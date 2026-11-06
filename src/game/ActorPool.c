#include <dolphin/types.h>
#include <string.h>
#include <stddef.h>
#include <dolphin/mtx.h>

#include "doom/z_zone.h"
#include "game/GameHeap.h"
#include "game/ActorPool.h"
#include "game/Actor.h"
#include "game/ModelNodeDraw.h"
#include "game/Mtx44.h"
#include "game/AlignedMtx44.h"
#include "game/PlaneOutcode.h"
#include "game/SceneCamera.h"
#include "game/AccumulateCornerExtents.h"
#include "game/AsmQualifier.h"
#include "game/Scene.h"

/**
 * @note Address: 0x8012CCFC
 * @note Size: 0x64
 * @note Match: 100%
 *
 * Allocates a `count*0x80+0x10`-byte buffer via Z_Malloc, zeroes
 * it, and on success stores `count` at offset 4 (unlike its siblings,
 * which store it at offset 0).
 */
ActorPool *AllocActorPool(s32 count) {
    s32 size = (count << 7) + 0x10;
    void *buf = AllocFromGameHeap(size);

    if (buf != NULL) {
        memset(buf, 0, size);
        ((ActorPool *) buf)->capacity = count; /* the array is an ActorPool */
    }
    return buf;
}

/**
 * @note Address: 0x8012CC30
 * @note Size: 0xCC
 * @note Match: 100%
 *
 * Iterates ctx's own fixed-stride (0x80-byte) node array (base at ctx+0x10,
 * count at ctx+8) and, for each node whose +0x16 "in use" flag is set, runs
 * the same release logic as ReleaseActor's inner branch (see
 * ReleaseActor (game/ActorPool.c)): calls the optional g_poolNodeReleaseHook, frees
 * the node's own +0x74 sub-object via Z_Free unless the node's +0x10
 * flags word has its top bit set, clears +0x16, pushes the node onto its own
 * +0xC pool's freelist - but WITHOUT UnpoolActor's list-removal step and
 * WITHOUT ReleaseActor's "node has children" (+8) skip-check, since
 * this bulk-releases every node in the array unconditionally rather than
 * removing one live node from a list. Finishes by zeroing ctx's own +8
 * (count) and +0xC fields. `ctx` is AllocActorPool's returned
 * buffer - g_scene+0x48, the actor pool ActorTree pulls slots from (see
 * InitScene/ResetScene): that allocator's `count` store at +4 is the
 * array's fixed CAPACITY (0x400 here), while +8 is a separate live-count
 * that starts at 0 and only grows as actors are allocated - different
 * fields of the same 0x10-byte header. The header's +0 field is set by
 * SetActorPoolShapeTable (game/ShapeSkinning.c) right after
 * allocation to point at a companion 0x200-entry word array
 * (AllocShapeTable's g_scene+0x4C).
 */
void ReleaseAllPoolNodesInArray(ActorPool *ctx) {
    ActorPool *pool;
    s32 i;
    Actor *node = ((ActorPool *) ctx)->slots;

    for (i = 0; i < ((ActorPool *) ctx)->highWater; node++, i++) {
        if (node->type != ACTOR_TYPE_NONE) {
            pool = node->poolBackLink;

            if (g_poolNodeReleaseHook != NULL) {
                g_poolNodeReleaseHook(node);
            }
            if (node->extraData != NULL) {
                if ((node->flags & ACTOR_FLAG_EXTRA_BORROWED) == 0) {
                    FREE(node->extraData);
                }
            }
            node->type = ACTOR_TYPE_NONE;
            node->listNext = pool->freeList;
            pool->freeList = node;
        }
    }
    ((ActorPool *) ctx)->highWater = 0;
    ((ActorPool *) ctx)->freeList = NULL;
}

/**
 * @note Address: 0x8012CB5C
 * @note Size: 0xD4
 * @note Match: 100%
 *
 * The fixed-size actor pool's own raw slot allocator - what ActorTree's
 * `AllocActor` calls (via g_scene+0x48) to get a fresh, zeroed `Actor`
 * (game/Actor.h, 0x80 bytes) slot. `pool` layout: +0x4 = capacity, +0x8 =
 * high-water mark (slots ever bump-allocated), +0xC = free-list head (freed
 * slots relink via their OWN `Actor.listNext` at +0x1C, a different field
 * from `Actor.poolBackLink` at +0xC below), slots start at `pool+0x10` with
 * stride 0x80. Tries the free list first; only bump-allocates a brand-new
 * slot (advancing the high-water mark) once the free list is empty, and only
 * up to `capacity`. On success, zeroes the whole slot then sets: `subtype` to
 * a 0xFF sentinel (the same byte `AllocActor` later clears to 0 for types
 * 5/6/8 - types that DON'T reach that code leave this raw 0xFF sentinel in
 * place), a default IDENTITY 3x3 `rot` matrix, a default (1,1,1)
 * `scaleX/Y/Z`, and `poolBackLink` = `pool` itself.
 */
Actor *AllocActorSlot(ActorPool *pool) {
    Actor *slot = NULL;
    Actor *freed = pool->freeList;

    if (freed != NULL) {
        slot = freed;
        pool->freeList = freed->listNext;
    } else {
        s32 highWater = pool->highWater;
        if (highWater < pool->capacity) {
            slot = &pool->slots[highWater];
            pool->highWater = highWater + 1;
        }
    }

    if (slot != NULL) {
        memset(slot, 0, sizeof(*slot));
        slot->subtype = 0xFF;
        slot->scale.x = 1.0f;
        slot->scale.y = 1.0f;
        slot->scale.z = 1.0f;
        slot->rot[0].x = 1.0f;
        slot->rot[0].y = 0.0f;
        slot->rot[0].z = 0.0f;
        slot->rot[1].x = 0.0f;
        slot->rot[1].y = 1.0f;
        slot->rot[1].z = 0.0f;
        slot->rot[2].x = 0.0f;
        slot->rot[2].y = 0.0f;
        slot->rot[2].z = 1.0f;
        slot->poolBackLink = pool;
    }

    return slot;
}

PoolNodeReleaseFunc g_poolNodeReleaseHook;

/**
 * @note Address: 0x8012CB54
 * @note Size: 0x8
 * @note Match: 100%
 *
 * Sets the global g_poolNodeReleaseHook to `hook`. Sibling of
 * SetActorPool (game/ModelNodeDraw.c) (same shape, different global).
 */
void SetPoolNodeReleaseHook(PoolNodeReleaseFunc hook) {
    g_poolNodeReleaseHook = hook;
}

/**
 * @note Address: 0x8012CAB0
 * @note Size: 0xA4
 * @note Match: 100%
 *
 * Every caller passes the scene's actor pool as `actorPool`, which is
 * never read: the node's own +0xC back-link names its pool. Unlinks `node` via UnpoolActor, and if
 * its "in use" flag (+0x16) was set: calls the optional
 * g_poolNodeReleaseHook, frees `node`'s own +0x74 sub-object via Z_Free
 * unless `node`'s +0x10 flags word has its top bit set, clears the +0x16
 * flag, then pushes `node` onto `node`'s own +0xC pool's freelist (head at
 * the pool's own +0xC, next-link at the freed node's own +0x1C) - a
 * DIFFERENT, simpler singly-linked-list mechanism than
 * UnpoolActor/PoolActor's owner/sibling/child-list one. The entire body
 * is skipped if `node`'s own +8 field (its child-list head, per
 * UnpoolActor/PoolActor) is non-NULL - a node with children isn't
 * released.
 */
void ReleaseActor(ActorPool *actorPool, Actor *node) {
    ActorPool *pool;

    if (node->child != NULL) {
        return;
    }

    UnpoolActor(node);
    if (node->type != ACTOR_TYPE_NONE) {
        pool = node->poolBackLink;

        if (g_poolNodeReleaseHook != NULL) {
            g_poolNodeReleaseHook(node);
        }
        if (node->extraData != NULL) {
            if ((node->flags & ACTOR_FLAG_EXTRA_BORROWED) == 0) {
                FREE(node->extraData);
            }
        }
        node->type = ACTOR_TYPE_NONE;
        node->listNext = pool->freeList;
        pool->freeList = node;
    }
}

/**
 * @note Address: 0x8012C8F4
 * @note Size: 0x1BC
 * @note Match: 100%
 *
 * Produces the 8 world-space corners of `node`'s own local AABB
 * (`extentMin`/`extentMax`) into `out[8]`, always building the node's
 * local-to-world matrix first via BuildNodeLocalToWorldMtx (`scratch`).
 *
 * - If `ACTOR_FLAG_ROTATED` is set: writes the 8 corners out directly (the
 *   same min/max pattern as BuildAabbCorners), then transforms all 8
 *   through `scratch` via TransformPoints.
 * - Otherwise (axis-aligned node): a faster paired-single path that scales
 *   and translates each extent directly (no matrix multiply, since the
 *   basis is identity), giving the same 8 corners the rotated path would.
 *
 * Sole caller: ResolveActorSweepCollision's face branch
 * (`BuildNodeWorldAabbCorners(initOut, self, initScratch)`). `scratch` (the
 * matrix) is otherwise unused by that caller once this returns.
 *
 * Asm: paired-single code.
 */
void BuildNodeWorldAabbCorners(register Vec *out, register Actor *node, Mtx44 scratch) {
    BuildNodeLocalToWorldMtx(scratch, node);

    if (node->flags & ACTOR_FLAG_ROTATED) {
        out[0].x = node->extentMin.x;
        out[0].y = node->extentMax.y;
        out[0].z = node->extentMax.z;
        out[1].x = node->extentMax.x;
        out[1].y = node->extentMax.y;
        out[1].z = node->extentMax.z;
        out[2].x = node->extentMax.x;
        out[2].y = node->extentMax.y;
        out[2].z = node->extentMin.z;
        out[3].x = node->extentMin.x;
        out[3].y = node->extentMax.y;
        out[3].z = node->extentMin.z;
        out[4].x = node->extentMin.x;
        out[4].y = node->extentMin.y;
        out[4].z = node->extentMax.z;
        out[5].x = node->extentMax.x;
        out[5].y = node->extentMin.y;
        out[5].z = node->extentMax.z;
        out[6].x = node->extentMax.x;
        out[6].y = node->extentMin.y;
        out[6].z = node->extentMin.z;
        out[7].x = node->extentMin.x;
        out[7].y = node->extentMin.y;
        out[7].z = node->extentMin.z;

        TransformPoints(scratch, out, out, 8);
        return;
    }

    {
        register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5;
#ifndef __MWERKS__
        Vec lo;
        Vec hi;
#endif

#ifdef __MWERKS__ // clang-format off
        ASM {
            psq_l    ps_2, 0x20(node), 0, 0
            psq_l    ps_3, 0x28(node), 1, 0
            psq_l    ps_4, 0x2c(node), 0, 0
            psq_l    ps_5, 0x34(node), 1, 0
        }
#else // clang-format on
        lo = node->extentMin;
        hi = node->extentMax;
#endif

        if (node->flags & ACTOR_FLAG_SCALED) {
#ifdef __MWERKS__ // clang-format off
            ASM {
                psq_l    ps_0, 0x68(node), 0, 0
                psq_l    ps_1, 0x70(node), 1, 0
                ps_mul   ps_2, ps_2, ps_0
                ps_mul   ps_3, ps_3, ps_1
                ps_mul   ps_4, ps_4, ps_0
                ps_mul   ps_5, ps_5, ps_1
            }
#else // clang-format on
            lo.x *= node->scale.x;
            lo.y *= node->scale.y;
            lo.z *= node->scale.z;
            hi.x *= node->scale.x;
            hi.y *= node->scale.y;
            hi.z *= node->scale.z;
#endif
        }

#ifdef __MWERKS__ // clang-format off
        ASM {
            psq_l      ps_0, 0x38(node), 0, 0
            psq_l      ps_1, 0x40(node), 1, 0
            ps_add     ps_4, ps_4, ps_0
            ps_add     ps_2, ps_2, ps_0
            ps_add     ps_5, ps_5, ps_1
            psq_st     ps_4, 0xc(out), 0, 0
            ps_add     ps_3, ps_3, ps_1
            ps_merge01 ps_0, ps_2, ps_4
            psq_st     ps_5, 0x14(out), 1, 0
            psq_st     ps_2, 0x54(out), 0, 0
            psq_st     ps_3, 0x5c(out), 1, 0
            psq_st     ps_2, 0x30(out), 0, 0
            ps_merge01 ps_2, ps_4, ps_2
            psq_st     ps_5, 0x38(out), 1, 0
            psq_st     ps_4, 0x18(out), 0, 0
            psq_st     ps_3, 0x20(out), 1, 0
            psq_st     ps_0, 0x0(out), 0, 0
            psq_st     ps_5, 0x8(out), 1, 0
            psq_st     ps_0, 0x24(out), 0, 0
            psq_st     ps_3, 0x2c(out), 1, 0
            psq_st     ps_2, 0x3c(out), 0, 0
            psq_st     ps_5, 0x44(out), 1, 0
            psq_st     ps_2, 0x48(out), 0, 0
            psq_st     ps_3, 0x50(out), 1, 0
        }
#else // clang-format on
        {
                lo.x += node->pos.x;
            lo.y += node->pos.y;
            lo.z += node->pos.z;
            hi.x += node->pos.x;
            hi.y += node->pos.y;
            hi.z += node->pos.z;

            out[0].x = lo.x;
            out[0].y = hi.y;
            out[0].z = hi.z;
            out[1] = hi;
            out[2].x = hi.x;
            out[2].y = hi.y;
            out[2].z = lo.z;
            out[3].x = lo.x;
            out[3].y = hi.y;
            out[3].z = lo.z;
            out[4].x = lo.x;
            out[4].y = lo.y;
            out[4].z = hi.z;
            out[5].x = hi.x;
            out[5].y = lo.y;
            out[5].z = hi.z;
            out[6].x = hi.x;
            out[6].y = lo.y;
            out[6].z = lo.z;
            out[7] = lo;
        }
#endif
    }
}

/**
 * @note Address: 0x8012C874
 * @note Size: 0x80
 * @note Match: 100%
 *
 * Classifies a box's 8 corners against `planeCount` planes: 1 if every
 * corner is inside all of them, -1 if every corner is outside one same
 * plane, 0 if the box straddles.
 */
s32 ClassifyAabbCorners(Vec *corners, s32 planeCount, Plane *planes) {
    s32 i;
    s32 allOutside = 0x3F;
    s32 anyOutside = 0;

    for (i = 0; i < 8; i++) {
        s32 code = ComputePointPlaneOutcode(&corners[i].x, planeCount, planes);
        allOutside &= code;
        anyOutside |= code;
    }
    if (anyOutside == 0) {
        return 1;
    }
    if (allOutside != 0) {
        return -1;
    }
    return 0;
}

/**
 * @note Address: 0x8012C780
 * @note Size: 0xF4
 * @note Match: 100%
 *
 * Writes the 8 corners of the axis-aligned box spanned by `min`/`max` into
 * `dest`, picking min or max per axis for each of the 8 combinations:
 *   dest[0] = (min.x, max.y, max.z)
 *   dest[1] = (max.x, max.y, max.z)
 *   dest[2] = (max.x, max.y, min.z)
 *   dest[3] = (min.x, max.y, min.z)
 *   dest[4] = (min.x, min.y, max.z)
 *   dest[5] = (max.x, min.y, max.z)
 *   dest[6] = (max.x, min.y, min.z)
 *   dest[7] = (min.x, min.y, min.z)
 * then tail-calls TransformPoints(mtx, dest, dest, 8), transforming the
 * corners in place by `mtx`.
 */
void BuildAabbCorners(Vec *dest, Vec *min, Vec *max, Mtx44 mtx) {

    dest[0].x = min->x;
    dest[0].y = max->y;
    dest[0].z = max->z;
    dest[1].x = max->x;
    dest[1].y = max->y;
    dest[1].z = max->z;
    dest[2].x = max->x;
    dest[2].y = max->y;
    dest[2].z = min->z;
    dest[3].x = min->x;
    dest[3].y = max->y;
    dest[3].z = min->z;
    dest[4].x = min->x;
    dest[4].y = min->y;
    dest[4].z = max->z;
    dest[5].x = max->x;
    dest[5].y = min->y;
    dest[5].z = max->z;
    dest[6].x = max->x;
    dest[6].y = min->y;
    dest[6].z = min->z;
    dest[7].x = min->x;
    dest[7].y = min->y;
    dest[7].z = min->z;

    TransformPoints(mtx, dest, dest, 8);
}

/**
 * @note Address: 0x8012C5C4
 * @note Size: 0x1BC
 * @note Match: 100%
 *
 * Grows the running bounds (*outMin, *outMax) by `node`'s local box in
 * world space: builds the node's local-to-world matrix
 * (BuildNodeLocalToWorldMtx), lists the box's eight corners from
 * extentMin/extentMax, transforms them (TransformPoints) and folds them in
 * with the paired-single min/max idiom (ACCUMULATE_CORNER_EXTENTS).
 * MergeAabbTreeRecursive calls it across a node chain, so the bounds
 * arrive pre-seeded.
 */
void ResolveNodeAabb(Actor *node, register Vec *outMin, register Vec *outMax) {
    AlignedMtx44 mtx;
    Vec corners[8];
    register Vec *pCorners;
    register s32 loopCount;
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7;

    BuildNodeLocalToWorldMtx(mtx.m, node);

    corners[0].x = node->extentMin.x;
    corners[0].y = node->extentMax.y;
    corners[0].z = node->extentMax.z;
    corners[1].x = node->extentMax.x;
    corners[1].y = node->extentMax.y;
    corners[1].z = node->extentMax.z;
    corners[2].x = node->extentMax.x;
    corners[2].y = node->extentMax.y;
    corners[2].z = node->extentMin.z;
    corners[3].x = node->extentMin.x;
    corners[3].y = node->extentMax.y;
    corners[3].z = node->extentMin.z;
    corners[4].x = node->extentMin.x;
    corners[4].y = node->extentMin.y;
    corners[4].z = node->extentMax.z;
    corners[5].x = node->extentMax.x;
    corners[5].y = node->extentMin.y;
    corners[5].z = node->extentMax.z;
    corners[6].x = node->extentMax.x;
    corners[6].y = node->extentMin.y;
    corners[6].z = node->extentMin.z;
    corners[7].x = node->extentMin.x;
    corners[7].y = node->extentMin.y;
    corners[7].z = node->extentMin.z;

    TransformPoints(mtx.m, corners, corners, 8);

    pCorners = corners;
    loopCount = 2;
    ACCUMULATE_CORNER_EXTENTS(pCorners, outMin, outMax, loopCount);
}

/**
 * @note Address: 0x8012C52C
 * @note Size: 0x98
 * @note Match: 100%
 *
 * Classifies `node`'s world-space box (built with view's +0xD0 matrix)
 * against `planeCount` planes, as ClassifyAabbCorners (inlined here).
 */
s32 ClassifyNodeWorldAabbCorners(SceneView *view, Actor *node, s32 planeCount, Plane *planes) {
    Vec corners[8];

    BuildNodeWorldAabbCorners(corners, node, view->modelMtx.m);
    return ClassifyAabbCorners(corners, planeCount, planes);
}
