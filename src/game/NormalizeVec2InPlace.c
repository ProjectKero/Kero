#include <dolphin/types.h>

#include "game/NormalizeVec2InPlace.h"
#include "game/MathConstants.h"

/* Below this length a vector is too small to normalize. */
const f32 kNormalizeVec2Epsilon = 1e-7f;

/**
 * @note Address: 0x80140B1C
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Paired-single (Gekko SIMD) lerp: `dest[i] = a[i] + t * (b[i] - a[i])`
 * for i=0..2 (a real Vec3, not 4 floats - the `+0x8` loads/stores use
 * quantized-load "single" mode, loading/storing only one real float each
 * with a hardware-supplied dummy `1.0` in the unused paired lane).
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C).
 */
void LerpVec3(void *dest, void *a, void *b, f32 t) {
    register void *d = dest;
    register void *ra = a;
    register void *rb = b;
    register f32 rt = t;
    register f32 p0, p1, pa, pb;

    /* FIXME: asm with no C equivalent for non-MWCC builds. */
#ifdef __MWERKS__ // clang-format off
    asm {
        psq_l p0, 0(ra), 0, 0
        psq_l pa, 0(rb), 0, 0
        psq_l p1, 8(ra), 1, 0
        ps_sub pa, pa, p0
        psq_l pb, 8(rb), 1, 0
        ps_sub pb, pb, p1
        ps_madds0 pa, pa, rt, p0
        ps_madds0 pb, pb, rt, p1
        psq_st pa, 0(d), 0, 0
        psq_st pb, 8(d), 1, 0
    }
#endif // clang-format on
}

/**
 * @note Address: 0x80140AC8
 * @note Size: 0x54
 * @note Match: 100%
 *
 * Normalizes a 2-float pair `v` to unit length IN PLACE, using the same
 * homogeneous fast-inverse-sqrt routine as game/
 * ComputeNormalizedDelta/game/Vec3NormalizeH.c (`kRsqrtNRCoeffs`), but for
 * only 2 components (both packed in one `psq_l`/`psq_st` pair) and a distinct
 * "too small" threshold (`kNormalizeVec2Epsilon`, not `kNormalizeEpsilon`).
 * Does nothing if the computed length is below that threshold. Was previously
 * unclaimed, address-contiguous right before this file's own LerpVec3; sole
 * real caller at 0x80137648, itself still fully unclaimed. Gekko
 * paired-single SIMD, hand-transcribed from disasm.
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C). It takes the
 * ps_rsqrte estimate.
 */
void NormalizeVec2InPlace(register f32 *v) {
    register f32 ps0, ps1, ps2, ps3, ps4, ps5;
    register const f32 *pNRCoef = kRsqrtNRCoeffs;
    register const f32 *pThresh = &kNormalizeVec2Epsilon;
    register const f32 *pOne = &kFloatOne;

    /* FIXME: asm with no C equivalent for non-MWCC builds. */
#ifdef __MWERKS__ // clang-format off
    asm {
        psq_l     ps1, 0(v), 0, 0
        psq_l     ps2, 0(pNRCoef), 0, 0
        ps_mul    ps1, ps1, ps1
        lfs       ps0, 0(pThresh)
        ps_sum0   ps1, ps1, ps1, ps1
        ps_rsqrte ps4, ps1
        fmuls     ps3, ps4, ps1
        ps_nmsub  ps3, ps3, ps4, ps2
        ps_muls1  ps4, ps4, ps2
        fmuls     ps4, ps4, ps3
        fmuls     ps1, ps1, ps4
        fcmpo     cr0, ps1, ps0
        cror      2, 1, 2
        bflr      2
        lfs       ps5, 0(pOne)
        psq_l     ps0, 0(v), 0, 0
        fdivs     ps5, ps5, ps1
        ps_muls0  ps0, ps0, ps5
        psq_st    ps0, 0(v), 0, 0
    }
#endif // clang-format on
}
