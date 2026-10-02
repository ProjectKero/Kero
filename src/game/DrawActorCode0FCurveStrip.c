#include <dolphin/types.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include "game/ActorCode0FExtraData.h"
#include "game/AlignedMtx44.h"
#include "game/Actor.h"
#include "game/DrawActorCode0FCurveStrip.h"
#include "game/Mtx44Identity.h"
#include "game/Message.h"
#include "game/MessageChannelParams.h"
#include "game/RenderPipelineState.h"
#include "game/SetChannelMtx.h"
#include "game/TevStageSetters.h"
#include "game/TransformPoints.h"
#include "game/TransposeMtx44InPlace.h"

/**
 * @note Address: 0x80042B18
 * @note Size: 0x404
 *
 * Draw callback of a code 0xF actor of kind 2 (the one with `curve`): a
 * hanging strip of 17 steps, unlit and drawn without depth writes. Each step
 * is two vertices half a unit either side of `curve[i]`, facing the camera
 * (the channel matrix is the camera's, transposed, placed at the parent
 * node), one `gap / 16` lower than the last and with its texture coordinate
 * running down the strip by `gap / 64`. Its colour is white with the alpha
 * `body->fade` scaled to 0-255. Skipped when the actor's own callback says
 * so; fog is switched off while it draws.
 *
 * NonMatching: the extra data pointer's register and the operand order of the
 * two `gap` multiplies (the pool names also differ until the code 9 unit
 * owns the constants).
 */
void DrawActorCode0FCurveStrip(Actor *node, void *item) {
    Actor *parent = *(Actor **) node;
    ActorCode0FBody *body = &((ActorCode0FExtraData *) node->extraData)->body;
    AlignedMtx44 mtx;
    s32 fog;

    if (node->callback != NULL && ((s32 (*)(Actor *)) node->callback)(node) == 0) {
        return;
    }

    Mtx44Identity(mtx.m);
    SetChannelMtx(0, mtx.m);
    GetChannelMtx(1, mtx.m);
    mtx.m[3][2] = mtx.m[3][1] = mtx.m[3][0] = 0.0f;
    TransposeMtx44InPlace(mtx.m);
    if (parent != NULL) {
        mtx.m[3][0] = parent->pos.x;
        mtx.m[3][1] = parent->pos.y;
        mtx.m[3][2] = parent->pos.z;
    }
    GetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, &fog);
    if (fog != 0) {
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
    }
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
    BindTextTexture(body->texture[body->pick]);
    SetChannelParams(0, 0xF, 0, 0, 0, 1);
    SetChannelParams(2, 0xF, 0, 0, 0, 1);
    DisableTexCoordGen(0, 0, 4, 0x3C);
    SetTevOrder(0, 0, 0, 4);
    SetTexCoordGenCount(1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 1);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);

    {
        GXColor color = {0xFF, 0xFF, 0xFF, 0xFF};
        f32 v;
        f32 y;
        f32 stepV;
        f32 stepY;
        s32 i;
        f32 in[6];
        f32 out[6];

        stepY = 0.0625f * body->gap;
        y = node->pos.y;
        stepV = 0.015625f * body->gap;
        v = 0.0f;
        color.a = (u8) (s32) (255.0f * body->fade);
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_F32, 0);
        FlushChannelState();

        in[0] = -0.5f;
        in[1] = 0.0f;
        in[2] = 0.0f;
        in[3] = 0.5f;
        in[4] = 0.0f;
        in[5] = 0.0f;
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 34);
        /* Steps over the body four bytes at a time, reading `curve` (+0x20)
         * and `curveRate` (+0x60) from it: they are one run of 32 floats, so
         * the last step reads curve[16], the first `curveRate`. */
        for (i = 0; i < 17; i++) {
            mtx.m[3][1] = y;
            TransformPoints(mtx.m, out, in, 2);
            y -= stepY;
            GXPosition3f32(out[0], out[1], out[2]);
            GXColor4u8(color.r, color.g, color.b, color.a);
            GXTexCoord2f32(0.0f, v);
            GXPosition3f32(out[3], out[4], out[5]);
            GXColor4u8(color.r, color.g, color.b, color.a);
            GXTexCoord2f32(1.0f, v);
            v += stepV;
            in[0] = *(f32 *) ((u8 *) body + 0x20) - 0.5f;
            in[1] = 0.0f;
            in[2] = *(f32 *) ((u8 *) body + 0x60);
            in[3] = 0.5f + *(f32 *) ((u8 *) body + 0x20);
            in[4] = 0.0f;
            in[5] = *(f32 *) ((u8 *) body + 0x60);
            body = (ActorCode0FBody *) ((u8 *) body + 4);
        }
    }
    if (fog != 0) {
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 1);
    }
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 1);
}
