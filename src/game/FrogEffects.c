#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <stddef.h>

#include "game/ByteSwap.h"
#include "game/ParticleEmitter.h"
#include "game/ParticleTasks.h"
#include "game/GameState.h"
#include "game/FrogEffects.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/PsVec.h"
#include "game/NormalizeVec2InPlace.h"
#include "game/AlignedMtx44.h"
#include "game/Actor.h"
#include "game/CurveKey.h"
#include "game/EvaluatePackedCurve.h"
#include "game/Mtx44.h"
#include "game/RenderPipelineState.h"
#include "game/RenderPipeline.h"
#include "game/Scene.h"
#include "game/ParticleBlades.h"
#include "game/TrigPoly.h"
#include "game/Vec3Math.h"
#include "game/ActorTreeOps.h"
#include "game/MathConstants.h"
#include <dolphin/gx/GXEnum.h>
#include <dolphin/gx/GXGeometry.h>
#include <dolphin/gx/GXStruct.h>
#include <dolphin/gx/GXVert.h>
#include "game/ParticleHeader.h"

/* Four floats, copied as a block. */
typedef struct Float4 {
    f32 v[4];
} Float4;

/* One particle of a RipplePool (0x50 bytes): a quad drawn in its own color
 * with two textures (rows of the texture-coordinate table). A negative age
 * means the slot is free. */
typedef struct RippleParticle {
    f32 age;         /* 0x00: seconds, counted up to `lifetime` */
    f32 lifetime;    /* 0x04 */
    f32 size;        /* 0x08: grows by growth each second */
    f32 growth;      /* 0x0C */
    f32 angle;       /* 0x10: radians the quad is turned by about the vertical */
    Vec pos;         /* 0x14: where it was spawned */
    Float4 color;    /* 0x20: starts as the pool's `start` color */
    Float4 colorStep; /* 0x30: (pool `end` color - start) / lifetime */
    u16 rowA;        /* 0x40: the first texture's row of g_ringUvRows (13 or 14) */
    u16 rowB;        /* 0x42: the second texture's (1 or 5) */
    u8 pad44[0x50 - 0x44];
} RippleParticle;

/* The particle pool that is LevelData.effectsNode's first item (SpawnFrogEffectsNode's
 * ripple pool), drawn by DrawRippleQuads: spawn ranges and the slots. Each
 * "x / xSpread" pair is a value and how far a random draw may move it. Only the
 * fields its users touch are named. */
typedef struct RipplePool {
    ParticleHeader header; /* 0x00 */
    u8 pad1C[0x34 - 0x1C];
    s32 liveCount;       /* 0x34: how many particles the last step kept alive */
    f32 life;            /* 0x38: a particle's lifetime in seconds */
    f32 lifeSpread;      /* 0x3C */
    f32 size;            /* 0x40 */
    f32 sizeSpread;      /* 0x44 */
    f32 sizeEnd;         /* 0x48: the size a particle grows to by the end of its life */
    u8 pad4C[4];
    Float4 start;        /* 0x50: a particle's starting color */
    Float4 end;          /* 0x60: its color at the end of the lifetime */
    u8 pad70[0x110 - 0x70];
    RippleParticle particles[1]; /* 0x110: really `count` */
} RipplePool;

/* The packed curves of DrawFadingParticleItem's two task rings, by the
 * item's fade: ring 0's height and fade, ring 1's height, swell and fade. */
PackedCurveKey g_fadingRing0Height[3] = { { 0.0f, 0, 0, 0.0f, 0.0f, 0.0f }, { 2.0f, 30, 0, 0.0f, 0.0f, 0.0f }, { 0.0f, 60, 0, 0.0f, 0.0f, 0.0f } };
PackedCurveKey g_fadingRing0Fade[4] = { { 0.0f, 0, 3, 0.0f, 0.0f, 0.0f }, { 0.0f, 30, 3, 0.0f, 0.0f, 0.0f }, { 0.17085715f, 50, 0, 0.0f, 0.0f, 0.0f }, { 1.0f, 60, 0, 0.0f, 0.0f, 0.0f } };
PackedCurveKey g_fadingRing1Height[2] = { { 0.0f, 0, 0, 0.0f, 0.0f, 0.0f }, { 1.5f, 30, 0, 1.0f, 0.0f, 0.0f } };
PackedCurveKey g_fadingRing1Swell[4] = { { 0.0f, 0, 3, 0.0f, 0.0f, 0.0f }, { 0.0f, 15, 0, 1.0f, 0.0f, 0.0f }, { 0.94f, 40, 0, 0.39f, 0.0f, 0.0f }, { 1.0f, 60, 0, 0.0f, 0.0f, 0.0f } };
PackedCurveKey g_fadingRing1Fade[2] = { { 0.0f, 50, 0, 0.0f, 0.0f, 0.0f }, { 0.5f, 60, 0, 0.0f, 0.0f, 0.0f } };

static void InitRipplePool(RipplePool *light, Actor *node);
static void InitSplashPool(ParticleEmitter *task, Actor *node);
static void InitDustCloudPool(ParticleEmitter *task, Actor *node);
static void InitSmokePuffPool(ParticleEmitter *task, Actor *node);

/**
 * @note Address: 0x80050788
 * @note Size: 0x378
 *
 * Builds the level's effects node for the frog: a particle actor whose four
 * particle items (its `particleTasks`) are pools allocated as tasks. The
 * first is the ripple pool (the rings a swimming frog leaves)
 * of 0x20 particles (kind 7) ticked by StepRipplePool, each particle starting
 * out unused (its age set to -1.0f). The other three are a splash,
 * a dust cloud and a smoke puff pool with 0x80, 0x80 and 0x40 slots (the first is kind 0xC; the last two are
 * drawn by PullDustCloudParticles and FadeSmokePuffTail), ticked by TickSplash, TickDustCloud
 * and TickSmokePuffs; each gets its own set of start values. The node is
 * flagged (bit 0x40000 set, bits 0x20000040 cleared) and returned.
 */
Actor *SpawnFrogEffectsNode(void) {
    Actor *node = AllocActor(ACTOR_TYPE_PARTICLE, 0, -1);
    RipplePool *light;
    ParticleEmitter *task;

    if (node != NULL) {
        light = AllocParticleTask(0x20, NULL, StepRipplePool, NULL, 0x50);
        if (light != NULL) {
            InitRipplePool(light, node);
        }
        node->particleTasks[0] = light;

        task = AllocParticleTask(0x80, NULL, TickSplash, NULL, 0x70);
        if (task != NULL) {
            InitSplashPool(task, node);
        }
        node->particleTasks[1] = task;

        task = AllocParticleTask(0x80, NULL, TickDustCloud, PullDustCloudParticles, 0x70);
        if (task != NULL) {
            InitDustCloudPool(task, node);
        }
        node->particleTasks[2] = task;

        task = AllocParticleTask(0x40, NULL, TickSmokePuffs, FadeSmokePuffTail, 0x70);
        if (task != NULL) {
            InitSmokePuffPool(task, node);
        }
        node->particleTasks[3] = task;

        node->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
        node->flags |= ACTOR_FLAG_DEFER_DRAW;
    }
    return node;
}

/**
 * @note Address: 0x800505F4
 * @note Size: 0x194
 *
 * Steps every live particle of `pool` (age not negative) by `dt` seconds:
 * ages it (retiring it with age -1 once it reaches its lifetime), grows its
 * size, advances its color toward its end values (AddScaledVec4) and grows the
 * pool's bounds to hold the particle's box (x and z by the size, y by the
 * point alone). `liveCount` becomes how many were stepped. Returns 0.
 */
s32 StepRipplePool(void *data, f32 dt) {
    RipplePool *pool = data;
    f32 zero;
    RippleParticle *p;
    s32 i;
    Actor *bounds = pool->header.bounds;

    zero = 0.0f;
    p = pool->particles;
    pool->liveCount = 0;
    for (i = 0; i < pool->header.count; i++, p++) {
        f32 age;

        if (p->age < zero) {
            continue;
        }
        age = p->age + dt;
        p->age = age;
        if (age >= p->lifetime) {
            p->age = -1.0f;
            continue;
        }
        p->size = p->growth * dt + p->size;
        AddScaledVec4(p->color.v, p->colorStep.v, dt);
        if (bounds != NULL) {
            if (bounds->extentMin.x > p->pos.x - p->size) {
                bounds->extentMin.x = p->pos.x - p->size;
            }
            if (bounds->extentMin.y > p->pos.y) {
                bounds->extentMin.y = p->pos.y;
            }
            if (bounds->extentMin.z > p->pos.z - p->size) {
                bounds->extentMin.z = p->pos.z - p->size;
            }
            if (bounds->extentMax.x < p->pos.x + p->size) {
                bounds->extentMax.x = p->pos.x + p->size;
            }
            if (bounds->extentMax.y < p->pos.y) {
                bounds->extentMax.y = p->pos.y;
            }
            if (bounds->extentMax.z < p->pos.z + p->size) {
                bounds->extentMax.z = p->pos.z + p->size;
            }
        }
        pool->liveCount += 1;
    }
    return 0;
}

/* Sets up the effects node's ripple pool: its start values and every particle unused. */
static void InitRipplePool(RipplePool *light, Actor *node) {
    RippleParticle *p;
    s32 i;

    light->header.bounds = node;
    light->header.flags = 0;
    light->header.vertexArray = 1;
    light->header.kind = 7;
    light->liveCount = 0;
    light->life = 1.0f;
    light->lifeSpread = 0.5f;
    light->size = 0.2f;
    light->sizeSpread = 0.1f;
    light->sizeEnd = 1.0f;
    light->start.v[0] = 0.4f;
    light->start.v[1] = 0.4f;
    light->start.v[2] = 0.8f;
    light->start.v[3] = 0.6f;
    light->end.v[0] = 0.8f;
    light->end.v[1] = 0.8f;
    light->end.v[2] = 0.8f;
    light->end.v[3] = 0.1f;
    p = light->particles;
    for (i = 0; i < light->header.count; i++, p++) {
        p->age = -1.0f;
    }
}

/**
 * @note Address: 0x80050470
 * @note Size: 0x184
 *
 * Spawns a water ripple at the position `v` points to (a point on the
 * liquid surface): finds the first free slot of
 * the level's particle pool (age below the starting age), starts it there,
 * gives it a random value, two values integrated from the pool's ranges and
 * a color step that carries its color to the pool's end color, and two
 * random texture rows (`rowA` 13 or 14, `rowB` 1 or 5). Returns whether a
 * slot was free.
 */
BOOL SpawnRipple(f32 *v) {
    Actor *node = g_levelData->effectsNode;
    RipplePool *pool;
    RippleParticle *p;
    f32 rate;
    s32 i;

    if (node != NULL) {
        pool = node->particleTasks[0];
        p = pool->particles;
        for (i = pool->header.count; i > 0; i--, p++) {
            if (p->age >= 0.0f) {
                continue;
            }
            p->age = 0.0f;
            p->pos = *(Vec *) v;
            p->angle = 2.0f * (PI_F * MTRandomFloat());
            p->lifetime = RandomSpreadClamped(pool->life, pool->lifeSpread, 0.01f, 30.0f);
            rate = 1.0f / p->lifetime;
            p->size = RandomSpreadClamped(pool->size, pool->sizeSpread, 0.001f, 10.0f);
            p->growth = rate * (pool->sizeEnd - p->size);
            p->color = pool->start;
            SubScaleFloat4(p->colorStep.v, pool->end.v, p->color.v, rate);
            p->rowB = (MTRandomSmall() & 1) ? 1 : 5;
            p->rowA = -(MTRandomSmall() & 1) + 0xE;
            return TRUE;
        }
    }
    return FALSE;
}

/**
 * @note Address: 0x8004FEB8
 * @note Size: 0x5B8
 *
 * Draw callback of a RipplePool: each live ripple is a quad in its own color,
 * `size` either side of its position, lying flat in the world (turned by
 * `angle` about the vertical), drawn with two textures at once (rows `rowA` and
 * `rowB` of the texture-coordinate table) and the task's texture, found first
 * if it has not been. Fog and lighting are off, Z is not written and the blend
 * adds to what is there while it draws.
 */
void DrawRippleQuads(SceneView *view, Actor *node, void *item) {
    RipplePool *pool = item;
    AlignedMtx44 channelMtx;
    s32 fogWasOn;
    GXColor packed;
    f32 sinA;
    f32 cosA;
    GXColor *c;
    s32 i;
    RippleParticle *p;

    if (pool->liveCount > 0) {
        Mtx44Identity(channelMtx.m);
        SetChannelMtx(RS_MTX_MODEL, channelMtx.m);
        GetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, &fogWasOn);
        if (fogWasOn != 0) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, FALSE);
        }
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, FALSE);
        BindTexture(NO_TEXTURE);
        if (pool->header.texture == -1U) {
            ResolveParticleTaskManagerTexture(item, pool->header.textureName);
        }
        SetSlotOption(0, 1, 2);
        SetSlotOption(0, 2, 2);
        SetSlotOption(0, 4, 2);
        SetSlotOption(0, 5, 2);
        SetSlotOption(1, 1, 4);
        SetSlotOption(1, 2, 2);
        SetSlotOption(1, 3, 1);
        SetSlotOption(1, 4, 4);
        SetSlotOption(1, 5, 2);
        SetSlotOption(1, 6, 1);
        SetSlotOption(2, 1, 4);
        SetSlotOption(2, 2, 1);
        SetSlotOption(2, 3, 0);
        SetSlotOption(2, 4, 4);
        SetSlotOption(2, 5, 1);
        SetSlotOption(2, 6, 0);
        SetSlotOption(3, 1, 1);
        SetSlotOption(3, 4, 1);
        SetTexObjByIndex(0, pool->header.texture);
        SetTexObjByIndex(1, pool->header.texture);
        SetChannelParams(0, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_AMB_SRC | CHANNEL_FIELD_AMB_COLOR | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_REG, 0, GX_SRC_VTX);
        SetChannelParams(2, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_AMB_SRC | CHANNEL_FIELD_AMB_COLOR | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_REG, 0, GX_SRC_VTX);
        DisableTexCoordGen(0, 0, 4, 0x3C);
        DisableTexCoordGen(1, 0, 5, 0x3C);
        SetTevOrder(0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
        SetTevOrder(1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR_NULL);
        SetTevOrder(2, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        SetTexCoordGenCount(2);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, TRUE);
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, GX_BL_SRCALPHA);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, GX_BL_ONE);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, FALSE);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, TRUE);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_COMP0, GX_GREATER);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_INDEX8, GX_TEX_ST, GX_S16, 14);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX1, GX_INDEX8, GX_TEX_ST, GX_S16, 14);
        FlushChannelState();
        p = pool->particles;
        for (i = 0; i < pool->header.count; i++, p++) {
            if (p->age >= 0.0f) {
                f32 b;
                f32 a;

                SinCosPoly(&sinA, &cosA, p->angle);
                b = p->size * (sinA - cosA);
                a = p->size * (sinA + cosA);
                packed = QuantizedColor(p->color.v);
                c = &packed;
                GXSetArray(GX_VA_TEX0, g_ringUvRows[p->rowA], 4);
                GXSetArray(GX_VA_TEX1, g_ringUvRows[p->rowB], 4);
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition3f32(p->pos.x + b, p->pos.y, p->pos.z + a);
                GXColor4u8(c->r, c->g, c->b, c->a);
                GXTexCoord1x8(0);
                GXTexCoord1x8(0);
                GXPosition3f32(p->pos.x + a, p->pos.y, p->pos.z - b);
                GXColor4u8(c->r, c->g, c->b, c->a);
                GXTexCoord1x8(2);
                GXTexCoord1x8(2);
                GXPosition3f32(p->pos.x - b, p->pos.y, p->pos.z - a);
                GXColor4u8(c->r, c->g, c->b, c->a);
                GXTexCoord1x8(3);
                GXTexCoord1x8(3);
                GXPosition3f32(p->pos.x - a, p->pos.y, p->pos.z + b);
                GXColor4u8(c->r, c->g, c->b, c->a);
                GXTexCoord1x8(1);
                GXTexCoord1x8(1);
                GXEnd();
            }
        }
        if (fogWasOn != 0) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, TRUE);
        }
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, TRUE);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, FALSE);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, TRUE);
    }
}

/* Sets up the effects node's splash pool (TickSplash). */
static void InitSplashPool(ParticleEmitter *task, Actor *node) {
    task->header.bounds = node;
    task->emitRate = 0x20;
    task->life = 0.25f;
    task->lifeSpread = 0.1f;
    task->radius = 0.25f;
    task->cone = 25.0f;
    task->speed = 2.0f;
    task->speedSpread = 0.1f;
    task->gravityEnd = 0.0f;
    task->gravity = 0.0f;
    task->size = 0.01f;
    task->sizeEnd = 0.025f;
    task->colorStart[0] = 0.06666667f;
    task->colorStart[1] = 0.21960784f;
    task->colorStart[2] = 1.0f;
    task->colorStart[3] = 1.0f;
    task->colorEnd[0] = 1.0f;
    task->colorEnd[1] = 1.0f;
    task->colorEnd[2] = 1.0f;
    task->colorEnd[3] = 0.5f;
    task->rollSpread = DEG_TO_RAD(45.0f);
    task->header.vertexArray = 0x1E;
    task->header.flags |= PARTICLE_TASK_WORLD_FIXED | PARTICLE_TASK_PAUSED;
    task->header.kind = 0xC;
}

/**
 * @note Address: 0x8004FE78
 * @note Size: 0x40
 *
 * Tick of the effects node's splash task: while its `timer` is positive,
 * counts it down by `dt`; once it runs out, flags the task (bit 0x4) and
 * clamps the timer at 0. Always returns 1.
 */
s32 TickSplash(void *data, f32 dt) {
    ParticleEmitter *task = data;
    f32 current = task->timer;
    f32 threshold = 0.0f;

    if (current > threshold) {
        task->timer -= dt;

        if (task->timer <= threshold) {
            task->header.flags |= PARTICLE_TASK_PAUSED;
            task->timer = threshold;
        }
    }

    return 1;
}

/**
 * @note Address: 0x8004FC60
 * @note Size: 0x218
 *
 * Draws a ring as a two-pass (both faces) triangle strip of 17 segments:
 * `rowIndex` picks the texture rectangle row of g_ringUvRows, `color` is the RGB
 * packed in its bytes 0-2, `outer` and `inner` are the radii of the two edges
 * (at heights `height` and 0) and `fade` (0 to 1) sets the alpha byte to fade
 * out. Each vertex is a position, a color and a texture coordinate pair;
 * the texture coordinate steps along the row's width.
 */
void DrawRingStrip(s32 rowIndex, s32 color, f32 outer, f32 inner, f32 height, f32 fade) {
    s16 *row = g_ringUvRows[rowIndex];
    u8 *rgba = KERO_COLOR_BYTES(color);
    f32 angle;
    f32 sine;
    f32 cosine;
    u32 cull;
    s32 segment;
    s32 pass;
    s16 u;
    s16 step;

    rgba[3] = 255.0f * (1.0f - fade);
    for (pass = 0; pass < 2; pass++) {
        cull = pass == 0 ? GX_CULL_FRONT : GX_CULL_BACK;
        SetRenderOption(RENDER_OPTION_CULL_MODE, cull);
        ClearVtxDesc(0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
        FlushChannelState();
        u = row[0];
        angle = 0.0f;
        step = (row[4] - row[0]) / 16;
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 0x22);
        for (segment = 0; segment <= 0x10; segment++) {
            SinCosPoly(&sine, &cosine, angle);
                        GXPosition3f32(outer * sine, height, outer * cosine);
            GXColor4u8(rgba[0], rgba[1], rgba[2], rgba[3]);
            angle += DEG_TO_RAD(22.5f);
            GXTexCoord2s16(u, row[1]);
            GXPosition3f32(inner * sine, 0.0f, inner * cosine);
            GXColor4u8(rgba[0], rgba[1], rgba[2], rgba[3]);
            GXTexCoord2s16(u, row[3]);
            u += step;
        }
        GXEnd();
    }
}

/**
 * @note Address: 0x8004FA60
 * @note Size: 0x200
 *
 * The draw handler of a particle item that fades out over its last moments:
 * while the item's timer (+0x44) is positive, it takes the elapsed share of
 * the fade, puts an identity matrix at the item's position, switches to the
 * textured blend state and draws two task layers (DrawRingStrip) whose sizes
 * and tints follow its packed curves (g_fadingRing0Height and the rest).
 * Items with a count in +0x38 go on to DrawParticleChannelQuads. When it
 * changed the render state it puts fog, depth writes, blending and lighting
 * back.
 */
void DrawFadingParticleItem(SceneView *view, Actor *node, void *item) {
    ParticleEmitter *itemBytes;
    AlignedMtx44 mtx;
    f32 curve;
    f32 sizeA;
    f32 sizeB;
    f32 widthLo;
    f32 fade;
    s32 drawn;
    s32 blend;

    itemBytes = item;
    drawn = 0;

    if (itemBytes->timer > 0.0f) {
        fade = 2.0f * (0.75f - itemBytes->timer);
        Mtx44Identity(mtx.m);
        mtx.m[3][0] = itemBytes->pos.x;
        mtx.m[3][1] = itemBytes->pos.y;
        mtx.m[3][2] = itemBytes->pos.z;
        SetChannelMtx(RS_MTX_MODEL, mtx.m);
        blend = BeginAdditiveParticleDraw(item);
        drawn = 1;
        sizeB = EvaluatePackedCurve(g_fadingRing0Height, 3, fade);
        DrawRingStrip(0x21, -0x100, 0.25f, 0.25f, 0.5f * sizeB,
                    EvaluatePackedCurve(g_fadingRing0Fade, 4, fade));
        sizeB = EvaluatePackedCurve(g_fadingRing1Height, 2, fade);
        widthLo = EvaluatePackedCurve(g_fadingRing1Fade, 2, fade);
        if (fade < 0.5f) {
            sizeA = 0.4f;
        } else {
            curve = EvaluatePackedCurve(g_fadingRing1Swell, 4, fade);
            sizeB = -1.01f * curve + 1.5f;
            sizeA = 1.2f * curve + 0.4f;
        }
        DrawRingStrip(0x20, -0x100, 0.5f * sizeA, 0.2f, 0.5f * sizeB, widthLo);
    }
    if (itemBytes->liveCount > 0) {
        DrawParticleChannelQuads(view, node, item);
        return;
    }
    if (drawn) {
        if (blend) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, TRUE);
        }
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, TRUE);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, FALSE);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, TRUE);
    }
}

/**
 * @note Address: 0x8004FA08
 * @note Size: 0x58
 *
 * If the level's effectsNode exists, starts its splash task (particleTasks[1])
 * at `actor`'s position: timer 0.75f, emitAccum 0, bit 0x4 of its flags
 * cleared; returns 1. Otherwise returns 0. Called by
 * UpdateSplashDownMovementState.
 */
s32 StartSplash(Actor *actor) {
    Actor *outer = g_levelData->effectsNode;

    if (outer != NULL) {
        ParticleEmitter *inner = outer->particleTasks[1];

        inner->pos = actor->pos;
        inner->timer = 0.75f;
        inner->header.flags &= ~PARTICLE_TASK_PAUSED;
        inner->emitAccum = 0.0f;
        return 1;
    }

    return 0;
}

/* Sets up the effects node's dust cloud pool (TickDustCloud). */
static void InitDustCloudPool(ParticleEmitter *task, Actor *node) {
    task->header.bounds = node;
    task->emitRate = 0x20;
    task->life = 0.5f;
    task->lifeSpread = 0.25f;
    task->radius = 0.5f;
    task->cone = 90.0f;
    task->speed = 0.0f;
    task->speedSpread = 0.0f;
    task->gravity = 0.0f;
    task->gravityEnd = 0.0f;
    task->size = 0.5f;
    task->sizeEnd = 2.0f;
    task->colorStart[0] = 0.7137255f;
    task->colorStart[1] = 0.5764706f;
    task->colorStart[2] = 0.3882353f;
    task->colorStart[3] = 0.1f;
    task->colorEnd[0] = 0.90588236f;
    task->colorEnd[1] = 0.827451f;
    task->colorEnd[2] = 0.627451f;
    task->colorEnd[3] = 0.0f;
    task->rollSpread = DEG_TO_RAD(45.0f);
    task->header.vertexArray = 0xD;
    task->header.flags |= PARTICLE_TASK_WORLD_FIXED | PARTICLE_TASK_PAUSED;
}

/**
 * @note Address: 0x8004F99C
 * @note Size: 0x6C
 *
 * Tick of the effects node's dust cloud task (`task`, `dt` the frame time).
 * While its countdown at +0x44 runs (an effect start such as
 * StartDustCloud/StartDustCloudAt set it): counts it down, flags the task (0x4 at
 * +0x18) once it runs out, keeps the emitter on the followed actor at +0xA0
 * when there is one, and flips the spin sign at +0x78. Returns 1.
 *
 * Idle tasks hold AllocParticleTask's identity matrix at +0xA0, so the followed
 * actor is only read while the countdown runs.
 */
s32 TickDustCloud(void *data, f32 dt) {
    ParticleEmitter *task = data;
    f32 current = task->timer;
    f32 threshold = 0.0f;
    Actor *other;

    if (current > threshold) {
        task->timer -= dt;

        if (task->timer <= threshold) {
            task->header.flags |= PARTICLE_TASK_PAUSED;
        }

        other = task->follow;
        if (other != NULL) {
            task->pos = other->pos;
        }

        task->rollSpread = -task->rollSpread;
    }

    return 1;
}

/**
 * @note Address: 0x8004F950
 * @note Size: 0x4C
 *
 * Lerps `particle`'s velocity toward a quarter of itself by `t`, in place
 * (LerpVec3). `unused` is unused. Always returns 1.
 */
s32 PullDustCloudParticles(ParticleEmitter *unused, TaskParticle *particle, f32 t) {
    Vec *pos = &particle->velocity;
    Vec scaled;

    ScaleVec(&scaled, pos, 0.25f);
    LerpVec3(pos, pos, &scaled, t);

    return 1;
}

/**
 * @note Address: 0x8004F8B4
 * @note Size: 0x9C
 *
 * Like StartDustCloud, but at `pos` with an optional `actor`: if the
 * level's effectsNode exists, starts its dust cloud task (particleTasks[2]) at
 * `pos` for `duration` seconds (emitAccum 0, radius and size 0.5f, sizeEnd
 * 2.0f, bit 0x4 of its flags cleared). With an `actor` the cone is 180 and
 * the cloud follows it; without one the cone is 90, nothing is followed and
 * the cloud starts 0.25f lower. Returns 1, or 0 with no effectsNode.
 */
s32 StartDustCloudAt(void *pos, void *actor, f32 duration) {
    Actor *outer = g_levelData->effectsNode;
    ParticleEmitter *inner;
    u16 flags;
    f32 c, b, a;

    if (outer != NULL) {
        inner = outer->particleTasks[2];

        inner->pos = *(Vec *) pos;
        a = 0.0f;
        b = 0.5f;
        c = 2.0f;

        inner->emitAccum = a;
        inner->timer = duration;

        flags = inner->header.flags;
        inner->header.flags = flags & ~4;

        inner->radius = b;
        inner->size = b;
        inner->sizeEnd = c;

        if (actor != NULL) {
            f32 d = 180.0f;
            inner->cone = d;
            inner->follow = actor;
        } else {
            f32 e = 90.0f;
            f32 f = 0.25f;
            inner->cone = e;
            inner->transform[0][0] = a; /* clears `follow` */
            inner->pos.y -= f;
        }

        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x8004F884
 * @note Size: 0x30
 *
 * Whether the level effects node's dust cloud (its third particle item) is still
 * running.
 */
s32 IsDustCloudActive(void) {
    Actor *node;
    ParticleEmitter *dust;

    node = g_levelData->effectsNode;
    if ((node != NULL) && (dust = node->particleTasks[2], !(dust->header.flags & PARTICLE_TASK_PAUSED))) {
        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x8004F858
 * @note Size: 0x2C
 *
 * Stops the level effects node's dust cloud (its third particle item), unless it is
 * already stopped.
 */
void StopDustCloud(void) {
    Actor *temp = g_levelData->effectsNode;

    if (temp != NULL) {
        ParticleEmitter *task = temp->particleTasks[2];
        u16 flags = task->header.flags;

        if (!(flags & PARTICLE_TASK_PAUSED)) {
            task->header.flags = flags | PARTICLE_TASK_PAUSED;
        }
    }
}

/**
 * @note Address: 0x8004F7E4
 * @note Size: 0x74
 *
 * If the level's effectsNode exists, starts its dust cloud task (particleTasks[2])
 * at `actor`'s position for `duration` seconds, following `actor`:
 * emitAccum and radius 0, size 0.25f, sizeEnd 1.0f, cone 180, bit 0x4 of
 * its flags cleared; returns 1. Otherwise returns 0.
 */
s32 StartDustCloud(Actor *actor, f32 duration) {
    Actor *outer = g_levelData->effectsNode;
    ParticleEmitter *inner;
    u16 flags;
    f32 d, c, b, a;

    if (outer != NULL) {
        inner = outer->particleTasks[2];

        inner->pos = ((Actor *) actor)->pos;
        a = 0.0f;
        b = 0.25f;
        c = 1.0f;
        d = 180.0f;

        inner->emitAccum = a;
        inner->timer = duration;

        flags = inner->header.flags;
        inner->header.flags = flags & ~4;

        inner->radius = a;
        inner->size = b;
        inner->sizeEnd = c;
        inner->cone = d;
        inner->follow = actor;

        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x8004F73C
 * @note Size: 0xA8
 *
 * Tick of the effects node's smoke puff task: like TickDustCloud, and while
 * the countdown runs it also picks a random angle (0 to 2 pi) at +0x74.
 */
s32 TickSmokePuffs(void *data, f32 dt) {
    ParticleEmitter *task = data;
    f32 current = task->timer;
    f32 threshold = 0.0f;
    Actor *other;

    if (current > threshold) {
        task->timer -= dt;

        if (task->timer <= threshold) {
            task->header.flags |= PARTICLE_TASK_PAUSED;
        }

        other = task->follow;
        if (other != NULL) {
            task->pos = other->pos;
        }

        task->roll = 2.0f * (PI_F * MTRandomFloat());
        task->rollSpread = -task->rollSpread;
    }

    return 1;
}

/**
 * @note Address: 0x8004F704
 * @note Size: 0x38
 *
 * Over the last fifth of a particle's life, fades its alpha (color[3])
 * from 1 to 0. Always returns 1.
 */
s32 FadeSmokePuffTail(ParticleEmitter *task, TaskParticle *f, f32 dt) {

    if (f->age >= 0.8f * f->lifetime) {
        f->color[3] = (f->lifetime - f->age) / (0.2f * f->lifetime);
    }
    return 1;
}

/* Sets up the effects node's burst pool (TickSmokePuffs). */
static void InitSmokePuffPool(ParticleEmitter *task, Actor *node) {
    task->header.bounds = node;
    task->emitRate = 8;
    task->life = 0.5f;
    task->lifeSpread = 0.25f;
    task->radius = 0.5f;
    task->cone = 0.0f;
    task->speed = 0.0f;
    task->speedSpread = 0.0f;
    task->gravity = 0.0f;
    task->gravityEnd = -0.05f;
    task->size = 0.05f;
    task->sizeSpread = 0.1f;
    task->sizeEnd = 0.5f;
    task->colorStart[0] = 0.78431374f;
    task->colorStart[1] = 0.3372549f;
    task->colorStart[2] = 0.0f;
    task->colorStart[3] = 1.0f;
    task->colorEnd[0] = 0.78431374f;
    task->colorEnd[1] = 0.78431374f;
    task->colorEnd[2] = 0.78431374f;
    task->colorEnd[3] = 1.0f;
    task->rollSpread = DEG_TO_RAD(30.0f);
    task->header.vertexArray = 0x1F;
    task->header.flags |= PARTICLE_TASK_WORLD_FIXED | PARTICLE_TASK_PAUSED;
}

/**
 * @note Address: 0x8004F6A4
 * @note Size: 0x60
 *
 * If the level's effectsNode exists, starts its burst task (particleTasks[3])
 * at `pos` for `duration` seconds: emitAccum 0, cone 180, bit 0x4 of its
 * flags cleared, following `follow`; returns 1. Otherwise returns 0.
 */
s32 StartSmokePuffs(void *pos, s32 follow, f32 duration) {
    Actor *outer;
    ParticleEmitter *inner;
    u16 *flagsPtr;
    f32 b;
    f32 a;

    outer = g_levelData->effectsNode;
    if (outer != NULL) {
        inner = outer->particleTasks[3];
        inner->pos = *(Vec *) pos;
        a = 0.0f;
        b = 180.0f;
        flagsPtr = &inner->header.flags;

        inner->timer = duration;
        inner->emitAccum = a;

        *flagsPtr = *flagsPtr & ~PARTICLE_TASK_PAUSED;

        inner->cone = b;
        inner->follow = (Actor *) follow;
        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x8004F678
 * @note Size: 0x2C
 *
 * If the level's effectsNode exists, stops its burst task (particleTasks[3])
 * by setting PARTICLE_TASK_PAUSED, unless it is already set.
 */
void StopSmokePuffs(void) {
    Actor *temp = g_levelData->effectsNode;

    if (temp != NULL) {
        ParticleEmitter *inner = temp->particleTasks[3];
        u16 flags = inner->header.flags;

        if (!(flags & PARTICLE_TASK_PAUSED)) {
            inner->header.flags = flags | PARTICLE_TASK_PAUSED;
        }
    }
}
