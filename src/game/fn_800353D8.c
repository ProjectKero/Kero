#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/MathConstants.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif


/* Confirmed empirically (not just by convention): compiling an
 * equivalent plain-C Newton-Raphson refinement, and separately 2
 * independent scalar fmuls, with this project's real cflags
 * (-proc gekko -O4,p -fp_contract on) produces ordinary scalar
 * instructions in both cases - MWCC does NOT auto-synthesize
 * ps_rsqrte/ps_muls1/psq_l from scalar C here. Only this refinement
 * needs a real hand-transcribed asm block; see fn_800353D8's own doc
 * comment below for why the rest of the file doesn't. */
static inline f32 RsqrtNR3(register f32 x) {
    register const f32 *pNRCoef = &kRsqrtNRCoeffs;
    register f32 nr, est, scratch, result;

#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l      nr, 0(pNRCoef), 0, 0
        ps_rsqrte  est, x
        fmuls      scratch, est, est
        ps_muls1   est, est, nr
        fnmsubs    scratch, scratch, x, nr
        fmuls      est, scratch, est
        fmuls      scratch, est, est
        ps_muls1   est, est, nr
        fnmsubs    scratch, scratch, x, nr
        fmuls      est, scratch, est
        fmuls      scratch, est, est
        ps_muls1   est, est, nr
        fnmsubs    scratch, scratch, x, nr
        fmuls      result, scratch, est
    }
#endif // clang-format on
    return result;
}

/**
 * @note Address: 0x800353D8
 * @note Size: 0x9C
 * @note Match: 95.13% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap. A sibling
 * of the already-landed game/SetActorSubStateDirAndAngleAt0x48.c: computes a 2D delta
 * `(dx,dy) = (farg0-outer->0x38, farg1-outer->0x40)`, normalizes it
 * via the same `kRsqrtNRCoeffs` 3x Newton-Raphson rsqrt refinement,
 * and stores the normalized `(dx,dy)` into `outer->0x74`'s own sub-
 * object's own +0x20/+0x24 fields. Also stores `farg2` unchanged into
 * +0x28, `0.017453292f * -farg3` into +0x2C, `0.017453292f * farg4`
 * into +0x30, `farg5` unchanged into +0x34, `0.017453292f * farg6`
 * into +0x38, and sets a byte flag at +0x1F. `outer`'s real type is a
 * pointer despite `s32`-typed callers (see game/ForwardSpawnParams.c's
 * own real caller/header) - matches this project's common
 * raw-offset-cast convention. No struct/field/function names
 * confirmed beyond this shape.
 *
 * Only `RsqrtNR3`'s own body needs real Gekko paired-single SIMD
 * (m2c can't decode it, and plain C has no way to express
 * ps_rsqrte/ps_muls1/a paired-single psq_l load) - the rest of this
 * function (the delta computation, the 3 scale-multiply outputs, and
 * every store) is ordinary scalar C, not asm, since none of it
 * actually needs SIMD.
 *
 * NonMatching, 25/39 raw_bytes_match word-diffs, same length as
 * retail (0x9C/0x9C) - every diff is a same-opcode register-number
 * swap (confirmed instruction-by-instruction, not just by size): the
 * final 8 stores (0x78-0x98) are already byte-IDENTICAL, and the
 * diffs are confined to the delta/setup computation and RsqrtNR3's
 * own inlined body. Tried reordering RsqrtNR3's `nr`/`est`/`scratch`/
 * `result` locals and adding explicit `register` to fn_800353D8's own
 * locals - no effect on either. Not chased further.
 */
void fn_800353D8(s32 outer, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    f32 dy = farg1 - *(f32 *) ((u8 *) outer + 0x40);
    f32 dx = farg0 - *(f32 *) ((u8 *) outer + 0x38);
    void *sub = *(void **) ((u8 *) outer + 0x74);
    f32 scale = DEG_TO_RAD(1.0f);
    f32 rsqrt = RsqrtNR3(dx * dx + dy * dy);

    *(f32 *) ((u8 *) sub + 0x20) = dx * rsqrt;
    *(f32 *) ((u8 *) sub + 0x24) = dy * rsqrt;
    *(f32 *) ((u8 *) sub + 0x28) = farg2;
    *(f32 *) ((u8 *) sub + 0x2C) = scale * -farg3;
    *(f32 *) ((u8 *) sub + 0x34) = farg5;
    *(f32 *) ((u8 *) sub + 0x30) = scale * farg4;
    *(f32 *) ((u8 *) sub + 0x38) = scale * farg6;
    *(u8 *) ((u8 *) sub + 0x1F) = 1;
}
