#ifndef _GAME_DRAWWIDGETGLYPHQUAD
#define _GAME_DRAWWIDGETGLYPHQUAD

#include <dolphin/types.h>
#include "game/Message.h"

/* Real shared per-glyph draw-cursor block, ground-truth-disasm-confirmed as
 * this function's own 2nd argument: {x, y, z, advance, rowStep} (5 floats,
 * 0x14 bytes - matches game/DrawWidgetGlyphGrid.c's own `f32 local[5]`
 * exactly) immediately followed by a packed RGBA8 vertex `color` word at
 * +0x14. That caller declares `color` as a SEPARATE `u32` local (not a
 * field of `local[]`) - but its own already-confirmed-matching compiled
 * stack layout places it at exactly local+0x14 (`stw r27, 0x34(r1)`, right
 * after `local[5]` which starts at 0x20(r1), re-emitted immediately before
 * both real call sites here) - i.e. retail really does pass this as one
 * contiguous 0x18-byte block, and the current caller already reproduces
 * that layout without needing any change. */
typedef struct GlyphQuadCursor {
    f32 x;
    f32 y;
    f32 z;
    f32 advance;  /* this glyph's own pixel advance width */
    f32 rowStep;  /* the grid's per-row pixel height (constant across a row) */
    u32 color;    /* packed RGBA8, read back byte-by-byte (r,g,b,a in memory order) */
} GlyphQuadCursor;

void DrawWidgetGlyphQuad(FontAtlasContext *atlas, GlyphQuadCursor *cursor, s16 u, s16 v);

#endif
