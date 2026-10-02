#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/DrawEngineFlush.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/DrawPlayerColorRings.h"
#include "game/FloatSplitUtil.h"
#include "game/Fmodf.h"
#include "game/Message.h"
#include "game/MessageChannelParams.h"
#include "game/RenderPipelineState.h"
#include "game/SetTaskManagerSlot.h"
#include "game/SharedConstants.h"
#include "game/TevStageSetters.h"
#include "game/ParticleTexCoords.h"

extern u32 lbl_80166400[8];

/* One ring: it grows from nothing at `phase` 0 to 96 across at 1, staying
 * opaque for the first three quarters of that and fading out over the rest. */
static inline void DrawColorRing(u32 *packed, f32 phase, f32 centreY, f32 depth) {
    FloatUvRect rect;
    s16 *uv = (s16 *) lbl_8024FAA0;
    f32 half;

    if (phase < lbl_8029C9BC) {
        ((u8 *) packed)[3] = 0xFF;
    } else {
        ((u8 *) packed)[3] = (s32) (lbl_8029C9C0 * (lbl_8029C9C4 * (lbl_8029C9AC - phase)));
    }
    half = lbl_8029C9CC * phase;
    rect.x0 = lbl_8029C9C8 - half;
    rect.y0 = centreY - half;
    rect.x1 = lbl_8029C9C8 + half;
    rect.y1 = centreY + half;
    rect.uv.corners.u0 = uv[4];
    rect.uv.corners.v0 = uv[5];
    rect.uv.corners.u1 = uv[10];
    rect.uv.corners.v1 = uv[11];
    DrawColoredFloatUvRectQuad(&rect, *packed, depth);
}

/**
 * @note Address: 0x8000D4C4
 * @note Size: 0x4C4
 *
 * Draws three rings, a third of a cycle (`time` over three seconds) apart,
 * each growing and fading as DrawColorRing says, on the left of the screen at
 * a height that rises with `fade` below 1. The ring colour is entry `slot`
 * of the player colour table; slot 0 is the rainbow instead, blending
 * between the table's entries 1-7 as `time` runs through them (seven in
 * seven seconds).
 *
 * NonMatching: retail copies the four texture coordinates before the alpha test and the colour blend is scheduled differently.
 */
void DrawPlayerColorRings(void *ctx, s32 slot, f32 time, f32 depth, f32 fade) {
    u32 packed = lbl_80166400[slot];
    f32 phaseTime;
    f32 centreY;
    f32 phase;

    if (slot == 0) {
        s32 index;
        f32 frac = SplitFloatToInt(&index, Fmodf(time, lbl_8029C9A8));
        u32 from = lbl_80166400[1 + index];
        u32 to;
        u8 *a;
        u8 *b;
        u8 *out;

        index = index + 1;
        if (index >= 7) {
            index = 0;
        }
        to = lbl_80166400[1 + index];
        a = (u8 *) &from;
        b = (u8 *) &to;
        out = (u8 *) &packed;
        out[0] = (s32) (frac * b[0] + (lbl_8029C9AC - frac) * a[0]);
        out[1] = (s32) (frac * b[1] + (lbl_8029C9AC - frac) * a[1]);
        out[2] = (s32) (frac * b[2] + (lbl_8029C9AC - frac) * a[2]);
    }
    BindTextTexture(-1);
    SetTexObjByIndex(0, GetTaskManagerSlotId(0));
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 1);
    SetChannelParams(0, 9, 0, 1);
    SetChannelParams(2, 9, 0, 1);
    DisableTexCoordGen(0, 0, 4, 0x3C);
    SetTevOrder(0, 0, 0, 4);
    SetTexCoordGenCount(1);
    ClearVtxDesc(GX_VTXFMT0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 0xE);
    SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
    FlushChannelState();

    phaseTime = Fmodf(time, lbl_8029C9B0);
    if (fade < lbl_8029C9AC) {
        centreY = lbl_8029C9B8 * (lbl_8029C9AC - fade) + lbl_8029C9B4;
    } else {
        centreY = lbl_8029C9B4;
    }
    phase = phaseTime / lbl_8029C9B0;
    DrawColorRing(&packed, phase, centreY, depth);
    phaseTime = phaseTime + lbl_8029C9AC;
    if (phaseTime >= lbl_8029C9B0) {
        phaseTime -= lbl_8029C9B0;
    }
    phase = phaseTime / lbl_8029C9B0;
    DrawColorRing(&packed, phase, centreY, depth);
    phaseTime = phaseTime + lbl_8029C9AC;
    if (phaseTime >= lbl_8029C9B0) {
        phaseTime -= lbl_8029C9B0;
    }
    phase = phaseTime / lbl_8029C9B0;
    DrawColorRing(&packed, phase, centreY, depth);
}
