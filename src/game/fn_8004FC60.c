#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/DrawEngineFlush.h"
#include "game/RenderPipelineState.h"
#include "game/SharedConstants.h"
#include "game/SinCosPoly.h"
#include "game/fn_8004FC60.h"

extern u8 lbl_8024FAA0[]; /* 8-byte rows: left and right texture coordinates (the next row's), top and bottom */
extern const f32 lbl_8029D87C;
extern const f32 lbl_8029D8C8;
extern const f32 lbl_8029D8CC;

/**
 * @note Address: 0x8004FC60
 * @note Size: 0x218
 * @note Match: 91.13% (fuzzy)
 *
 * Draws a ring as a two-pass (both faces) triangle strip of 17 segments:
 * `a` picks the texture rectangle row of lbl_8024FAA0, `color` is the RGB
 * packed in its bytes 0-2, `outer` and `inner` are the radii of the two edges
 * (at heights `height` and 0) and `fade` (0 to 1) sets the alpha byte to fade
 * out. Each vertex is a position, a color and a texture coordinate pair;
 * the texture coordinate steps along the row's width.
 *
 * NonMatching: register allocation - retail keeps the four floats it is
 * given in f27-f29 and reloads lbl_8029D858 for the inner ring where this
 * compile hoists it into a callee-saved register (one register more).
 */
void fn_8004FC60(s32 a, s32 color, f32 outer, f32 inner, f32 height, f32 fade) {
    s16 *row = (s16 *) (lbl_8024FAA0 + a * 8);
    u8 *rgba = (u8 *) &color;
    f32 angle;
    f32 sine;
    f32 cosine;
    s16 u;
    s16 step;
    s32 pass;
    u32 cull;
    s32 segment;

    rgba[3] = (s32) (lbl_8029D8C8 * (lbl_8029D87C - fade));
    for (pass = 0; pass < 2; pass++) {
        cull = 2;
        if (pass == 0) {
            cull = 1;
        }
        SetRenderOption(RENDER_OPTION_CULL_MODE, cull);
        ClearVtxDesc(0);
        SetVtxAttr(0, 9, 1, 1, 4, 0);
        SetVtxAttr(0, 0xB, 1, 1, 5, 0);
        SetVtxAttr(0, 0xD, 1, 1, 3, 0xE);
        FlushChannelState();
        u = row[0];
        angle = lbl_8029D858;
        step = (row[4] - row[0]) / 16;
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 0x22);
        for (segment = 0; segment <= 0x10; segment++) {
            SinCosPoly(&sine, &cosine, angle);
            angle += lbl_8029D8CC;
            GXPosition3f32(outer * sine, height, outer * cosine);
            GXColor4u8(rgba[0], rgba[1], rgba[2], rgba[3]);
            GXTexCoord2s16(u, row[1]);
            GXPosition3f32(inner * sine, lbl_8029D858, inner * cosine);
            GXColor4u8(rgba[0], rgba[1], rgba[2], rgba[3]);
            GXTexCoord2s16(u, row[3]);
            u += step;
        }
        GXEnd();
    }
}
