#include <dolphin/types.h>

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 kRsqrtNRCoeffs; /* real {3.0f, 0.5f} pair, see game/Vec3NormalizeH.c */
extern const f32 kDegToRadAngle0x80;

/**
 * @note Address: 0x80058320
 * @note Size: 0xA0
 * @note Match: 69.7% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap, called by
 * game/ForwardSpawnEffectParams.c's own OpForwardSpawnEffectParams.
 * Computes a normalized 2D direction from `a`'s own position
 * (+0x38/+0x40) toward (b, c) via a real 3-iteration Newton-Raphson-
 * refined inverse-sqrt (same `kRsqrtNRCoeffs` {3.0f, 0.5f} pair as
 * game/fn_80035650.c's own RefineSqrt3/game/ComputeNormalizedXZDelta.c -
 * this variant stops one step earlier, returning the raw reciprocal
 * instead of multiplying back by the input to get a plain sqrt),
 * converts `e` (degrees) to radians, and appends a new entry
 * `{-dirA, dirB, d, angle}` into a ring buffer at `a`'s own +0x74
 * pointer (16-byte-stride array starting at +0x1C, cursor byte at
 * +0x23), then advances the cursor. Real Gekko paired-single SIMD,
 * hand-transcribed directly from disasm.
 *
 * NonMatching, 14 raw diffs, all register/scheduling: the `kRsqrtNRCoeffs`
 * pointer materializes one instruction later than retail, and the
 * `mgr`/`ring`/`idx` pointer-math trio picks different physical registers
 * (entry's own register does match). Same class of gap as game/
 * TransformAndNormalizeVectors.c's own documented residual - an external
 * symbol's `@sda21` relocation is only accepted by this compiler as part
 * of ordinary C-level codegen, never literally inside an `ASM{}` block, so
 * the exact retail schedule can't be forced from source. Logic/values
 * fully correct (all 46 target instructions present in matching order).
 */
void fn_80058320(register s32 a, register f32 b, register f32 c, register f32 d, register f32 e) {
    register f32 angle, y, coefLo, tmp, dirA, dirB, magSq;
    register const f32 *pCoef = &kRsqrtNRCoeffs;
    register u8 *mgr, *entry, *ring;
    register u32 idx;

    coefLo = kDegToRadAngle0x80;
#ifdef __MWERKS__ // clang-format off
    ASM {
        lfs       dirA, 0x40(a)
        lfs       dirB, 0x38(a)
        fneg      angle, e
        fsubs     dirA, c, dirA
        lwz       mgr, 0x74(a)
        fsubs     dirB, b, dirB
        addi      ring, mgr, 0x1c
        fmuls     y, dirA, dirA
        lbz       idx, 0x23(mgr)
        fmuls     angle, coefLo, angle
        psq_l     coefLo, 0(pCoef), 0, 0
        fmadds    magSq, dirB, dirB, y
        slwi      idx, idx, 4
        add       entry, ring, idx
        ps_rsqrte y, magSq
        fmuls     tmp, y, y
        ps_muls1  y, y, coefLo
        fnmsubs   tmp, tmp, magSq, coefLo
        fmuls     y, tmp, y
        fmuls     tmp, y, y
        ps_muls1  y, y, coefLo
        fnmsubs   tmp, tmp, magSq, coefLo
        fmuls     y, tmp, y
        fmuls     tmp, y, y
        ps_muls1  y, y, coefLo
        fnmsubs   tmp, tmp, magSq, coefLo
        fmuls     tmp, tmp, y
        fmuls     dirA, dirA, tmp
        fmuls     dirB, dirB, tmp
        fneg      y, dirA
        stfs      y, 0xc(entry)
        stfs      dirB, 0x10(entry)
        stfs      d, 0x14(entry)
        stfs      angle, 0x18(entry)
        lbz       a, 0x7(ring)
        addi      idx, a, 0x1
        stb       idx, 0x7(ring)
    }
#endif // clang-format on
}
