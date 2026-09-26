#ifndef _GAME_LAYOUTGLYPHCELLS
#define _GAME_LAYOUTGLYPHCELLS

#include <dolphin/types.h>

/* One laid-out character: its font-atlas texture coordinates and its
 * screen position. */
typedef struct GlyphCell {
    f32 u;
    f32 v;
    s16 x;
    s16 y;
} GlyphCell;

s32 LayoutGlyphCellsCrLines(GlyphCell *cells, char *text, s32 x, s32 y, s32 lineHeight);
s32 LayoutGlyphCellsLfLines(GlyphCell *cells, char *text, s32 x, s32 y, s32 lineHeight);
s32 LayoutGlyphCells(GlyphCell *cells, char *text, s32 x, s32 y);

#endif
