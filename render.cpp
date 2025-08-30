#include "render.h"

Arduino_DataBus *bus = new Arduino_ESP32SPI(
  TFT_DC, TFT_CS, TFT_SCK, TFT_MOSI, -1 /*MISO*/, FSPI
);
Arduino_GFX *gfx = new Arduino_ST7789(
  bus, TFT_RST, 0 /*rotation*/, true /*IPS*/, 240, 240, 0, 0
);

void setupDisplay() { gfx->begin(80000000); }

int px_x(int f) { return X0 + f * STRIDE; }
int px_y(int r) { return Y0 + r * STRIDE; }

void drawRGB565_Colorkey(int x, int y, const uint16_t *spr, int w, int h) {
  for (int row = 0; row < h; ++row) {
    int count = 0; static uint16_t line[240];
    for (int col = 0; col < w; ++col) {
      uint16_t px = spr[row*w + col];
      if (px != COLORKEY) line[count++] = px;
      else { if (count) { gfx->draw16bitRGBBitmap(x + col - count, y + row, line, count, 1); count = 0; } }
    }
    if (count) gfx->draw16bitRGBBitmap(x + w - count, y + row, line, count, 1);
  }
}

void drawRGB565_Colorkey_Partial(
  int dx, int dy,
  const uint16_t *src, int srcW, int srcH,
  int sx, int sy, int w, int h
) {
  // Clipping di sicurezza sui limiti sorgente
  if (sx < 0) { w += sx; dx -= sx; sx = 0; }
  if (sy < 0) { h += sy; dy -= sy; sy = 0; }
  if (sx + w > srcW) w = srcW - sx;
  if (sy + h > srcH) h = srcH - sy;
  if (w <= 0 || h <= 0) return;

  // Piccolo: loop per-pixel (area max 16x16) → ok in termini di prestazioni
  for (int j = 0; j < h; ++j) {
    const uint16_t *row = src + (sy + j) * srcW + sx;
    int y = dy + j;
    for (int i = 0; i < w; ++i) {
      uint16_t c = row[i];
      if (c != COLORKEY) gfx->drawPixel(dx + i, y, c);
    }
  }
}
