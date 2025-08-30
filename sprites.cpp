#include <stdint.h>
#define SPRITES_DEFINE

// === Board tiles & borders ===
#include "board_white.h"
#include "board_black.h"

#include "board_border_tl.h"
#include "board_border_t.h"
#include "board_border_tr.h"
#include "board_border_r.h"
#include "board_border_br.h"
#include "board_border_b.h"
#include "board_border_bl.h"
#include "board_border_l.h"

// === Pieces (black/white) ===
#include "black_rook.h"
#include "black_knight.h"
#include "black_bishop.h"
#include "black_queen.h"
#include "black_king.h"
#include "black_pawn.h"

#include "white_rook.h"
#include "white_knight.h"
#include "white_bishop.h"
#include "white_queen.h"
#include "white_king.h"
#include "white_pawn.h"

// === Shadows ===
#include "shadow_chess.h"
#include "shadow_board_black.h"
#include "shadow_board_white.h"

// === Coordinates ===
#include "letter_a.h"
#include "letter_b.h"
#include "letter_c.h"
#include "letter_d.h"
#include "letter_e.h"
#include "letter_f.h"
#include "letter_g.h"
#include "letter_h.h"
#include "number_1.h"
#include "number_2.h"
#include "number_3.h"
#include "number_4.h"
#include "number_5.h"
#include "number_6.h"
#include "number_7.h"
#include "number_8.h"

// === Info panel / texts ===
#include "text_your_turn.h"
#include "text_pc_turn.h"
#include "text_g1_turn.h"
#include "text_g2_turn.h"

#include "info_border_tl.h"
#include "info_border_t.h"
#include "info_border_tr.h"
#include "info_border_r.h"
#include "info_border_br.h"
#include "info_border_b.h"
#include "info_border_bl.h"
#include "info_border_l.h"
#include "info_border_cl.h"
#include "info_border_cr.h"

// (opzionale, se lo usi nello sfondo menu)
#include "menu_main_background.h"

// === EDGE overlays (white/yellow/red) per TUTTI i pezzi ===
// Pedone (già presenti, li lascio qui per completezza)
#include "edge_white_pawn.h"
#include "edge_yellow_pawn.h"
#include "edge_red_pawn.h"

// Torre
#include "edge_white_rook.h"
#include "edge_yellow_rook.h"
#include "edge_red_rook.h"

// Cavallo
#include "edge_white_knight.h"
#include "edge_yellow_knight.h"
#include "edge_red_knight.h"

// Alfiere
#include "edge_white_bishop.h"
#include "edge_yellow_bishop.h"
#include "edge_red_bishop.h"

// Regina
#include "edge_white_queen.h"
#include "edge_yellow_queen.h"
#include "edge_red_queen.h"

// Re
#include "edge_white_king.h"
#include "edge_yellow_king.h"
#include "edge_red_king.h"

// Fallback “generico” (se in futuro vorrai usarli)
#include "edge_white_piece.h"
#include "edge_yellow_piece.h"
#include "edge_red_piece.h"

#include "white_piece.h"
#include "black_piece.h"
#include "edge_white_piece.h"
