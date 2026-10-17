#include "game/DrawNineSliceFrame.h"

#include "game/RenderPipeline.h"
#include "dolphin/types.h"
#include "game/DrawQuad.h"

/* A texture sub-rectangle in texels. */
typedef struct TexelRect {
    s16 u, v, width, height;
} TexelRect;

/* Source rectangle of each frame title, in texels of the 128-texel-wide
 * frame texture. */
TexelRect g_frameTitleTexels[1] = {
    {0x20, 0x60, 0x40, 0x20},
};

/* Texel coordinate -> TexturedRect UV (0x4000 = 1.0) on the 128-texel-wide
 * frame texture. */
#define FRAME_TEXEL_UV(t) (((t) << 14) / 128)

/**
 * @note Address: 0x800C06AC
 * @note Size: 0x150
 * @note Match: 100%
 *
 * Draws the four title-bar ornaments of a DrawNineSliceFrame window: a
 * 24x24 piece at (x0, y0) and (x2, y2) and a 32x32 piece at (x1, y1) and
 * (x3, y3), all from the frame texture.
 */
void DrawNineSliceTitleOrnaments(s32 x0, s32 y0, s32 x1, s32 y1, s32 x2, s32 y2, s32 x3, s32 y3, s32 depth) {
    TexturedRect quad;

    quad.x0 = x0;
    quad.x1 = x0 + 0x18;
    quad.y0 = y0;
    quad.y1 = y0 + 0x18;
    quad.u0 = 0x3000;
    quad.u1 = 0x3C00;
    quad.v0 = 0x1C00;
    quad.v1 = 0x2800;
    DrawQuad(&quad, depth);

    quad.x0 = x1;
    quad.x1 = x1 + 0x20;
    quad.y0 = y1;
    quad.y1 = y1 + 0x20;
    quad.u0 = 0x3000;
    quad.u1 = 0x4000;
    quad.v0 = 0xC00;
    quad.v1 = 0x1C00;
    DrawQuad(&quad, depth);

    quad.x0 = x2;
    quad.x1 = x2 + 0x18;
    quad.y0 = y2;
    quad.y1 = y2 + 0x18;
    quad.u0 = 0x3000;
    quad.u1 = 0x3C00;
    quad.v0 = 0x1C00;
    quad.v1 = 0x2800;
    DrawQuad(&quad, depth);

    quad.x0 = x3;
    quad.x1 = x3 + 0x20;
    quad.y0 = y3;
    quad.y1 = y3 + 0x20;
    quad.u0 = 0x3000;
    quad.u1 = 0x4000;
    quad.v0 = 0xC00;
    quad.v1 = 0x1C00;
    DrawQuad(&quad, depth);
}

/**
 * @note Address: 0x800C0294
 * @note Size: 0x418
 * @note Match: 100%
 *
 * Draws a nine-slice window frame filling `rect` from the frame texture:
 * 32x56 top corners, 32x32 bottom corners, stretched edges and centre. With
 * a `title` index >= 0 it also centres that entry of g_frameTitleTexels in
 * the 44-pixel title bar and draws the title bar ornaments (DrawNineSliceTitleOrnaments).
 */
void DrawNineSliceFrame(ScreenRect *rect, s32 depth, s32 title) {
    TexturedRect quad;

    FlushChannelState();

    /* top-left corner */
    quad.x0 = rect->x0;
    quad.x1 = rect->x0 + 0x20;
    quad.y0 = rect->y0;
    quad.y1 = rect->y0 + 0x38;
    quad.u0 = 0;
    quad.u1 = 0x1000;
    quad.v0 = 0;
    quad.v1 = 0x1C00;
    DrawQuad(&quad, depth);

    /* top-right corner */
    quad.x1 = rect->x1;
    quad.x0 = rect->x1 - 0x20;
    quad.y0 = rect->y0;
    quad.y1 = rect->y0 + 0x38;
    quad.u0 = 0x1400;
    quad.u1 = 0x2400;
    quad.v0 = 0;
    quad.v1 = 0x1C00;
    DrawQuad(&quad, depth);

    /* bottom-left corner */
    quad.x0 = rect->x0;
    quad.x1 = rect->x0 + 0x20;
    quad.y1 = rect->y1;
    quad.y0 = rect->y1 - 0x20;
    quad.u0 = 0;
    quad.u1 = 0x1000;
    quad.v0 = 0x2000;
    quad.v1 = 0x3000;
    DrawQuad(&quad, depth);

    /* bottom-right corner */
    quad.x1 = rect->x1;
    quad.x0 = rect->x1 - 0x20;
    quad.y1 = rect->y1;
    quad.y0 = rect->y1 - 0x20;
    quad.u0 = 0x1400;
    quad.u1 = 0x2400;
    quad.v0 = 0x2000;
    quad.v1 = 0x3000;
    DrawQuad(&quad, depth);

    /* left edge */
    quad.x0 = rect->x0;
    quad.x1 = rect->x0 + 0x20;
    quad.y0 = rect->y0 + 0x38;
    quad.y1 = rect->y1 - 0x20;
    quad.u0 = 0;
    quad.u1 = 0x1000;
    quad.v0 = 0x1C00;
    quad.v1 = 0x2000;
    DrawQuad(&quad, depth);

    /* right edge */
    quad.x1 = rect->x1;
    quad.x0 = rect->x1 - 0x20;
    quad.y0 = rect->y0 + 0x38;
    quad.y1 = rect->y1 - 0x20;
    quad.u0 = 0x1400;
    quad.u1 = 0x2400;
    quad.v0 = 0x1C00;
    quad.v1 = 0x2000;
    DrawQuad(&quad, depth);

    /* centre */
    quad.x0 = rect->x0 + 0x20;
    quad.x1 = rect->x1 - 0x20;
    quad.y0 = rect->y0 + 0x38;
    quad.y1 = rect->y1 - 0x20;
    quad.u0 = 0x1000;
    quad.u1 = 0x1400;
    quad.v0 = 0x1C00;
    quad.v1 = 0x2000;
    DrawQuad(&quad, depth);

    /* top edge */
    quad.x0 = rect->x0 + 0x20;
    quad.x1 = rect->x1 - 0x20;
    quad.y0 = rect->y0;
    quad.y1 = rect->y0 + 0x38;
    quad.u0 = 0x1000;
    quad.u1 = 0x1400;
    quad.v0 = 0;
    quad.v1 = 0x1C00;
    DrawQuad(&quad, depth);

    if (title >= 0) {
        TexelRect *texels = &g_frameTitleTexels[title];
        s32 x = rect->x0 + (rect->x1 - rect->x0 - texels->width) / 2;
        s32 y = rect->y0 + (0x2C - texels->height) / 2;

        quad.x0 = x;
        quad.x1 = x + texels->width;
        quad.y0 = y;
        quad.y1 = y + texels->height;
        quad.u0 = FRAME_TEXEL_UV(texels->u);
        quad.u1 = FRAME_TEXEL_UV(texels->u + texels->width);
        quad.v0 = FRAME_TEXEL_UV(texels->v);
        quad.v1 = FRAME_TEXEL_UV(texels->v + texels->height);
        DrawQuad(&quad, depth);

        DrawNineSliceTitleOrnaments(rect->x0 + 0x18, rect->y0 + 0xB, rect->x0 + 0x2F, rect->y0 + 4,
                    rect->x1 - 0x30, rect->y0 + 0xB, rect->x1 - 0x4F, rect->y0 + 4, depth);
    }

    /* bottom edge */
    quad.x0 = rect->x0 + 0x20;
    quad.x1 = rect->x1 - 0x20;
    quad.y1 = rect->y1;
    quad.y0 = rect->y1 - 0x20;
    quad.u0 = 0x1000;
    quad.u1 = 0x1400;
    quad.v0 = 0x2000;
    quad.v1 = 0x3000;
    DrawQuad(&quad, depth);
}
