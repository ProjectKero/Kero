#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/TransformPoints.h"
#include "game/TestSweepVsFaceWithComputedNormal.h"
#include "game/BlendVertexSkinningWeights.h"
#include "game/RenderSlotAnim.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/SweepQueryContext.h"
#include "game/AlignedMtx44.h"
#include "game/TestSweepVsSkinnedMeshEntry.h"

extern Vec lbl_80268D40[]; /* skinned-vertex scratch output buffer BlendVertexSkinningWeights
 * fills, real type confirmed via that function's own decompilation -
 * NOT a "shared lookup table" as this file previously guessed before
 * BlendVertexSkinningWeights was decompiled. */

/* game/TestSweepVsFaceWithComputedNormal.c - tests `a` against the face `cur` describes, using
 * `arrBase`'s 0xc-stride record array for the face's vertex positions. */

/**
 * @note Address: 0x800B2928
 * @note Size: 0x1C4
 * @note Match: 78.5% (fuzzy)
 *
 * Part of the same previously-unclaimed 33-function cluster (see
 * game/SegmentHitsPlane.c). Shares `a`'s struct layout and the
 * BuildNodeWorldToLocalMtx/TransformPoints call pair with game/TestSweepVsFaceMesh.c/TestSweepVsFacePlaneAndPolygonAlt.c
 * (`a->0x4` = a margin/radius float, `a->0x28` = 2 input points transformed
 * by `b`'s orientation into `a->0xb8`/`a->0xc4`), but here `entry` is always
 * caller-resolved (never NULL-looked-up like TestSweepVsFaceMesh.c's own `entryIn`).
 *
 * `entry` is a small header: u16 count @+2, array of u16-count `record`
 * pointers @+4 (4-byte stride). For each record whose `+0xc` flag byte has
 * bit 0 set, `self` = record+0x20 (fields, now confirmed via
 * game/BlendVertexSkinningWeights.c's own decompilation: u16 @0 = skin-point count N,
 * Vec[N] @0x10 = rest-pose local positions, u16 @8 = byte length of the
 * variable-length blend-weight stream that follows the point array -
 * doubling as the nonzero flag selecting which branch below runs). If
 * `self->8` is nonzero, BlendVertexSkinningWeights skins `self`'s N points (weighted
 * multi-bone blend, see that file's own comment) into `lbl_80268D40`
 * (confirmed real type `Vec[]`, NOT a lookup table - this file's own
 * previous guess before BlendVertexSkinningWeights was decompiled) and computes their
 * AABB into a local 6-float buffer (min/max-ish per axis); `arrBase`
 * becomes `lbl_80268D40`'s address, i.e. the just-skinned points. Otherwise
 * `arrBase` = self+0x10 (the raw rest-pose Vec[] itself, used unskinned)
 * and the bounds buffer is left holding whatever BlendVertexSkinningWeights last wrote on
 * an earlier iteration (see note below).
 *
 * The 6-float bounds buffer is then used for an unusual short-circuit
 * overlap test against `a`'s transformed/margin-expanded position - not a
 * clean per-axis AABB test: reject if (x+m < b0), or ((x-m > b3) AND
 * (y+m < b1)), or ((y-m > b4) AND (z+m < b2)), or (z-m > b5). This exact
 * branch shape (skip the next axis' lower-bound check entirely unless the
 * previous axis' upper bound was exceeded) is confirmed via full
 * instruction cross-check against ground-truth disasm, not a plain source
 * cascade our compile reproduces automatically - see residual note.
 *
 * On overlap, walks `self`'s inner record count calling TestSweepVsFaceWithComputedNormal(a, cur,
 * arrBase) per sub-record (cur is a u16-length-prefixed array, same
 * length-prefixed stepping idiom as TestSweepVsFacePlaneAndPolygon.c/TestSweepVsFacePlaneAndPolygonAlt.c), returning
 * 1 on the first hit. Returns 0 if every entry/record/sub-record fails.
 *
 * NonMatching (raw_bytes_match: ~77 real diffs, retail 452 bytes vs our 440):
 * TestSweepVsFaceWithComputedNormal and PoseRenderSlotSkeleton are not independently landed (real logic here
 * calls into them as opaque externs only), and BlendVertexSkinningWeights (now landed,
 * see game/BlendVertexSkinningWeights.c) is itself a plain-scalar-C rewrite of dense
 * paired-single SIMD rather than a byte-match, so no byte-match was
 * attempted here either. Control flow and every field offset are fully
 * confirmed correct via full instruction cross-check against ground-truth
 * disasm.
 * Two real residuals even in isolation: (1) retail hoists `entry`'s count
 * field and a raw walking pointer (`entry+4`, +=4 per iteration) once
 * before the loop and keeps them live in r30/r31 for its whole duration,
 * while this compile re-fetches the count from memory every iteration and
 * still uses a `void **` index instead of a pure incrementing walk -
 * tried an explicit `rec++` walk with no effect, a real MWCC register-
 * pressure/loop-shape gap, not chased further given the size of the
 * remaining unclaimed cluster. (2) `a`/`b`/`entry` land in different
 * non-volatile registers than retail (r26/r25/r24 there vs r26/r24/r27
 * here) - a register-numbering tie-break of the same class documented in
 * kero_return_type_register_perturbation, not a logic gap. One real
 * residual even in isolation: ground-truth disasm shows the 6-float bounds
 * buffer read (in the overlap test) is NEVER written on the `self->8 == 0`
 * path - retail relies on it still holding a prior iteration's BlendVertexSkinningWeights
 * output (or, on a first iteration whose first qualifying record takes
 * this path, genuinely uninitialized stack). Reproduced as a plain
 * uninitialized local to match retail's real (likely latent) behavior
 * rather than inventing a fabricated default. A decomp-permuter run
 * (~2800+ iterations, -j 8, GC/2.7 + `-use_lmw_stmw on`) found an
 * improved-but-nonzero score (1575 vs base 2005) without reaching an
 * exact match - a real, not-yet-closed residual, not confirmed
 * unfixable given the run length.
 */
s32 TestSweepVsSkinnedMeshEntry(SweepQueryContext *ctx, Actor *b, ParsedBlobHeader *entry) {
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

                if (!((x + m) < bounds[0]) &&
                    (!((x - m) > bounds[3]) || !((y + m) < bounds[1])) &&
                    (!((y - m) > bounds[4]) || !((z + m) < bounds[2])) &&
                    !((z - m) > bounds[5])) {
                    for (j = 0; j < *(u16 *) (self + 4); j++) {
                        if (TestSweepVsFaceWithComputedNormal(ctx, cur, arrBase) != 0) {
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
