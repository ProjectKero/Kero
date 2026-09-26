#ifndef GAME_DRAWFLOATUVRECTQUAD_H
#define GAME_DRAWFLOATUVRECTQUAD_H

#include <dolphin/types.h>

/* A 0x18-byte-stride quad record: f32 screen-space corners (x0,y0)-(x1,y1)
 * plus s16 texture UV corners (u0,v0)-(u1,v1) - the widget/UI system's own
 * float-precision sibling of game/DrawQuad.h's TexturedRect (which is all
 * s16, including position). Real name unconfirmed.
 *
 * The trailing 8 bytes are genuinely polytypical across producers: the UV
 * halfwords here, but f32+s32 or s32+s32 pairs in the widget records that
 * fn_8000E3A4 copies onto the stack (real disasm reads them as such) and
 * 2 f32s in HubRect-style records (HubRect keeps its own typedef) - hence
 * the union rather than 4 plain s16s. */
typedef struct FloatUvUvCorners {
    s16 u0, v0, u1, v1;
} FloatUvUvCorners;

typedef struct FloatUvRect {
    f32 x0, y0, x1, y1;
    union {
        FloatUvUvCorners corners;
        f32 f0x10;
        s32 w0x10, w0x14;
    } uv;
} FloatUvRect;

void DrawFloatUvRectQuad(FloatUvRect *rect, f32 depth);

#endif
