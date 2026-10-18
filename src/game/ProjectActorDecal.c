#include <dolphin/types.h>
#include <stddef.h>

#include "game/ProjectActorDecal.h"
#include "game/IndexedElementArray.h"
#include "game/OctreeCollision.h"
#include "game/OctreeNode.h"
#include "game/Scene.h"
#include "game/Actor.h"
#include "game/PlaneOutcode.h"
#include "game/ShapeRecord.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* The five clip planes of a marker decal (x, y, z normal and distance, filled in per decal). */
f32 g_markerDecalCorners[20] = {
    0.0f, 0.0f, -1.0f, 0.0f,
    -1.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 1.0f, 0.0f,
    1.0f, 0.0f, 0.0f, 0.0f,
    0.0f, -1.0f, 0.0f, 0.0f,
};

/**
 * @note Address: 0x800C6F68
 * @note Size: 0x1B4
 * @note Match: 100%
 *
 * Appends a new decal to the octree root `octree`'s fixed-capacity (64)
 * `decals` array - a NO-OP if already full. Looks up the actor `actor`'s
 * `shapeIndex` in the root's shapeTable, and the shape's first primitive's
 * textureId seeds the new decal's textureId. Allocates an
 * IndexedElementArray via CreateIndexedElementArray(4, 0x200, 0x100) -
 * same allocator/args as FlushActorMarkerQueue's own
 * `trail` local - into the decal's `vertices`.
 *
 * If that allocation succeeds, computes 5 "corner delta" values into
 * the shared `g_markerDecalCorners` scratch buffer: for each of 5 fixed
 * template corners (real content not confirmed - likely a symmetric
 * footprint/basis, same role as DrawActorMarkerGeometry's own
 * local `corners[10]`), dots the template's xyz against
 * the actor's `pos` and stores `radius - dot` back into each group's 4th
 * float. Hands that buffer to SetGqr6AndCullOctree (4 arguments) along
 * with the slot's own vertex-record list
 * (`vertices`, freshly allocated above).
 *
 * If that produced any vertex-record words (`vertices->count > 0`), commits
 * the new decal: caches the actor's position, a back-pointer to it and
 * `radius` (as `radius`), marks the actor's flags bit 0x40 (a "marker already spawned" latch,
 * plausibly), increments the slot count, and returns 1. Otherwise frees
 * the just-allocated (but empty) list via FreeIndexedElementArray
 * and returns 0 (also the return value whenever the slot array is
 * already full).
 *
 * Sits right before game/OctreeCollision.c (the mesh octree's clip,
 * sphere-push and ground-probe queries) - unlike that unit, this one is
 * its own thing, sharing only
 * SetGqr6AndCullOctree/the "kind + 0x14-byte vertex records" convention with the
 * project's separate Champion-mode actor-marker-decal cluster
 * (DrawActorMarkerGeometry and neighbors) - reinforcing
 * that this whole gap is NOT related to the neighboring sound-test menu
 * cluster it happens to sit next to in address space.
 *
 * The paired-single dot-product math (ps_mul/ps_madd/ps_sum0) is a
 * straight-line, branch-free asm island. Matches once the vertex list is
 * re-read through `ctx->vertices` and the count bumped in place, as retail
 * does.
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C).
 */
s32 ProjectActorDecal(void *octree, void *actor, f32 radius) {
    OctreeRoot *a0 = (OctreeRoot *) octree;
    Actor *a1 = (Actor *) actor;
    s32 count = a0->decalCount;

    if (count < 0x40) {
        ShapeTable *table = a0->shapeTable;
        u16 idx = a1->shapeIndex;
        ShapeRecord *entry = table->entries[idx].shape;
        OctreeDecal *ctx = &a0->decals[count];

        ctx->textureId = entry->firstPrimitive.textureId;
        ctx->vertices = CreateIndexedElementArray(4, 0x200, 0x100);

        if (ctx->vertices != NULL) {
            f32 dot0, dot1, dot2, dot3, dot4;

            {
                register f32 *corners = g_markerDecalCorners;
                register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7, ps_8, ps_9, ps_10, ps_11;
                register f32 *pQuery = (f32 *) a1;
                /* FIXME: asm with no C equivalent for non-MWCC builds. */
#ifdef __MWERKS__ // clang-format off
                ASM {
                    psq_l   ps_1, 0x38(pQuery), 0, 0
                    psq_l   ps_0, 0x40(pQuery), 1, 0
                    psq_l   ps_3, 0x0(corners), 0, 0
                    psq_l   ps_5, 0x10(corners), 0, 0
                    ps_mul  ps_3, ps_3, ps_1
                    psq_l   ps_7, 0x20(corners), 0, 0
                    psq_l   ps_9, 0x30(corners), 0, 0
                    ps_mul  ps_5, ps_5, ps_1
                    psq_l   ps_11, 0x40(corners), 0, 0
                    ps_mul  ps_7, ps_7, ps_1
                    psq_l   ps_2, 0x8(corners), 1, 0
                    ps_mul  ps_9, ps_9, ps_1
                    psq_l   ps_4, 0x18(corners), 1, 0
                    ps_mul  ps_11, ps_11, ps_1
                    ps_madd ps_2, ps_2, ps_0, ps_3
                    psq_l   ps_6, 0x28(corners), 1, 0
                    psq_l   ps_8, 0x38(corners), 1, 0
                    psq_l   ps_10, 0x48(corners), 1, 0
                    ps_madd ps_4, ps_4, ps_0, ps_5
                    ps_madd ps_6, ps_6, ps_0, ps_7
                    ps_madd ps_8, ps_8, ps_0, ps_9
                    ps_madd ps_10, ps_10, ps_0, ps_11
                    ps_sum0 ps_3, ps_2, ps_3, ps_3
                    ps_sum0 ps_7, ps_6, ps_7, ps_7
                    ps_sum0 ps_9, ps_8, ps_9, ps_9
                    ps_sum0 ps_5, ps_4, ps_5, ps_5
                    ps_sum0 ps_11, ps_10, ps_11, ps_11
                }
#endif // clang-format on
                dot0 = ps_3;
                dot1 = ps_5;
                dot2 = ps_7;
                dot3 = ps_9;
                dot4 = ps_11;
            }

            g_markerDecalCorners[3] = radius - dot0;
            g_markerDecalCorners[7] = radius - dot1;
            g_markerDecalCorners[11] = radius - dot2;
            g_markerDecalCorners[15] = radius - dot3;
            g_markerDecalCorners[19] = radius - dot4;

            SetGqr6AndCullOctree(octree, 5, (Plane *) g_markerDecalCorners, ctx->vertices);

            if ((s32) ctx->vertices->count > 0) {
                SealIndexedElementArray(ctx->vertices, TRUE);
                ctx->pos.x = a1->pos.x;
                ctx->pos.y = a1->pos.y;
                ctx->pos.z = a1->pos.z;
                ctx->node = actor;
                ctx->radius = radius;
                a1->flags |= 0x40;
                a0->decalCount++;
                return 1;
            }

            FreeIndexedElementArray(ctx->vertices);
            ctx->vertices = NULL;
        }
    }

    return 0;
}
