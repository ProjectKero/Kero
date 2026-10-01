#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/AlignedMtx44.h"
#include "game/DrawEngineFlush.h"
#include "game/Mtx44Identity.h"
#include "game/RenderPipelineState.h"
#include "game/RingEffectData.h"
#include "game/SetActorTexturedBlendState.h"
#include "game/SetChannelMtx.h"
#include "game/SinCosPoly.h"
#include "game/fn_800690F0.h"

extern u8 lbl_8024FAA0[]; /* 8-byte rows: left and right texture coordinates (the next row's), top and bottom */
extern const f32 kFadeCountdownFloorZero; /* 0.0f */
extern const f32 lbl_8029DE60;
extern const f32 lbl_8029DE68;
extern const f32 lbl_8029DE6C; /* 1.0f */
extern const f32 lbl_8029DE70; /* 255.0f */
extern const f32 lbl_8029DE74;
extern const f32 lbl_8029DE78;
extern const f32 lbl_8029DE7C;

static void DrawFadingTube(s32 a, f32 *from, f32 *to, u32 colorA, u32 colorB, f32 blend, f32 fade);
static void DrawFadingRing(s32 a, f32 *from, f32 *to, u32 colorA, u32 colorB, f32 blend, f32 fade);

/**
 * @note Address: 0x800690F0
 * @note Size: 0x250
 * @note Match: 85.11% (fuzzy)
 *
 * Draws a particle item's four glow rings while its timer (+0x44) is above
 * zero: the timer sets how far each ring's animation has run, and each ring
 * is drawn only while its fade curve is still below 1. The rings sit at the
 * item's position (+0x88), three of them flat (DrawFadingRing) and the last
 * a four-sided tube (DrawFadingTube).
 *
 * NonMatching: register numbering, and retail passes each ring's shape as a
 * pointer plus a copy of it (`mr r5,r4; addi r5,r5,0x10`) where this
 * compile computes both from the data pointer.
 */
void fn_800690F0(SceneView *view, CollisionNode *node, ParticleItem *item) {
    RingEffectData *data = &lbl_8016BC58;
    AlignedMtx44 mtx;
    f32 age;
    f32 fade;
    f32 blend;
    s32 fog;

    if (item->timer > kFadeCountdownFloorZero) {
        age = lbl_8029DE68 * (lbl_8029DE60 - item->timer);
        Mtx44Identity(mtx.m);
        mtx.m[3][0] = item->pos.x;
        mtx.m[3][1] = item->pos.y;
        mtx.m[3][2] = item->pos.z;
        SetChannelMtx(0, mtx.m);
        fog = SetActorTexturedBlendState(item);
        fade = EvaluatePackedCurve(data->rings[0].fade, 4, age);
        if (fade < lbl_8029DE6C) {
            blend = EvaluatePackedCurve(data->rings[0].blend, 2, age);
            DrawFadingRing(0xF, data->shapes[0], data->shapes[0] + 4, 0x62D3FA00, 0xAEB40000, blend, fade);
        }
        fade = EvaluatePackedCurve(data->rings[1].fade, 4, age);
        if (fade < lbl_8029DE6C) {
            blend = EvaluatePackedCurve(data->rings[1].blend, 2, age);
            DrawFadingRing(0xF, data->shapes[0], data->shapes[0] + 4, 0xB091FF00, 0x1EFF2F00, blend, fade);
        }
        fade = EvaluatePackedCurve(data->rings[2].fade, 4, age);
        if (fade < lbl_8029DE6C) {
            blend = EvaluatePackedCurve(data->rings[2].blend, 2, age);
            DrawFadingRing(0xF, data->shapes[0], data->shapes[0] + 4, 0xFF91A300, 0x1EB1FF00, blend, fade);
        }
        fade = EvaluatePackedCurve(data->rings[3].fade, 4, age);
        if (fade < lbl_8029DE6C) {
            blend = EvaluatePackedCurve(data->rings[3].blend, 2, age);
            DrawFadingTube(0x22, data->shapes[2], data->shapes[2] + 4, 0x62D3FA00, 0xAEB40000, blend, fade);
        }
        if (fog != 0) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 1);
        }
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 1);
    }
}

/**
 * @note Address: 0x80069340
 * @note Size: 0x338
 * @note Match: 92.62% (fuzzy)
 *
 * Draws a four-sided open tube of quads (both faces) turned 90 degrees per
 * side: `from` and `to` are {top height, outer radius, bottom height, inner
 * radius} shapes mixed by `blend`, `colorA` colors the top edge and `colorB`
 * the bottom, `fade` (0 to 1) sets the alpha byte, and `a` picks the texture
 * rectangle row of lbl_8024FAA0.
 *
 * NonMatching: register numbering and the order the four shape values are
 * mixed and the vertex math scheduled.
 */
static void DrawFadingTube(s32 a, f32 *from, f32 *to, u32 colorA, u32 colorB, f32 blend, f32 fade) {
    s16 *row = (s16 *) (lbl_8024FAA0 + a * 8);
    u8 *top = (u8 *) &colorA;
    u8 *bottom = (u8 *) &colorB;
    f32 topY = from[0] + blend * (to[0] - from[0]);
    f32 bottomY = from[2] + blend * (to[2] - from[2]);
    f32 outer = from[1] + blend * (to[1] - from[1]);
    f32 inner = from[3] + blend * (to[3] - from[3]);
    f32 angle;
    f32 sine;
    f32 cosine;
    s32 side;

    bottom[3] = top[3] = (s32) (lbl_8029DE70 * (lbl_8029DE6C - fade));
    ClearVtxDesc(0);
    SetVtxAttr(0, 9, 1, 1, 4, 0);
    SetVtxAttr(0, 0xB, 1, 1, 5, 0);
    SetVtxAttr(0, 0xD, 1, 1, 3, 0xE);
    FlushChannelState();
    angle = lbl_8029DE74;
    GXBegin(GX_QUADS, GX_VTXFMT0, 0x20);
    for (side = 0; side < 4; side++) {
        SinCosPoly(&sine, &cosine, angle);
        angle += lbl_8029DE78;
        GXPosition3f32(outer * sine, topY, outer * cosine);
        GXColor4u8(top[0], top[1], top[2], top[3]);
        GXTexCoord2s16(row[4], row[5]);
        GXPosition3f32(inner * sine, topY, inner * cosine);
        GXColor4u8(top[0], top[1], top[2], top[3]);
        GXTexCoord2s16(row[0], row[1]);
        GXPosition3f32(inner * sine, bottomY, inner * cosine);
        GXColor4u8(bottom[0], bottom[1], bottom[2], bottom[3]);
        GXTexCoord2s16(row[2], row[3]);
        GXPosition3f32(outer * sine, bottomY, outer * cosine);
        GXColor4u8(bottom[0], bottom[1], bottom[2], bottom[3]);
        GXTexCoord2s16(row[6], row[7]);
        GXPosition3f32(inner * sine, topY, inner * cosine);
        GXColor4u8(top[0], top[1], top[2], top[3]);
        GXTexCoord2s16(row[0], row[1]);
        GXPosition3f32(outer * sine, topY, outer * cosine);
        GXColor4u8(top[0], top[1], top[2], top[3]);
        GXTexCoord2s16(row[4], row[5]);
        GXPosition3f32(outer * sine, bottomY, outer * cosine);
        GXColor4u8(bottom[0], bottom[1], bottom[2], bottom[3]);
        GXTexCoord2s16(row[6], row[7]);
        GXPosition3f32(inner * sine, bottomY, inner * cosine);
        GXColor4u8(bottom[0], bottom[1], bottom[2], bottom[3]);
        GXTexCoord2s16(row[2], row[3]);
    }
    GXEnd();
}

/**
 * @note Address: 0x80069678
 * @note Size: 0x264
 * @note Match: 96.22% (fuzzy)
 *
 * Draws a flat ring as a two-pass (both faces) triangle strip of 13 points,
 * with the same arguments as DrawFadingTube: the outer edge sits at the top
 * height and the inner edge at the bottom, and the texture coordinates
 * alternate between the row and the next row's.
 *
 * NonMatching: register numbering only.
 */
static void DrawFadingRing(s32 a, f32 *from, f32 *to, u32 colorA, u32 colorB, f32 blend, f32 fade) {
    s16 *row = (s16 *) (lbl_8024FAA0 + a * 8);
    u8 *top = (u8 *) &colorA;
    u8 *bottom = (u8 *) &colorB;
    f32 topY = from[0] + blend * (to[0] - from[0]);
    f32 bottomY = from[2] + blend * (to[2] - from[2]);
    f32 outer = from[1] + blend * (to[1] - from[1]);
    f32 inner = from[3] + blend * (to[3] - from[3]);
    f32 angle;
    f32 sine;
    f32 cosine;
    s16 *uv;
    s32 col;
    u32 cull;
    s32 pass;
    s32 segment;

    bottom[3] = top[3] = (s32) (lbl_8029DE70 * (lbl_8029DE6C - fade));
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
        angle = kFadeCountdownFloorZero;
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 0x1A);
        col = 0;
        for (segment = 0; segment <= 12; segment++) {
            SinCosPoly(&sine, &cosine, angle);
            uv = row + col * 2;
            angle += lbl_8029DE7C;
            col ^= 2;
            GXPosition3f32(outer * sine, topY, outer * cosine);
            GXColor4u8(top[0], top[1], top[2], top[3]);
            GXTexCoord2s16(uv[0], uv[1]);
            GXPosition3f32(inner * sine, bottomY, inner * cosine);
            GXColor4u8(bottom[0], bottom[1], bottom[2], bottom[3]);
            GXTexCoord2s16(uv[2], uv[3]);
        }
        GXEnd();
    }
}
