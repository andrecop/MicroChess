#pragma once
#include <stdint.h>

// Solo dichiarazioni (extern). Le definizioni stanno in sprites.cpp.

// === Board tiles & borders ===
extern const uint16_t board_white[];
extern const uint16_t board_black[];

extern const uint16_t board_border_tl[];
extern const uint16_t board_border_t[];
extern const uint16_t board_border_tr[];
extern const uint16_t board_border_r[];
extern const uint16_t board_border_br[];
extern const uint16_t board_border_b[];
extern const uint16_t board_border_bl[];
extern const uint16_t board_border_l[];

// === Pieces (black/white) ===
extern const uint16_t black_rook[];
extern const uint16_t black_knight[];
extern const uint16_t black_bishop[];
extern const uint16_t black_queen[];
extern const uint16_t black_king[];
extern const uint16_t black_pawn[];

extern const uint16_t white_rook[];
extern const uint16_t white_knight[];
extern const uint16_t white_bishop[];
extern const uint16_t white_queen[];
extern const uint16_t white_king[];
extern const uint16_t white_pawn[];

// === Shadows ===
extern const uint16_t shadow_chess[];
extern const uint16_t shadow_board_black[];
extern const uint16_t shadow_board_white[];

// === Coordinates ===
extern const uint16_t letter_a[];
extern const uint16_t letter_b[];
extern const uint16_t letter_c[];
extern const uint16_t letter_d[];
extern const uint16_t letter_e[];
extern const uint16_t letter_f[];
extern const uint16_t letter_g[];
extern const uint16_t letter_h[];

extern const uint16_t number_1[];
extern const uint16_t number_2[];
extern const uint16_t number_3[];
extern const uint16_t number_4[];
extern const uint16_t number_5[];
extern const uint16_t number_6[];
extern const uint16_t number_7[];
extern const uint16_t number_8[];

// === Info panel / texts ===
extern const uint16_t text_your_turn[];
extern const uint16_t text_pc_turn[];
extern const uint16_t text_g1_turn[];
extern const uint16_t text_g2_turn[];

extern const uint16_t info_border_tl[];
extern const uint16_t info_border_t[];
extern const uint16_t info_border_tr[];
extern const uint16_t info_border_r[];
extern const uint16_t info_border_br[];
extern const uint16_t info_border_b[];
extern const uint16_t info_border_bl[];
extern const uint16_t info_border_l[];
extern const uint16_t info_border_cl[];
extern const uint16_t info_border_cr[];

// (opzionale, se usato nello sfondo del menu)
extern const uint16_t menu_main_background[];

// === EDGE overlays (white/yellow/red) per TUTTI i pezzi ===
// Pawn
extern const uint16_t edge_white_pawn[];
extern const uint16_t edge_yellow_pawn[];
extern const uint16_t edge_red_pawn[];

// Rook
extern const uint16_t edge_white_rook[];
extern const uint16_t edge_yellow_rook[];
extern const uint16_t edge_red_rook[];

// Knight
extern const uint16_t edge_white_knight[];
extern const uint16_t edge_yellow_knight[];
extern const uint16_t edge_red_knight[];

// Bishop
extern const uint16_t edge_white_bishop[];
extern const uint16_t edge_yellow_bishop[];
extern const uint16_t edge_red_bishop[];

// Queen
extern const uint16_t edge_white_queen[];
extern const uint16_t edge_yellow_queen[];
extern const uint16_t edge_red_queen[];

// King
extern const uint16_t edge_white_king[];
extern const uint16_t edge_yellow_king[];
extern const uint16_t edge_red_king[];

// Fallback “generico”
extern const uint16_t edge_white_piece[];
extern const uint16_t edge_yellow_piece[];
extern const uint16_t edge_red_piece[];

// Ghost/selector
extern const uint16_t white_piece[];
extern const uint16_t black_piece[];
extern const uint16_t edge_white_piece[];

