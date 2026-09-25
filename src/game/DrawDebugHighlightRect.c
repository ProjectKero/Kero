#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <dolphin/gx.h>
#include "game/Mtx44Identity.h"
#include "game/MtxRowConcat.h"
#include "game/TransformPoint.h"
#include "game/RenderPipelineState.h"
#include "game/Message.h"
#include "game/game.h"
#include "game/MaybeSetSlotOption.h"
#include "game/MessageChannelParams.h"
#include "game/TevStageSetters.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawDebugHighlightRect.h"
#include "game/SetChannelMtx.h"
#include "game/fn_80140244.h"
#include "game/TransformPoints.h"
#include "game/fn_80131F4C.h"
#include "game/BuildRotationMatrices.h"
#include "game/AlignedMtx44.h"
#include "game/SharedConstants.h"

/* writes a camera Mtx44 */
/* Mtx44 affine-invert, game/AxisAngleToMtx44.c */
extern f32 lbl_8029C900;
extern f32 lbl_8029C904;

/**
 * @note Address: 0x80007774
 * @note Size: 0x414
 * @note Match: 87.51% (fuzzy)
 *
 * Called from `UpdateLevelState`'s draw path as part of the camera-
 * relative UI billboard rect group (`GetViewportRect`/
 * `fn_80131F4C`/`fn_8014257C`/`TransformPoint`/`DrawDebugHighlightRect`/
 * `fn_80128568`/`SetViewportRect`). `actorObj`, `f` and `g` are
 * dead - never read in real retail.
 *
 * Builds a camera-relative transform: `fn_80131F4C(2, camMtx)` /
 * `fn_80131F4C(1, viewMtx)` write 2 camera matrices, a fresh identity
 * channel matrix is bound via `SetChannelMtx`, `fn_80140244` post-
 * processes `camMtx`, then both `camMtx` and `viewMtx` are affine-
 * inverted (`fn_8014257C`) - `invCam`'s own 3rd column (row-wise +0x8/
 * +0x18/+0x28/+0x38) is negated first (a Z-axis flip). `fn_801402A8`
 * concatenates `invCam`/`invView` into the channel matrix.
 *
 * Computes a scale from `rect6` (a real `{x, y, w, h}` rect, `e` scaled
 * by `lbl_8029C900`) and the rounded texture-space center pixel
 * (`(w|h)*lbl_8029C8C8 + x|y`), converts the 4 screen-space rect corners
 * (`a`=left, `b`=top, `c`=right, `d`=bottom) into 4 3D points (constant
 * `z` = `lbl_8029C904`), transforms them by the channel matrix
 * (`TransformPoints` - its real signature only takes `(mtx, dst, src,
 * count)`; m2c's own guess wrongly kept 6 trailing floats that are just
 * leftover live FPU registers from the preceding computation, the same
 * "extra call argument" m2c bug class already documented elsewhere in
 * this project), sets a fixed alpha-blended/Z-tested/untextured render
 * state, then draws the 4 transformed points as a triangle strip (a
 * quad) with a fixed per-corner color gradient (red/yellow/green/cyan) -
 * a debug or selection-highlight rect, not a normal textured UI element.
 */
void DrawDebugHighlightRect(f32 *rect6, void *actorObj, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g) {
    AlignedMtx44 camMtx;
    AlignedMtx44 viewMtx;
    AlignedMtx44 channelMtx;
    AlignedMtx44 invCam;
    AlignedMtx44 invView;
    f32 points[4][3];
    f32 scaleX, scaleY;
    s32 centerX, centerY;
    f32 left, right, top, bottom;

    fn_80131F4C(2, camMtx.m);
    fn_80131F4C(1, viewMtx.m);
    Mtx44Identity(channelMtx.m);
    SetChannelMtx(0, channelMtx.m);
    fn_80140244(camMtx.m);
    fn_8014257C(invCam.m, camMtx.m);

    invCam.m[0][2] = -invCam.m[0][2];
    invCam.m[1][2] = -invCam.m[1][2];
    invCam.m[2][2] = -invCam.m[2][2];
    invCam.m[3][2] = -invCam.m[3][2];

    fn_8014257C(invView.m, viewMtx.m);
    fn_801402A8(channelMtx.m, invCam.m, invView.m);

    scaleX = (lbl_8029C900 * e) / rect6[2];
    scaleY = (lbl_8029C900 * e) / rect6[3];
    centerX = (s32) ((rect6[2] * lbl_8029C8C8) + rect6[0]);
    centerY = (s32) ((rect6[3] * lbl_8029C8C8) + rect6[1]);

    left = scaleX * (a - (f32) centerX);
    right = scaleX * (c - (f32) centerX);
    top = scaleY * ((f32) centerY - b);
    bottom = scaleY * ((f32) centerY - d);

    points[0][0] = left;
    points[0][1] = top;
    points[0][2] = lbl_8029C904;
    points[1][0] = right;
    points[1][1] = top;
    points[1][2] = lbl_8029C904;
    points[2][0] = left;
    points[2][1] = bottom;
    points[2][2] = lbl_8029C904;
    points[3][0] = right;
    points[3][1] = bottom;
    points[3][2] = lbl_8029C904;

    TransformPoints(channelMtx.m, points, points, 4);

    SetRenderOption(RENDER_OPTION_COLOR_ALPHA_UPDATE, 8);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
    SetRenderOption(RENDER_OPTION_CULL_MODE, 0);
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_Z_COMPARE_FUNC, 7);
    SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
    BindTextTexture(-1);
    MaybeSetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 2);
    MaybeSetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 0);
    SetChannelParams(0, 8, 1);
    SetChannelParams(2, 8, 1);
    SetTevOrder(0, 0xFF, 0xFF, 4);
    SetTexCoordGenCount(0);
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
    MaybeSetTevStageParam(0, 0xB, 1, 1, 5, 0);
    MaybeFlushChannelState();

    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 4);
    GXPosition3f32(points[0][0], points[0][1], points[0][2]);
    GXColor4u8(0xFF, 0, 0, 0xFF);
    GXPosition3f32(points[1][0], points[1][1], points[1][2]);
    GXColor4u8(0xFF, 0xFF, 0, 0xFF);
    GXPosition3f32(points[2][0], points[2][1], points[2][2]);
    GXColor4u8(0, 0xFF, 0, 0xFF);
    GXPosition3f32(points[3][0], points[3][1], points[3][2]);
    GXColor4u8(0, 0xFF, 0xFF, 0xFF);
    GXEnd();

    SetRenderOption(RENDER_OPTION_Z_COMPARE_FUNC, 3);
    SetRenderOption(RENDER_OPTION_COLOR_ALPHA_UPDATE, 0xF);
}

#include "game/fn_80007B88.h"
#include "game/fn_80088198.h"

/**
 * @note Address: 0x80007B88
 * @note Size: 0x98
 * @note Match: 100.00% (fuzzy)
 *
 * `actorManager` is dead (never read - retail's own body only ever
 * reads `ctx`). For each of `ctx`'s own `+0xc` count slots (0xA0-byte
 * stride, entry = ctx + i*0xA0): skips the slot if `ctx`'s own `+0xe`
 * byte equals `i` (the local player's own slot), if `entry->0x15` is
 * 0, if `entry->0x16` is nonzero, or if `entry->0x24->0x10`'s bit
 * 0x40 is clear; otherwise calls `fn_80088198(ctx, entry->0x24, i)`.
 * Real caller confirmed (game/LevelStateUpdateAttractMode.c,
 * game/StrokePlayLevelState.c) - real signature per the pre-existing
 * header's own confirmed disasm at those call sites.
 */
void fn_80007B88(void *ctx, s32 actorManager) {
    s32 i;
    u8 *base = (u8 *) ctx;

    for (i = 0; i < base[0xc]; i++) {
        u8 *entry = base + i * 0xa0;

        if (base[0xe] == i) {
            continue;
        }
        if (entry[0x15] == 0) {
            continue;
        }
        if (entry[0x16] != 0) {
            continue;
        }
        {
            u8 *sub = *(void **) (entry + 0x24);
            if ((*(s32 *) (sub + 0x10) & 0x40) == 0) {
                continue;
            }
        }

        fn_80088198(ctx, *(void **) (entry + 0x24), i);
    }
}
