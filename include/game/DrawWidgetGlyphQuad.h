#ifndef _GAME_DRAWWIDGETGLYPHQUAD
#define _GAME_DRAWWIDGETGLYPHQUAD

#include <dolphin/types.h>
#include "game/Message.h"

/* The glyph grid draws' pen: position, the current glyph's advance, the
 * row height and the packed RGBA8 vertex color. */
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
