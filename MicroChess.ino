#include "config.h"
#include "render.h"
#include "board.h"
#include "ui.h"
#include "input.h"
#include "sprites.h"

void setup() {
  Serial.begin(115200);
  Serial.println("Start");

  setupDisplay();
  setupJoystick();

  // Sfondo
  gfx->fillScreen(BG);

  // Board + decorazioni
  drawBoard16();
  drawBorder16();
  drawRightColumnShadow();

  // Strisce catture
  drawCaptureRow_Black();
  drawCaptureRow_White();

  // Notazione
  drawLetters();
  drawNumbers();

  // Pannelli a destra
  drawTurnPanel(TURN_WHITE, LABEL_YOUR);
  clearMoves();
  drawInfoFrame();

  // Stato logico + pezzi + overlay iniziale
  initBoardStateStart();
  drawPiecesFromState();
  applySelectionRedrawOrder(selFile, selRank, selFile, selRank);
  
  clearMoves();
  pushMove("e2-e4");
  pushMove("e7-e5");
}

void loop() {
  JoyEvt e = readJoystickEvent();
  if (e != J_NONE) handleJoyEvent(e);

  updateSelectionPulse();   // <-- aggiungi questo
  updateMoveLongPress();

}
