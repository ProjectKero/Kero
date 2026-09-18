#include <dolphin/types.h>

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 kRsqrtNRCoeffs;
extern f32 lbl_8029C898;
extern const f32 kNormalizeEpsilon;
extern const f32 kFloatOne;

/**
 * @note Address: 0x80140E6C
 * @note Size: 0x74
 * @note Match: 100%
 *
 * A 3-float (x,y,z) in-place vector scale routine built on the standard
 * Gekko paired-single fast-inverse-magnitude idiom: computes
 * x*x+y*y+z*z+1 (the "+1" is real, confirmed via disasm - ps_madd's frB
 * operand is f1 with ps1 already holding 1.0 from the single/WD=1 load
 * of z, so this is a homogeneous-coordinate-shaped magnitude, not a
 * plain vec3 length - source data is likely (x,y,z) with an implicit
 * w=1), then a `ps_rsqrte` + one Newton-Raphson refinement step
 * (skipped entirely if the value already equals `lbl_8029C898` exactly -
 * a real .sbss global, always 0.0f at runtime since nothing decompiled
 * writes it, not a compiled literal, so left un-renamed/non-const),
 * then re-inverts and scales (x,y) and z by the result IF it's >=
 * `kNormalizeEpsilon`, else returns without touching the vector. Called
 * from game/DrawItemListSetup.c (as `fn_80140E6C(dir)`, right after
 * `fn_801404E0` builds `dir`) to make the reflection direction unit
 * length before feeding `ComputeReflectionGate`/`ComputeReflectionVectors`.
 * Hand-transcribed directly from disasm (real Gekko paired-single SIMD
 * incl. `ps_rsqrte`/`ps_nmsub`/`ps_cmpo0`, m2c can't decode any of it -
 * see kero_ps_math_asm_blocks memory), not derived - `register f32 ps_N`
 * locals let MWCC's own allocator pick the physical f-regs, and the 4
 * sda21-relative constants are referenced via `register f32 *` C locals
 * (letting the compiler pick its own addressing for them, same as any
 * other pointer operand in this project's asm-block idiom - dolphin/gx/
 * GXTransform.c). Real values confirmed via direct retail .sdata/.sdata2
 * byte reads: kRsqrtNRCoeffs is the real {3.0f, 0.5f} pair used by the
 * classic paired-single Newton-Raphson rsqrt refinement
 * y1 = y0 * 0.5*(3 - x*y0^2), kNormalizeEpsilon = 1.0e-7f (a near-zero
 * magnitude floor), and kFloatOne = 1.0f (the fdivs numerator, matching
 * Mtx44Identity.c's own confirmation of the same shared constant).
 */
void fn_80140E6C(register void *dir) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4;
    register const f32 *pNRCoef = &kRsqrtNRCoeffs;
    register f32 *pThresh1 = &lbl_8029C898;

#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l     ps_1, 0(dir), 0, 0
        psq_l     ps_3, 8(dir), 1, 0
        ps_mul    ps_1, ps_1, ps_1
        psq_l     ps_0, 0(pNRCoef), 0, 0
        ps_madd   ps_3, ps_3, ps_3, ps_1
        ps_sum0.  ps_1, ps_3, ps_1, ps_1
        lfs       ps_3, 0(pThresh1)
        ps_cmpo0  cr0, ps_3, ps_1
        beq       skip_rsqrt
        ps_rsqrte ps_3, ps_1
        fmuls     ps_2, ps_3, ps_1
        ps_nmsub  ps_2, ps_2, ps_3, ps_0
        ps_muls1  ps_3, ps_3, ps_0
        fmuls     ps_3, ps_3, ps_2
        fmuls     ps_1, ps_1, ps_3
skip_rsqrt:
    }
#endif // clang-format on

    {
        register const f32 *pThresh2 = &kNormalizeEpsilon;
#ifdef __MWERKS__ // clang-format off
        ASM {
            lfs      ps_0, 0(pThresh2)
            fcmpo    cr0, ps_1, ps_0
            cror     2, 1, 2
            bnelr
        }
#endif // clang-format on
    }

    {
        register const f32 *pOne = &kFloatOne;
#ifdef __MWERKS__ // clang-format off
        ASM {
            lfs       ps_0, 0(pOne)
            psq_l     ps_2, 0(dir), 0, 0
            fdivs     ps_4, ps_0, ps_1
            psq_l     ps_0, 8(dir), 1, 0
            ps_muls0  ps_2, ps_2, ps_4
            ps_muls0  ps_0, ps_0, ps_4
            psq_st    ps_2, 0(dir), 0, 0
            psq_st    ps_0, 8(dir), 1, 0
        }
#endif // clang-format on
    }
}
