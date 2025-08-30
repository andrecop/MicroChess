#pragma once
#include "config.h"
#include "render.h"
#include "board.h"
#include "sprites.h"

void drawLastMoveHighlight();

// Board & decorazioni
void drawBoard16();
void drawBorder16();
void drawRightColumnShadow();

// Notazione
void drawLetters();
void drawNumbers();

// Strisce catture
void drawCaptureRow_Black();
void drawCaptureRow_White();

// Turn panel
enum TurnLabel { LABEL_YOUR, LABEL_PC, LABEL_G1, LABEL_G2 };
void drawTurnPanel(TurnSide side, TurnLabel label);

// Moves panel (64x91) + history (5 righe, 4 char a 13px)
void clearMoves();
void pushMove(const char* moveText);
void drawMovesHistory();

// Info frame a destra
void drawInfoFrame();

// Util usata da board.cpp
void drawPiece16x32_withShadow(int file, int rank, const uint16_t *sprite, int w, int h);
