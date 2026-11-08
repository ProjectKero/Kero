#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <stddef.h>

#include "game/Actor.h"
#include "game/RenderPipeline.h"
#include "game/ElectricBall.h"
#include "game/JitteredWaves.h"
#include "game/PsVec.h"
#include "game/ShapeRecord.h"
#include "game/CameraMatrices.h"
#include "game/Vec3Math.h"
#include "game/DrawItemList.h"
#include "game/RenderPipelineState.h"
#include "game/Mtx44.h"
#include "game/ModelNodeDraw.h"
#include "game/AlignedMtx44.h"
#include "game/ElectricBallExtraData.h"
#include "game/ActorTreeOps.h"
#include "game/TrigPoly.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/GameState.h"
#include "game/ActorCode.h"
#include "game/DispatchActorHit.h"
#include <dolphin/gx/GXEnum.h>
#include <dolphin/gx/GXGeometry.h>
#include <dolphin/gx/GXVert.h>
#include "game/Scene.h"
#include "game/VertexFormats.h"

/* The extra data of the node DrawJitteredShapePrimitive draws for; only the
 * wave clock is modeled. */
typedef struct ShapeJitterState {
    u8 pad00[0x3C];
    f32 time; /* 0x3C: the clock the texture coordinate jitter follows */
} ShapeJitterState;

/* The extra data of the node DrawShimmerShapePrimitive draws for; only the
 * wave clock is modeled. */
typedef struct ShapeShimmerState {
    u8 pad00[0x40];
    f32 clock; /* 0x40: the time the shimmer's wave follows */
} ShapeShimmerState;

f32 g_uvJitterScratch[2];

/* Sends the texture coordinate pair at `uvTable + index * 4`, each half moved
 * by a square wave of its own value and `time`, quantized through `pair`. */
static inline void SendJitteredUv(u8 *uvTable, s32 index, f32 time, s16 *pair) {
    f32 *scratch = g_uvJitterScratch;

    PsStorePair(scratch, PsLoadS16PairIndexedGQR6(uvTable, index * 4, 14));
    g_uvJitterScratch[0] = g_uvJitterScratch[0]
        + SampleJitteredSquareWave(time + g_uvJitterScratch[0], 0.0f, 0.0f, 1.0f);
    g_uvJitterScratch[1] = g_uvJitterScratch[1]
        + SampleJitteredSquareWave(time + g_uvJitterScratch[1], 0.0f, 0.0f, 1.0f);
    PsStoreS16PairGQR6(pair, PsLoadPair(g_uvJitterScratch), 14);
    GXTexCoord2s16(pair[0], pair[1]);
}

/* Sends the corner whose vertex index is `*entry`: its position and normal indices, then
 * its color, the tint of the draw list with an alpha that shimmers. The alpha
 * is how squarely the corner faces `eye`, times a jittered wave of the corner's
 * x + y and the node's clock. */
static inline void SendShimmerCorner(ShapeSkinVertex *vertices, u16 *entry, ShapeShimmerState *state, Vec *eye,
                                     u8 *tint) {
    ShapeSkinVertex *vertex;
    f32 phase;
    f32 clock;
    Vec normal;
    Vec toward;
    f32 alpha;

    GXPosition1x16(*entry);
    GXNormal1x16(*entry);
    clock = state->clock;
    vertex = &vertices[*entry];
    phase = vertex->pos.x + vertex->pos.y;
    S16VecToVecGQR6(&normal, &vertex->normal);
    ComputeNormalizedDelta(&toward, &vertex->pos, eye);
    alpha = 0.1f
        * (10.0f
           * (DotVec(&toward, &normal)
              * (0.5f
                 * (1.0f
                    + SampleJitteredSmoothWave(50.0f * clock + 100.0f * phase, 0.0f, 0.0f,
                                               1.0f)))));
    if (alpha < 0.0f) {
        alpha = 0.0f;
    }
    if (alpha > 1.0f) {
        alpha = 1.0f;
    }
    GXColor4u8(tint[0], tint[1], tint[2], (u32) (255.0f * alpha));
}

/* SendShimmerCorner for the third corner of each quad, with two quirks: the
 * wave's phase is the corner's x alone (not
 * x + y), and the alpha byte is the corner's height plus the shimmer alpha
 * (the other six corners send the alpha alone). */
static inline void SendShimmerCornerPlusHeight(ShapeSkinVertex *vertices, u16 *entry, ShapeShimmerState *state, Vec *eye,
                                     u8 *tint) {
    ShapeSkinVertex *vertex;
    f32 phase;
    f32 clock;
    Vec normal;
    Vec toward;
    f32 alpha;
    f32 height;

    GXPosition1x16(*entry);
    GXNormal1x16(*entry);
    clock = state->clock;
    vertex = &vertices[*entry];
    phase = vertex->pos.x;
    S16VecToVecGQR6(&normal, &vertex->normal);
    ComputeNormalizedDelta(&toward, &vertex->pos, eye);
    alpha = 0.1f
        * (10.0f
           * (DotVec(&toward, &normal)
              * (0.5f
                 * (1.0f
                    + SampleJitteredSmoothWave(50.0f * clock + 100.0f * phase, 0.0f, 0.0f,
                                               1.0f)))));
    if (alpha < 0.0f) {
        alpha = 0.0f;
    }
    if (alpha > 1.0f) {
        alpha = 1.0f;
    }
    height = vertices[*entry].pos.y;
    GXColor4u8(tint[0], tint[1], tint[2], height + (u32) (255.0f * alpha));
}

/* Ends the ball: both of its actors are flagged 0x20000040 and its values
 * cleared, ELECTRIC_BALL_OFF. */
static inline void StopElectricBall(ElectricBallExtraData *extra) {
    extra->first->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
    extra->second->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
    extra->pulse = 0.0f;
    extra->shimmerClock = 0.0f;
    extra->wobble = 0.0f;
    extra->timer = 0.0f;
    extra->state = ELECTRIC_BALL_OFF;
}

/**
 * @note Address: 0x80057210
 * @note Size: 0x110
 *
 * Makes an electric ball of `owner` (ACTOR_CODE_ELECTRIC_BALL, DRAW_KIND_JITTERED) and its shell
 * `other`, both hidden until it runs. Its
 * extra data keeps both nodes (+0x20 owner, +0x24 other), `other`'s scale
 * (+0x30) and zeroes for its counters and float fields (+0x28, +0x2C,
 * +0x2E, +0x3C..+0x44); `other` gets 0x10000000 and 0x80000000 and points
 * its extraData back at `owner`'s.
 */
void InitElectricBall(Actor *owner, Actor *other) {
    ElectricBallExtraData *extra;

    InitCtxSubtypeAndAllocExtraData(owner, ACTOR_CODE_ELECTRIC_BALL);
    extra = owner->extraData;
    owner->drawKind = DRAW_KIND_JITTERED;
    owner->flags |= (ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    other->flags |= (ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    extra->first = owner;
    extra->second = other;
    extra->timer = 0.0f;
    extra->state = ELECTRIC_BALL_OFF;
    extra->unused2C = 0;
    (extra->second)->flags |= ACTOR_FLAG_SCALED;
    extra->direction = (extra->second)->scale;
    (extra->second)->flags |= ACTOR_FLAG_EXTRA_BORROWED;
    (extra->second)->extraData = extra;
    StopElectricBall(extra);
}

/**
 * @note Address: 0x80057150
 * @note Size: 0xC0
 *
 * Starts the electric ball `ctx` (see InitElectricBall) for `duration`
 * seconds: shows its first actor, keeps `link` (may be NULL) and moves both
 * actors to it, and records the player's position if there is a player.
 */
void StartElectricBall(Actor *ctx, Actor *link, f32 duration) {
    ElectricBallExtraData *extra = ctx->extraData;
    Actor *first;

    extra->link = link;
    first = extra->first;
    first->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    extra->duration = duration;
    extra->state = ELECTRIC_BALL_RUNNING;

    if (link != NULL) {
        extra->first->pos.x = link->pos.x;
        extra->first->pos.y = link->pos.y;
        extra->first->pos.z = link->pos.z;
        extra->second->pos.x = link->pos.x;
        extra->second->pos.y = link->pos.y;
        extra->second->pos.z = link->pos.z;
    }

    if (g_levelData != NULL) {
        if (g_levelData->player != NULL) {
            extra->startPlayerPos.x = g_levelData->player->pos.x;
            extra->startPlayerPos.y = g_levelData->player->pos.y;
            extra->startPlayerPos.z = g_levelData->player->pos.z;
        }
    }
}

/**
 * @note Address: 0x80056FC4
 * @note Size: 0x18C
 *
 * Per-frame update of an electric ball (ACTOR_CODE_ELECTRIC_BALL), the crackling ball
 * around the frog; it runs in ELECTRIC_BALL_RUNNING. Counts its timer up by the frame time;
 * once it reaches the duration it ends: ELECTRIC_BALL_OFF, the two actors flagged 0x20000040
 * and its values cleared. Otherwise it derives a wobble from the running
 * time, a pulse from the timer (a cosine, scaled and offset) and stretches
 * the shell's scale along `direction` by the pulse, then puts both actors
 * on the frog if there is one.
 */
void TickElectricBall(Scene *scene, Actor *actor) {
    ElectricBallExtraData *extra = actor->extraData;
    Actor *player;
    Actor *second;

    switch (extra->state) {
    case ELECTRIC_BALL_OFF:
        break;
    case ELECTRIC_BALL_RUNNING:
        extra->timer += scene->frameDt;
        if (extra->timer >= extra->duration) {
            extra->link = NULL;
            StopElectricBall(extra);
            break;
        }
        extra->wobble = Fmodf(scene->elapsedTime, 4.0f);
        extra->wobble *= 32.0f;
        extra->pulse = 0.1f * (0.5f * (1.0f + CosPoly(15.0f * extra->timer))) + 1.0f;
        ScaleVec(&extra->second->scale, &extra->direction, extra->pulse);
        extra->shimmerClock = extra->timer;
        FlagParentGroup(actor);
        player = g_levelData->player;
        if (player != NULL) {
            second = extra->second;
            second->pos = player->pos;
            extra->first->pos = second->pos;
        }
        break;
    }
}

/**
 * @note Address: 0x800566CC
 * @note Size: 0x8F8
 *
 * Draws a shape primitive that has no vertex colors (kind 6 of the node-item
 * draw table), its triangles and then its quads, with a shimmering alpha: each
 * corner is sent as its position and normal indices and the draw list's tint
 * colour with an alpha made from how squarely it faces the camera and a
 * jittered wave over time (SendShimmerCorner). The camera is found as the
 * channel 1 matrix's translation taken into the node's space.
 */
void DrawShimmerShapePrimitive(Actor *node, void *item) {
    ShapePrimitive *prim = item;
    AlignedMtx44 worldToLocal;
    AlignedMtx44 cameraMtx;
    Vec eye;
    PackedColor tint;
    s32 quadCount;
    u16 *stream;
    ShapeShimmerState *state;
    ShapeSkinVertex *vertices;
    s32 stride;
    s32 i;
    s32 triangleCount;

    SetGQR6(PSVEC_GQR6_FIXED14);
    state = node->extraData;
    GetChannelMtx(1, cameraMtx.m);
    InverseAffineMtx44(worldToLocal.m, cameraMtx.m);
    eye.x = worldToLocal.m[3][0];
    eye.y = worldToLocal.m[3][1];
    eye.z = worldToLocal.m[3][2];
    BuildNodeWorldToLocalMtx(worldToLocal.m, node);
    TransformPoint(&eye, &eye, worldToLocal.m);
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, FALSE);
    BindTexture(prim->textureId);
    tint = g_renderState.drawItemList->tevColor0;
    SetIndexedPosNrmVtxFormat();
    SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGB, GX_RGBA8, 0);
    vertices = (ShapeSkinVertex *) prim->vertices;
    stride = prim->uvSetCount * 4 + 0x14;
    GXSetArray(GX_VA_POS, vertices, stride);
    GXSetArray(GX_VA_NRM, &vertices->normal, stride);
    SetChannelParams(2, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_AMB_SRC | CHANNEL_FIELD_AMB_COLOR | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_REG, 0, GX_SRC_VTX);
    FlushChannelState();
    stream = (u16 *) ((u8 *) vertices + stride * prim->vertexCount);
    triangleCount = stream[0];
    quadCount = stream[1];
    stream += 2;
    if (triangleCount > 0) {
        GXBegin(GX_TRIANGLES, GX_VTXFMT0, (triangleCount * 3));
        for (i = 0; i < triangleCount; i++) {
            SendShimmerCorner(vertices, &stream[0], state, &eye, (u8 *) &tint.rgba);
            SendShimmerCorner(vertices, &stream[1], state, &eye, (u8 *) &tint.rgba);
            SendShimmerCorner(vertices, &stream[2], state, &eye, (u8 *) &tint.rgba);
            stream += 3;
        }
        GXEnd();
    }
    if (quadCount > 0) {
        GXBegin(GX_QUADS, GX_VTXFMT0, (quadCount * 4) & 0xFFFC);
        for (i = 0; i < quadCount; i++) {
            SendShimmerCorner(vertices, &stream[0], state, &eye, (u8 *) &tint.rgba);
            SendShimmerCorner(vertices, &stream[1], state, &eye, (u8 *) &tint.rgba);
            SendShimmerCornerPlusHeight(vertices, &stream[2], state, &eye, (u8 *) &tint.rgba);
            SendShimmerCorner(vertices, &stream[3], state, &eye, (u8 *) &tint.rgba);
            stream += 4;
        }
        GXEnd();
    }
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, TRUE);
}

/**
 * @note Address: 0x800561B0
 * @note Size: 0x51C
 *
 * Draws a shape primitive that has no vertex colors and one set of separate
 * texture coordinates (DrawShapePrimitive's SHAPE_PRIMITIVE_SEPARATE_UVS path),
 * with every texture coordinate wobbling: each corner's pair is moved by a
 * jittered square wave of its own value and the node's wave clock, so the
 * texture shimmers.
 */
void DrawJitteredShapePrimitive(Actor *node, void *item) {
    ShapePrimitive *prim = item;
    f32 time;
    s32 setCount;
    u8 *vertices;
    s32 triangleCount;
    s32 quadCount;
    u16 *stream;
    u8 *uvTable;
    s32 i;
    s16 pair[2];

    SetGQR6(PSVEC_GQR6_FIXED14);
    time = ((ShapeJitterState *) node->extraData)->time;
    BindTexture(prim->textureId);
    SetIndexedPosNrmVtxFormat();
    vertices = (u8 *) prim->vertices;
    setCount = prim->uvSetCount;
    uvTable = vertices + prim->vertexCount * 0x14;
    GXSetArray(GX_VA_POS, vertices, 0x14);
    GXSetArray(GX_VA_NRM, vertices + 0xC, 0x14);
    stream = (u16 *) (uvTable + prim->uvCount * setCount * 4);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 10);
    FlushChannelState();
    triangleCount = *stream++;
    quadCount = *stream++;
    if (triangleCount > 0) {
        GXBegin(GX_TRIANGLES, GX_VTXFMT0, (triangleCount * 3));
        for (i = 0; i < triangleCount; i++) {
            GXPosition1x16(stream[0]);
            GXNormal1x16(stream[0]);
            SendJitteredUv(uvTable, stream[1], time, pair);
            GXPosition1x16(stream[2]);
            GXNormal1x16(stream[2]);
            SendJitteredUv(uvTable, stream[3], time, pair);
            GXPosition1x16(stream[4]);
            GXNormal1x16(stream[4]);
            SendJitteredUv(uvTable, stream[5], time, pair);
            stream += 6;
        }
        GXEnd();
    }
    if (quadCount > 0) {
        GXBegin(GX_QUADS, GX_VTXFMT0, (quadCount * 4) & 0xFFFC);
        for (i = 0; i < quadCount; i++) {
            GXPosition1x16(stream[0]);
            GXNormal1x16(stream[0]);
            SendJitteredUv(uvTable, stream[1], time, pair);
            GXPosition1x16(stream[2]);
            GXNormal1x16(stream[2]);
            SendJitteredUv(uvTable, stream[3], time, pair);
            GXPosition1x16(stream[4]);
            GXNormal1x16(stream[4]);
            SendJitteredUv(uvTable, stream[5], time, pair);
            GXPosition1x16(stream[6]);
            GXNormal1x16(stream[6]);
            SendJitteredUv(uvTable, stream[7], time, pair);
            stream += 8;
        }
        GXEnd();
    }
}
