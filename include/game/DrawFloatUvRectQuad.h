#ifndef GAME_DRAWFLOATUVRECTQUAD_H
#define GAME_DRAWFLOATUVRECTQUAD_H

#include <dolphin/types.h>

/* A 0x18-byte-stride quad record: f32 screen-space corners (x0,y0)-(x1,y1)
 * plus s16 texture UV corners (u0,v0)-(u1,v1) - the widget/UI system's own
 * float-precision sibling of game/DrawQuad.h's TexturedRect (which is all
 * s16, including position). Real name unconfirmed. */
typedef struct FloatUvRect {
    f32 x0, y0, x1, y1;
    s16 u0, v0, u1, v1;
} FloatUvRect;

void DrawFloatUvRectQuad(void *rect, f32 depth);

#endif
