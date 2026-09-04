#include <dolphin/types.h>

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 kSegmentIntersectEpsilon;
extern const f32 kSegmentIntersectZero;
extern const f32 kSegmentIntersectOne;

/**
 * @note Address: 0x800B5A94
 * @note Size: 0xC0
 *
 * Real signature is 4 raw pointers (m2c only traced 2 - its own ps_*
 * M2C_ERROR placeholders hid the r4/r5 uses): `(a, b, c, out)`, each `a`/
 * `b`/`c` a 2-float (x,z-style) pair. Computes a 2x2 determinant of `a`
 * and `c` (a real cross-product/parallel-direction test) and bails
 * (returns 0) if it's outside a `[kSegmentIntersectEpsilon, kSegmentIntersectZero]`-shaped
 * band; otherwise computes a second determinant of `a` and `b` plus a
 * fixed field at `a+0xC`, divides by the first determinant, checks the
 * ratio isn't exactly on either of 2 more threshold constants
 * (`kSegmentIntersectZero`/`kSegmentIntersectOne` again), and - only if the 4th pointer is
 * non-NULL - writes an interpolated 2-float point into it via
 * `c + t*b`-style paired-single multiply-adds. Reads as a classic 2D
 * ray/line-segment-vs-line intersection test with an optional output
 * point. Hand-transcribed directly from disasm (real Gekko paired-single
 * determinant/interp math m2c can't decode - see kero_ps_math_asm_blocks
 * memory) as several separate scoped asm{} blocks, one per sda21 constant
 * used after a branch, matching this project's established convention for
 * avoiding MWCC hoisting a later constant's address materialization
 * across an earlier branch (see game/Vec3NormalizeH.c's own comment for
 * the same gotcha). TRUE 100% match. Real struct/field names and the
 * exact geometric role of each argument are unconfirmed; `Maybe`-prefixed
 * pending a caller found.
 */
s32 MaybeSegmentIntersect2D(register void *a, register void *b, register void *c, register void *out) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7;
    register s32 result;

    {
        register const f32 *pThresh1 = &kSegmentIntersectEpsilon;
#ifdef __MWERKS__ // clang-format off
        ASM {
            psq_l    ps_4, 0(c), 0, 0
            psq_l    ps_3, 0(a), 0, 0
            psq_l    ps_1, 8(c), 1, 0
            ps_mul   ps_4, ps_4, ps_3
            psq_l    ps_2, 8(a), 1, 0
            lfs      ps_0, 0(pThresh1)
            ps_madd  ps_1, ps_1, ps_2, ps_4
            ps_sum0  ps_4, ps_1, ps_4, ps_4
            ps_abs   ps_1, ps_4
            fcmpo    cr0, ps_1, ps_0
            bge      pass_lower_bound
            li       r3, 0
            mr       result, r3
            b        done
        pass_lower_bound:
        }
#endif // clang-format on
    }

    {
        register const f32 *pThresh2 = &kSegmentIntersectZero;
#ifdef __MWERKS__ // clang-format off
        ASM {
            lfs      ps_1, 0(pThresh2)
            fcmpo    cr0, ps_4, ps_1
            ble      pass_upper_bound
            li       r3, 0
            mr       result, r3
            b        done
        pass_upper_bound:
            psq_l    ps_6, 0(b), 0, 0
            psq_l    ps_5, 8(b), 1, 0
            ps_mul   ps_6, ps_6, ps_3
            lfs      ps_0, 0xc(a)
            ps_madd  ps_5, ps_5, ps_2, ps_6
            ps_sum0  ps_6, ps_5, ps_6, ps_6
            fadds    ps_0, ps_0, ps_6
            fneg     ps_0, ps_0
            fdivs    ps_7, ps_0, ps_4
            fcmpo    cr0, ps_7, ps_1
            cror     2, 0, 2
            beq      no_intersection
        }
#endif // clang-format on
    }

    {
        register const f32 *pThresh3 = &kSegmentIntersectOne;
#ifdef __MWERKS__ // clang-format off
        ASM {
            lfs      ps_0, 0(pThresh3)
            fcmpo    cr0, ps_7, ps_0
            cror     2, 1, 2
            bne      have_ratio
        no_intersection:
            li       r3, 0
            mr       result, r3
            b        done
        have_ratio:
            cmplwi   out, 0
            beq      no_output
            psq_l    ps_3, 0(c), 0, 0
            psq_l    ps_1, 0(b), 0, 0
            psq_l    ps_2, 8(c), 1, 0
            psq_l    ps_0, 8(b), 1, 0
            ps_madds0 ps_3, ps_3, ps_7, ps_1
            ps_madds0 ps_2, ps_2, ps_7, ps_0
            psq_st   ps_3, 0(out), 0, 0
            psq_st   ps_2, 8(out), 1, 0
        no_output:
            li       r3, 1
            mr       result, r3
        }
#endif // clang-format on
    }

done:
    return result;
}
