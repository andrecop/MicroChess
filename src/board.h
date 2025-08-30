#pragma once
#include <stdint.h>

enum Piece : uint8_t {
  EMPTY = 0,
  W_PAWN, W_ROOK, W_KNIGHT, W_BISHOP, W_QUEEN, W_KING,
  B_PAWN, B_ROOK, B_KNIGHT, B_BISHOP, B_QUEEN, B_KING
};

enum TurnSide { TURN_WHITE, TURN_BLACK };

extern Piece boardState[8][8]; // [rank][file]

extern int lastFromFile, lastFromRank, lastToFile, lastToRank;
void setLastMove(int ff,int fr,int tf,int tr);

// Cursore & selezione
extern int selFile, selRank;     // 0..7
extern bool selectionLocked;     // false: bordo bianco, true: giallo
extern TurnSide turnSide;

void initBoardStateStart();

// helpers logici
bool isInside(int f, int r);
bool isWhitePiece(Piece p);
bool isBlackPiece(Piece p);

// draw dal model
void drawPiecesFromState();
void redrawCell(int f, int r);

// --- compositi per selezione (usati da input.cpp)
void drawSelectionComposite(int f, int r);
void redrawSelectionRegion(int f, int r);

// overlays
enum EdgeColor { EDGE_WHITE_C, EDGE_YELLOW_C, EDGE_RED_C };
void drawEdgeForPiece(int f, int r, EdgeColor col);
void drawSelectionOverlay();

// logica minima mosse (per ora W_PAWN)
bool pieceHasAnyMove(int f, int r);

void applySelectionRedrawOrder(int oldF,int oldR,int newF,int newR);

// Modalità mossa: target “ghost”
void showMoveTargetsForSelection();         // calcola e disegna i target
void clearMoveTargets();                    // ripulisce i ghost
void selectNextMoveTarget(int delta);       // -1=prev, +1=next
bool confirmSelectedMoveTarget();           // applica la mossa selezionata

bool tryMoveSelectedTo(int tf,int tr);
void bringSelectionToFront();
