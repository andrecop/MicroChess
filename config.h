#pragma once
#define JOY_DEBUG 1
#define JOY_ACTIVE_HIGH 0   // se il tuo joystick dà HIGH quando premi, metti 1
#include <Arduino.h>

// ===== PIN (ESP32-C3 + ST7789 240x240)
#define TFT_SCK   4
#define TFT_MOSI  6
#define TFT_CS    7
#define TFT_DC    5
#define TFT_RST   3
// (BLK a 3V3 fisso)

// ===== Color & layout
static const uint16_t BG = 0x1144; // #152a26
static const uint16_t COLORKEY = 0x0001;

// Board
static const int X0 = 21;
static const int Y0 = 86;
static const int STRIDE = 16;

// Pannelli a destra
static const int TURN_X = 167, TURN_Y = 86,  TURN_W = 64, TURN_H = 32;
static const int MOVES_X = 167, MOVES_Y = 123, MOVES_W = 64, MOVES_H = 91;

// Colori pannelli
static const uint16_t TURN_BG_WHITE = 0xA5D8; // #a6bac4
static const uint16_t TURN_BG_BLACK = 0x7189; // #70334c
static const uint16_t MOVES_BG      = 0xA514; // #878787
static const uint16_t MOVES_FG      = 0xFFFF; // white

// Joystick 5-dir (active-low con pull-up)
// Joystick pins (ESP32-C3, tutti con INPUT_PULLUP)
#define JOY_UP_PIN     1
#define JOY_DOWN_PIN   2
#define JOY_LEFT_PIN   20
#define JOY_RIGHT_PIN  21
#define JOY_BTN_PIN    7


// Fallback size (se non definite negli header sprite)
#ifndef BOARD_WHITE_W
  #define BOARD_WHITE_W 16
  #define BOARD_WHITE_H 16
#endif
#ifndef BOARD_BLACK_W
  #define BOARD_BLACK_W 16
  #define BOARD_BLACK_H 16
#endif
#ifndef SHADOW_CHESS_W
  #define SHADOW_CHESS_W 16
  #define SHADOW_CHESS_H 16
#endif
#ifndef SHADOW_BOARD_BLACK_W
  #define SHADOW_BOARD_BLACK_W 16
  #define SHADOW_BOARD_BLACK_H 16
#endif
#ifndef SHADOW_BOARD_WHITE_W
  #define SHADOW_BOARD_WHITE_W 16
  #define SHADOW_BOARD_WHITE_H 16
#endif

#ifndef BLACK_PAWN_W
  #define BLACK_PAWN_W 16
  #define BLACK_PAWN_H 32
#endif
#ifndef WHITE_PAWN_W
  #define WHITE_PAWN_W 16
  #define WHITE_PAWN_H 32
#endif

#ifndef TEXT_YOUR_TURN_W
  #define TEXT_YOUR_TURN_W 64
  #define TEXT_YOUR_TURN_H 32
#endif
#ifndef TEXT_PC_TURN_W
  #define TEXT_PC_TURN_W 64
  #define TEXT_PC_TURN_H 32
#endif
#ifndef TEXT_G1_TURN_W
  #define TEXT_G1_TURN_W 64
  #define TEXT_G1_TURN_H 32
#endif
#ifndef TEXT_G2_TURN_W
  #define TEXT_G2_TURN_W 64
  #define TEXT_G2_TURN_H 32
#endif

#ifndef GHOST_W
#define GHOST_W 16
#define GHOST_H 16
#endif

#ifndef PIECE_OVERLAP_DIR
#define PIECE_OVERLAP_DIR +1   // +1 = il pezzo 16x32 sborda sulla casella SOTTO (r+1)
                               // -1 = sborda sulla casella SOPRA (r-1)
#endif

// Colore di sfondo pannello / bordo (hex #152a26 -> RGB565 = 0x1144)
#ifndef UI_BG_COLOR_565
#define UI_BG_COLOR_565 0x1144
#endif
