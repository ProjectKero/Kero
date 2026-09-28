#include <dolphin/types.h>
#include "game/ComputeDistanceHelpers.h"
#include "game/ResolveCircleOverlapXZ.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

 /* still undecompiled: 3D distance sqrt(x^2+y^2+z^2) via rsqrte+Newton-Raphson refine, then *lenSq to recover sqrt */
extern const f32 kSegmentIntersectZero;

/* delta = a - b (paired-single, x/y then z/pad - same idiom as
 * ComputeVec4Delta in game/fn_80025F50.c). Caller passes a
 * pre-offset pointer for `b` so both reads line up at +0/+8. */
static void ComputeDeltaXZ(register f32 *dst, register void *a, register void *b) {
#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l    f3, 0(a), 0, 0
        psq_l    f0, 0(b), 0, 0
        psq_l    f2, 8(a), 1, 0
        ps_sub   f3, f3, f0
        psq_l    f1, 8(b), 1, 0
        ps_sub   f2, f2, f1
        psq_st   f3, 0(dst), 0, 0
        psq_st   f2, 8(dst), 1, 0
    }
#endif // clang-format on
}

/* point.xz = candXZ + delta.xz * scale (point.y left untouched) */
static void ApplyPushXZ(register void *point, register void *delta, register f32 scale, register void *candXZ) {
    register f32 py;
#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l    f3, 0(delta), 0, 0
        psq_l    f1, 0(candXZ), 0, 0
        psq_l    f2, 8(delta), 1, 0
        psq_l    f0, 8(candXZ), 1, 0
        lfs      py, 4(point)
        ps_madds0 f3, f3, scale, f1
        ps_madds0 f2, f2, scale, f0
        psq_st   f3, 0(point), 0, 0
        psq_st   f2, 8(point), 1, 0
        stfs     py, 4(point)
    }
#endif // clang-format on
}

/**
 * @note Address: 0x800B44E8
 * @note Size: 0x138
 * @note Match: 98.33% (fuzzy)
 *
 * For each of `count` candidates in `array` (skipping NULL entries, `self`,
 * and any candidate whose own `+0x10` flags word HAS bit 0x20000000 set),
 * tests whether `point`'s Y falls within a band around candidate->0x3c
 * (from candidate->0x3c up to candidate->0x3c + candidate->0x74->0x128),
 * and whether the XZ-plane distance between `point` and candidate (fields
 * at +0x38/+0x40) is less than `candidate->0x74->0x80 + x` - if both
 * hold, pushes `point` away from the candidate along the XZ delta,
 * scaled by the overlap ratio (classic "resolve circle overlap" collision
 * response). Ground-plane only (Y forced to kSegmentIntersectZero/0.0f before the
 * distance call - ComputeDistance3D is a generic 3D-distance helper, every
 * caller in this cluster zeroes Y to get an XZ-only result, matching
 * SegmentIntersect2D/TestPointWithinScaledRadiusOfAabb/TestAabbAgainstFrustum's own ground-plane
 * convention). `x`/`y` are per-call tuning values (push-radius grow and
 * Y-band grow respectively). Void - no return value in the real disasm.
 * Real struct/field names beyond the confirmed offsets are unconfirmed.
 * NonMatching, 17/312 bytes: real logic and control flow fully match
 * (confirmed via full instruction diff, including branch shapes for
 * every comparison) - the sole residual is `x`/`y` landing in f29/f30
 * instead of retail's f30/f31 (a non-volatile FP register-numbering
 * tie-break, same class as SegmentIntersect2D's/TestAabbAgainstFrustum's own
 * documented cases; declaration-order swaps that fixed those didn't move
 * this one). Re-confirmed via a real decomp-permuter run (base score 3155,
 * 10,285 iterations, -j 20, genetic mode - the earlier "tooling snag" no
 * longer applies now that permuter_new.py auto-wraps this file's asm{}
 * blocks): the ONLY score improvement found (2725, discovered 7 times
 * independently) is a broken candidate that deletes `lo = *(f32*)(cand+0x3c);`
 * and inlines the read into the `if` condition, leaving the later
 * `hi = lo + ...` read an uninitialized `lo` - confirmed broken by
 * inspection, not landed. The real gap is a 3-way cyclic rotation among
 * x/y/pushFactor's non-volatile FPR assignment (retail: x=f30, y=f31,
 * pushFactor=f29; ours: x=f29, y=f30, pushFactor=f31) - a coordinated
 * multi-site register reassignment that random/genetic single-statement
 * mutation can't reach; a genuine plateau, not a tooling gap.
 */
void ResolveCircleOverlapXZ(s32 count, void *array, f32 x, f32 y, void *self, void *point) {
    void **arr = (void **) array;
    u8 *pt = (u8 *) point;
    s32 i;

    for (i = 0; i < count; i++) {
        u8 *cand = (u8 *) arr[i];
        u8 *nested;
        f32 pushFactor;
        f32 delta[3] __attribute__((aligned(8)));
        f32 dist;
        f32 py, lo, hi, combined;

        if (cand == NULL) {
            continue;
        }
        if (cand == (u8 *) self) {
            continue;
        }
        if ((*(u32 *) (cand + 0x10) & 0x20000000) != 0) {
            continue;
        }

        py = *(f32 *) (pt + 4);
        lo = *(f32 *) (cand + 0x3c);
        nested = *(u8 **) (cand + 0x74);
        if (py + y > lo) {
            hi = lo + *(f32 *) (nested + 0x128);
            if (py < hi) {
                ComputeDeltaXZ(delta, pt, cand + 0x38);
                delta[1] = kSegmentIntersectZero;

                dist = ComputeDistance3D(delta);

                combined = *(f32 *) (nested + 0x80) + x;
                if (dist < combined) {
                    pushFactor = combined / dist;

                    ApplyPushXZ(pt, delta, pushFactor, cand + 0x38);
                }
            }
        }
    }
}
