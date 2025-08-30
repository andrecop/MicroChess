#pragma once
#include <Arduino_GFX_Library.h>
#include "config.h"

extern Arduino_GFX *gfx;

void setupDisplay();

// helpers
int px_x(int f);
int px_y(int r);

// blit colorkey
void drawRGB565_Colorkey(int x, int y, const uint16_t *spr, int w, int h);

// Blit parziale con trasparenza: copia un sotto-rettangolo dello sprite
void drawRGB565_Colorkey_Partial(
  int dx, int dy,
  const uint16_t *src, int srcW, int srcH,
  int sx, int sy, int w, int h
);
