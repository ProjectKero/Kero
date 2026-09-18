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
 * NonMatching, 84.1% fuzzy (29 raw diffs). `d[0x1c] = 1` is hoisted
 * right after `threshold = lbl_8029C9AC` (instead of after the
 * if/else), and 3 scratch-variable aliases hold the division/if-branch
 * results - both needed to match retail's real scheduling. All 6
 * pooled `.sdata2` float constants are declared `extern const` (not
 * bare externs), per the standing anonymous-vs-named pooled-constant
 * rule. Residual gap not fully closed - still an opening
 * float-register-scheduling class of issue, not chased further.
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
