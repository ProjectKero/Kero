#include <dolphin/types.h>
#include <string.h>
#include "game/ActorMarkerQueue.h"
#include "game/AllocActorMarkerQueue.h"
#include "doom/z_zone.h"
#include "dolphin/gx/GXEnum.h"
#include "game/ResetActorMarkerQueue.h"
#include "game/IndexedElementArray.h"
#include "game/ClearActorMarkerQueue.h"
#include "game/QueueActorMarkerNode.h"
#include <stddef.h>
#include "game/Scene.h"
#include "game/Vec3Math.h"
#include "game/RenderPipeline.h"
#include "game/Mtx44Identity.h"
#include "game/OctreeCollision.h"
#include "game/OctreeNode.h"
#include "game/AlignedMtx44.h"
#include "game/fabsf.h"
#include "game/PsVec.h"
#include "game/RenderSlotExtraData.h"
#include "game/InitDrawItemRecord.h"
#include "game/RenderPipelineState.h"
#include "game/ResourceSlotTable.h"
#include "game/macros.h"
#include "game/MarkerVertex.h"
#include "dolphin/gx/GXGeometry.h"
#include "dolphin/mtx.h"
#include "game/Actor.h"
#include "game/DrawItemList.h"
#include "game/PlaneOutcode.h"
#include "game/ShapeRecord.h"

static inline ActorMarkerQueue *HeapAllocActorMarkerQueue(s32 size) {
    return Z_Malloc(size);
}

/**
 * @note Address: 0x800AE208
 * @note Size: 0xCC
 * @note Match: 100%
 *
 * Allocates an empty queue for up to `capacity` markers, with its draw
 * list set up for untextured, blended marker drawing.
 */
ActorMarkerQueue *AllocActorMarkerQueue(s32 capacity) {
    s32 size = capacity * sizeof(void *) + 0x58;
    ActorMarkerQueue *queue = HeapAllocActorMarkerQueue(size);

    if (queue != NULL) {
        memset(queue, 0, size);
        queue->record.type = 2;
        queue->record.unk1 = 2;
        queue->record.unk2 = 1;
        queue->record.unk4 = 4;
        queue->record.unk5 = 2;
        queue->record.unk6 = 3;
        queue->record.unk8 = -1;
        queue->record.wrapS = GX_CLAMP;
        queue->record.wrapT = GX_CLAMP;
        queue->record.magFilt = GX_LINEAR;
        queue->record.minFilt = GX_LINEAR;
        queue->record.unk11 = 1;
        queue->record.maxAniso = GX_ANISO_2;
        queue->list.tevColor0.packed = 0xFFFFFFFF;
        queue->list.unk1C = 0x30;
        queue->list.itemCount = 1;
        queue->list.blendFactors = 0x85;
        queue->list.items = &queue->record;
        queue->capacity = capacity;
    }
    return queue;
}

/**
 * @note Address: 0x800AE1B8
 * @note Size: 0x50
 * @note Match: 100%
 *
 * Frees the queue's vertex array and forgets its cached texture and
 * queued markers.
 */
void ResetActorMarkerQueue(ActorMarkerQueue *queue) {
    if (queue->vertexArray != NULL) {
        FreeIndexedElementArray(queue->vertexArray);
        queue->vertexArray = NULL;
    }
    queue->record.unk8 = -1;
    queue->count = 0;
}

/**
 * @note Address: 0x800AE1AC
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Empties the queue (returning it).
 */
ActorMarkerQueue *ClearActorMarkerQueue(ActorMarkerQueue *queue) {
    queue->count = 0;
    return queue;
}

/**
 * @note Address: 0x800AE184
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Bounded array-append: pushes `node` onto `queue`'s own +0x58
 * pointer array at index +0x50 (current count) if it's still below
 * the fixed capacity at +0x54, then increments +0x50. A no-op once
 * the queue is full. `queue` is g_scene->0x64. The append
 * indexes the original `void **` view of `queue` at `count + 0x16`
 * (0x16*4 == 0x58) rather than pointer-arithmetic-and-cast, since the
 * latter folds into an indexed `stwx` retail doesn't use - keep the
 * index form.
 */
void QueueActorMarkerNode(ActorMarkerQueue *queue, void *node) {
    s32 count = queue->count;

    if (count < queue->capacity) {
        queue->nodes[count] = node;
        queue->count = count + 1;
    }
}

/**
 * @note Address: 0x800ADFC4
 * @note Size: 0x1C0
 * @note Match: 100%
 *
 * Takes `queue` = g_scene->0x64 (the AllocActorMarkerQueue-allocated
 * descriptor block). Both `bl` callers load `r3 = *(mgr + 0x64)` right
 * before the call, and `record.unk8`'s -1 sentinel and `count` are the
 * fields ResetActorMarkerQueue resets.
 *
 * If the queue holds nodes:
 * 1. Lazily allocates the IndexedElementArray at `vertexArray`
 *    (`CreateIndexedElementArray(4, 0x200, 0x100)`; freed by
 *    ResetActorMarkerQueue).
 * 2. Ensures message-texture resource slot 7 is loaded
 *    (`IsResourceSlotLoaded(7)` / `LoadResourceSlot(7)`).
 * 3. While `record.unk8` still holds the -1 sentinel, caches the
 *    texture-cache slot's item index into it via
 *    `GetTextureCacheSlot(texBindingCache, GetResourceSlotBinding(7))`.
 * 4. Resets the embedded render list via `SetDrawItemList`.
 * 5. Walks the queued node pointers at +0x58, picking a per-node
 *    `scale`:
 *    - kind 3 or 12 with `node->unk10 & 3` of 2 or 3: the node's
 *      sphere or capsule shape's radius.
 *    - kind 3 or 12 otherwise: the largest component of the node's
 *      +0x2C minus +0x20 extent, times 0.5f.
 *    - kind 4: `node->unk74->unk80`.
 *    - any other kind: `scale` keeps its previous value (retail reads it
 *      uninitialized for a leading entry of that kind too).
 *    then draws the node via DrawActorMarkerGeometry(vertexArray, node,
 *    scale).
 */
void FlushActorMarkerQueue(ActorMarkerQueue *queue) {
    f32 scale;

    if (queue->count != 0) {
        void *base;
        u8 *walk;
        s32 i;

        if (queue->vertexArray == NULL) {
            queue->vertexArray = CreateIndexedElementArray(4, 0x200, 0x100);
        }

        if (IsResourceSlotLoaded(7) == 0) {
            LoadResourceSlot(7);
        }

        if (queue->record.unk8 < 0) {
            DrawItemList *list;

            base = g_renderState.texBindingCache;
            list = GetTextureCacheSlot(base, GetResourceSlotBinding(7));

            queue->record.unk8 = list->items->unk8;
        }

        SetDrawItemList(&queue->list);

        walk = (u8 *) queue;
        for (i = 0; i < queue->count; i++) {
            Actor *node = ((ActorMarkerQueue *) walk)->nodes[0]; /* walk moves 4 bytes a node */
            u8 kind = node->type;

            switch (kind) {
            case 3:
            case 0xC: {
                switch (node->flags & ACTOR_FLAG_SHAPE_KIND_MASK) {
                case 2:
                case 3: {
                    u16 shapeIndex = node->shapeIndex;
                    ShapeRecord *shape = g_scene->shapeTable->entries[shapeIndex].shape;

                    scale = shape->radius;
                    break;
                }
                default: {
                    Vec size;

                    SubVec(&size, &node->extentMax, &node->extentMin);
                    scale = MAX(size.x, size.y);
                    if (scale < size.z) {
                        scale = size.z;
                    }
                    scale *= 0.5f;
                    break;
                }
                }
                break;
            }
            case 4:
                scale = ((RenderSlotExtraData *) node->extraData)->modelScale;
                break;
            }

            DrawActorMarkerGeometry(queue->vertexArray, node, scale);
            walk += 4;
        }
    }
}

/**
 * @note Address: 0x800ADB64
 * @note Size: 0x460
 * @note Match: 99.59% (fuzzy) 21 (objcmp) 21 (rawdiff) equivalent
 *
 * Draws `node`'s ground marker: the octree mesh faces within `scale` of
 * the node, clipped and textured as a decal. Does nothing without a scene
 * octree (g_scene->octree).
 *
 * The decal's two horizontal axes are `node`'s rot[0] and whichever of
 * rot[1]/rot[2] is closer to horizontal, flattened and normalized. The
 * five clip planes keep what lies within `scale` of the node along both
 * axes and no more than `scale` above it; SetGqr6AndCullOctree appends the faces inside them
 * to `faces` as a vertex count (3 or 4) followed by that many
 * ClipVertex records. Those are streamed to GX in vertex format 7
 * (f32 position, s16 normal, f32 texture coordinates) under an identity
 * channel matrix.
 *
 * `planes` has room for six: retail's frame is 0x10 bytes larger than five
 * planes need, and the sixth slot is never written. NonMatching: `node`
 * and the face index `i` swap callee-saved registers (r30/r31); everything
 * else matches.
 *
 * Tried without gain: retail colors the face index `i` before the `node`
 * parameter. `i` first in the declarations keeps 21; every other position
 * is worse (44-47); the face loop as an inline helper (with the aligned
 * matrix moved into it) is 136.
 */
void DrawActorMarkerGeometry(IndexedElementArray *faces, Actor *node, f32 scale) {
    Vec side;
    Vec across;
    AlignedMtx44 mtx;
    Plane planes[6];
    s32 i;
    s32 *cursor;
    s32 count;
    s32 kind;
    s32 j;
    f32 step;

    if (g_scene->octree == NULL) {
        return;
    }

    if (fabsf(node->rot[1].y) >= fabsf(node->rot[2].y)) {
        side.x = node->rot[2].x;
        side.y = 0.0f;
        side.z = node->rot[2].z;
        across.x = node->rot[0].x;
        across.y = 0.0f;
        across.z = node->rot[0].z;
    } else {
        side.x = node->rot[1].x;
        side.y = 0.0f;
        side.z = node->rot[1].z;
        across.x = node->rot[0].x;
        across.y = 0.0f;
        across.z = node->rot[0].z;
    }
    NormalizeVec3(&side);
    NormalizeVec3(&across);

    planes[0].normal.x = -side.x;
    planes[0].normal.y = -side.y;
    planes[0].normal.z = -side.z;
    planes[1].normal.x = -across.x;
    planes[1].normal.y = -across.y;
    planes[1].normal.z = -across.z;
    planes[2].normal.x = side.x;
    planes[2].normal.y = side.y;
    planes[2].normal.z = side.z;
    planes[3].normal.x = across.x;
    planes[3].normal.y = across.y;
    planes[3].normal.z = across.z;
    planes[4].normal.x = 0.0f;
    planes[4].normal.y = -1.0f;
    planes[4].normal.z = 0.0f;
    planes[0].d = scale - DotVec(&planes[0].normal, &node->pos);
    planes[1].d = scale - DotVec(&planes[1].normal, &node->pos);
    planes[2].d = scale - DotVec(&planes[2].normal, &node->pos);
    planes[3].d = scale - DotVec(&planes[3].normal, &node->pos);
    planes[4].d = scale - DotVec(&planes[4].normal, &node->pos);

    faces->count = 0;
    SetGqr6AndCullOctree(g_scene->octree, 5, planes, faces);
    count = faces->count;
    if (count <= 0) {
        return;
    }

    cursor = (s32 *) faces->data;
    Mtx44Identity(mtx.m);
    SetChannelMtx(0, mtx.m);
    ClearVtxDesc(GX_VTXFMT7);
    SetVtxAttr(GX_VTXFMT7, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT7, GX_VA_NRM, GX_DIRECT, GX_NRM_XYZ, GX_S16, 0);
    SetVtxAttr(GX_VTXFMT7, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_F32, 0);
    FlushChannelState();
    step = 0.5f / scale;

    for (i = 0; i < count; i += kind * sizeof(ClipVertex) / sizeof(s32) + 1) {
        kind = *cursor++;
        switch (kind) {
        case 3:
            /* Inline copy of DecalDraws.c's SendMarkerFace: calling it (from a
             * shared header) changes this function's code. */
            GXBegin(GX_TRIANGLES, GX_VTXFMT7, 3);
            for (j = 0; j < 3; j++) {
                SendMarkerVertex((ClipVertex *) cursor, &node->pos, &side, &across, step);
                cursor += sizeof(ClipVertex) / sizeof(s32);
            }
            GXEnd();
            break;
        case 4:
            /* Inline copy of DecalDraws.c's SendMarkerFace: calling it (from a
             * shared header) changes this function's code. */
            GXBegin(GX_QUADS, GX_VTXFMT7, 4);
            for (j = 0; j < 4; j++) {
                SendMarkerVertex((ClipVertex *) cursor, &node->pos, &side, &across, step);
                cursor += sizeof(ClipVertex) / sizeof(s32);
            }
            GXEnd();
            break;
        }
    }
}
