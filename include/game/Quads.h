#ifndef GAME_QUADS_H
#define GAME_QUADS_H

#include <dolphin/types.h>

/* A screen rectangle and its texture coordinates. */
typedef struct TexturedRect {
    s16 x0, y0, x1, y1;
    s16 u0, v0, u1, v1;
} TexturedRect;

void DrawQuadAtPointsF(TexturedRect *uvRect, s32 x0, s32 y0, s32 x1, s32 y1, s32 x2, s32 y2, s32 x3, s32 y3, f32 depth);
void DrawQuadAtPoints(TexturedRect *uvRect, s16 depth, s32 x0, s32 y0, s32 x1, s32 y1, s32 x2, s32 y2, s32 x3, s32 y3);
void DrawQuadAtCorners(TexturedRect *uvRect, s16 depth, s32 x0, s32 y0, s32 x1, s32 y1);

void SetColoredTexturedQuadState(s32 flush);
void SetTexturedQuadState(s32 flush);
void SetTexturedBlendState(void);
void EnableBlendingA(void);
void EnableBlendingB(void);

void DrawQuad(TexturedRect *rect, s32 depth);
void DrawColoredQuad(TexturedRect *rect, s16 depth, u32 color);
void DrawColoredQuadOffset(TexturedRect *rect, s16 depth, u32 color, s32 dx, s32 dy);
void DrawQuadOffsetXYU(TexturedRect *rect, s16 depth, s32 dx, s32 dy, s16 du);
void DrawQuadOffsetXY(TexturedRect *rect, s16 depth, s32 dx, s32 dy);
void DrawQuadOffsetY(TexturedRect *rect, s16 depth, s32 dy);
void DrawQuadOffsetXU(TexturedRect *rect, s16 depth, s32 dx, s32 du);
void DrawQuadOffsetX(TexturedRect *rect, s16 depth, s32 dx);

/* A screen rectangle in float pixels: corners (x0,y0)-(x1,y1). */
typedef struct FloatRect {
    f32 x0, y0, x1, y1;
} FloatRect;

/* A rectangle in a texture: corners (u0,v0)-(u1,v1) as s16 texture
 * coordinates with 14 fraction bits. */
typedef struct UvRect {
    s16 u0, v0, u1, v1;
} UvRect;

/* A 0x18-byte-stride quad record: f32 screen-space corners (x0,y0)-(x1,y1)
 * plus its texture rectangle - the widget/UI system's own float-precision
 * sibling of TexturedRect (above) (which is all s16, including position).
 */
typedef struct FloatUvRect {
    f32 x0, y0, x1, y1;
    UvRect uv;
} FloatUvRect;

void DrawFloatUvRectQuadOffsetXY(FloatUvRect *rect, f32 depth, f32 dx, f32 dy);
void DrawFloatUvRectQuadOffsetX(FloatUvRect *rect, f32 depth, f32 dx);
void DrawColoredFloatUvRectQuad(FloatUvRect *rect, u32 color, f32 depth);
void DrawFloatUvRectQuad(FloatUvRect *rect, f32 depth);

void DrawColoredQuadAtCorners(TexturedRect *uvRect, s16 depth, u32 color, s32 x0, s32 y0, s32 x1, s32 y1);

#endif
