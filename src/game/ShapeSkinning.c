#include "game/ActorPool.h"
#include <dolphin/types.h>
#include "game/ShapeRecord.h"
#include <string.h>
#include "doom/z_zone.h"
#include "game/GameHeap.h"
#include "game/ParseResourceBlobAndComputeBounds.h"
#include <stddef.h>
#include "game/ModelExtraData.h"
#include "game/Actor.h"
#include "game/PoolNodeList.h"
#include "game/ShapeSkinning.h" // IWYU pragma: keep
#include "game/SkinnedMeshEntry.h" // IWYU pragma: keep
#include "game/PsVec.h"
#include <dolphin/mtx.h>
#include "game/AlignedMtx44.h"
#include "game/AnimSkeleton.h"
#include "game/AttachPoint.h"
#include "game/ModelNodeDraw.h"
#include "game/Mtx44.h"
#include "game/MathConstants.h"
#include "game/CameraMatrices.h"
#include "game/SplatVec.h"

/**
 * @note Address: 0x8012C524
 * @note Size: 0x8
 * @note Match: 100%
 *
 * Records the scene's shape table in the actor pool's header (InitScene).
 */
void SetActorPoolShapeTable(ActorPool *pool, struct ShapeTable *shapeTable) {
    pool->shapeTable = shapeTable;
}

/**
 * @note Address: 0x8012C4F0
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Adds `firstTexBindingIndex` to the texture id of each of `shape`'s
 * primitives, rebasing a loaded model's ids onto the texBindingCache
 * entries it registered.
 */
void RebaseShapeTextureIds(ShapeRecord *shape, u16 firstTexBindingIndex) {
    s32 i = 0;
    ShapePrimitive *prim = &shape->firstPrimitive;

    while (i < shape->primitiveCount) {
        prim->textureId += firstTexBindingIndex;
        i++;
        prim = NextShapePrimitive(prim);
    }
}

/**
 * @note Address: 0x8012C428
 * @note Size: 0xC8
 * @note Match: 100%
 *
 * Allocates a zeroed buffer of 0x14 bytes per vertex of every
 * SHAPE_PRIMITIVE_NEEDS_VERTEX_BUFFER primitive in `model`'s enabled
 * shapes, for a render slot's ModelExtraData.vertexBuffer (freed by
 * FreeActorVertexBuffer). Returns NULL when there are no such vertices or the
 * allocation fails.
 */
void *AllocShapeVertexBuffer(ParsedBlobHeader *model) {
    s32 i;
    s32 vertexCount = 0;
    void *buffer = NULL;

    for (i = 0; i < model->recordCount; i++) {
        ShapeRecord *shape = model->recordTable[i];

        if (!(shape->flags & SHAPE_RECORD_COLLISION_MESH)) {
            ShapePrimitive *prim = &shape->firstPrimitive;
            s32 j;

            for (j = 0; j < shape->primitiveCount; j++) {
                if (prim->flags & SHAPE_PRIMITIVE_NEEDS_VERTEX_BUFFER) {
                    vertexCount += prim->vertexCount;
                }
                prim = NextShapePrimitive(prim);
            }
        }
    }

    if (vertexCount > 0) {
        s32 size = vertexCount * 0x14;

        buffer = Z_Malloc(size);
        if (buffer != NULL) {
            memset(buffer, 0, size);
        }
    }
    return buffer;
}

/**
 * @note Address: 0x8012C3E0
 * @note Size: 0x48
 * @note Match: 100%
 *
 * Drops a render slot's model and frees its vertex buffer, if it has one.
 */
void FreeActorVertexBuffer(Actor *actor) {
    ModelExtraData *obj = actor->extraData;

    obj->link = NULL;
    FREE_IF_USED(obj->vertexBuffer);
}

/**
 * @note Address: 0x8012C390
 * @note Size: 0x50
 * @note Match: 100%
 *
 * Shows or hides shape `index` of render slot `actor`'s model by clearing
 * or setting its SHAPE_RECORD_HIDDEN flag. Returns the shape, or NULL if
 * `index` is out of range. Callers pair it on two models to move a part
 * (shape 5) from one to the other, which is what `visible` is read as;
 * the flag's effect on drawing is not yet traced.
 */
ShapeRecord *SetModelShapeHidden(Actor *actor, s32 index, BOOL visible) {
    ModelExtraData *extraData = actor->extraData;
    ParsedBlobHeader *model = extraData->link;
    ShapeRecord *shape;

    if (index < model->recordCount) {
        shape = model->recordTable[index];
        if (visible) {
            shape->flags &= ~SHAPE_RECORD_HIDDEN;
        } else {
            shape->flags |= SHAPE_RECORD_HIDDEN;
        }
    } else {
        shape = NULL;
    }
    return shape;
}

Mtx44 g_boneMatrices[64]; /* indexed by bone */

/**
 * @note Address: 0x8012B604
 * @note Size: 0x1E0
 * @note Match: 100%
 *
 * Skins `entry`'s points into `positions` and writes their bounding box to
 * `outBounds` (min xyz, then max xyz). Past `entry`'s `vertexCount` local
 * positions is a blend stream: per point a u16 influence count, then that
 * many {u16 boneIndex; s16 weight} pairs, the weight fixed point with 14
 * fraction bits (read through GQR6). Each point is the weighted sum of
 * `g_boneMatrices[boneIndex]` applied to its local position. Hand-written
 * paired-single code (the influence loop unrolled by two).
 */
#ifdef __MWERKS__ // clang-format off
asm void BlendVertexSkinningWeights(SkinnedMeshEntry *entry, f32 *outBounds, Vec *positions) {
    // clang-format off
    nofralloc
    lhz        r0, 0x0(r3)
    lis        r6, 0xe07
    addi       r9, r3, 0x10
    mulli      r0, r0, 0xc
    addi       r6, r6, 0xe07
    add        r8, r3, r0
    mtspr      GQR6, r6
    la         r6, g_emptyBoundsSeed(r0)
    psq_l      f2, 0x0(r6), 0, 0
    li         r10, 0x0
    psq_l      f0, 0x8(r6), 0, 0
    addi       r8, r8, 0x10
    ps_mr      f3, f2
    ps_mr      f1, f0
    lis        r6, g_boneMatrices@ha
    addi       r6, r6, g_boneMatrices@l
    b          L_8012B7C4
L_8012B648:
    lhz        r7, 0x0(r8)
    ps_sub     f4, f4, f4
    ps_sub     f5, f5, f5
    addi       r8, r8, 0x2
    cmpwi      r7, 0x0
    ble        L_8012B790
    srwi.      r0, r7, 1
    mtctr      r0
    beq        L_8012B72C
L_8012B66C:
    lhz        r0, 0x0(r8)
    psq_l      f6, 0x0(r9), 0, 0
    slwi       r0, r0, 6
    add        r11, r6, r0
    psq_l      f7, 0x0(r11), 0, 0
    psq_l      f9, 0x30(r11), 0, 0
    psq_l      f8, 0x8(r11), 0, 0
    psq_l      f11, 0x38(r11), 0, 0
    ps_madds0  f7, f7, f6, f9
    psq_l      f9, 0x10(r11), 0, 0
    ps_madds0  f8, f8, f6, f11
    psq_l      f10, 0x18(r11), 0, 0
    ps_madds1  f7, f9, f6, f7
    psq_l      f9, 0x20(r11), 0, 0
    psq_l      f11, 0x28(r11), 0, 0
    ps_madds1  f8, f10, f6, f8
    psq_l      f6, 0x8(r9), 1, 0
    ps_madds0  f7, f9, f6, f7
    ps_madds0  f8, f11, f6, f8
    psq_l      f6, 0x2(r8), 1, 6
    lhz        r0, 0x4(r8)
    ps_madds0  f4, f7, f6, f4
    slwi       r0, r0, 6
    ps_madds0  f5, f8, f6, f5
    add        r11, r6, r0
    psq_l      f6, 0x0(r9), 0, 0
    psq_l      f7, 0x0(r11), 0, 0
    psq_l      f9, 0x30(r11), 0, 0
    psq_l      f8, 0x8(r11), 0, 0
    psq_l      f11, 0x38(r11), 0, 0
    ps_madds0  f7, f7, f6, f9
    psq_l      f9, 0x10(r11), 0, 0
    ps_madds0  f8, f8, f6, f11
    psq_l      f10, 0x18(r11), 0, 0
    ps_madds1  f7, f9, f6, f7
    psq_l      f9, 0x20(r11), 0, 0
    psq_l      f11, 0x28(r11), 0, 0
    ps_madds1  f8, f10, f6, f8
    psq_l      f6, 0x8(r9), 1, 0
    ps_madds0  f7, f9, f6, f7
    ps_madds0  f8, f11, f6, f8
    psq_l      f6, 0x6(r8), 1, 6
    addi       r8, r8, 0x8
    ps_madds0  f4, f7, f6, f4
    ps_madds0  f5, f8, f6, f5
    bdnz       L_8012B66C
    andi.      r7, r7, 0x1
    beq        L_8012B790
L_8012B72C:
    mtctr      r7
L_8012B730:
    lhz        r0, 0x0(r8)
    psq_l      f6, 0x0(r9), 0, 0
    slwi       r0, r0, 6
    add        r11, r6, r0
    psq_l      f7, 0x0(r11), 0, 0
    psq_l      f9, 0x30(r11), 0, 0
    psq_l      f8, 0x8(r11), 0, 0
    psq_l      f11, 0x38(r11), 0, 0
    ps_madds0  f7, f7, f6, f9
    psq_l      f9, 0x10(r11), 0, 0
    ps_madds0  f8, f8, f6, f11
    psq_l      f10, 0x18(r11), 0, 0
    ps_madds1  f7, f9, f6, f7
    psq_l      f9, 0x20(r11), 0, 0
    psq_l      f11, 0x28(r11), 0, 0
    ps_madds1  f8, f10, f6, f8
    psq_l      f6, 0x8(r9), 1, 0
    ps_madds0  f7, f9, f6, f7
    ps_madds0  f8, f11, f6, f8
    psq_l      f6, 0x2(r8), 1, 6
    addi       r8, r8, 0x4
    ps_madds0  f4, f7, f6, f4
    ps_madds0  f5, f8, f6, f5
    bdnz       L_8012B730
L_8012B790:
    ps_sub     f6, f0, f4
    psq_st     f4, 0x0(r5), 0, 0
    ps_sub     f7, f1, f5
    addi       r9, r9, 0xc
    psq_st     f5, 0x8(r5), 1, 0
    addi       r5, r5, 0xc
    ps_sel     f0, f6, f4, f0
    addi       r10, r10, 0x1
    ps_sel     f1, f7, f5, f1
    ps_sub     f6, f2, f4
    ps_sub     f7, f3, f5
    ps_sel     f2, f6, f2, f4
    ps_sel     f3, f7, f3, f5
L_8012B7C4:
    lhz        r0, 0x0(r3)
    cmpw       r10, r0
    blt        L_8012B648
    psq_st     f0, 0x0(r4), 0, 0
    psq_st     f1, 0x8(r4), 1, 0
    psq_st     f2, 0xc(r4), 0, 0
    psq_st     f3, 0x14(r4), 1, 0
    blr
    // clang-format on
}
#else // clang-format on
void BlendVertexSkinningWeights(SkinnedMeshEntry *entry, f32 *outBounds, Vec *positions) {
    u16 *stream = (u16 *) &entry->positions[entry->vertexCount];
    Vec boundsMin;
    Vec boundsMax;
    s32 i;

    boundsMax.x = boundsMax.z = g_emptyBoundsSeed[0];
    boundsMax.y = g_emptyBoundsSeed[1];
    boundsMin.x = boundsMin.z = g_emptyBoundsSeed[2];
    boundsMin.y = g_emptyBoundsSeed[3];
    for (i = 0; i < entry->vertexCount; i++) {
        Vec *local = &entry->positions[i];
        s32 count = *stream++;
        Vec pos;
        s32 j;

        pos.x = pos.y = pos.z = 0.0f;
        for (j = 0; j < count; j++) {
            f32 (*m)[4] = g_boneMatrices[stream[0]];
            f32 w = (s16) stream[1] / 16384.0f;

            pos.x += (m[3][0] + m[0][0] * local->x + m[1][0] * local->y + m[2][0] * local->z) * w;
            pos.y += (m[3][1] + m[0][1] * local->x + m[1][1] * local->y + m[2][1] * local->z) * w;
            pos.z += (m[3][2] + m[0][2] * local->x + m[1][2] * local->y + m[2][2] * local->z) * w;
            stream += 2;
        }
        positions[i] = pos;
        if (boundsMin.x - pos.x >= 0.0f) boundsMin.x = pos.x;
        if (boundsMin.y - pos.y >= 0.0f) boundsMin.y = pos.y;
        if (boundsMin.z - pos.z >= 0.0f) boundsMin.z = pos.z;
        if (!(boundsMax.x - pos.x >= 0.0f)) boundsMax.x = pos.x;
        if (!(boundsMax.y - pos.y >= 0.0f)) boundsMax.y = pos.y;
        if (!(boundsMax.z - pos.z >= 0.0f)) boundsMax.z = pos.z;
    }
    outBounds[0] = boundsMin.x;
    outBounds[1] = boundsMin.y;
    outBounds[2] = boundsMin.z;
    outBounds[3] = boundsMax.x;
    outBounds[4] = boundsMax.y;
    outBounds[5] = boundsMax.z;
}
#endif

/* dst += (m * src) * w's quantized weight, the bone's share of an attach
 * point. */
static inline void AddWeightedBonePoint(register Vec *dst, register Mtx44 m, Vec *pos, register AttachInfluence *w) {
    register f32 *src = &pos->x;
    register f32 v;
    register f32 rowA;
    register f32 rowB;
    register f32 oXY;
    register f32 oZ;
    register f32 pXY;
    register f32 pZ;

#ifdef __MWERKS__ // clang-format off
    asm {
        psq_l     v, 0(src), 0, 0
        psq_l     rowA, 0(m), 0, 0
        psq_l     pXY, 0x30(m), 0, 0
        psq_l     rowB, 8(m), 0, 0
        psq_l     pZ, 0x38(m), 0, 0
        ps_madds0 pXY, rowA, v, pXY
        psq_l     rowA, 0x10(m), 0, 0
        ps_madds0 pZ, rowB, v, pZ
        psq_l     rowB, 0x18(m), 0, 0
        ps_madds1 pXY, rowA, v, pXY
        psq_l     rowA, 0x20(m), 0, 0
        ps_madds1 pZ, rowB, v, pZ
        psq_l     v, 8(src), 1, 0
        psq_l     rowB, 0x28(m), 0, 0
        ps_madds0 pXY, rowA, v, pXY
        ps_madds0 pZ, rowB, v, pZ
        psq_l     v, 2(w), 1, 6
        psq_l     oXY, 0(dst), 0, 0
        psq_l     oZ, 8(dst), 1, 0
        ps_madds0 oXY, pXY, v, oXY
        ps_madds0 oZ, pZ, v, oZ
        psq_st    oXY, 0(dst), 0, 0
        psq_st    oZ, 8(dst), 1, 0
    }
#else // clang-format on
    f32 x = src[0], y = src[1], z = src[2];
    f32 weight = w->weight / 16384.0f;

    dst->x += (m[3][0] + m[0][0] * x + m[1][0] * y + m[2][0] * z) * weight;
    dst->y += (m[3][1] + m[0][1] * x + m[1][1] * y + m[2][1] * z) * weight;
    dst->z += (m[3][2] + m[0][2] * x + m[1][2] * y + m[2][2] * z) * weight;
#endif
}

/* The model a render slot draws. */
static inline ParsedBlobHeader *GetSlotModel(ModelExtraData *slot) {
    return slot->link;
}

/**
 * @note Address: 0x8012C2B0
 * @note Size: 0xE0
 * @note Match: 100%
 *
 * Starts animation `animIndex` on a render slot from time 0: picks the
 * skeleton (bit 0x8000 selects the model's second one), reads the
 * animation's length, poses the skeleton and records the root position.
 */
void SwitchAnimChannel(Actor *actor, s32 animIndex) {
    ModelExtraData *slot = actor->extraData;

    slot->animIndex = animIndex;
    slot->animTime = 0;
    slot->flags &= ~MODEL_ANIM_DONE;
    if (animIndex < 0x8000) {
        slot->skeleton = &slot->link->skeletons[0];
    } else {
        slot->skeleton = &slot->link->skeletons[1];
    }
    slot->animDuration = GetAnimChannelDuration(slot->skeleton, animIndex & ANIM_INDEX_MASK);
    slot->skeleton->cachedTime = -1;
    EvaluateAnimChannel(slot->skeleton, slot->animIndex & ANIM_INDEX_MASK, slot->animTime);

    if (slot->skeleton->rootCount > 0) {
        slot->rootPos = *(Vec *) slot->skeleton->root->mtx[3];
        slot->prevRootPos = slot->rootPos;
    }
}

/**
 * @note Address: 0x8012C180
 * @note Size: 0x130
 * @note Match: 100%
 *
 * SwitchAnimChannel, then jumps to `time` and poses the skeleton there.
 */
void SeekAnimChannel(Actor *actor, s32 animIndex, u32 time) {
    ModelExtraData *slot = actor->extraData;

    SwitchAnimChannel(actor, animIndex);
    slot->animTime = time;
    slot->skeleton->cachedTime = -1;
    EvaluateAnimChannel(slot->skeleton, slot->animIndex & ANIM_INDEX_MASK, slot->animTime);
    slot->rootPos = *(Vec *) slot->skeleton->root->mtx[3];
}

/**
 * @note Address: 0x8012BF64
 * @note Size: 0x21C
 * @note Match: 100%
 *
 * Advances a render slot's animation by `delta` at its speed. At the end
 * it holds (MODEL_ANIM_HOLD), starts the pending animation, or loops
 * from the start. Then it poses the skeleton and stores how far the root
 * moved this frame in rootDelta, scaled by the node's scale if it has one.
 */
void AdvanceAnimTimerAndEvaluate(Actor *actor, f32 delta) {
    ModelExtraData *slot = actor->extraData;
    AnimSkeleton *skeleton = slot->skeleton;
    Vec *root;
    s32 pending;

    slot->animTime += (s32) (1000.0f * (slot->animSpeed * delta));
    if (slot->animTime > slot->animDuration) {
        if (slot->flags & MODEL_ANIM_HOLD) {
            slot->animTime = slot->animDuration;
            slot->flags |= MODEL_ANIM_DONE;
        } else if ((pending = slot->pendingAnim) >= 0) {
            SwitchAnimChannel(actor, pending);
            slot->pendingAnim = -1;
            skeleton = slot->skeleton;
        } else {
            slot->animTime -= slot->animDuration;
            slot->rootPos = *CacheAnimChannelOrigin(skeleton, slot->animIndex & ANIM_INDEX_MASK);
        }
    }

    EvaluateAnimChannel(skeleton, slot->animIndex & ANIM_INDEX_MASK, slot->animTime);
    root = (Vec *) skeleton->root->mtx[3];
    SubVec(&slot->rootDelta, root, &slot->rootPos);
    slot->rootPos = *root;
    if (actor->flags & ACTOR_FLAG_SCALED) {
        MulVec(&slot->rootDelta, &actor->scale, &slot->rootDelta);
    }
}

/**
 * @note Address: 0x8012BDC0
 * @note Size: 0x1A4
 * @note Match: 100%
 *
 * Poses a render slot's skeleton at its current animation time and fills
 * g_boneMatrices: each bone's track matrix times its pose, times a
 * correction that swaps the model's Y and Z axes and, unless
 * `skipRootAdjust`, keeps the root in place per the slot's
 * MODEL_CANCEL_ROOT_POSE / PIN_ROOT / PIN_ROOT_HEIGHT flags. Then
 * rewinds the slot's skinned-vertex cursor for SkinShapePrimitive.
 */
void PoseActorSkeleton(Actor *node, BOOL skipRootAdjust) {
    ModelExtraData *slot = node->extraData;
    AnimSkeleton *skeleton = slot->skeleton;
    s32 anim = slot->animIndex & ANIM_INDEX_MASK;
    AlignedMtx44 adjust;
    AlignedMtx44 rootInv;
    s32 i;
    f32 (*dst)[4][4];
    AnimBone *bone;

    PoseAnimSkeleton(skeleton, anim, slot->animTime);
    Mtx44Identity(adjust.m);
    adjust.m[1][1] = adjust.m[2][2] = 0.0f;
    adjust.m[1][2] = adjust.m[2][1] = 1.0f;
    if (!skipRootAdjust) {
        if (slot->flags & MODEL_CANCEL_ROOT_POSE) {
            InverseAffineMtx44(rootInv.m, skeleton->root->mtx);
            if (!(slot->flags & MODEL_PIN_ROOT)) {
                rootInv.m[3][0] = rootInv.m[3][1] = rootInv.m[3][2] = 0.0f;
            }
            Mtx44Identity(adjust.m);
            adjust.m[0][0] = adjust.m[1][1] = 0.0f;
            adjust.m[1][0] = adjust.m[0][1] = -1.0f;
            ConcatMtx44(adjust.m, rootInv.m, adjust.m);
        } else if (slot->flags & MODEL_PIN_ROOT) {
            adjust.m[3][0] = -slot->rootPos.x;
            adjust.m[3][1] = -slot->rootPos.z;
            adjust.m[3][2] = -slot->rootPos.y;
        } else {
            adjust.m[3][2] = -slot->rootPos.y;
            if (slot->flags & MODEL_PIN_ROOT_HEIGHT) {
                adjust.m[3][1] = -(slot->rootPos.z - slot->rootZOffset);
            }
        }
    }

    bone = skeleton->bones;
    dst = g_boneMatrices;
    for (i = 0; i < skeleton->boneCount; dst++, i++, bone++) {
        ConcatMtx44(*dst, bone->tracks[anim].mtx, bone->mtx);
        ConcatMtx44(*dst, *dst, adjust.m);
    }
    slot->vertexCursor = slot->vertexBuffer;
}

/**
 * @note Address: 0x8012BAD4
 * @note Size: 0x2EC
 * @note Match: 100%
 *
 * Skins the vertices of `prim` (position, then a normal as s16 with 14
 * fraction bits; 0x14 bytes each) into the render slot's vertex buffer at
 * its cursor, which it advances: each vertex is the sum of its influences,
 * a bone matrix of g_boneMatrices applied with a weight, read from the
 * stream after the vertices (and after `uvCount` more words when flag 0x1
 * is set) as a count and then (bone, weight) pairs. `bounds` gets the
 * skinned positions' min and max. Returns where the vertices went.
 * `model` is not read (DrawActorModel passes the slot's model). The
 * vertex loads and stores convert through GQR 6.
 */
ShapeSkinVertex *SkinShapePrimitive(ParsedBlobHeader *model, ModelExtraData *slot, ShapePrimitive *prim, Vec *bounds) {
    register u16 *stream;
    register ShapeSkinVertex *src;
    register ShapeSkinVertex *dst;
    s32 i;
    ShapeSkinVertex *start;
    register f32 minXY;
    register f32 minZ;
    register f32 maxXY;
    register f32 maxZ;
#ifndef __MWERKS__
    Vec boundsMin;
    Vec boundsMax;
#endif

    src = (ShapeSkinVertex *) prim->vertices;
    start = slot->vertexCursor;
    slot->vertexCursor = start + prim->vertexCount;
    if (prim->flags & SHAPE_PRIMITIVE_INDEXED_UVS) {
        stream = (u16 *) ((u8 *) (src + prim->vertexCount) + prim->uvCount * 4);
    } else {
        stream = (u16 *) (src + prim->vertexCount);
    }
    SetShapeNormalGQR();
    {
        register f32 *seed = g_emptyBoundsSeed;

#ifdef __MWERKS__ // clang-format off
        asm {
            psq_l maxXY, 0(seed), 0, 0
            psq_l minXY, 8(seed), 0, 0
            ps_mr maxZ, maxXY
            ps_mr minZ, minXY
        }
#else // clang-format on
        boundsMax.x = boundsMax.z = seed[0];
        boundsMax.y = seed[1];
        boundsMin.x = boundsMin.z = seed[2];
        boundsMin.y = seed[3];
#endif
    }
    dst = start;
    for (i = 0; i < prim->vertexCount; dst++, src++, i++) {
        s32 count = *stream++;
        s32 j;
        register f32 posXY;
        register f32 posZ;
        register f32 nrmXY;
        register f32 nrmZ;

#ifdef __MWERKS__ // clang-format off
        asm {
            ps_sub posXY, posXY, posXY
            ps_sub posZ, posZ, posZ
            ps_sub nrmXY, nrmXY, nrmXY
            ps_sub nrmZ, nrmZ, nrmZ
        }
#else // clang-format on
        Vec pos;
        Vec nrm;

        pos.x = pos.y = pos.z = 0.0f;
        nrm.x = nrm.y = nrm.z = 0.0f;
#endif
        for (j = 0; j < count; j++) {
            register f32 *m = g_boneMatrices[stream[0]][0];
            register f32 v;
            register f32 n;
            register f32 pXY;
            register f32 pZ;
            register f32 nXY;
            register f32 nZ;
            register f32 m10;
            register f32 m12;
            register f32 m20;
            register f32 m22;

#ifdef __MWERKS__ // clang-format off
            asm {
                psq_l     nXY, 0(m), 0, 0
                psq_l     nZ, 8(m), 0, 0
                psq_l     m10, 0x10(m), 0, 0
                psq_l     m12, 0x18(m), 0, 0
                psq_l     m20, 0x30(m), 0, 0
                psq_l     m22, 0x38(m), 0, 0
                psq_l     v, 0(src), 0, 0
                psq_l     n, 0xc(src), 0, 6
                ps_madds0 pXY, nXY, v, m20
                ps_madds0 pZ, nZ, v, m22
                psq_l     m20, 0x20(m), 0, 0
                ps_muls0  nXY, nXY, n
                psq_l     m22, 0x28(m), 0, 0
                ps_muls0  nZ, nZ, n
                ps_madds1 pXY, m10, v, pXY
                ps_madds1 pZ, m12, v, pZ
                psq_l     v, 8(src), 1, 0
                ps_madds1 nXY, m10, n, nXY
                ps_madds1 nZ, m12, n, nZ
                psq_l     n, 0x10(src), 1, 6
                ps_madds0 pXY, m20, v, pXY
                ps_madds0 pZ, m22, v, pZ
                ps_madds0 nXY, m20, n, nXY
                ps_madds0 nZ, m22, n, nZ
                psq_l     v, 2(stream), 1, 6
                ps_madds0 posXY, pXY, v, posXY
                ps_madds0 posZ, pZ, v, posZ
                ps_madds0 nrmXY, nXY, v, nrmXY
                ps_madds0 nrmZ, nZ, v, nrmZ
            }
#else // clang-format on
            f32 x = src->pos.x, y = src->pos.y, z = src->pos.z;
            f32 nx = src->normal.x / 16384.0f;
            f32 ny = src->normal.y / 16384.0f;
            f32 nz = src->normal.z / 16384.0f;
            f32 w = (s16) stream[1] / 16384.0f;
            f32 (*bm)[4] = (f32 (*)[4]) m;

            pos.x += (bm[3][0] + bm[0][0] * x + bm[1][0] * y + bm[2][0] * z) * w;
            pos.y += (bm[3][1] + bm[0][1] * x + bm[1][1] * y + bm[2][1] * z) * w;
            pos.z += (bm[3][2] + bm[0][2] * x + bm[1][2] * y + bm[2][2] * z) * w;
            nrm.x += (bm[0][0] * nx + bm[1][0] * ny + bm[2][0] * nz) * w;
            nrm.y += (bm[0][1] * nx + bm[1][1] * ny + bm[2][1] * nz) * w;
            nrm.z += (bm[0][2] * nx + bm[1][2] * ny + bm[2][2] * nz) * w;
#endif
            stream += 2;
        }
        {
            register f32 t0;
            register f32 t1;

#ifdef __MWERKS__ // clang-format off
            asm {
                psq_st posXY, 0(dst), 0, 0
                psq_st posZ, 8(dst), 1, 0
                psq_st nrmXY, 0xc(dst), 0, 6
                psq_st nrmZ, 0x10(dst), 1, 6
                ps_sub t0, minXY, posXY
                ps_sub t1, minZ, posZ
                ps_sel minXY, t0, posXY, minXY
                ps_sel minZ, t1, posZ, minZ
                ps_sub t0, maxXY, posXY
                ps_sub t1, maxZ, posZ
                ps_sel maxXY, t0, maxXY, posXY
                ps_sel maxZ, t1, maxZ, posZ
            }
#else // clang-format on
            dst->pos = pos;
            dst->normal.x = PsQuantizeS16(nrm.x, 14);
            dst->normal.y = PsQuantizeS16(nrm.y, 14);
            dst->normal.z = PsQuantizeS16(nrm.z, 14);
            if (boundsMin.x - pos.x >= 0.0f) boundsMin.x = pos.x;
            if (boundsMin.y - pos.y >= 0.0f) boundsMin.y = pos.y;
            if (boundsMin.z - pos.z >= 0.0f) boundsMin.z = pos.z;
            if (!(boundsMax.x - pos.x >= 0.0f)) boundsMax.x = pos.x;
            if (!(boundsMax.y - pos.y >= 0.0f)) boundsMax.y = pos.y;
            if (!(boundsMax.z - pos.z >= 0.0f)) boundsMax.z = pos.z;
#endif
        }
    }
    {
        register Vec *out = bounds;

#ifdef __MWERKS__ // clang-format off
        asm {
            psq_st minXY, 0(out), 0, 0
            psq_st minZ, 8(out), 1, 0
            psq_st maxXY, 0xc(out), 0, 0
            psq_st maxZ, 0x14(out), 1, 0
        }
#else // clang-format on
        out[0] = boundsMin;
        out[1] = boundsMax;
#endif
    }
    return start;
}

/**
 * @note Address: 0x8012B7E4
 * @note Size: 0x2F0
 * @note Match: 100%
 *
 * Poses the render slot's skeleton at its current animation time and builds
 * the matrix that takes it from model space to the world: a correction that
 * swaps the model's Y and Z axes and, unless `skipRootAdjust`, keeps the
 * root in place per the slot's MODEL_PIN_ROOT / PIN_ROOT_HEIGHT flags
 * (as PoseActorSkeleton does), then the node's own local-to-world
 * matrix. Each of the `count` indices then picks an attach point; its
 * position is the sum, over the bones that carry it, of the point run
 * through that bone's posed matrix and the world matrix, times the bone's
 * weight. An index past the model's last point writes (0, 0, 0). Returns 0
 * when the model has no attach points.
 */
s32 GetAttachPointPositions(Actor *actor, s32 count, u16 *indices, Vec *out, BOOL skipRootAdjust) {
    Vec *cur;
    AlignedMtx44 bone;
    s32 n;
    AlignedMtx44 world;
    AnimSkeleton *skeleton;
    s32 anim;
    AlignedMtx44 local;
    ParsedBlobHeader *model;
    ModelExtraData *slot;
    AttachPoint *point;
    s32 i;

    slot = actor->extraData;
    model = GetSlotModel(slot);
    skeleton = slot->skeleton;

    if (model->attachPoints == NULL) {
        return 0;
    }
    anim = slot->animIndex & ANIM_INDEX_MASK;
    PoseAnimSkeleton(skeleton, anim, slot->animTime);
    Mtx44Identity(world.m);
    world.m[1][1] = world.m[2][2] = 0.0f;
    world.m[1][2] = world.m[2][1] = 1.0f;
    if (!skipRootAdjust) {
        if (slot->flags & MODEL_PIN_ROOT) {
            world.m[3][0] = -slot->rootPos.x;
            world.m[3][1] = -slot->rootPos.z;
            world.m[3][2] = -slot->rootPos.y;
        } else {
            world.m[3][2] = -slot->rootPos.y;
            if (slot->flags & MODEL_PIN_ROOT_HEIGHT) {
                world.m[3][1] = -(slot->rootPos.z - slot->rootZOffset);
            }
        }
    }
    SetShapeNormalGQR();
    BuildNodeLocalToWorldMtx(local.m, actor);
    ConcatMtx44(world.m, world.m, local.m);

    for (i = 0; i < count; i++) {
        s32 index = *indices++;

        cur = &out[i];

        SplatVec(cur, 0.0f);
        if (index < model->attachPointCount) {
            AttachInfluence *influence;
            AnimBone *bones;
            s32 j;

            point = model->attachPoints;
            j = index;
            while (j-- != 0) {
                point = (AttachPoint *) ((u8 *) point + point->influenceCount * 4);
                point++;
            }
            n = point->influenceCount;
            influence = point->influences;
            bones = skeleton->bones;
            for (j = 0; j < n; j++, influence++) {
                AnimBone *b = &bones[influence->bone];
                ConcatMtx44(bone.m, b->tracks[anim].mtx, b->mtx);
                ConcatMtx44(bone.m, bone.m, world.m);
                AddWeightedBonePoint(cur, bone.m, &point->pos, influence);
            }
        }
    }
    return 1;
}
