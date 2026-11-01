#include <dolphin/types.h>
#include <stddef.h>
#include "game/GameState.h"
#include "game/GlowRings.h"
#include "game/ParticleTask.h"
#include "game/AlignedMtx44.h"
#include "game/RenderPipeline.h"
#include "game/Mtx44.h"
#include "game/RenderPipelineState.h"
#include "game/ParticleBlades.h"
#include "game/TrigPoly.h"
#include "dolphin/gx/GXEnum.h"
#include "dolphin/gx/GXGeometry.h"
#include "dolphin/gx/GXVert.h"
#include "dolphin/mtx.h"
#include "game/Actor.h"
#include "game/CurveKey.h"
#include "game/EvaluatePackedCurve.h"
#include "game/Scene.h"
#include "game/SpawnGlowRingNode.h"
#include "game/ActorTreeOps.h"
#include "game/ParticleTasks.h"


/* The four glow rings' shapes and animation curves. */
/* DrawGlowRings' data. Each shape is {top height, outer radius, bottom
 * height, inner radius}: rings 0-2 blend between the two ring shapes and
 * ring 3 between the two tube shapes. Each ring's `Blend` curve (0 to 1 over
 * its life) mixes the shapes and its `Fade` curve (1 = invisible) sets its
 * alpha. */
f32 g_glowRingShapes[2][4] = {
    { 2.4f, 0.95f, 0.0f, 0.27f },
    { 2.0f, 3.18f, 0.0f, 0.92f },
};

f32 g_glowTubeShapes[2][4] = {
    { 3.98f, 0.2f, -1.7f, 2.96f },
    { 1.803f, 0.045f, 0.5f, 0.675f },
};

PackedCurveKey g_glowRing0Blend[2] = { { 0.0f, 5, 3, 0.0f, 0.0f, 0.0f }, { 1.0f, 15, 0, 0.0f, 0.0f, 0.0f } };

PackedCurveKey g_glowRing0Fade[4] = { { 1.0f, 0, 0, 0.0f, 0.0f, 0.0f }, { 0.5f, 5, 0, 0.0f, 0.0f, 0.0f }, { 0.5f, 10, 0, 0.0f, 0.0f, 0.0f }, { 1.0f, 15, 0, 0.0f, 0.0f, 0.0f } };

PackedCurveKey g_glowRing1Blend[2] = { { 0.0f, 10, 3, 0.0f, 0.0f, 0.0f }, { 1.0f, 25, 0, 0.0f, 0.0f, 0.0f } };

PackedCurveKey g_glowRing1Fade[4] = { { 1.0f, 5, 0, 0.0f, 0.0f, 0.0f }, { 0.0f, 10, 0, 0.0f, 0.0f, 0.0f }, { 0.0f, 15, 3, 0.0f, 0.0f, 0.0f }, { 1.0f, 20, 0, 0.0f, 0.0f, 0.0f } };

PackedCurveKey g_glowRing2Blend[2] = { { 0.0f, 15, 3, 0.0f, 0.0f, 0.0f }, { 1.0f, 30, 0, 0.0f, 0.0f, 0.0f } };

PackedCurveKey g_glowRing2Fade[4] = { { 1.0f, 10, 0, 0.0f, 0.0f, 0.0f }, { 0.5f, 15, 0, 0.0f, 0.0f, 0.0f }, { 0.5f, 20, 3, 0.0f, 0.0f, 0.0f }, { 1.0f, 25, 0, 0.0f, 0.0f, 0.0f } };

PackedCurveKey g_glowRing3Blend[2] = { { 0.0f, 0, 0, 0.0f, 0.0f, 0.0f }, { 1.0f, 15, 0, 0.0f, 0.0f, 0.0f } };

PackedCurveKey g_glowRing3Fade[4] = { { 1.0f, 0, 0, 0.0f, 0.0f, 0.0f }, { 0.5f, 5, 0, 0.0f, 0.0f, 0.0f }, { 0.5f, 10, 0, 0.0f, 0.0f, 0.0f }, { 1.0f, 15, 0, 0.0f, 0.0f, 0.0f } };

/**
 * @note Address: 0x800698DC
 * @note Size: 0x98
 * @note Match: 100%
 *
 * Builds the level's glow-ring node (LevelData.glowRingNode): a particle
 * node whose one item is a paused task drawn by DrawGlowRings (draw kind
 * 0xB), with TickFadeOutCountdown running its timer down. ShowGlowRingsAt
 * places and starts it.
 */
Actor *SpawnGlowRingNode(void) {
    Actor *node = AllocActor(ACTOR_TYPE_PARTICLE, 0, -1);

    if (node != NULL) {
        ParticleTask *task = AllocParticleTask(0x40, 0, (ParticleTaskTickFn) TickFadeOutCountdown, 0, 0x70);

        if (task != NULL) {
            task->bounds = node;
            task->flags = PARTICLE_TASK_PAUSED;
            task->liveCount = 0;
            task->kind = 0xB;
        }
        node->particleTasks[0] = task;
        node->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    }
    return node;
}

/**
 * @note Address: 0x80069678
 * @note Size: 0x264
 * @note Match: 100%
 *
 * Draws a flat ring as a two-pass (both faces) triangle strip of 13 points,
 * with the same arguments as DrawFadingTube: the outer edge sits at the top
 * height and the inner edge at the bottom, and the texture coordinates
 * alternate between the row and the next row's.
 */
void DrawFadingRing(s32 rowIndex, f32 *from, f32 *to, u32 colorA, u32 colorB, f32 blend, f32 fade) {
    u8 *top = (u8 *) &colorA;
    u8 *bottom = (u8 *) &colorB;
    f32 topY;
    f32 bottomY;
    f32 outer;
    f32 inner;
    f32 angle;
    f32 sine;
    f32 cosine;
    s16 *uv;
    s32 segment;
    u32 cull;
    s32 pass;
    s32 col;
    s16 *row;

    topY = from[0] + blend * (to[0] - from[0]);
    outer = from[1] + blend * (to[1] - from[1]);
    bottomY = from[2] + blend * (to[2] - from[2]);
    inner = from[3] + blend * (to[3] - from[3]);
    bottom[3] = top[3] = (s32) (255.0f * (1.0f - fade));
    for (pass = 0; pass < 2; pass++) {
        cull = pass == 0 ? GX_CULL_FRONT : GX_CULL_BACK;
        SetRenderOption(RENDER_OPTION_CULL_MODE, cull);
        ClearVtxDesc(0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
        FlushChannelState();
        angle = 0.0f;
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 0x1A);
        for (segment = 0, col = 0; segment <= 12; segment++) {
            SinCosPoly(&sine, &cosine, angle);
            row = g_ringUvRows[rowIndex];
            uv = row + col * 2;
            col ^= 2;
            GXPosition3f32(outer * sine, topY, outer * cosine);
            GXColor4u8(top[0], top[1], top[2], top[3]);
            GXTexCoord2s16(uv[0], uv[1]);
            GXPosition3f32(inner * sine, bottomY, inner * cosine);
            /* Artificial: identity mask, kept for register allocation. */
            GXColor4u8(bottom[0], bottom[1], bottom[2], bottom[3] & 0xFFFFFFFFFFFFFFFFu);
            GXTexCoord2s16(uv[2], uv[3]);
            angle += 0.5235988f;
        }
        GXEnd();
    }
}

/**
 * @note Address: 0x80069340
 * @note Size: 0x338
 * @note Match: 100%
 *
 * Draws a four-sided open tube of quads (both faces) turned 90 degrees per
 * side: `from` and `to` are {top height, outer radius, bottom height, inner
 * radius} shapes mixed by `blend`, `colorA` colors the top edge and `colorB`
 * the bottom, `fade` (0 to 1) sets the alpha byte, and `rowIndex` picks the texture
 * rectangle row of g_ringUvRows.
 */
void DrawFadingTube(s32 rowIndex, f32 *from, f32 *to, u32 colorA, u32 colorB, f32 blend, f32 fade) {
    u8 *top = (u8 *) &colorA;
    u8 *bottom = (u8 *) &colorB;
    f32 topY;
    f32 bottomY;
    f32 outer;
    f32 inner;
    f32 angle;
    f32 sine;
    f32 cosine;
    s32 side;
    s16 *row;

    topY = from[0] + blend * (to[0] - from[0]);
    outer = from[1] + blend * (to[1] - from[1]);
    bottomY = from[2] + blend * (to[2] - from[2]);
    inner = from[3] + blend * (to[3] - from[3]);
    row = g_ringUvRows[rowIndex];
    bottom[3] = top[3] = (s32) (255.0f * (1.0f - fade));
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    FlushChannelState();
    angle = 0.7853982f;
    GXBegin(GX_QUADS, GX_VTXFMT0, 0x20);
    for (side = 0; side < 4; side++) {
        f32 outerSin;
        f32 outerCos;
        f32 innerSin;
        f32 innerCos;

        SinCosPoly(&sine, &cosine, angle);
        outerSin = outer * sine;
        outerCos = outer * cosine;
        innerSin = inner * sine;
        innerCos = inner * cosine;
        GXPosition3f32(outerSin, topY, outerCos);
        GXColor4u8(top[0], top[1], top[2], top[3]);
        GXTexCoord2s16(row[4], row[5]);
        GXPosition3f32(innerSin, topY, innerCos);
        GXColor4u8(top[0], top[1], top[2], top[3]);
        GXTexCoord2s16(row[0], row[1]);
        GXPosition3f32(innerSin, bottomY, innerCos);
        GXColor4u8(bottom[0], bottom[1], bottom[2], bottom[3]);
        GXTexCoord2s16(row[2], row[3]);
        GXPosition3f32(outerSin, bottomY, outerCos);
        GXColor4u8(bottom[0], bottom[1], bottom[2], bottom[3]);
        GXTexCoord2s16(row[6], row[7]);
        GXPosition3f32(innerSin, topY, innerCos);
        GXColor4u8(top[0], top[1], top[2], top[3]);
        GXTexCoord2s16(row[0], row[1]);
        GXPosition3f32(outerSin, topY, outerCos);
        GXColor4u8(top[0], top[1], top[2], top[3]);
        GXTexCoord2s16(row[4], row[5]);
        GXPosition3f32(outerSin, bottomY, outerCos);
        GXColor4u8(bottom[0], bottom[1], bottom[2], bottom[3]);
        GXTexCoord2s16(row[6], row[7]);
        GXPosition3f32(innerSin, bottomY, innerCos);
        GXColor4u8(bottom[0], bottom[1], bottom[2], bottom[3]);
        GXTexCoord2s16(row[2], row[3]);
        angle += 1.5707964f;
    }
    GXEnd();
}

/**
 * @note Address: 0x800690F0
 * @note Size: 0x250
 * @note Match: 100%
 *
 * Draws a particle item's four glow rings while its timer (+0x44) is above
 * zero: the timer sets how far each ring's animation has run, and each ring
 * is drawn only while its fade curve is still below 1. The rings sit at the
 * item's position (+0x88), three of them flat (DrawFadingRing) and the last
 * a four-sided tube (DrawFadingTube).
 */
void DrawGlowRings(SceneView *view, Actor *node, void *rawItem) {
    AlignedMtx44 mtx;
    f32 age;
    f32 fade;
    f32 blend;
    s32 fog;

    if (((ParticleTask *) rawItem)->timer > 0.0f) {
        age = 0.5f * (2.0f - ((ParticleTask *) rawItem)->timer);
        Mtx44Identity(mtx.m);
        mtx.m[3][0] = ((ParticleTask *) rawItem)->pos.x;
        mtx.m[3][1] = ((ParticleTask *) rawItem)->pos.y;
        mtx.m[3][2] = ((ParticleTask *) rawItem)->pos.z;
        SetChannelMtx(RS_MTX_MODEL, mtx.m);
        fog = SetActorTexturedBlendState(rawItem);
        fade = EvaluatePackedCurve(g_glowRing0Fade, 4, age);
        if (fade < 1.0f) {
            blend = EvaluatePackedCurve(g_glowRing0Blend, 2, age);
            DrawFadingRing(0xF, g_glowRingShapes[0], g_glowRingShapes[1], 0x62D3FA00, 0xAEB40000, blend, fade);
        }
        fade = EvaluatePackedCurve(g_glowRing1Fade, 4, age);
        if (fade < 1.0f) {
            blend = EvaluatePackedCurve(g_glowRing1Blend, 2, age);
            DrawFadingRing(0xF, g_glowRingShapes[0], g_glowRingShapes[1], 0xB091FF00, 0x1EFF2F00, blend, fade);
        }
        fade = EvaluatePackedCurve(g_glowRing2Fade, 4, age);
        if (fade < 1.0f) {
            blend = EvaluatePackedCurve(g_glowRing2Blend, 2, age);
            DrawFadingRing(0xF, g_glowRingShapes[0], g_glowRingShapes[1], 0xFF91A300, 0x1EB1FF00, blend, fade);
        }
        fade = EvaluatePackedCurve(g_glowRing3Fade, 4, age);
        if (fade < 1.0f) {
            blend = EvaluatePackedCurve(g_glowRing3Blend, 2, age);
            DrawFadingTube(0x22, g_glowTubeShapes[0], g_glowTubeShapes[1], 0x62D3FA00, 0xAEB40000, blend, fade);
        }
        if (fog != 0) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, TRUE);
        }
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, TRUE);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, FALSE);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, TRUE);
    }
}

/**
 * @note Address: 0x800690C0
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Task tick callback for the fade-out countdown task
 * (game/SpawnGlowRingNode.c's SpawnGlowRingNode). While `base`'s timer is above the floor value 0.0f,
 * subtracts `delta` from it, clamping back up to the floor if it
 * undershoots. Always returns 0.
 */
s32 TickFadeOutCountdown(ParticleTask *base, f32 delta) {
    f32 current = base->timer;
    f32 floor = 0.0f;

    if (current > floor) {
        base->timer -= delta;
        if (base->timer < floor) {
            base->timer = floor;
        }
    }
    /* Artificial: no-op pair, kept for instruction scheduling. */
    current++;
    current--;
    return 0;
}

/**
 * @note Address: 0x80069084
 * @note Size: 0x3C
 * @note Match: 100%
 *
 * If the level has a glow-ring node, moves its task to `pos` and gives it
 * two seconds to show. Always returns 0. Called by UpdateActorWalker.
 */
s32 ShowGlowRingsAt(Vec *pos, f32 unused) {
    Actor *node = g_levelData->glowRingNode;

    if (node != NULL) {
        ParticleTask *task = node->particleTasks[0];

        task->pos = *pos;
        task->timer = 2.0f;
    }

    return 0;
}
