#include <Arduino.h>
#include "board.h"
#include "config.h"
#include "render.h"
#include "sprites.h"
#include "ui.h"

// Se la funzione è definita in ui.cpp o altrove:
extern void drawPiece16x32_withShadow(int file, int rank, const uint16_t *sprite, int w, int h);

// ====================== Fallback config ======================
#ifndef GHOST_W
#define GHOST_W 16
#define GHOST_H 16
#endif

#ifndef PIECE_OVERLAP_DIR
// -1: lo sprite 16x32 sborda sulla casella SOPRA (r-1)   |  +1: sborda sulla casella SOTTO (r+1)
#define PIECE_OVERLAP_DIR -1
#endif

// ====================== Stato ======================
Piece    boardState[8][8];
int      selFile = 0, selRank = 6;        // A2 (f=0,r=6) - bianchi al turno
bool     selectionLocked = false;
TurnSide turnSide = TURN_WHITE;

// ===== Modalità mossa (ghost targets) =====
static int  mvF[32];
static int  mvR[32];
static int  mvN   = 0;
static int  mvSel = 0;
static bool moveMode = false;

// ====================== Helper di base ======================
bool isInside(int f,int r) { return (unsigned)f < 8u && (unsigned)r < 8u; }

bool isWhitePiece(Piece p) {
  switch (p) {
    case W_PAWN: case W_ROOK: case W_KNIGHT: case W_BISHOP: case W_QUEEN: case W_KING: return true;
    default: return false;
  }
}
bool isBlackPiece(Piece p) {
  switch (p) {
    case B_PAWN: case B_ROOK: case B_KNIGHT: case B_BISHOP: case B_QUEEN: case B_KING: return true;
    default: return false;
  }
}

// Mappa pezzo -> sprite 16x32
static const uint16_t* spriteForPiece(Piece p) {
  switch (p) {
    case W_PAWN:   return white_pawn;
    case W_ROOK:   return white_rook;
    case W_KNIGHT: return white_knight;
    case W_BISHOP: return white_bishop;
    case W_QUEEN:  return white_queen;
    case W_KING:   return white_king;

    case B_PAWN:   return black_pawn;
    case B_ROOK:   return black_rook;
    case B_KNIGHT: return black_knight;
    case B_BISHOP: return black_bishop;
    case B_QUEEN:  return black_queen;
    case B_KING:   return black_king;

    default:       return nullptr;
  }
}

// fallback dimensioni 16x16 se i .h dei border non espongono macro
#ifndef BOARD_BORDER_T_W
#define BOARD_BORDER_T_W 16
#define BOARD_BORDER_T_H 16
#endif
#ifndef BOARD_BORDER_TL_W
#define BOARD_BORDER_TL_W 16
#define BOARD_BORDER_TL_H 16
#endif
#ifndef BOARD_BORDER_TR_W
#define BOARD_BORDER_TR_W 16
#define BOARD_BORDER_TR_H 16
#endif

// Edge sprite per pezzo+colore (come drawEdgeForPiece, ma restituisce il puntatore)
static const uint16_t* edgeSpriteForPieceColor(Piece p, EdgeColor col) {
  auto pick = [&](const uint16_t* w, const uint16_t* y, const uint16_t* rd)->const uint16_t* {
    return (col == EDGE_YELLOW_C) ? y : (col == EDGE_RED_C) ? rd : w;
  };
  switch (p) {
    // bianchi
    case W_PAWN:   return pick(edge_white_pawn,   edge_yellow_pawn,   edge_red_pawn);
    case W_ROOK:   return pick(edge_white_rook,   edge_yellow_rook,   edge_red_rook);
    case W_KNIGHT: return pick(edge_white_knight, edge_yellow_knight, edge_red_knight);
    case W_BISHOP: return pick(edge_white_bishop, edge_yellow_bishop, edge_red_bishop);
    case W_QUEEN:  return pick(edge_white_queen,  edge_yellow_queen,  edge_red_queen);
    case W_KING:   return pick(edge_white_king,   edge_yellow_king,   edge_red_king);
    // neri (stesse silhouette)
    case B_PAWN:   return pick(edge_white_pawn,   edge_yellow_pawn,   edge_red_pawn);
    case B_ROOK:   return pick(edge_white_rook,   edge_yellow_rook,   edge_red_rook);
    case B_KNIGHT: return pick(edge_white_knight, edge_yellow_knight, edge_red_knight);
    case B_BISHOP: return pick(edge_white_bishop, edge_yellow_bishop, edge_red_bishop);
    case B_QUEEN:  return pick(edge_white_queen,  edge_yellow_queen,  edge_red_queen);
    case B_KING:   return pick(edge_white_king,   edge_yellow_king,   edge_red_king);
    default:       return nullptr;
  }
}

// Ritorna l'indice del target (f,r) in mvF/mvR, o -1 se non è un target
static int findMoveTargetIndex(int f, int r) {
  for (int i=0;i<mvN;++i) if (mvF[i]==f && mvR[i]==r) return i;
  return -1;
}

#ifndef BOARD_BORDER_T_W
#define BOARD_BORDER_T_W 16
#define BOARD_BORDER_T_H 16
#endif
#ifndef BOARD_BORDER_TL_W
#define BOARD_BORDER_TL_W 16
#define BOARD_BORDER_TL_H 16
#endif
#ifndef BOARD_BORDER_TR_W
#define BOARD_BORDER_TR_W 16
#define BOARD_BORDER_TR_H 16
#endif

// PULIZIA pura della zona sopra (f0,r0):
// - se r0==0: sfondo #152a26 + bordo top (TL/T/TR) + metà ALTA del pezzo in (f,0) (se c'è).
// - altrimenti: ridisegna la cella r0-1 (tile, ombre, bottom-16 del pezzo).
static void redrawCellAboveStrict(int f0, int r0) {
  const int f = f0;
  const int r = r0 - 1;   // "sopra" la casella r0

  // --- BORDO SUPERIORE ---
  if (r < 0) {
    const int xTop = px_x(f);
    const int yTop = px_y(0) - 16;

    // 0) sfondo pieno
    gfx->fillRect(xTop, yTop, 16, 16, UI_BG_COLOR_565);

    // 1) segmento/angolo bordo
    if (f == 0)      drawRGB565_Colorkey(xTop, yTop, board_border_tl, BOARD_BORDER_TL_W, BOARD_BORDER_TL_H);
    else if (f == 7) drawRGB565_Colorkey(xTop, yTop, board_border_tr, BOARD_BORDER_TR_W, BOARD_BORDER_TR_H);
    else             drawRGB565_Colorkey(xTop, yTop, board_border_t,  BOARD_BORDER_T_W,  BOARD_BORDER_T_H);

    // 2) metà ALTA del pezzo nella (f,0) se presente — **niente edge qui**
    Piece below = boardState[0][f];
    if (below != EMPTY) {
      if (const uint16_t* spr = spriteForPiece(below)) {
        drawRGB565_Colorkey_Partial(xTop, yTop, spr, 16, 32, 0, 0, 16, 16);
      }
    }
    return;
  }

  // --- CASO NORMALE: c'è una casella sopra ---
  const int x = px_x(f);
  const int y = px_y(r);
  const bool dark = ((f + r) & 1);

  // 1) tile
  if (dark) gfx->draw16bitRGBBitmap(x, y, board_black, BOARD_BLACK_W, BOARD_BLACK_H);
  else      gfx->draw16bitRGBBitmap(x, y, board_white, BOARD_WHITE_W, BOARD_WHITE_H);

  // 2) ombra del pezzo presente in (f,r)
  Piece q = boardState[r][f];
  if (q != EMPTY) {
    drawRGB565_Colorkey(x, y, shadow_chess, SHADOW_CHESS_W, SHADOW_CHESS_H);
  }

  // 3) ombra della scacchiera (bordo destro colonna 7)
  if (f == 7) {
    if (dark) drawRGB565_Colorkey(x, y, shadow_board_black, SHADOW_BOARD_BLACK_W, SHADOW_BOARD_BLACK_H);
    else      drawRGB565_Colorkey(x, y, shadow_board_white, SHADOW_BOARD_WHITE_W, SHADOW_BOARD_WHITE_H);
  }

  // 4) bottom 16 del pezzo in (f,r)
  if (q != EMPTY) {
    if (const uint16_t* spr = spriteForPiece(q)) {
      drawRGB565_Colorkey_Partial(x, y, spr, 16, 32, 0, 16, 16, 16);
    }
  }
}

// ====================== Disegno celle/pezzi ======================
static void _redrawCellBaseAndPiece(int f, int r) {
  const bool dark = ((f + r) & 1);
  const int x = px_x(f), y = px_y(r);

  if (dark) gfx->draw16bitRGBBitmap(x, y, board_black, BOARD_BLACK_W, BOARD_BLACK_H);
  else      gfx->draw16bitRGBBitmap(x, y, board_white, BOARD_WHITE_W, BOARD_WHITE_H);

  // Ombra bordo destro (colonna 7)
  if (f == 7) {
    if (dark) drawRGB565_Colorkey(x, y, shadow_board_black, SHADOW_BOARD_BLACK_W, SHADOW_BOARD_BLACK_H);
    else      drawRGB565_Colorkey(x, y, shadow_board_white, SHADOW_BOARD_WHITE_W, SHADOW_BOARD_WHITE_H);
  }

  // Pezzo (se presente)
  Piece p = boardState[r][f];
  if (p != EMPTY) {
    const uint16_t* spr = spriteForPiece(p);
    if (spr) drawPiece16x32_withShadow(f, r, spr, 16, 32);
  }
}

// Blit parziale: ridisegna solo il "cappello" 16×16 del pezzo nella casella adiacente lungo l'overlap
static void redrawOverlapNeighborCap(int f, int r) {
  int rn = r + PIECE_OVERLAP_DIR;
  if (!isInside(f, rn)) return;
  Piece q = boardState[rn][f];
  if (q == EMPTY) return;

  const uint16_t* spr = spriteForPiece(q);
  if (!spr) return;

  const int x = px_x(f);
  const int yPieceTop = px_y(rn) - 16; // top della sprite 16x32 del vicino
  drawRGB565_Colorkey_Partial(x, yPieceTop, spr, 16, 32, 0, 0, 16, 16);
}

void redrawCell(int f, int r) {
  if (!isInside(f,r)) return;
  _redrawCellBaseAndPiece(f,r);

  // Evita di coprire l’edge del selezionato: se il "vicino lungo overlap"
  // è proprio la casella selezionata, NON ridisegnare il suo cap 16x16.
  int rn = r + PIECE_OVERLAP_DIR;   // -1 se lo sbordo è verso SOPRA
  if (!(rn == selRank && f == selFile)) {
    redrawOverlapNeighborCap(f,r);
  }
}

// Ridisegna il "blocco" interessato quando cambi selezione:
// 1) sopra della vecchia, 2) vecchia, 3) sotto della vecchia,
// 4) nuova selezionata (composito), 5) sotto della nuova
void applySelectionRedrawOrder(int oldF,int oldR,int newF,int newR) {
  // Vecchia selezione: sopra -> centro -> sotto
  redrawCellAboveStrict(oldF, oldR);
  if (isInside(oldF, oldR))   redrawCell(oldF, oldR);
  if (isInside(oldF, oldR+1)) redrawCell(oldF, oldR+1);

  // Nuova selezione: PREPARA la fascia sopra...
  redrawCellAboveStrict(newF, newR);
  // ...poi disegna la selezione (pezzo + edge) in primo piano
  drawSelectionComposite(newF, newR);

  // Ridisegna sotto nuova. (redrawCell ora NON ridisegna il cap se il vicino è la selezione)
  if (isInside(newF, newR+1)) redrawCell(newF, newR+1);

  selFile = newF;
  selRank = newR;
}



void redrawSelectionRegion(int f, int r) {
  if (!isInside(f,r)) return;
  if (isInside(f, r-1)) redrawCell(f, r-1);
  redrawCell(f, r);
  if (isInside(f, r+1)) redrawCell(f, r+1);
}

// ====================== Edge / Overlay selezione ======================
void drawEdgeForPiece(int f, int r, EdgeColor col) {
  if (!isInside(f,r)) return;
  Piece p = boardState[r][f];
  if (p == EMPTY) return;

  auto pick = [&](const uint16_t* w, const uint16_t* y, const uint16_t* rd)->const uint16_t* {
    return (col == EDGE_YELLOW_C) ? y : (col == EDGE_RED_C) ? rd : w;
  };

  const uint16_t* spr = nullptr;
  switch (p) {
    // Bianchi
    case W_PAWN:   spr = pick(edge_white_pawn,   edge_yellow_pawn,   edge_red_pawn);   break;
    case W_ROOK:   spr = pick(edge_white_rook,   edge_yellow_rook,   edge_red_rook);   break;
    case W_KNIGHT: spr = pick(edge_white_knight, edge_yellow_knight, edge_red_knight); break;
    case W_BISHOP: spr = pick(edge_white_bishop, edge_yellow_bishop, edge_red_bishop); break;
    case W_QUEEN:  spr = pick(edge_white_queen,  edge_yellow_queen,  edge_red_queen);  break;
    case W_KING:   spr = pick(edge_white_king,   edge_yellow_king,   edge_red_king);   break;
    // Neri: usiamo le stesse silhouette
    case B_PAWN:   spr = pick(edge_white_pawn,   edge_yellow_pawn,   edge_red_pawn);   break;
    case B_ROOK:   spr = pick(edge_white_rook,   edge_yellow_rook,   edge_red_rook);   break;
    case B_KNIGHT: spr = pick(edge_white_knight, edge_yellow_knight, edge_red_knight); break;
    case B_BISHOP: spr = pick(edge_white_bishop, edge_yellow_bishop, edge_red_bishop); break;
    case B_QUEEN:  spr = pick(edge_white_queen,  edge_yellow_queen,  edge_red_queen);  break;
    case B_KING:   spr = pick(edge_white_king,   edge_yellow_king,   edge_red_king);   break;
    default: break;
  }
  if (!spr) return;

  const int x = px_x(f);
  const int y = px_y(r) - 16;  // edge 16x32
  drawRGB565_Colorkey(x, y, spr, 16, 32);
}

void drawSelectionOverlay() {
  if (!isInside(selFile, selRank)) return;
  if (boardState[selRank][selFile] == EMPTY) return;
  drawEdgeForPiece(selFile, selRank, selectionLocked ? EDGE_YELLOW_C : EDGE_WHITE_C);
}

void drawSelectionComposite(int f, int r) {
  if (!isInside(f,r)) return;
  _redrawCellBaseAndPiece(f, r);                             // casella + pezzo
  if (boardState[r][f] != EMPTY) {
    drawEdgeForPiece(f, r, selectionLocked ? EDGE_YELLOW_C : EDGE_WHITE_C); // edge sopra a tutto
  }
  // Rimetti il "cap" del vicino lungo overlap
  redrawOverlapNeighborCap(f, r);
}

// Utility: rimetti la selezione in primo piano (utile con ghost/pulse)
void bringSelectionToFront() {
  if (!isInside(selFile, selRank)) return;
  drawSelectionComposite(selFile, selRank);
}

// ====================== Inizializzazione & disegno pezzi ======================
void initBoardStateStart() {
  for (int r=0;r<8;++r) for (int f=0;f<8;++f) boardState[r][f] = EMPTY;

  // Neri in alto (rank 0-1)
  boardState[0][0]=B_ROOK;   boardState[0][1]=B_KNIGHT; boardState[0][2]=B_BISHOP; boardState[0][3]=B_QUEEN;
  boardState[0][4]=B_KING;   boardState[0][5]=B_BISHOP; boardState[0][6]=B_KNIGHT; boardState[0][7]=B_ROOK;
  for (int f=0; f<8; ++f) boardState[1][f]=B_PAWN;

  // Bianchi in basso (rank 6-7)
  boardState[7][0]=W_ROOK;   boardState[7][1]=W_KNIGHT; boardState[7][2]=W_BISHOP; boardState[7][3]=W_QUEEN;
  boardState[7][4]=W_KING;   boardState[7][5]=W_BISHOP; boardState[7][6]=W_KNIGHT; boardState[7][7]=W_ROOK;
  for (int f=0; f<8; ++f) boardState[6][f]=W_PAWN;

  selFile = 0; selRank = 6;         // A2
  selectionLocked = false;
  turnSide = TURN_WHITE;

  mvN = 0; mvSel = 0; moveMode = false;
}

void drawPiecesFromState() {
  for (int r=0;r<8;++r) for (int f=0;f<8;++f) {
    Piece p = boardState[r][f];
    if (p == EMPTY) continue;
    const uint16_t* spr = spriteForPiece(p);
    if (spr) drawPiece16x32_withShadow(f, r, spr, 16, 32);
  }
}

// ====================== Logica mosse & validazione ======================
static inline bool canLand(bool whiteMover, int tf, int tr) {
  if (!isInside(tf,tr)) return false;
  Piece t = boardState[tr][tf];
  if (t == EMPTY) return true;
  return whiteMover ? isBlackPiece(t) : isWhitePiece(t);
}

static bool legalMove_Pawn(int ff,int fr,int tf,int tr, bool whiteMover) {
  int dir = whiteMover ? -1 : +1;
  // avanti 1
  if (tf==ff && tr==fr+dir && boardState[tr][tf]==EMPTY) return true;
  // avanti 2 da riga iniziale
  bool startRank = whiteMover ? (fr==6) : (fr==1);
  if (tf==ff && startRank && tr==fr+2*dir &&
      boardState[fr+dir][ff]==EMPTY && boardState[fr+2*dir][ff]==EMPTY) return true;
  // catture
  if (tr==fr+dir && (tf==ff-1 || tf==ff+1)) {
    Piece t = boardState[tr][tf];
    if (t!=EMPTY && (whiteMover?isBlackPiece(t):isWhitePiece(t))) return true;
  }
  return false;
}

static bool legalMove_Knight(int ff,int fr,int tf,int tr, bool whiteMover) {
  int df = tf-ff, dr = tr-fr;
  int adf = df<0?-df:df, adr = dr<0?-dr:dr;
  if (!((adf==1 && adr==2) || (adf==2 && adr==1))) return false;
  Piece t = boardState[tr][tf];
  if (t==EMPTY) return true;
  return whiteMover ? isBlackPiece(t) : isWhitePiece(t);
}

bool pieceHasAnyMove(int f, int r) {
  if (!isInside(f,r)) return false;
  const Piece p = boardState[r][f];
  if (p == EMPTY) return false;

  const bool moverIsWhite = isWhitePiece(p);

  switch (p) {
    case W_PAWN:
    case B_PAWN: {
      int dir = moverIsWhite ? -1 : +1;
      if (isInside(f, r+dir) && boardState[r+dir][f]==EMPTY) return true;
      bool startRank = moverIsWhite ? (r==6) : (r==1);
      if (startRank && isInside(f, r+2*dir) &&
          boardState[r+dir][f]==EMPTY && boardState[r+2*dir][f]==EMPTY) return true;
      if (canLand(moverIsWhite, f-1, r+dir) && boardState[r+dir][f-1]!=EMPTY) return true;
      if (canLand(moverIsWhite, f+1, r+dir) && boardState[r+dir][f+1]!=EMPTY) return true;
      return false;
    }
    case W_KNIGHT:
    case B_KNIGHT: {
      static const int D[8][2] = {{+1,-2},{+2,-1},{+2,+1},{+1,+2},{-1,+2},{-2,+1},{-2,-1},{-1,-2}};
      for (int i=0;i<8;++i) {
        int tf=f+D[i][0], tr=r+D[i][1];
        if (canLand(moverIsWhite, tf, tr)) return true;
      }
      return false;
    }
    default:
      return false; // altri pezzi non ancora implementati
  }
}

static void doMoveNoChecks(int ff,int fr,int tf,int tr) {
  Piece moving = boardState[fr][ff];
  boardState[fr][ff] = EMPTY;
  boardState[tr][tf] = moving;

  // PARTENZA: pulisci la cella X e poi "ripara" la cella sopra X con ordine rigoroso
  redrawCell(ff, fr);
  redrawCellAboveStrict(ff, fr);    // <<< aggiunta

  // ARRIVO: ridisegna Y (se vuoi simmetria perfetta, puoi anche chiamare qui
  // redrawCellAboveStrict(tf, tr); ma la richiesta specifica solo sopra X)
  redrawCell(tf, tr);
  redrawCellAboveStrict(tf, tr);   // opzionale, rifinisce la fascia sopra Y
}

bool tryMoveSelectedTo(int tf,int tr) {
  int ff = selFile, fr = selRank;
  if (!isInside(tf,tr) || !isInside(ff,fr)) return false;

  Piece p = boardState[fr][ff];
  if (p==EMPTY) return false;

  // Solo turno del lato corretto
  if (turnSide==TURN_WHITE && !isWhitePiece(p)) return false;
  if (turnSide==TURN_BLACK && !isBlackPiece(p)) return false;

  bool legal = false;
  const bool moverIsWhite = isWhitePiece(p);
  switch (p) {
    case W_PAWN: case B_PAWN:
      legal = legalMove_Pawn(ff,fr,tf,tr,moverIsWhite); break;
    case W_KNIGHT: case B_KNIGHT:
      legal = legalMove_Knight(ff,fr,tf,tr,moverIsWhite); break;
    default:
      legal = false;
  }
  if (!legal) return false;

  doMoveNoChecks(ff,fr,tf,tr);

  // aggiorna selezione sulla nuova casella
  selFile = tf; selRank = tr;
  selectionLocked = false;               // torna bianco
  turnSide = (turnSide==TURN_WHITE)?TURN_BLACK:TURN_WHITE;
  drawSelectionOverlay();                // nuovo overlay
  return true;
}

// ====================== Ghost / Modalità mossa ======================
static inline void addMoveTarget(int tf, int tr) {
  if (mvN < 32) { mvF[mvN] = tf; mvR[mvN] = tr; mvN++; }
}

static void drawGhostAt(int f, int r, bool selected) {
  const uint16_t* ghost = (turnSide == TURN_WHITE) ? white_piece : black_piece;
  drawRGB565_Colorkey(px_x(f), px_y(r), ghost, GHOST_W, GHOST_H);
  if (selected) drawRGB565_Colorkey(px_x(f), px_y(r), edge_white_piece, GHOST_W, GHOST_H);
}

static void gatherMovesForSelected() {
  mvN = 0; mvSel = 0;

  const int f = selFile, r = selRank;
  const Piece p = boardState[r][f];
  const bool moverIsWhite = isWhitePiece(p);

  // Non proporre nulla se il pezzo non è del lato al turno
  if ((turnSide == TURN_WHITE && !moverIsWhite) ||
      (turnSide == TURN_BLACK &&  moverIsWhite)) return;

  switch (p) {
    case W_PAWN:
    case B_PAWN: {
      int dir = moverIsWhite ? -1 : +1;
      // avanti 1
      if (isInside(f, r+dir) && boardState[r+dir][f] == EMPTY) {
        addMoveTarget(f, r+dir);
        // avanti 2 da rank iniziale
        bool startRank = moverIsWhite ? (r==6) : (r==1);
        if (startRank && boardState[r+2*dir][f]==EMPTY) addMoveTarget(f, r+2*dir);
      }
      // catture
      if (canLand(moverIsWhite, f-1, r+dir) && boardState[r+dir][f-1]!=EMPTY) addMoveTarget(f-1, r+dir);
      if (canLand(moverIsWhite, f+1, r+dir) && boardState[r+dir][f+1]!=EMPTY) addMoveTarget(f+1, r+dir);
    } break;

    case W_KNIGHT:
    case B_KNIGHT: {
      static const int D[8][2] = {{+1,-2},{+2,-1},{+2,+1},{+1,+2},{-1,+2},{-2,+1},{-2,-1},{-1,-2}};
      for (int i=0;i<8;++i) {
        int tf = f + D[i][0], tr = r + D[i][1];
        if (canLand(moverIsWhite, tf, tr)) addMoveTarget(tf, tr);
      }
    } break;

    default: break; // altri pezzi: TODO
  }
}

// Visualizza il target di mossa su (f,r):
// - se la casella è occupata: edge rosso (non selezionato) o edge bianco (selezionato)
// - se è vuota: ghost + (se selezionato) bordo bianco 16x16
static void drawMoveTargetViz(int f, int r, bool selected) {
  if (!isInside(f,r)) return;

  if (boardState[r][f] != EMPTY) {
    // pezzo presente: edge bianco se è il target selezionato, altrimenti rosso
    drawEdgeForPiece(f, r, selected ? EDGE_WHITE_C : EDGE_RED_C);
  } else {
    const uint16_t* ghost = (turnSide == TURN_WHITE) ? white_piece : black_piece;
    drawRGB565_Colorkey(px_x(f), px_y(r), ghost, GHOST_W, GHOST_H);
    if (selected) {
      drawRGB565_Colorkey(px_x(f), px_y(r), edge_white_piece, GHOST_W, GHOST_H);
    }
  }
}

void showMoveTargetsForSelection() {
  gatherMovesForSelected();
  if (mvN <= 0) return;

  moveMode = true;
  mvSel = 0;

  // Assicura la selezione sopra a tutto
  drawSelectionComposite(selFile, selRank);

  // Disegna i ghost (pulendo prima le celle target)
  for (int i=0;i<mvN;++i) {
    const bool isSel = (i == mvSel);
    redrawCell(mvF[i], mvR[i]);                 // pulizia cella target
    redrawCellAboveStrict(mvF[i], mvR[i]);      // <<< pulizia della cella SOPRA (o bordo)
    drawMoveTargetViz(mvF[i], mvR[i], isSel);   // edge rosso/bianco o ghost
  }
  bringSelectionToFront();
}

void clearMoveTargets() {
  if (mvN <= 0 && !moveMode) return;

  // Disattiva la modalità mossa PRIMA di ridisegnare, così
  // redrawCellAboveStrict NON riposiziona la metà alta dell'edge sul bordo
  moveMode = false;

  for (int i=0; i<mvN; ++i) {
    redrawCell(mvF[i], mvR[i]);            // pulizia casella target
    redrawCellAboveStrict(mvF[i], mvR[i]);  // pulizia fascia sopra / bordo superiore
  }

  mvN = 0;
  mvSel = 0;

  // Rimetti la selezione in primo piano (se è sulla riga 0 e vuoi anche il top-border completo,
  // puoi, se preferisci, aggiungere qui: redrawCellAboveStrict(selFile, selRank);)
  bringSelectionToFront();
}


void selectNextMoveTarget(int delta) {
  if (!moveMode || mvN <= 0) return;
  int old = mvSel;
  mvSel = (mvSel + delta) % mvN;
  if (mvSel < 0) mvSel += mvN;

  // Vecchio target: ridisegna cella e ghost non selezionato
// Vecchio target
  redrawCell(mvF[old], mvR[old]);
  redrawCellAboveStrict(mvF[old], mvR[old]);    // <<< elimina eventuale bordo residuo
  drawMoveTargetViz(mvF[old], mvR[old], false);

  // Nuovo target
  redrawCell(mvF[mvSel], mvR[mvSel]);
  redrawCellAboveStrict(mvF[mvSel], mvR[mvSel]); // <<< idem per passaggi bianco↔rosso↔ghost
  drawMoveTargetViz(mvF[mvSel], mvR[mvSel], true);

  bringSelectionToFront();
}

bool confirmSelectedMoveTarget() {
  if (!moveMode || mvN <= 0) return false;
  int tf = mvF[mvSel], tr = mvR[mvSel];

  bool ok = tryMoveSelectedTo(tf, tr);
  clearMoveTargets();      // ripulisce ghost e riporta overlay selezione

  return ok;
}
