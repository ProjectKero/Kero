#include <dolphin/types.h>
#include "game/PlayUISound.h"

extern const f32 lbl_8029CA20;
extern const f32 lbl_8029C9AC;
extern const f32 lbl_8029CA78;
extern const f32 lbl_8029CA74;
extern const f32 lbl_8029C9D8;
extern const f32 lbl_8029CA7C;

/**
 * @note Address: 0x8001013C
 * @note Size: 0xA8
 * @note Match: 84.12%
 *
 * Initializes a struct from a 2-float `src` (width, height): +0x0 =
 * height, +0x4 = width/height (aspect ratio), +0x8 = a shared constant
 * (lbl_8029CA20). Computes +0xc as lbl_8029C9D8 / (k*diff +
 * lbl_8029CA74), where diff = lbl_8029C9AC - aspect and k is one of two
 * different constants (lbl_8029CA78 if aspect > lbl_8029C9AC, else
 * lbl_8029CA7C) - a piecewise-linear fit, likely deriving some
 * aspect-ratio-dependent scale/FOV factor. Also sets +0x1c=1,
 * +0x14=lbl_8029C9AC, +0x1d=3, then plays UI sound 0x178. Real struct/
 * field/constant names are unconfirmed; no caller found yet.
 *
 * NonMatching, 79.7% -> 84.1% fuzzy (2026-09-06). RE-TRIED 2026-09-04:
 * moving the `d+0x8=constA20` store statement earlier (right after
 * declaration, before the `d+0x0=s[1]` store) regressed to 18 raw
 * diffs - reverted. A ~2480-iteration permuter run that same session
 * found a false positive (score 415 looked better but regressed to 17
 * raw diffs on raw_bytes_match). UPDATE 2026-09-06: a longer ~25k-
 * iteration run found a genuine improvement (verified via a real
 * rebuild + report regen, not the permuter's own score) - moving
 * `d[0x1c] = 1` earlier (right after `threshold = lbl_8029C9AC`,
 * instead of after the if/else) plus 3 scratch-variable aliases for
 * the division/if-branch results. UPDATE 2026-09-17: all 6 pooled
 * `.sdata2` float constants were declared as bare (non-`const`) externs;
 * per kero_register_tiebreak_playbook's "always fix" rule, re-declared
 * `extern const` - real improvement, 31 -> 29 raw diffs, no regression.
 * Residual gap not fully closed; still the same opening
 * float-register-scheduling class of issue described in earlier
 * sessions' notes.
 */
void InitAspectRatioStructAndPlaySound(void *dst, void *src) {
    u8 *d = (u8 *) dst;
    f32 *s = (f32 *) src;
    f32 constA20 = lbl_8029CA20;
    f32 aspect;
    float scratchDiv;
    f32 threshold;
    float scratchTerm;
    f32 *aspectPtr;

    *(f32 *) (d + 0x0) = s[1];
    threshold = lbl_8029C9AC;
    d[0x1c] = 1;
    scratchDiv = s[1];
    scratchDiv = s[0] / scratchDiv;
    *(f32 *) (d + 0x4) = scratchDiv;
    *(f32 *) (d + 0x8) = constA20;
    aspectPtr = (f32 *) (d + 0x4);
    aspect = *aspectPtr;
    if (aspect > threshold) {
        scratchTerm = lbl_8029C9D8 / (lbl_8029CA78 * (threshold - aspect) + lbl_8029CA74);
        *(f32 *) (d + 0xc) = scratchTerm;
    } else {
        *(f32 *) (d + 0xc) = lbl_8029C9D8 / (lbl_8029CA7C * (threshold - aspect) + lbl_8029CA74);
    }
    *(f32 *) (d + 0x14) = lbl_8029C9AC;
    d[0x1d] = 3;
    MaybePlayUISound(0x178);
}
