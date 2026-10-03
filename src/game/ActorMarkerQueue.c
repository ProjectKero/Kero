#include <dolphin/types.h>
#include "game/Scene.h"
#include <dolphin/gx.h>
#include "game/Vec3NormalizeH.h"
#include "game/SetChannelMtx.h"
#include "game/Mtx44Identity.h"
#include "game/DrawEngineFlush.h"
#include "game/OctreeCollision.h"
#include "game/OctreeNode.h"
#include "game/AlignedMtx44.h"
#include "game/fabsf.h"
#include "game/PsVec.h"
#include "game/ActorMarkerQueue.h"
#include "game/GetTextureCacheSlot.h"
#include "game/RenderPipelineState.h"
#include "game/IndexedElementArray.h"
#include "game/DrawActorMarkerGeometry.h"
#include "game/ResourceSlotTable.h"
#include "game/macros.h"


/* Sends one clipped vertex: position, normal, and as its texture coordinate
 * the offset from `center` along `side` and `across`, mapped from
 * [-scale, scale] to [1, 0] (`step` is 0.5 / scale). */
static inline void SendMarkerVertex(ClipVertex *v, Vec *center, Vec *side, Vec *across, f32 step) {
    Vec rel;
    f32 s;
    f32 t;

    GXPosition3f32(v->pos.x, v->pos.y, v->pos.z);
    GXNormal3s16(v->normal.x, v->normal.y, v->normal.z);
    SubVec(&rel, &v->pos, center);
    t = DotVec(&rel, across);
    s = DotVec(&rel, side);
    GXTexCoord2f32(step * -s + 0.5f, step * -t + 0.5f);
}

/**
 * @note Address: 0x800ADB64
 * @note Size: 0x460
 * @note Match: 99.59% (fuzzy)
 *
 * Draws `node`'s ground marker: the octree mesh faces within `scale` of
 * the node, clipped and textured as a decal. Does nothing without a scene
 * octree (g_scene->field0x1C).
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

    if (g_scene->field0x1C == NULL) {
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
    SetGqr6AndCullOctree(g_scene->field0x1C, 5, planes, faces);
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
            GXBegin(GX_TRIANGLES, GX_VTXFMT7, 3);
            for (j = 0; j < 3; j++) {
                SendMarkerVertex((ClipVertex *) cursor, &node->pos, &side, &across, step);
                cursor += sizeof(ClipVertex) / sizeof(s32);
            }
            GXEnd();
            break;
        case 4:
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

/**
 * @note Address: 0x800ADFC4
 * @note Size: 0x1C0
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
            Actor *node = *(Actor **) (walk + 0x58);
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
                scale = *(f32 *) ((u8 *) node->extraData + 0x80);
                break;
            }

            DrawActorMarkerGeometry(queue->vertexArray, node, scale);
            walk += 4;
        }
    }
}
