#include "ui.h"
#include "config.h"
#include "render.h"
#include "sprites.h"
#include <string.h>

// === helper pieces
void drawPiece16x32_withShadow(int file, int rank, const uint16_t *sprite, int w, int h) {
  drawRGB565_Colorkey(px_x(file), px_y(rank), shadow_chess, SHADOW_CHESS_W, SHADOW_CHESS_H);
  drawRGB565_Colorkey(px_x(file), px_y(rank) - (h - STRIDE), sprite, w, h);
}

// === board 8x8
void drawBoard16() {
  for (int r = 0; r < 8; ++r)
    for (int f = 0; f < 8; ++f) {
      const bool dark = ((f + r) & 1);
      const int x = px_x(f), y = px_y(r);
      if (dark) gfx->draw16bitRGBBitmap(x, y, board_black, BOARD_BLACK_W, BOARD_BLACK_H);
      else      gfx->draw16bitRGBBitmap(x, y, board_white, BOARD_WHITE_W, BOARD_WHITE_H);
    }
}

// Cornici board
void drawBorder16() {
  const int W = 8 * STRIDE, H = 8 * STRIDE;
  drawRGB565_Colorkey(X0 - 16, Y0 - 16, board_border_tl, 16,16);
  for (int i = 0; i < 8; ++i)
    drawRGB565_Colorkey(X0 + i*16, Y0 - 16, board_border_t, 16,16);
  drawRGB565_Colorkey(X0 + W, Y0 - 16, board_border_tr, 16,16);

  for (int i = 0; i < 8; ++i)
    drawRGB565_Colorkey(X0 + W, Y0 + i*16, board_border_r, 16,16);

  drawRGB565_Colorkey(X0 + W - 1, Y0 + H - 1, board_border_br, 16,16);
  for (int i = 0; i < 8; ++i)
    drawRGB565_Colorkey(X0 + i*16, Y0 + H, board_border_b, 16,16);
  drawRGB565_Colorkey(X0 - 16 + 1, Y0 + H - 1, board_border_bl, 16,16);

  for (int i = 0; i < 8; ++i)
    drawRGB565_Colorkey(X0 - 16, Y0 + i*16, board_border_l, 16,16);
}

// Ombra colonna destra board
void drawRightColumnShadow() {
  const int f = 7;
  for (int r = 0; r < 8; ++r) {
    const bool dark = ((f + r) & 1);
    const int x = px_x(f), y = px_y(r);
    if (dark) drawRGB565_Colorkey(x, y, shadow_board_black, SHADOW_BOARD_BLACK_W, SHADOW_BOARD_BLACK_H);
    else      drawRGB565_Colorkey(x, y, shadow_board_white, SHADOW_BOARD_WHITE_W, SHADOW_BOARD_WHITE_H);
  }
}

// Notazione (numeri -5px a sinistra; lettere +5px in basso)
static const uint16_t* lettersArr[8] = {
  letter_a, letter_b, letter_c, letter_d, letter_e, letter_f, letter_g, letter_h
};
static const uint16_t* numbersArr[8] = {
  number_1, number_2, number_3, number_4, number_5, number_6, number_7, number_8
};
void drawLetters() {
  const int y = Y0 + 8*STRIDE + 5;
  for (int f = 0; f < 8; ++f)
    drawRGB565_Colorkey(px_x(f), y, lettersArr[f], 16, 16);
}
void drawNumbers() {
  for (int r = 0; r < 8; ++r) {
    // usa 7 - r per mappare 0..7 -> 8..1
    drawRGB565_Colorkey(X0 - 21, px_y(r), numbersArr[7 - r], 16, 16);
  }
}

// Strisce catture (14 tasselli) — Y: 13 (neri), 47 (bianchi)
static void drawTileStrip16(int x0, int y0, int count, bool dark) {
  for (int i = 0; i < count; ++i) {
    int x = x0 + i*16;
    if (dark) gfx->draw16bitRGBBitmap(x, y0, board_black, 16, 16);
    else      gfx->draw16bitRGBBitmap(x, y0, board_white, 16, 16);
  }
}
static void drawStripBorder16(int x0, int y0, int count) {
  const int W = count * 16, H = 16;
  drawRGB565_Colorkey(x0 - 16,     y0 - 16,    board_border_tl, 16,16);
  for (int i = 0; i < count; ++i)
    drawRGB565_Colorkey(x0 + i*16, y0 - 16,    board_border_t,  16,16);
  drawRGB565_Colorkey(x0 + W,      y0 - 16,    board_border_tr, 16,16);
  drawRGB565_Colorkey(x0 + W,      y0,         board_border_r,  16,16);
  drawRGB565_Colorkey(x0 + W - 1,  y0 + H - 1, board_border_br, 16,16);
  for (int i = 0; i < count; ++i)
    drawRGB565_Colorkey(x0 + i*16, y0 + H,     board_border_b,  16,16);
  drawRGB565_Colorkey(x0 - 16 + 1, y0 + H - 1, board_border_bl, 16,16);
  drawRGB565_Colorkey(x0 - 16,     y0,         board_border_l,  16,16);
}
static void drawStripRightShadow(int x0, int y0, int count, bool darkRight) {
  const int xf = x0 + (count - 1) * 16;
  if (darkRight) drawRGB565_Colorkey(xf, y0, shadow_board_black, 16,16);
  else           drawRGB565_Colorkey(xf, y0, shadow_board_white, 16,16);
}
void drawCaptureRow_Black() {
  const int X = 8, Y = 13, N = 14;
  drawTileStrip16(X, Y, N, true);
  drawStripBorder16(X, Y, N);
  drawStripRightShadow(X, Y, N, true);
}
void drawCaptureRow_White() {
  const int X = 8, Y = 47, N = 14;
  drawTileStrip16(X, Y, N, false);
  drawStripBorder16(X, Y, N);
  drawStripRightShadow(X, Y, N, false);
}

// Turn panel
static const uint16_t* _turnLabelSprite(TurnLabel L) {
  switch (L) {
    case LABEL_PC:  return text_pc_turn;
    case LABEL_G1:  return text_g1_turn;
    case LABEL_G2:  return text_g2_turn;
    default:        return text_your_turn;
  }
}
static void _turnLabelSize(TurnLabel L, int &w, int &h) {
  switch (L) {
    case LABEL_PC:  w = TEXT_PC_TURN_W;  h = TEXT_PC_TURN_H;  return;
    case LABEL_G1:  w = TEXT_G1_TURN_W;  h = TEXT_G1_TURN_H;  return;
    case LABEL_G2:  w = TEXT_G2_TURN_W;  h = TEXT_G2_TURN_H;  return;
    default:        w = TEXT_YOUR_TURN_W; h = TEXT_YOUR_TURN_H; return;
  }
}
void drawTurnPanel(TurnSide side, TurnLabel label) {
  gfx->fillRect(TURN_X, TURN_Y, TURN_W, TURN_H,
                (side == TURN_WHITE) ? TURN_BG_WHITE : TURN_BG_BLACK);
  int lw, lh; _turnLabelSize(label, lw, lh);
  int lx = TURN_X + (TURN_W - lw) / 2;
  int ly = TURN_Y + (TURN_H - lh) / 2;
  drawRGB565_Colorkey(lx, ly, _turnLabelSprite(label), lw, lh);
}

// ===== Moves panel 64x91 + history di 5 righe (4 char compressi 13px)
static const int MOVES_MAX_LOCAL = 5;
static char moves_buf[MOVES_MAX_LOCAL][5]; // 4 + '\0'
static int  moves_count = 0;

// sprite helper per lettere/numeri (riuso degli array locali in alto)
static const uint16_t* glyphSprite(char c) {
  if (c >= 'a' && c <= 'h') return lettersArr[c - 'a'];
  if (c >= 'A' && c <= 'H') return lettersArr[c - 'A'];
  if (c >= '1' && c <= '8') return numbersArr[c - '1'];
  return nullptr;
}

static void drawMovesPanel() { gfx->fillRect(MOVES_X, MOVES_Y, MOVES_W, MOVES_H, MOVES_BG); }

static void drawDash16(int x, int y) { gfx->fillRect(x + 3, y + 7, 10, 2, MOVES_FG); }
static void drawX16(int x, int y) {
  for (int i = 2; i <= 13; ++i) {
    gfx->drawPixel(x + i, y + i, MOVES_FG);
    gfx->drawPixel(x + i, y + 15 - i, MOVES_FG);
  }
}

// Disegna 16x16 ma ritagliato 13px (2 left + 1 right)
static void drawGlyph13(char c, int x, int y) {
  if (c == '-') { drawDash16(x, y); return; }
  if (c == 'x' || c == 'X') { drawX16(x, y); return; }

  const uint16_t* spr = glyphSprite(c);
  if (!spr) return;
  for (int j = 0; j < 16; ++j)
    for (int i = 0; i < 13; ++i) {
      uint16_t col = spr[j * 16 + (i + 2)];
      if (col != COLORKEY) gfx->drawPixel(x + i, y + j, col); // adegua colorkey se diverso
    }
}

// normalize a 4 char (filtra -, spazi; tiene a..h, 1..8, x/X)
static void normalizeMove4(const char* in, char out[5]) {
  int k = 0;
  for (const char* p = in; *p && k < 4; ++p) {
    char c = *p;
    bool ok = (c>='a'&&c<='h')||(c>='A'&&c<='H')||(c>='1'&&c<='8')||(c=='x')||(c=='X')||(c=='-');
    if (ok) {
      if (c!='-') out[k++] = c;
    }
  }
  while (k < 4) out[k++] = ' ';
  out[4]='\0';
}

void clearMoves() { moves_count = 0; drawMovesPanel(); }

void drawMovesHistory() {
  drawMovesPanel();
  for (int row=0; row<moves_count; ++row) {
    int gy = MOVES_Y + row*16;
    if (gy + 16 > MOVES_Y + MOVES_H) break;
    for (int col=0; col<4; ++col) {
      int gx = MOVES_X + col*13; // passo 13
      drawGlyph13(moves_buf[row][col], gx, gy);
    }
  }
}

void pushMove(const char* moveText) {
  char norm[5]; normalizeMove4(moveText, norm);
  if (moves_count < MOVES_MAX_LOCAL) {
    strncpy(moves_buf[moves_count], norm, 5);
    moves_count++;
  } else {
    for (int i=0;i<MOVES_MAX_LOCAL-1;++i) memcpy(moves_buf[i], moves_buf[i+1], 5);
    memcpy(moves_buf[MOVES_MAX_LOCAL-1], norm, 5);
  }
  drawMovesHistory();
}

// Info frame a destra (attorno a turno + mosse)
void drawInfoFrame() {
  const int X = TURN_X, Y = TURN_Y;
  const int Wt = 4, Ht = 8, TW = 16, TH = 16;
  drawRGB565_Colorkey(X - TW, Y - TH, info_border_tl, 16,16);
  for (int i = 0; i < Wt; ++i)
    drawRGB565_Colorkey(X + i*TW, Y - TH, info_border_t, 16,16);
  drawRGB565_Colorkey(X + Wt*TW, Y - TH, info_border_tr, 16,16);

  for (int r = 0; r < 2; ++r)
    drawRGB565_Colorkey(X + Wt*TW, Y + r*TH, info_border_r, 16,16);
  drawRGB565_Colorkey(X + Wt*TW, Y + 2*TH, info_border_cr, 16,16);
  for (int r = 3; r < Ht; ++r)
    drawRGB565_Colorkey(X + Wt*TW, Y + r*TH, info_border_r, 16,16);

  drawRGB565_Colorkey(X + Wt*TW - 1, Y + Ht*TH - 1, info_border_br, 16,16);
  for (int i = 0; i < Wt; ++i)
    drawRGB565_Colorkey(X + i*TW, Y + Ht*TH, info_border_b, 16,16);
  drawRGB565_Colorkey(X - TW + 1, Y + Ht*TH - 1, info_border_bl, 16,16);

  for (int r = 0; r < 2; ++r)
    drawRGB565_Colorkey(X - TW, Y + r*TH, info_border_l, 16,16);
  drawRGB565_Colorkey(X - TW, Y + 2*TH, info_border_cl, 16,16);
  for (int r = 3; r < Ht; ++r)
    drawRGB565_Colorkey(X - TW, Y + r*TH, info_border_l, 16,16);

  for (int i = 0; i < Wt; ++i)
    drawRGB565_Colorkey(X + i*TW, Y + 2*TH, info_border_b, 16,16);
}

static void fillDitherRect(int x,int y,int w,int h,uint16_t color) {
  for (int j=0;j<h;j++) {
    if ((j & 1)==0) continue;            // riga sì / riga no (effetto "trasparente")
    gfx->drawFastHLine(x, y+j, w, color);
  }
}

static void highlightSquare(int f,int r) {
  if (f<0||f>7||r<0||r>7) return;
  int x = px_x(f), y = px_y(r);
  // bordo giallo soft + fill a pattern
  uint16_t Y = 0xFFE0;                   // giallo
  gfx->drawRect(x, y, 16, 16, Y);
  fillDitherRect(x+1, y+1, 14, 14, Y);
}

void drawLastMoveHighlight() {
  // ridisegna le caselle coinvolte dalla mossa precedente
  // (prima assicurati che le celle siano disegnate, poi overlay)
  if (lastFromFile>=0) highlightSquare(lastFromFile, lastFromRank);
  if (lastToFile>=0)   highlightSquare(lastToFile,   lastToRank);
}
