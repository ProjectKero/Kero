#include <dolphin/types.h>
#include "game/SharedConstants.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* 6 half-space planes, each {normal[3], dist}; normals are fixed .data
 * constants, only `dist` gets patched per-call below - same convention
 * as lbl_8024FDA0/MaybeTestAabbAgainstFrustum.c but a DIFFERENT array (opposite sign
 * per axis from lbl_8024FDA0's own patches - a different, presumably
 * inverse-facing plane set). Shared scratch, not owned by any one file
 * - see MaybeTestAabbAgainstFrustum.c's own comment for why this stays an untyped
 * extern rather than claiming an Object(). */
typedef struct {
    f32 normal[3];
    f32 dist;
} CullPlane;

extern CullPlane lbl_8024FE70[6];
extern const f32 kSegmentIntersectEpsilon;
extern const f32 kSegmentIntersectZero;

/**
 * @note Address: 0x800B27CC
 * @note Size: 0x158
 * @note Match: 94.36% (fuzzy)
 *
 * `a`'s own AABB (max/min at the same +0x20../+0x34 layout as
 * MaybeTestAabbAgainstFrustum.c/TestPointInsideConvexFaceRegion.c/MergeAabbTreeRecursive.c) patches lbl_8024FE70's 6
 * plane distances (opposite sign per axis from MaybeTestAabbAgainstFrustum.c's own
 * lbl_8024FDA0 patches). Then runs a classic Liang-Barsky-style
 * parametric segment-vs-convex-polyhedron clip of the line from `b` to
 * `c` against all 6 planes: for each plane, computes the segment's
 * direction (`c`-`b`) dotted with the plane normal (denominator) and
 * `b`'s own signed distance from the plane (numerator, `dist +
 * dot(b,normal)`); a near-zero denominator (segment parallel to the
 * plane, |denom| < kSegmentIntersectEpsilon) returns 0 immediately if `b` is
 * already outside (numerator > kSegmentIntersectZero); otherwise computes
 * t = -numerator/denom and narrows a running [near,far] parametric
 * interval (seeded from lbl_8029ED58/lbl_8029ED5C), returning 0
 * immediately if any plane would make the interval empty. After all 6
 * planes: returns 1 if near >= kSegmentIntersectZero, else returns whether
 * far < lbl_8029ED5C (the disasm's own real final comparison, re-using
 * the same constant `far` was originally seeded from - not a
 * simplification). Sibling of SegmentIntersect2D.c (same cluster,
 * same paired-single "asm block per sda21 constant" gotcha - see
 * kero_ps_math_asm_blocks memory) but 3D and against a real 6-plane
 * bounding volume rather than a single 2D determinant test.
 *
 * Two hand-transcription gotchas found while landing this, both now
 * documented for reuse: (1) a local scratch buffer passed to `psq_l`/
 * `psq_st` inside an asm block must be a `register f32 *` pointing at a
 * plain (non-register) backing array, NOT a `register f32 arr[]`
 * itself - using the array directly ICEs MWCC's inline assembler
 * (InlineAsmPPC.c:4196); (2) a small-data global's address must get its
 * OWN single-use `register f32 *pXxx = &lbl_X;` right before its one
 * `lfs`/`stfs` (MWCC then folds it into one `R_PPC_EMB_SDA21`-relocated
 * instruction with no separate address-compute - reusing one pointer
 * across multiple sites, or computing a non-small-data array's full
 * address into a plain `register T *` C variable instead of raw
 * `lis/addi @ha/@l` text, both leave a real extra instruction retail
 * doesn't have).
 *
 * NonMatching, tiny residual (338/344 bytes - only 6 real diffs, all
 * relocation-only, no byte-count/length difference): MWCC's inline
 * assembler schedules the two loop-invariant `lbl_8029ED58`/
 * `lbl_8029ED5C` seed loads (`near`/`far`) earlier/later respectively
 * than written, even across separate asm{} blocks (confirmed by
 * splitting each into its own block, which made no difference) - this
 * is NOT the same "hoist across a branch" hazard as
 * SegmentIntersect2D.c (there's no branch between these two loads
 * here) but some other MWCC scheduling heuristic for long-lived
 * register-pinned values; the sibling `kSegmentIntersectEpsilon` seed 2 lines later
 * does NOT get moved, so it isn't a blanket "hoist all loop-invariant
 * sda21 loads" rule either. Every actual comparison, branch, and
 * arithmetic op is byte-identical; only these 2 loads' relative
 * position swapped. Not chased further - real logic and structure are
 * fully confirmed correct via the instruction-level diff. Real
 * struct/field names beyond the confirmed offsets are unconfirmed; no
 * caller found yet. Hand-transcribed directly from disasm (real Gekko
 * paired-single dot-product math m2c can't decode).
 */
s32 ClipSegmentAgainstAabbPlanes(register void *a, register void *b, register void *c) {
    f32 deltaBuf[4] __attribute__((aligned(8)));
    register f32 *delta = deltaBuf;
    register s32 result;

    {
#ifdef __MWERKS__ // clang-format off
        ASM {
            lis      r6, lbl_8024FE70@ha
            addi     r6, r6, lbl_8024FE70@l
            li       r0, 6
            psq_l    f2, 0(c), 0, 0
            psq_l    f0, 0(b), 0, 0
            psq_l    f3, 8(c), 1, 0
            ps_sub   f2, f2, f0
            psq_l    f1, 8(b), 1, 0
            lfs      f0, 0x20(a)
            ps_sub   f3, f3, f1
        }
#endif // clang-format on
        {
            register const f32 *pED58 = &lbl_8029ED58;
#ifdef __MWERKS__ // clang-format off
            ASM {
                lfs      f6, 0(pED58)
                stfs     f0, 0xc(r6)
            }
#endif // clang-format on
        }
        {
            register const f32 *pED5C = &lbl_8029ED5C;
#ifdef __MWERKS__ // clang-format off
            ASM {
                lfs      f7, 0(pED5C)
                lfs      f0, 0x34(a)
                psq_st   f2, 0(delta), 0, 0
                fneg     f0, f0
            }
#endif // clang-format on
        }
        {
            register const f32 *pED60 = &kSegmentIntersectEpsilon;
#ifdef __MWERKS__ // clang-format off
            ASM {
                lfs      f2, 0(pED60)
                psq_st   f3, 8(delta), 1, 0
                stfs     f0, 0x1c(r6)
            }
#endif // clang-format on
        }
#ifdef __MWERKS__ // clang-format off
        ASM {
            lfs      f0, 0x2c(a)
            fneg     f0, f0
            stfs     f0, 0x2c(r6)
            lfs      f0, 0x28(a)
            stfs     f0, 0x3c(r6)
            lfs      f0, 0x30(a)
            fneg     f0, f0
            stfs     f0, 0x4c(r6)
            lfs      f0, 0x24(a)
            stfs     f0, 0x5c(r6)
            mtctr    r0
        loop_top:
            psq_l    f4, 0(delta), 0, 0
            psq_l    f1, 0(r6), 0, 0
            psq_l    f5, 0(b), 0, 0
            ps_mul   f4, f4, f1
            psq_l    f3, 8(delta), 1, 0
            psq_l    f0, 8(r6), 1, 0
            ps_mul   f5, f5, f1
            psq_l    f1, 8(b), 1, 0
            ps_madd  f3, f3, f0, f4
            ps_madd  f1, f1, f0, f5
            lfs      f0, 0xc(r6)
            ps_sum0  f4, f3, f4, f4
            ps_sum0  f5, f1, f5, f5
            ps_abs   f1, f4
            fadds    f3, f0, f5
            fcmpo    cr0, f1, f2
            bge      not_parallel
        }
#endif // clang-format on
        {
            register const f32 *pED64a = &kSegmentIntersectZero;
#ifdef __MWERKS__ // clang-format off
            ASM {
                lfs      f0, 0(pED64a)
                fcmpo    cr0, f3, f0
                ble      loop_continue
                li       r3, 0
                mr       result, r3
                b        done
            }
#endif // clang-format on
        }
#ifdef __MWERKS__ // clang-format off
        ASM {
        not_parallel:
            fneg     f1, f3
        }
#endif // clang-format on
        {
            register const f32 *pED64b = &kSegmentIntersectZero;
#ifdef __MWERKS__ // clang-format off
            ASM {
                lfs      f0, 0(pED64b)
                fcmpo    cr0, f4, f0
                fdivs    f0, f1, f4
                bge      denom_nonneg
                fcmpo    cr0, f0, f7
                ble      check_near
                li       r3, 0
                mr       result, r3
                b        done
            check_near:
                fcmpo    cr0, f0, f6
                ble      loop_continue
                fmr      f6, f0
                b        loop_continue
            denom_nonneg:
                fcmpo    cr0, f0, f6
                bge      check_far
                li       r3, 0
                mr       result, r3
                b        done
            check_far:
                fcmpo    cr0, f0, f7
                bge      loop_continue
                fmr      f7, f0
            loop_continue:
                addi     r6, r6, 0x10
                bdnz     loop_top
            }
#endif // clang-format on
        }
        {
            register const f32 *pED64c = &kSegmentIntersectZero;
#ifdef __MWERKS__ // clang-format off
            ASM {
                lfs      f0, 0(pED64c)
                fcmpo    cr0, f6, f0
                cror     2, 1, 2
                bne      check_far_final
                li       r3, 1
                mr       result, r3
                b        done
            }
#endif // clang-format on
        }
        {
            register const f32 *pED5Cb = &lbl_8029ED5C;
#ifdef __MWERKS__ // clang-format off
            ASM {
            check_far_final:
                lfs      f0, 0(pED5Cb)
                fcmpo    cr0, f7, f0
                mfcr     r0
                srwi     r3, r0, 31
                mr       result, r3
            }
#endif // clang-format on
        }
    }
done:
    return result;
}
