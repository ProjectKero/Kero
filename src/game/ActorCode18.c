#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/Actor.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawJitteredShapePrimitive.h"
#include "game/JitteredWaves.h"
#include "game/Message.h"
#include "game/PsVec.h"
#include "game/SharedConstants.h"
#include "game/ShapeJitterState.h"
#include "game/ShapeRecord.h"
#include "game/UvJitterScratch.h"
#include <dolphin/mtx.h>
#include "game/BuildRotationMatrices.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/DrawItemListSetup.h"
#include "game/DrawShimmerShapePrimitive.h"
#include "game/MessageChannelParams.h"
#include "game/RenderPipelineState.h"
#include "game/SetChannelMtx.h"
#include "game/ShapeShimmerState.h"
#include "game/TransformPoint.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/AlignedMtx44.h"
#include "game/ActorPairEffectExtraData.h"
#include "game/FlagParentGroup.h"
#include "game/CosPoly.h"
#include "game/Fmodf.h"
#include "game/GameState.h"
#include "game/TickActorCode18.h"
#include <game/GameState.h>
#include "game/RenderSlot.h"
#include "game/ActorCode.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/InitActorLink.h"
#include "game/RenderSlotLink.h"

f32 g_uvJitterScratch[2];




















/* Sends the texture coordinate pair at `uvTable + index * 4`, each half moved
 * by a square wave of its own value and `time`. */
static inline void SendJitteredUv(u8 *uvTable, s32 index, f32 time) {
    s16 pair[2];

    PsStorePair(g_uvJitterScratch, PsLoadS16PairIndexedGQR6(uvTable, index * 4, 14));
    g_uvJitterScratch[0] = g_uvJitterScratch[0]
        + SampleJitteredSquareWave(time + g_uvJitterScratch[0], 0.0f, 0.0f, 1.0f);
    g_uvJitterScratch[1] = g_uvJitterScratch[1]
        + SampleJitteredSquareWave(time + g_uvJitterScratch[1], 0.0f, 0.0f, 1.0f);
    PsStoreS16PairGQR6(pair, PsLoadPair(g_uvJitterScratch), 14);
    GXWGFifo.u16 = pair[0];
    GXWGFifo.u16 = pair[1];
}

/**
 * @note Address: 0x800561B0
 * @note Size: 0x51C
 * @note Match: 90.59% (fuzzy)
 *
 * Draws a shape primitive that has no vertex colors and one set of separate
 * texture coordinates (DrawShapePrimitive's SHAPE_PRIMITIVE_SEPARATE_UVS path),
 * with every texture coordinate wobbling: each corner's pair is moved by a
 * jittered square wave of its own value and the node's wave clock, so the
 * texture shimmers.
 *
 * NonMatching: retail loads the two wave constants again at every use; as
 * `const` externs (the declaration InitActorLink needs to match) they are held
 * in float registers across the loops here, which makes this far larger.
 */
void DrawJitteredShapePrimitive(Actor *node, void *item) {
    ShapePrimitive *prim = item;
    f32 time;
    u8 *vertices;
    u8 *uvTable;
    u16 *stream;
    s32 triangleCount;
    s32 quadCount;
    s32 i;

    SetGQR6(PSVEC_GQR6_FIXED14);
    time = ((ShapeJitterState *) node->extraData)->time;
    BindTextTexture(prim->textureId);
    ClearVtxDesc(GX_VTXFMT0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_INDEX16, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_NRM, GX_INDEX16, GX_NRM_XYZ, GX_S16, 0);
    vertices = (u8 *) prim->vertices;
    uvTable = vertices + prim->vertexCount * 0x14;
    GXSetArray(GX_VA_POS, vertices, 0x14);
    GXSetArray(GX_VA_NRM, vertices + 0xC, 0x14);
    stream = (u16 *) (uvTable + prim->uvCount * prim->uvSetCount * 4);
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
            SendJitteredUv(uvTable, stream[1], time);
            GXWGFifo.u16 = stream[2];
            GXWGFifo.u16 = stream[2];
            SendJitteredUv(uvTable, stream[3], time);
            GXWGFifo.u16 = stream[4];
            GXWGFifo.u16 = stream[4];
            SendJitteredUv(uvTable, stream[5], time);
            stream += 6;
        }
    }
    if (quadCount > 0) {
        GXBegin(GX_QUADS, GX_VTXFMT0, (quadCount * 4) & 0xFFFC);
        for (i = 0; i < quadCount; i++) {
            GXWGFifo.u16 = stream[0];
            GXWGFifo.u16 = stream[0];
            SendJitteredUv(uvTable, stream[1], time);
            GXWGFifo.u16 = stream[2];
            GXWGFifo.u16 = stream[2];
            SendJitteredUv(uvTable, stream[3], time);
            GXWGFifo.u16 = stream[4];
            GXWGFifo.u16 = stream[4];
            SendJitteredUv(uvTable, stream[5], time);
            GXWGFifo.u16 = stream[6];
            GXWGFifo.u16 = stream[6];
            SendJitteredUv(uvTable, stream[7], time);
            stream += 8;
        }
    }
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
    Vec toward;
    Vec normal;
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
    Vec toward;
    Vec normal;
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
 * @note Address: 0x800566CC
 * @note Size: 0x8F8
 * @note Match: 95.36% (fuzzy)
 *
 * Draws a shape primitive that has no vertex colors (kind 6 of the node-item
 * draw table), its triangles and then its quads, with a shimmering alpha: each
 * corner is sent as its position and normal indices and the draw list's tint
 * colour with an alpha made from how squarely it faces the camera and a
 * jittered wave over time (SendShimmerCorner). The camera is found as the
 * channel 1 matrix's translation taken into the node's space.
 *
 * NonMatching: retail keeps three copies of the 0 and 1 constants in float
 * registers for the clamps and reloads them for the wave's arguments.
 */
void DrawShimmerShapePrimitive(Actor *node, void *item) {
    ShapePrimitive *prim = item;
    ShapeShimmerState *state = node->extraData;
    AlignedMtx44 cameraMtx;
    AlignedMtx44 worldToLocal;
    Vec eye;
    u32 tint;
    u16 *stream;
    u8 *vertices;
    s32 quadCount;
    s32 stride;
    s32 i;
    s32 triangleCount;

    SetGQR6(PSVEC_GQR6_FIXED14);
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
    SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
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
 * @note Address: 0x80056FC4
 * @note Size: 0x18C
 * @note Match: 100% (fuzzy)
 *
 * Tick callback of a timed effect (state 1 of its extraData; other states do
 * nothing). Counts its timer up by the frame time; once it reaches the
 * duration it ends the effect: state 0, the two actors flagged 0x20000040
 * and its values cleared. Otherwise it derives a wobble from the running
 * time, a pulse from the timer (a cosine, scaled and offset) and stretches
 * the second actor's scale along the effect's direction by the pulse, then
 * puts both actors at the level's actor position if there is one. Retail
 * loads the shared constant afresh at each use, hence no common
 * subexpression elimination.
 */
#pragma opt_common_subs off

void TickActorCode18(Scene *scene, Actor *actor) {
    ActorPairEffectExtraData *extra = (ActorPairEffectExtraData *) actor->extraData;
    Actor *player;
    Actor *second;

    switch (extra->state) {
    case 0:
        break;
    case 1:
        extra->timer = extra->timer + scene->frameDt;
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
        extra->unk3C = extra->unk3C * 32.0f;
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
 * @note Address: 0x80057150
 * @note Size: 0xC0
 * @note Match: 100% (fuzzy)
 *
 * Same ctx+0x74 render-slot pattern as InitActorMotion (see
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
    RenderSlot *slot = *(RenderSlot **) ((u8 *) ctx + 0x74);
    u8 *sub;

    slot->link = link;
    sub = (u8 *) slot->sub1;
    *(s32 *) (sub + 0x10) &= 0xDFFFFFBF;
    slot->motionSync[0] = scale;
    slot->linked = 1;

    if (link != NULL) {
        *(f32 *) ((u8 *) slot->sub1 + 0x38) = *(f32 *) ((u8 *) link + 0x38);
        *(f32 *) ((u8 *) slot->sub1 + 0x3C) = *(f32 *) ((u8 *) link + 0x3C);
        *(f32 *) ((u8 *) slot->sub1 + 0x40) = *(f32 *) ((u8 *) link + 0x40);
        *(f32 *) ((u8 *) slot->sub2 + 0x38) = *(f32 *) ((u8 *) link + 0x38);
        *(f32 *) ((u8 *) slot->sub2 + 0x3C) = *(f32 *) ((u8 *) link + 0x3C);
        *(f32 *) ((u8 *) slot->sub2 + 0x40) = *(f32 *) ((u8 *) link + 0x40);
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
 * @note Address: 0x80057210
 * @note Size: 0x110
 * @note Match: 100% (fuzzy)
 *
 * Makes `owner` a link between itself and `other`: gives `owner` extraData
 * subtype 0x18 and draw kind 5 and marks both nodes with 0x20000040. Its
 * extra data keeps both nodes (+0x20 owner, +0x24 other), `other`'s scale
 * (+0x30) and zeroes for its counters and float fields (+0x28, +0x2C,
 * +0x2E, +0x3C..+0x44); `other` gets 0x10000000 and 0x80000000 and points
 * its extraData back at `owner`'s. Real struct names past the offsets used
 * here are unconfirmed - kept as raw offset casts.
 */
void InitActorLink(Actor *owner, Actor *other) {
    u8 *extra;

    InitCtxSubtypeAndAllocExtraData(owner, ACTOR_CODE_18);
    extra = (u8 *) owner->extraData;
    owner->drawKind = 5;
    owner->flags |= (ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    other->flags |= (ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    *(Actor **) (extra + 0x20) = owner;
    *(Actor **) (extra + 0x24) = other;
    *(f32 *) (extra + 0x28) = 0.0f;
    extra[0x2E] = 0;
    *(u16 *) (extra + 0x2C) = 0;
    (*(Actor **) (extra + 0x24))->flags |= 0x10000000;
    *(Vec *) (extra + 0x30) = (*(Actor **) (extra + 0x24))->scale;
    (*(Actor **) (extra + 0x24))->flags |= 0x80000000;
    (*(Actor **) (extra + 0x24))->extraData = extra;
    (*(Actor **) (extra + 0x20))->flags |= 0x20000040;
    (*(Actor **) (extra + 0x24))->flags |= 0x20000040;
    *(f32 *) (extra + 0x44) = 0.0f;
    *(f32 *) (extra + 0x40) = 0.0f;
    *(f32 *) (extra + 0x3C) = 0.0f;
    *(f32 *) (extra + 0x28) = 0.0f;
    extra[0x2E] = 0;
}
