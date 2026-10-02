#ifndef GAME_DRAWFLOATUVRECTQUAD_H
#define GAME_DRAWFLOATUVRECTQUAD_H

#include <dolphin/types.h>

/* A 0x18-byte-stride quad record: f32 screen-space corners (x0,y0)-(x1,y1)
 * plus s16 texture UV corners (u0,v0)-(u1,v1) - the widget/UI system's own
 * float-precision sibling of game/DrawQuad.h's TexturedRect (which is all
 * s16, including position). Real name unconfirmed.
 *
 * The trailing 8 bytes are the UV corners. DrawChampionOverlay also copies them
 * as two whole words (sometimes through float registers) and adjusts the v
 * halves in place, hence the word/float views over the same bytes. */
typedef struct FloatUvUvCorners {
    s16 u0, v0, u1, v1;
} FloatUvUvCorners;

typedef struct FloatUvRect {
    f32 x0, y0, x1, y1;
    union {
        FloatUvUvCorners corners;
        s32 words[2];
        f32 floats[2];
    } uv;
} FloatUvRect;

void DrawFloatUvRectQuadOffsetXY(FloatUvRect *rect, f32 depth, f32 dx, f32 dy);
void DrawFloatUvRectQuadOffsetX(FloatUvRect *rect, f32 depth, f32 dx);
void DrawColoredFloatUvRectQuad(FloatUvRect *rect, u32 color, f32 depth);
void DrawFloatUvRectQuad(FloatUvRect *rect, f32 depth);

#endif
