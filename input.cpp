// input.cpp
#include "input.h"
#include "config.h"
#include "board.h"
#include "ui.h"
#include "render.h"
#include <Arduino.h>

// --- Long-press (cancel) ---
static bool     btnPendingConfirm = false;  // stiamo decidendo se "short" (conferma) o "long" (annulla)
static uint32_t btnDownAt         = 0;
#ifndef BTN_LONG_MS
#define BTN_LONG_MS 600
#endif

static inline void redrawBelowSelected() {
  const int f = selFile, r = selRank;
  if (isInside(f, r+1)) redrawCell(f, r+1);   // se la tua y è invertita, usa (r-1)
}

// --- Pulse non-bloccante ---
static bool     selPulseActive = false;
static uint32_t selPulseUntil  = 0;
static uint32_t lastPulseAt    = 0;   // anti-spam per autorepeat

static inline void triggerSelectionPulse() {
  // layering corretto (giallo)
  applySelectionRedrawOrder(selFile, selRank, selFile, selRank);

  // flash bianco
  drawEdgeForPiece(selFile, selRank, EDGE_WHITE_C);

  // >>> assicurati che la casella inferiore resti sopra
  redrawBelowSelected();

  selPulseActive = true;
  selPulseUntil  = millis() + 120;
  lastPulseAt    = millis();
}

void updateSelectionPulse() {
  if (selPulseActive && (int32_t)(millis() - selPulseUntil) >= 0) {
    // torna al composito “giallo” con layering corretto (include sotto nuova)
    applySelectionRedrawOrder(selFile, selRank, selFile, selRank);
    selPulseActive = false;
  }
}

// Piccolo feedback quando la selezione è lockata
static void pulseLockedSelection() {
  // ridisegno completo per rispettare il layering
  applySelectionRedrawOrder(selFile, selRank, selFile, selRank);
  // un brevissimo "flash" bianco->giallo
  drawEdgeForPiece(selFile, selRank, EDGE_WHITE_C);
  delay(200);
  // torna giallo
  applySelectionRedrawOrder(selFile, selRank, selFile, selRank);
}

// ====== Debug opzionale ======
#ifndef JOY_DEBUG
#define JOY_DEBUG 0
#endif

// ====== Pin candidati (mappa fissa da config.h) ======
static const uint8_t CAND_PINS[5] = {
  JOY_UP_PIN, JOY_DOWN_PIN, JOY_LEFT_PIN, JOY_RIGHT_PIN, JOY_BTN_PIN
};
enum { IDX_UP=0, IDX_DOWN=1, IDX_LEFT=2, IDX_RIGHT=3, IDX_BTN=4 };

// ====== Baseline per-pin (livello "a riposo") ======
static uint8_t g_idle[5] = {HIGH,HIGH,HIGH,HIGH,HIGH};

// Lettura grezza del pin i-esimo
static inline int rawIdx(uint8_t i) { return digitalRead(CAND_PINS[i]); }

// Premuto = diverso dal livello a riposo (vale per active-low e active-high)
static inline bool pressedIdx(uint8_t i) { return (uint8_t)rawIdx(i) != g_idle[i]; }

// Helper “logici”
static inline bool P_UP()    { return pressedIdx(IDX_UP); }
static inline bool P_DOWN()  { return pressedIdx(IDX_DOWN); }
static inline bool P_LEFT()  { return pressedIdx(IDX_LEFT); }
static inline bool P_RIGHT() { return pressedIdx(IDX_RIGHT); }
static inline bool P_BTN()   { return pressedIdx(IDX_BTN); }

// ====== Cattura baseline (media di campioni) ======
static void captureIdle() {
  const int NS = 16;
  for (int i=0;i<5;++i) {
    int ones = 0;
    for (int k=0;k<NS;++k) { ones += rawIdx(i); delay(1); }
    g_idle[i] = (ones >= (NS/2)) ? HIGH : LOW;
  }
#if JOY_DEBUG
  Serial.print("[JOY] idle U="); Serial.print(g_idle[IDX_UP]);
  Serial.print(" D="); Serial.print(g_idle[IDX_DOWN]);
  Serial.print(" L="); Serial.print(g_idle[IDX_LEFT]);
  Serial.print(" R="); Serial.print(g_idle[IDX_RIGHT]);
  Serial.print(" B="); Serial.println(g_idle[IDX_BTN]);
#endif
}

// ====== Movimento selezione: salta al prossimo pezzo amico ======
static void moveCursorToNextFriendly(int df, int dr) {
  if (selectionLocked) { pulseLockedSelection(); return; }  // <-- aggiungi questa riga
  // normalizza direzione a -1/0/+1
  if (df < 0) df = -1; else if (df > 0) df = 1; else df = 0;
  if (dr < 0) dr = -1; else if (dr > 0) dr = 1; else dr = 0;
  if (df == 0 && dr == 0) return;

  int f = selFile, r = selRank;
  for (;;) {
    f += df; r += dr;
    if (!isInside(f,r)) return; // bordo: ignora
    Piece p = boardState[r][f];
    if (p == EMPTY) continue;

    bool friendly = (turnSide == TURN_WHITE) ? isWhitePiece(p) : isBlackPiece(p);
    if (!friendly) return; // avversario “blocca” la vista, non si seleziona

    // sposta l’highlight
    applySelectionRedrawOrder(selFile, selRank, f, r);
    return;
  }
}

// Compat per eventuali chiamate esterne
void moveCursor(int df, int dr) { moveCursorToNextFriendly(df, dr); }

// ====== API ======
void setupJoystick() {
  // Tutti in PULLUP (funziona anche se hai resistenze esterne)
  for (int i=0;i<5;++i) pinMode(CAND_PINS[i], INPUT_PULLUP);
  delay(5);
  captureIdle();
}

JoyEvt readJoystickEvent() {
  // Priorità: BTN > LEFT > RIGHT > UP > DOWN
  JoyEvt now = J_NONE;
  if (P_BTN())       now = J_BTN;
  else if (P_LEFT())   now = J_LEFT;
  else if (P_RIGHT())  now = J_RIGHT;
  else if (P_UP())     now = J_UP;
  else if (P_DOWN())   now = J_DOWN;

  // Debounce + autorepeat solo per direzioni
  static JoyEvt   stable   = J_NONE;
  static JoyEvt   lastSent = J_NONE;
  static uint32_t tChange  = 0;
  static uint32_t tRepeat  = 0;

  uint32_t ms = millis();

#if JOY_DEBUG
  static JoyEvt lastLog = J_NONE;
  if (now != lastLog) {
    lastLog = now;
    Serial.print("[JOY] ");
    Serial.println(
      now==J_BTN?"BTN":
      now==J_LEFT?"LEFT":
      now==J_RIGHT?"RIGHT":
      now==J_UP?"UP":
      now==J_DOWN?"DOWN":"none"
    );
  }
#endif

  if (now != stable) {                // cambiamento: avvia debounce
    stable  = now;
    tChange = ms;
    tRepeat = 0;
    return J_NONE;
  }

  if (ms - tChange < 30) return J_NONE; // debounce 30ms

  if (stable == J_NONE) {              // rilasciato
    lastSent = J_NONE;
    tRepeat  = 0;
    return J_NONE;
  }

  // fronte di salita (prima emissione)
  if (lastSent != stable) {
    lastSent = stable;
    if (stable != J_BTN) tRepeat = ms + 450; // delay iniziale repeat
    else tRepeat = 0;
    return stable;
  }

  // hold: autorepeat (no BTN)
  if (stable != J_BTN && tRepeat && (int32_t)(ms - tRepeat) >= 0) {
    tRepeat = ms + 150;
    return stable;
  }

  return J_NONE;
}

void updateMoveLongPress() {
  if (!btnPendingConfirm) return;

  // Leggi stato attuale del bottone (stessa logica dei tasti)
  // P_BTN() è "premuto" se diverso da baseline
  bool held = P_BTN();

  if (held) {
    // Cancella se superato il tempo di long-press
    if ((int32_t)(millis() - btnDownAt) >= (int32_t)BTN_LONG_MS) {
      clearMoveTargets();                           // rimuovi i ghost (no-op se non in moveMode)
      selectionLocked = false;                      // sblocca selezione
      applySelectionRedrawOrder(selFile, selRank, selFile, selRank); // layering pulito
      btnPendingConfirm = false;
      // (opzionale) feedback annullamento: edge bianco rapido
      // triggerSelectionPulse();
    }
    return; // ancora tenuto premuto
  }

  // Rilasciato PRIMA della soglia => conferma mossa sul target selezionato
  if ((int32_t)(millis() - btnDownAt) < (int32_t)BTN_LONG_MS) {
    if (!confirmSelectedMoveTarget()) {
      // se per qualche motivo la conferma fallisce (nessun target ecc.)
      triggerSelectionPulse(); // feedback
    }
  }
  btnPendingConfirm = false;
}

void handleJoyEvent(JoyEvt e) {
  // Se siamo lockati e abbiamo i target di mossa -> le frecce ciclano i target
  // (altrimenti, se lockati ma senza target, pulse e basta)
  switch (e) {
    case J_LEFT:
    case J_UP:
      if (selectionLocked) {
        if (/* c'è move mode? */ true) { selectNextMoveTarget(-1); }
        else { /* feedback */ triggerSelectionPulse(); }
      } else {
        moveCursorToNextFriendly(e==J_LEFT?-1:0, e==J_UP?-1:0);
      }
      break;

    case J_RIGHT:
    case J_DOWN:
      if (selectionLocked) {
        if (/* c'è move mode? */ true) { selectNextMoveTarget(+1); }
        else { triggerSelectionPulse(); }
      } else {
        moveCursorToNextFriendly(e==J_RIGHT?+1:0, e==J_DOWN?+1:0);
      }
      break;

    case J_BTN: {
      Piece p = boardState[selRank][selFile];
      bool sideOk = (turnSide==TURN_WHITE) ? isWhitePiece(p) : isBlackPiece(p);

      if (!selectionLocked) {
        // Primo click: entra in modalità mossa (se pezzo valido)
        if (!sideOk || !pieceHasAnyMove(selFile, selRank)) {
          blinkIllegalSelection();
        } else {
          selectionLocked = true;                       // bordo giallo
          applySelectionRedrawOrder(selFile, selRank, selFile, selRank);
          showMoveTargetsForSelection();               // disegna i ghost
        }
      } else {
        // Siamo lockati: NON confermare subito — aspetta se è short o long
        if (!btnPendingConfirm) {                      // evita doppie attivazioni
          btnPendingConfirm = true;
          btnDownAt         = millis();
          // (opzionale) mini feedback visivo:
          // triggerSelectionPulse();
        }
      }
    } break;


    default: break;
  }
}

void blinkIllegalSelection() {
  drawEdgeForPiece(selFile, selRank, EDGE_RED_C);
  delay(90);
  redrawCell(selFile, selRank);
  drawSelectionOverlay();
}
