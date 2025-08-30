#include <stdint.h>
#define SPRITES_DEFINE

// === Board tiles & borders ===
#include "spr/board/board_white.h"
#include "spr/board/board_black.h"

#include "spr/board/border/board_border_tl.h"
#include "spr/board/border/board_border_t.h"
#include "spr/board/border/board_border_tr.h"
#include "spr/board/border/board_border_r.h"
#include "spr/board/border/board_border_br.h"
#include "spr/board/border/board_border_b.h"
#include "spr/board/border/board_border_bl.h"
#include "spr/board/border/board_border_l.h"

// === Pieces (black/white) ===
#include "spr/chess/black/black_rook.h"
#include "spr/chess/black/black_knight.h"
#include "spr/chess/black/black_bishop.h"
#include "spr/chess/black/black_queen.h"
#include "spr/chess/black/black_king.h"
#include "spr/chess/black/black_pawn.h"

#include "spr/chess/white/white_rook.h"
#include "spr/chess/white/white_knight.h"
#include "spr/chess/white/white_bishop.h"
#include "spr/chess/white/white_queen.h"
#include "spr/chess/white/white_king.h"
#include "spr/chess/white/white_pawn.h"

// === Shadows ===
#include "spr/board/shadow/shadow_chess.h"
#include "spr/board/shadow/shadow_board_black.h"
#include "spr/board/shadow/shadow_board_white.h"

// === Coordinates ===
#include "spr/window/font/letter/letter_a.h"
#include "spr/window/font/letter/letter_b.h"
#include "spr/window/font/letter/letter_c.h"
#include "spr/window/font/letter/letter_d.h"
#include "spr/window/font/letter/letter_e.h"
#include "spr/window/font/letter/letter_f.h"
#include "spr/window/font/letter/letter_g.h"
#include "spr/window/font/letter/letter_h.h"
#include "spr/window/font/number/number_1.h"
#include "spr/window/font/number/number_2.h"
#include "spr/window/font/number/number_3.h"
#include "spr/window/font/number/number_4.h"
#include "spr/window/font/number/number_5.h"
#include "spr/window/font/number/number_6.h"
#include "spr/window/font/number/number_7.h"
#include "spr/window/font/number/number_8.h"

// === Info panel / texts ===
#include "spr/window/info/text/text_your_turn.h"
#include "spr/window/info/text/text_pc_turn.h"
#include "spr/window/info/text/text_g1_turn.h"
#include "spr/window/info/text/text_g2_turn.h"

#include "spr/window/info/border/info_border_tl.h"
#include "spr/window/info/border/info_border_t.h"
#include "spr/window/info/border/info_border_tr.h"
#include "spr/window/info/border/info_border_r.h"
#include "spr/window/info/border/info_border_br.h"
#include "spr/window/info/border/info_border_b.h"
#include "spr/window/info/border/info_border_bl.h"
#include "spr/window/info/border/info_border_l.h"
#include "spr/window/info/border/info_border_cl.h"
#include "spr/window/info/border/info_border_cr.h"

// (opzionale, se lo usi nello sfondo menu)
#include "spr/window/background/menu_main_background.h"

// === EDGE overlays (white/yellow/red) per TUTTI i pezzi ===
// Pedone (già presenti, li lascio qui per completezza)
#include "spr/chess/edge/white/edge_white_pawn.h"
#include "spr/chess/edge/white/edge_yellow_pawn.h"
#include "spr/chess/edge/red/edge_red_pawn.h"

// Torre
#include "spr/chess/edge/white/edge_white_rook.h"
#include "spr/chess/edge/white/edge_yellow_rook.h"
#include "spr/chess/edge/red/edge_red_rook.h"

// Cavallo
#include "spr/chess/edge/white/edge_white_knight.h"
#include "spr/chess/edge/white/edge_yellow_knight.h"
#include "spr/chess/edge/red/edge_red_knight.h"

// Alfiere
#include "spr/chess/edge/white/edge_white_bishop.h"
#include "spr/chess/edge/white/edge_yellow_bishop.h"
#include "spr/chess/edge/red/edge_red_bishop.h"

// Regina
#include "spr/chess/edge/white/edge_white_queen.h"
#include "spr/chess/edge/white/edge_yellow_queen.h"
#include "spr/chess/edge/red/edge_red_queen.h"

// Re
#include "spr/chess/edge/white/edge_white_king.h"
#include "spr/chess/edge/white/edge_yellow_king.h"
#include "spr/chess/edge/red/edge_red_king.h"

// Fallback “generico” (se in futuro vorrai usarli)
#include "spr/chess/edge/white/edge_white_piece.h"
#include "spr/chess/edge/white/edge_yellow_piece.h"
#include "spr/chess/edge/red/edge_red_piece.h"

#include "spr/chess/white/white_piece.h"
#include "spr/chess/black/black_piece.h"
#include "spr/chess/edge/white/edge_white_piece.h"
