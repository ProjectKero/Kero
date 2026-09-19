#include <dolphin/types.h>
#include "game/TransformPoints.h"
#include "game/TestSweepVsFacePlaneAndPolygonAlt.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/ActorManager.h"
#include "game/SweepQueryContext.h"
#include "game/AlignedMtx44.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* game/TestSweepVsFacePlaneAndPolygonAlt.c, now decompiled - note its own 2nd/4th params are
 * the vertex-list header and face normal respectively, i.e. `cur`/`node`
 * play SWAPPED roles here versus AccumulateSweepAgainstFaceRecordList.c's call into TestSweepVsFacePlaneAndPolygon. */

/* 8-byte-stride table at g_actorManager->unk4c; reading `+8` off a given
 * index actually lands on the NEXT slot's own first field - same
 * struct-array-subscript trick as AccumulateSweepAgainstFaceRecordList.c/TestPointWithinScaledRadiusOfAabb.c. */
typedef struct {
    s32 field0;
    u8 pad[4];
} TableEntry8;

/* delta = a - b (paired-single, x/y then z/pad - same idiom as
 * ResolveCircleOverlapXZ.c's own MaybeComputeDeltaXZ). Register load order matches
 * retail's own inlined sequence exactly (f3/f1 for the xy pair, f2/f0
 * for the z pair). */
static void MaybeComputeDelta(register f32 *dst, register void *a, register void *b) {
#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l    f3, 0(a), 0, 0
        psq_l    f1, 0(b), 0, 0
        psq_l    f2, 8(a), 1, 0
        psq_l    f0, 8(b), 1, 0
        ps_sub   f3, f3, f1
        ps_sub   f2, f2, f0
        psq_st   f3, 0(dst), 0, 0
        psq_st   f2, 8(dst), 1, 0
    }
#endif // clang-format on
}

/**
 * @note Address: 0x800B3C44
 * @note Size: 0x108
 * @note Match: 100% (fuzzy)
 *
 * Sibling of game/AccumulateSweepAgainstFaceRecordList.c - same per-level variable-length-record
 * iteration idiom (entry->0x20/0x22/0x24 start/span/count into
 * entry+0x30's 0xc-stride array, length-prefixed sub-stepping), but
 * calls the still-undecompiled TestSweepVsFacePlaneAndPolygonAlt per record instead of
 * TestSweepVsFacePlaneAndPolygon, and returns as soon as any record matches (no
 * accumulation pass). If `entryIn` is NULL, looks it up from `b`'s own
 * `+0x14` u16 index into g_actorManager's `+0x4c` table (same table/
 * indexing trick as AccumulateSweepAgainstFaceRecordList.c/TestPointWithinScaledRadiusOfAabb.c) - otherwise uses it
 * directly, so callers can either pass a resolved entry or let this
 * function resolve one from a record. Builds an orientation matrix from
 * `b` via BuildNodeWorldToLocalMtx, transforms `ctx->srcPoints[2]` into
 * `ctx->transformedPoints[2]` via the confirmed 4-arg TransformPoints,
 * then stores their delta (transformedPoints[1] - transformedPoints[0])
 * into `ctx->delta` - the same real `SweepQueryContext` (see
 * include/game/SweepQueryContext.h) every other consumer in this
 * cluster shares; `a` here is built the same way by an as-yet-
 * unidentified caller. Matching (verified via elfutil.py rawdiff: obj vs
 * src IDENTICAL) - converting the raw offset casts to real
 * `SweepQueryContext*` field access reproduces the exact same bytes,
 * confirmed 2026-09-19, PROVIDED the parameter itself is retyped
 * directly (`SweepQueryContext *ctx`) rather than kept as `void*` with a
 * separate `u8*` alias local - the alias costs a real extra `mr`
 * register copy retail doesn't have (see the register-tiebreak skill's
 * own parameter-vs-local retype lever). Fixed 2026-09-04 from a genuine 36-diff/4-byte-short
 * residual (target 264 bytes, base 260) via two real source-shape
 * changes, not a register-tie-break perturbation: (1) `node`/`cur` are
 * computed from one shared `tmp = arrBase + start*0xc` temporary (`node
 * = tmp; cur = tmp + span*0xc;`) instead of `cur` being computed from
 * `node` directly - retail keeps the pre-`node` sum alive in its own
 * register and copies it into `node`'s register with an extra `mr`,
 * which is exactly the missing instruction/4 bytes; (2) the loop is a
 * `while` with `i++` written as its own statement between `node += 0xc`
 * and `cur += ...` (not a `for`'s implicit increment), matching
 * retail's real relative order of those two independent updates.
 * Once the codegen shape matched, the remaining register-permutation
 * diffs (entry/i/cur/node all sharing r26-r30 in a different order)
 * resolved by reordering the local declarations to `node, cur, arrBase,
 * i, entry` - MWCC assigns saved registers r26-r31 by first-use scan
 * order over that list, and this ordering happens to reproduce retail's
 * exact assignment (arrBase=r28 was already stable across every
 * permutation tried; entry/i/cur/node were not).
 */
s32 fn_800B3C44(SweepQueryContext *ctx, void *b, void *entryIn) {
    u8 *b1 = (u8 *) b;
    u8 *node, *cur, *arrBase;
    s32 i;
    u8 *entry = (u8 *) entryIn;
    AlignedMtx44 mtx;

    if (entry == NULL) {
        TableEntry8 *table = (TableEntry8 *) g_actorManager->shapeTable;
        u16 idx = *(u16 *) (b1 + 0x14);
        entry = (u8 *) (void *) (s32) table[idx + 1].field0;
    }

    BuildNodeWorldToLocalMtx(mtx.m, b1);
    TransformPoints(mtx.m, ctx->transformedPoints, ctx->srcPoints, 2);

    MaybeComputeDelta((f32 *) &ctx->delta, &ctx->transformedPoints[1], &ctx->transformedPoints[0]);

    arrBase = entry + 0x30;
    {
        u8 *tmp = arrBase + *(u16 *) (entry + 0x20) * 0xc;
        node = tmp;
        cur = tmp + *(u16 *) (entry + 0x22) * 0xc;
    }

    i = 0;
    while (i < *(u16 *) (entry + 0x24)) {
        u16 len;

        if (TestSweepVsFacePlaneAndPolygonAlt(ctx, cur, arrBase, node) != 0) {
            return 1;
        }

        len = *(u16 *) cur;
        node += 0xc;
        i++;
        cur += (len + 1) * 2;
    }

    return 0;
}
