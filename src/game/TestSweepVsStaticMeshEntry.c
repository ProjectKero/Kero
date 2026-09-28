#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/TransformPoints.h"
#include "game/TestSweepVsFaceWithComputedNormal.h"
#include "game/BlendVertexSkinningWeights.h"
#include "game/RenderSlotAnim.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/SweepQueryContext.h"
#include "game/AlignedMtx44.h"

extern Vec lbl_80268D40[]; /* see game/TestSweepVsSkinnedMeshEntry.c's own comment - real
 * type confirmed via game/BlendVertexSkinningWeights.c's own decompilation. */

/**
 * @note Address: 0x800B2DB8
 * @note Size: 0x1BC
 * @note Match: 83.62% (fuzzy)
 *
 * Part of the same previously-unclaimed 33-function cluster. Exact
 * structural twin of game/TestSweepVsSkinnedMeshEntry.c - same `a`/`b`/`entry` signature,
 * same entry array-of-record-pointers iteration, same BlendVertexSkinningWeights-or-
 * direct `arrBase`/bounds resolution - but here the 6-float bounds buffer
 * is used for a plain, clean per-axis AABB overlap test (6 independent
 * reject checks: `x+m < b0`, `x-m > b3`, `y+m < b1`, `y-m > b4`,
 * `z+m < b2`, `z-m > b5`) rather than TestSweepVsSkinnedMeshEntry.c's unusual corner-
 * clipped short-circuit test. Confirms that odd shape in TestSweepVsSkinnedMeshEntry.c is
 * real (not a disasm misread) since this sibling, sharing every other
 * byte-for-byte structural detail, uses the straightforward version.
 *
 * NonMatching (raw_bytes_match: retail 444 bytes vs our 440, 67/118
 * instructions differ): TestSweepVsFaceWithComputedNormal and PoseRenderSlotSkeleton are not independently
 * landed, and BlendVertexSkinningWeights (now landed, see game/BlendVertexSkinningWeights.c) is a
 * plain-scalar-C rewrite of dense paired-single SIMD rather than a
 * byte-match, so no byte-match was attempted here either. Real logic and
 * control flow confirmed correct via full instruction cross-check against
 * ground-truth disasm. Same 2 residuals as game/TestSweepVsSkinnedMeshEntry.c: retail
 * hoists a raw walking pointer for `entry`'s record array once before the
 * loop instead of re-deriving it from an index each iteration, and
 * `a`/`b`/`entry` land in different non-volatile registers (r26/r24/r27
 * there vs r26/r25/r24 here) - both register/loop-shape tie-breaks, not
 * logic gaps. Also same residual as game/TestSweepVsSkinnedMeshEntry.c: the 6-float
 * bounds buffer is never written on the `self->8 == 0` path - reproduced
 * as a plain uninitialized local to match retail's real behavior. A
 * decomp-permuter run (~5300 iterations, -j 8, GC/2.7 + `-use_lmw_stmw
 * on`) found an improved-but-nonzero score (1015 vs base 1540) without
 * reaching an exact match - a real, not-yet-closed residual, not
 * confirmed unfixable given the run length.
 */
s32 TestSweepVsStaticMeshEntry(void *a, void *b, void *entry) {
    SweepQueryContext *ctx = (SweepQueryContext *) a;
    u8 *e = (u8 *) entry;
    AlignedMtx44 mtx;
    f32 bounds[6];
    void **rec;
    u16 count;
    s32 i;

    BuildNodeWorldToLocalMtx(mtx.m, b);
    TransformPoints(mtx.m, ctx->transformedPoints, ctx->srcPoints, 2);
    PoseRenderSlotSkeleton(b, FALSE);

    count = *(u16 *) (e + 2);
    rec = (void **) (e + 4);

    for (i = 0; i < count; i++, rec++) {
        u8 *record = (u8 *) *rec;

        if (*(u8 *) (record + 0xc) & 1) {
            u8 *self = record + 0x20;
            void *arrBase;
            u16 *cur;
            s32 j;

            if (*(u16 *) (self + 8) != 0) {
                arrBase = lbl_80268D40;
                BlendVertexSkinningWeights((SkinnedMeshEntry *) self, bounds, lbl_80268D40);
                cur = (u16 *) (self + *(u16 *) self * 0xc + *(u16 *) (self + 8) + 0x10);
            } else {
                arrBase = self + 0x10;
                cur = (u16 *) (self + *(u16 *) self * 0xc + *(u16 *) (self + 2) * 0xc + 0x10);
            }

            {
                f32 x = ctx->transformedPoints[0].x;
                f32 y = ctx->transformedPoints[0].y;
                f32 z = ctx->transformedPoints[0].z;
                f32 m = ctx->threshold;

                if (!((x + m) < bounds[0]) && !((x - m) > bounds[3]) &&
                    !((y + m) < bounds[1]) && !((y - m) > bounds[4]) &&
                    !((z + m) < bounds[2]) && !((z - m) > bounds[5])) {
                    for (j = 0; j < *(u16 *) (self + 4); j++) {
                        if (TestSweepVsFaceWithComputedNormal(a, cur, arrBase) != 0) {
                            return 1;
                        }
                        cur = &cur[cur[0] + 1];
                    }
                }
            }
        }
    }

    return 0;
}
