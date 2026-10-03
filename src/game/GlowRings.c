#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/SharedConstants.h"
#include "game/fn_80069084.h"
#include <dolphin/gx.h>
#include "game/AlignedMtx44.h"
#include "game/DrawEngineFlush.h"
#include "game/Mtx44Identity.h"
#include "game/RenderPipelineState.h"
#include "game/RingEffectData.h"
#include "game/SetActorTexturedBlendState.h"
#include "game/SetChannelMtx.h"
#include "game/SinCosPoly.h"
#include "game/DrawGlowRings.h"
#include "game/ParticleTexCoords.h"




static void DrawFadingTube(s32 a, f32 *from, f32 *to, u32 colorA, u32 colorB, f32 blend, f32 fade);


static void DrawFadingRing(s32 a, f32 *from, f32 *to, u32 colorA, u32 colorB, f32 blend, f32 fade);

/* The four glow rings' shapes and animation curves. */
RingEffectData g_glowRings = {
    {
        { 2.4f, 0.95f, 0.0f, 0.27f },
        { 2.0f, 3.18f, 0.0f, 0.92f },
        { 3.98f, 0.2f, -1.7f, 2.96f },
        { 1.803f, 0.045f, 0.5f, 0.675f },
    },
    {
        {
            { { 0.0f, 5, 3, 0.0f, 0.0f, 0.0f }, { 1.0f, 15, 0, 0.0f, 0.0f, 0.0f } },
            { { 1.0f, 0, 0, 0.0f, 0.0f, 0.0f }, { 0.5f, 5, 0, 0.0f, 0.0f, 0.0f }, { 0.5f, 10, 0, 0.0f, 0.0f, 0.0f }, { 1.0f, 15, 0, 0.0f, 0.0f, 0.0f } },
        },
        {
            { { 0.0f, 10, 3, 0.0f, 0.0f, 0.0f }, { 1.0f, 25, 0, 0.0f, 0.0f, 0.0f } },
            { { 1.0f, 5, 0, 0.0f, 0.0f, 0.0f }, { 0.0f, 10, 0, 0.0f, 0.0f, 0.0f }, { 0.0f, 15, 3, 0.0f, 0.0f, 0.0f }, { 1.0f, 20, 0, 0.0f, 0.0f, 0.0f } },
        },
        {
            { { 0.0f, 15, 3, 0.0f, 0.0f, 0.0f }, { 1.0f, 30, 0, 0.0f, 0.0f, 0.0f } },
            { { 1.0f, 10, 0, 0.0f, 0.0f, 0.0f }, { 0.5f, 15, 0, 0.0f, 0.0f, 0.0f }, { 0.5f, 20, 3, 0.0f, 0.0f, 0.0f }, { 1.0f, 25, 0, 0.0f, 0.0f, 0.0f } },
        },
        {
            { { 0.0f, 0, 0, 0.0f, 0.0f, 0.0f }, { 1.0f, 15, 0, 0.0f, 0.0f, 0.0f } },
            { { 1.0f, 0, 0, 0.0f, 0.0f, 0.0f }, { 0.5f, 5, 0, 0.0f, 0.0f, 0.0f }, { 0.5f, 10, 0, 0.0f, 0.0f, 0.0f }, { 1.0f, 15, 0, 0.0f, 0.0f, 0.0f } },
        },
    },
};

/**
 * @note Address: 0x80069084
 * @note Size: 0x3C
 * @note Match: 83.20% (fuzzy)
 *
 * NonMatching: pure register-allocation tiebreak (retail keeps the
 * sub-object base in r5 vs this compiling it into r4) - 8/16-
 * instruction residual, accepted as an honest tiebreak.
 *
 * If `g_levelData->0x2A4` (a sibling "maybe absent" pointer of the
 * already-confirmed `g_levelData->0x2A0`/`0x2A8` family - see game/
 * fn_8004F678.c's own doc comment) is NULL, returns 0. Otherwise, into
 * that pointer's own +0x68 sub-object: copies `a`'s own +0/+4/+8
 * fields (a Vec3-style triple) into the sub-object's own +0x88/+0x8c/
 * +0x90 fields, stores a pooled float constant into its own +0x44
 * field, and returns 0. Was previously unclaimed; sole real caller at
 * 0x80010948, itself still fully unclaimed. Real struct/field names
 * beyond the confirmed g_levelData->0x2A4 outer offset unconfirmed -
 * kept as raw offsets.
 */
s32 fn_80069084(void *a, f32 unused) {
    u8 *outer = *(void **) ((u8 *) g_levelData + 0x2A4);

    if (outer != NULL) {
        u8 *sub = *(void **) (outer + 0x68);
        u8 *aB = (u8 *) a;
        s32 v0 = *(s32 *) (aB + 0);
        s32 v1 = *(s32 *) (aB + 4);
        s32 v2 = *(s32 *) (aB + 8);
        f32 constVal = 2.0f;

        *(s32 *) (sub + 0x88) = v0;
        *(s32 *) (sub + 0x8c) = v1;
        *(s32 *) (sub + 0x90) = v2;
        *(f32 *) (sub + 0x44) = constVal;
    }

    return 0;
}

/**
 * @note Address: 0x800690C0
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Task tick callback for the fade-out countdown task
 * (game/CreateFadeTask.c's CreateFadeTask). While `self`'s own
 * +0x44 float is above the floor value 0.0f,
 * subtracts `delta` from it, clamping back up to the floor if it
 * undershoots. Always returns 0. The trailing `current++; current--;`
 * is a semantically-empty perturbation needed to reproduce retail's
 * load scheduling - do not remove it.
 */
s32 TickFadeOutCountdown(void *self, f32 delta) {
    u8 *base = (u8 *) self;
    f32 current = *(f32 *) (base + 0x44);
    f32 floor = 0.0f;

    if (current > floor) {
        *(f32 *) (base + 0x44) = *(f32 *) (base + 0x44) - delta;
        if (*(f32 *) (base + 0x44) < floor) {
            *(f32 *) (base + 0x44) = floor;
        }
    }
    current++;
    current--;
    return 0;
}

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
void DrawGlowRings(SceneView *view, Actor *node, void *rawItem) {
    RingEffectData *data = &g_glowRings;
    AlignedMtx44 mtx;
    f32 age;
    f32 fade;
    f32 blend;
    s32 fog;

    if (((ParticleItem *) rawItem)->timer > 0.0f) {
        age = 0.5f * (2.0f - ((ParticleItem *) rawItem)->timer);
        Mtx44Identity(mtx.m);
        mtx.m[3][0] = ((ParticleItem *) rawItem)->pos.x;
        mtx.m[3][1] = ((ParticleItem *) rawItem)->pos.y;
        mtx.m[3][2] = ((ParticleItem *) rawItem)->pos.z;
        SetChannelMtx(0, mtx.m);
        fog = SetActorTexturedBlendState(rawItem);
        fade = EvaluatePackedCurve(data->rings[0].fade, 4, age);
        if (fade < 1.0f) {
            blend = EvaluatePackedCurve(data->rings[0].blend, 2, age);
            DrawFadingRing(0xF, data->shapes[0], data->shapes[0] + 4, 0x62D3FA00, 0xAEB40000, blend, fade);
        }
        fade = EvaluatePackedCurve(data->rings[1].fade, 4, age);
        if (fade < 1.0f) {
            blend = EvaluatePackedCurve(data->rings[1].blend, 2, age);
            DrawFadingRing(0xF, data->shapes[0], data->shapes[0] + 4, 0xB091FF00, 0x1EFF2F00, blend, fade);
        }
        fade = EvaluatePackedCurve(data->rings[2].fade, 4, age);
        if (fade < 1.0f) {
            blend = EvaluatePackedCurve(data->rings[2].blend, 2, age);
            DrawFadingRing(0xF, data->shapes[0], data->shapes[0] + 4, 0xFF91A300, 0x1EB1FF00, blend, fade);
        }
        fade = EvaluatePackedCurve(data->rings[3].fade, 4, age);
        if (fade < 1.0f) {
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

    bottom[3] = top[3] = (s32) (255.0f * (1.0f - fade));
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    FlushChannelState();
    angle = 0.7853982f;
    GXBegin(GX_QUADS, GX_VTXFMT0, 0x20);
    for (side = 0; side < 4; side++) {
        SinCosPoly(&sine, &cosine, angle);
        angle += 1.5707964f;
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

    bottom[3] = top[3] = (s32) (255.0f * (1.0f - fade));
    for (pass = 0; pass < 2; pass++) {
        cull = 2;
        if (pass == 0) {
            cull = 1;
        }
        SetRenderOption(RENDER_OPTION_CULL_MODE, cull);
        ClearVtxDesc(0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
        FlushChannelState();
        angle = 0.0f;
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 0x1A);
        col = 0;
        for (segment = 0; segment <= 12; segment++) {
            SinCosPoly(&sine, &cosine, angle);
            uv = row + col * 2;
            angle += 0.5235988f;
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
