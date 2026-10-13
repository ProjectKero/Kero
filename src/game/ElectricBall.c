#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/Actor.h"
#include "game/RenderPipeline.h"
#include "game/ElectricBall.h"
#include "game/JitteredWaves.h"
#include "game/Message.h"
#include "game/PsVec.h"
#include "game/SharedConstants.h"
#include "game/BlizzardMonster.h"
#include "game/ShapeJitterState.h"
#include "game/ShapeRecord.h"
#include <dolphin/mtx.h>
#include "game/CameraMatrices.h"
#include "game/Vec3Math.h"
#include "game/DrawItemList.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/InitDrawItemRecord.h"
#include "game/TexBindingCacheAlloc.h"
#include "game/RenderPipelineState.h"
#include "game/GameStates.h"
#include "game/ShapeShimmerState.h"
#include "game/TransformPoints.h"
#include "game/ModelNodeDraw.h"
#include "game/AlignedMtx44.h"
#include "game/ElectricBallExtraData.h"
#include "game/ActorTreeOps.h"
#include "game/TrigPoly.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/GameState.h"
#include "game/NowLoadingState.h"
#include "game/RenderSlot.h"
#include "game/ActorCode.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"

f32 g_uvJitterScratch[2];

/* Sends the texture coordinate pair at `uvTable + index * 4`, each half moved
 * by a square wave of its own value and `time`, quantized through `pair`. */
static inline void SendJitteredUv(u8 *uvTable, s32 index, f32 time, s16 *pair) {
    PsStorePair(g_uvJitterScratch, PsLoadS16PairIndexedGQR6(uvTable, index * 4, 14));
    g_uvJitterScratch[0] = g_uvJitterScratch[0]
        + SampleJitteredSquareWave(time + g_uvJitterScratch[0], 0.0f, 0.0f, 1.0f);
    g_uvJitterScratch[1] = g_uvJitterScratch[1]
        + SampleJitteredSquareWave(time + g_uvJitterScratch[1], 0.0f, 0.0f, 1.0f);
    PsStoreS16PairGQR6(pair, PsLoadPair(g_uvJitterScratch), 14);
    GXWGFifo.u16 = pair[0];
    GXWGFifo.u16 = pair[1];
}

/* Sends the corner whose vertex index is `*entry`: its position and normal indices, then
 * its color, the tint of the draw list with an alpha that shimmers. The alpha
 * is how squarely the corner faces `eye`, times a jittered wave of the corner's
 * x + y and the node's clock. */
static inline void SendShimmerCorner(ShapeSkinVertex *vertices, u16 *entry, ShapeShimmerState *state, Vec *eye,
                                     u8 *tint) {
    ShapeSkinVertex *vertex;
    f32 clock;
    f32 phase;
    Vec normal;
    Vec toward;
    f32 alpha;

    GXWGFifo.u16 = *entry;
    GXWGFifo.u16 = *entry;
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
    GXWGFifo.u8 = tint[0];
    GXWGFifo.u8 = tint[1];
    GXWGFifo.u8 = tint[2];
    GXWGFifo.u8 = (u8) (u32) (255.0f * alpha);
}

/* SendShimmerCorner as retail has it for the third corner of each quad: the
 * alpha byte there is the corner's height plus the shimmer alpha (a quirk of
 * the original; the other six corners send the alpha alone). */
static inline void SendShimmerCornerPlusHeight(ShapeSkinVertex *vertices, u16 *entry, ShapeShimmerState *state, Vec *eye,
                                     u8 *tint) {
    ShapeSkinVertex *vertex;
    f32 clock;
    f32 phase;
    Vec normal;
    Vec toward;
    f32 alpha;

    GXWGFifo.u16 = *entry;
    GXWGFifo.u16 = *entry;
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
    GXWGFifo.u8 = tint[0];
    GXWGFifo.u8 = tint[1];
    GXWGFifo.u8 = tint[2];
    GXWGFifo.u8 = (u8) (vertex->pos.y + (f32) (u32) (255.0f * alpha));
}

/**
 * @note Address: 0x80057210
 * @note Size: 0x110
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 1 (rawdiff)
 *
 * Makes an electric ball of `owner` (code 0x18, draw kind 5) and its shell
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
    owner->drawKind = 5;
    owner->flags |= (ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    other->flags |= (ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    extra->first = owner;
    extra->second = other;
    extra->timer = 0.0f;
    extra->state = 0;
    extra->unk2C = 0;
    (extra->second)->flags |= 0x10000000;
    extra->direction = (extra->second)->scale;
    (extra->second)->flags |= 0x80000000;
    (extra->second)->extraData = extra;
    (extra->first)->flags |= 0x20000040;
    (extra->second)->flags |= 0x20000040;
    extra->pulse = 0.0f;
    extra->unk40 = 0.0f;
    extra->unk3C = 0.0f;
    extra->timer = 0.0f;
    extra->state = 0;
}

/**
 * @note Address: 0x80057150
 * @note Size: 0xC0
 * @note Match: 100%
 *
 * Same ctx+0x74 render-slot pattern as InitFrogTeleporter (see
 * include/game/RenderSlot.h). Links the slot to `link` (arg1, may be NULL):
 * stores it at +0x1C, clears 2 flag bits (0x20000040) on a sub-object at
 * +0x20, sets the slot's own scale (motionSync[0], +0x48) and a "linked" byte
 * (+0x2E). If `link` is non-NULL, copies 3 floats (its own +0x38/+0x3C/+0x40)
 * into BOTH of 2 sibling sub-objects (+0x20 and +0x24). Separately, if the
 * current level has a target object (g_levelData+0x294), copies that object's
 * own +0x38/+0x3C/+0x40 into the slot's motionSync[1..3] (+0x4C/+0x50/+0x54).
 * Every pointer field here is re-read fresh before each individual use rather
 * than cached in a local - retail really does reload
 * +0x20/+0x24/g_levelData/+0x294 before every single store.
 */
void LinkRenderSlot(void *ctx, void *link, f32 scale) {
    RenderSlot *slot = ((Actor *) ctx)->extraData;
    Actor *sub;

    slot->link = link;
    sub = slot->sub1;
    sub->flags &= 0xDFFFFFBF;
    slot->motionSync[0] = scale;
    slot->linked = 1;

    if (link != NULL) {
        slot->sub1->pos.x = ((Actor *) link)->pos.x;
        slot->sub1->pos.y = ((Actor *) link)->pos.y;
        slot->sub1->pos.z = ((Actor *) link)->pos.z;
        slot->sub2->pos.x = ((Actor *) link)->pos.x;
        slot->sub2->pos.y = ((Actor *) link)->pos.y;
        slot->sub2->pos.z = ((Actor *) link)->pos.z;
    }

    if (g_levelData != NULL) {
        if (g_levelData->player != NULL) {
            slot->motionSync[1] = g_levelData->player->pos.x;
            slot->motionSync[2] = g_levelData->player->pos.y;
            slot->motionSync[3] = g_levelData->player->pos.z;
        }
    }
}

/**
 * @note Address: 0x80056FC4
 * @note Size: 0x18C
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 7 (rawdiff)
 *
 * Per-frame update of an electric ball (code 0x18), the crackling ball
 * around the frog; it runs in state 1. Counts its timer up by the frame time;
 * once it reaches the duration it ends: state 0, the two actors flagged 0x20000040
 * and its values cleared. Otherwise it derives a wobble from the running
 * time, a pulse from the timer (a cosine, scaled and offset) and stretches
 * the shell's scale along `direction` by the pulse, then puts both actors
 * on the frog if there is one. Retail
 * loads the shared constant afresh at each use, hence no common
 * subexpression elimination.
 */
#pragma opt_common_subs off
/**
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 7 (rawdiff)
 */
void TickElectricBall(Scene *scene, Actor *actor) {
    ElectricBallExtraData *extra = (ElectricBallExtraData *) actor->extraData;
    Actor *player;
    Actor *second;

    switch (extra->state) {
    case 0:
        break;
    case 1:
        extra->timer += scene->frameDt;
        if (extra->timer >= extra->duration) {
            extra->unk1C = 0;
            extra->first->flags |= 0x20000000 | 0x40;
            extra->second->flags |= 0x20000000 | 0x40;
            extra->pulse = 0.0f;
            extra->unk40 = 0.0f;
            extra->unk3C = 0.0f;
            extra->timer = 0.0f;
            extra->state = 0;
            break;
        }
        extra->unk3C = Fmodf(scene->elapsedTime, 4.0f);
        extra->unk3C *= 32.0f;
        extra->pulse = 0.1f * (0.5f * (1.0f + CosPoly(15.0f * extra->timer))) + 1.0f;
        ScaleVec(&extra->second->scale, &extra->direction, extra->pulse);
        extra->unk40 = extra->timer;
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
#pragma opt_common_subs reset

/**
 * @note Address: 0x800566CC
 * @note Size: 0x8F8
 * @note Match: 96.50% (fuzzy) 177 (objcmp) 177 (rawdiff)
 *
 * Draws a shape primitive that has no vertex colors (kind 6 of the node-item
 * draw table), its triangles and then its quads, with a shimmering alpha: each
 * corner is sent as its position and normal indices and the draw list's tint
 * colour with an alpha made from how squarely it faces the camera and a
 * jittered wave over time (SendShimmerCorner). The camera is found as the
 * channel 1 matrix's translation taken into the node's space.
 *
 * NonMatching: retail shares one callee-saved register between `prim` and
 * a tint byte and another between the node, the stride and the loop
 * counter, so it saves one GPR fewer; the float constants and tint bytes
 * take different register numbers as a result.
 */
void DrawShimmerShapePrimitive(Actor *node, void *item) {
    ShapePrimitive *prim = item;
    ShapeShimmerState *state;
    AlignedMtx44 worldToLocal;
    AlignedMtx44 cameraMtx;
    Vec eye;
    u32 tint;
    u16 *stream;
    s32 quadCount;
    u8 *vertices;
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
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
    BindTextTexture(prim->textureId);
    tint = g_renderState.drawItemList->unk18;
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_INDEX16, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_NRM, GX_INDEX16, GX_NRM_XYZ, GX_S16, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGB, GX_RGBA8, 0);
    vertices = (u8 *) prim->vertices;
    stride = prim->uvSetCount * 4 + 0x14;
    GXSetArray(GX_VA_POS, vertices, (u8) stride);
    GXSetArray(GX_VA_NRM, vertices + 0xC, (u8) stride);
    SetChannelParams(2, 0xF, 0, 0, 0, 1);
    FlushChannelState();
    stream = (u16 *) (vertices + stride * prim->vertexCount);
    triangleCount = stream[0];
    quadCount = stream[1];
    stream += 2;
    if (triangleCount > 0) {
        GXBegin(GX_TRIANGLES, GX_VTXFMT0, (u16) (triangleCount * 3));
        for (i = 0; i < triangleCount; i++) {
            SendShimmerCorner((ShapeSkinVertex *) vertices, &stream[0], state, &eye, (u8 *) &tint);
            SendShimmerCorner((ShapeSkinVertex *) vertices, &stream[1], state, &eye, (u8 *) &tint);
            SendShimmerCorner((ShapeSkinVertex *) vertices, &stream[2], state, &eye, (u8 *) &tint);
            stream += 3;
        }
    }
    if (quadCount > 0) {
        GXBegin(GX_QUADS, GX_VTXFMT0, (quadCount * 4) & 0xFFFC);
        for (i = 0; i < quadCount; i++) {
            SendShimmerCorner((ShapeSkinVertex *) vertices, &stream[0], state, &eye, (u8 *) &tint);
            SendShimmerCorner((ShapeSkinVertex *) vertices, &stream[1], state, &eye, (u8 *) &tint);
            SendShimmerCornerPlusHeight((ShapeSkinVertex *) vertices, &stream[2], state, &eye, (u8 *) &tint);
            SendShimmerCorner((ShapeSkinVertex *) vertices, &stream[3], state, &eye, (u8 *) &tint);
            stream += 4;
        }
    }
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 1);
}

/**
 * @note Address: 0x800561B0
 * @note Size: 0x51C
 * @note Match: 98.36% (fuzzy) 69 (objcmp) 69 (rawdiff)
 *
 * Draws a shape primitive that has no vertex colors and one set of separate
 * texture coordinates (DrawShapePrimitive's SHAPE_PRIMITIVE_SEPARATE_UVS path),
 * with every texture coordinate wobbling: each corner's pair is moved by a
 * jittered square wave of its own value and the node's wave clock, so the
 * texture shimmers.
 *
 * NonMatching: the vertex base and the coordinate set count trade r25/r27,
 * the wave scratch pointer is r30 where retail has r28, and its address is
 * loaded one instruction later in each corner.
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
    BindTextTexture(prim->textureId);
    ClearVtxDesc(GX_VTXFMT0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_INDEX16, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_NRM, GX_INDEX16, GX_NRM_XYZ, GX_S16, 0);
    vertices = (u8 *) prim->vertices;
    setCount = prim->uvSetCount;
    uvTable = vertices + prim->vertexCount * 0x14;
    GXSetArray(GX_VA_POS, vertices, 0x14);
    GXSetArray(GX_VA_NRM, vertices + 0xC, 0x14);
    stream = (u16 *) (uvTable + prim->uvCount * setCount * 4);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 10);
    FlushChannelState();
    triangleCount = stream[0];
    quadCount = stream[1];
    stream += 2;
    if (triangleCount > 0) {
        GXBegin(GX_TRIANGLES, GX_VTXFMT0, (u16) (triangleCount * 3));
        for (i = 0; i < triangleCount; i++) {
            GXWGFifo.u16 = stream[0];
            GXWGFifo.u16 = stream[0];
            SendJitteredUv(uvTable, stream[1], time, pair);
            GXWGFifo.u16 = stream[2];
            GXWGFifo.u16 = stream[2];
            SendJitteredUv(uvTable, stream[3], time, pair);
            GXWGFifo.u16 = stream[4];
            GXWGFifo.u16 = stream[4];
            SendJitteredUv(uvTable, stream[5], time, pair);
            stream += 6;
        }
    }
    if (quadCount > 0) {
        GXBegin(GX_QUADS, GX_VTXFMT0, (quadCount * 4) & 0xFFFC);
        for (i = 0; i < quadCount; i++) {
            GXWGFifo.u16 = stream[0];
            GXWGFifo.u16 = stream[0];
            SendJitteredUv(uvTable, stream[1], time, pair);
            GXWGFifo.u16 = stream[2];
            GXWGFifo.u16 = stream[2];
            SendJitteredUv(uvTable, stream[3], time, pair);
            GXWGFifo.u16 = stream[4];
            GXWGFifo.u16 = stream[4];
            SendJitteredUv(uvTable, stream[5], time, pair);
            GXWGFifo.u16 = stream[6];
            GXWGFifo.u16 = stream[6];
            SendJitteredUv(uvTable, stream[7], time, pair);
            stream += 8;
        }
    }
}
