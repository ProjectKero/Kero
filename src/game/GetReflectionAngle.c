#include <dolphin/types.h>

extern const f32 kHalfPi;
/* ArcSinPoly's real shared header (game/ArcSinPoly.h) declares its
 * actual full signature, f32(f32 x) - this file's own call is the one
 * genuine exception project-wide. Confirmed via ground-truth disasm
 * (build/GKREB2/asm/game/GetReflectionAngle.s): the `bl ArcSinPoly`
 * here has NO argument setup at all - no `lfs`/`fmr` writes f1 before
 * it - so `x` is whatever THIS function's own caller already left in
 * f1. fn_801405A4 itself never names/reads that value either; it's a
 * genuine 2-hop "hidden f1 forward" all the way through this thin
 * acos() wrapper into ArcSinPoly's own real f1 argument. Declared
 * locally with 0 params to reproduce that real forwarding, not a
 * fabricated signature. */
extern f32 ArcSinPoly(void);

/**
 * @note Address: 0x801405A4
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Returns `kHalfPi - ArcSinPoly()`. Now that game/ArcSinPoly.c is
 * independently decompiled, this is CONFIRMED to be exactly
 * `kHalfPi - asin(x) == acos(x)`: `ArcSinPoly` is a real, standalone,
 * single-float-argument arcsine minimax-polynomial approximation, and
 * this function is a thin acos() wrapper around it. Confirmed sink:
 * its return value flows straight through as AxisAngleToMtx44's own
 * `angle` argument at game/DrawItemListSetup.c's own call site (see
 * that file's own writeup and game/AxisAngleToMtx44.c).
 */
f32 fn_801405A4(void) {
    return kHalfPi - ArcSinPoly();
}
