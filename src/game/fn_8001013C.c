#include <dolphin/types.h>
#include "game/PlayUISound.h"

extern f32 lbl_8029CA20;
extern f32 lbl_8029C9AC;
extern f32 lbl_8029CA78;
extern f32 lbl_8029CA74;
extern f32 lbl_8029C9D8;
extern f32 lbl_8029CA7C;

/**
 * @note Address: 0x8001013C
 * @note Size: 0xA8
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
 * NonMatching, 16/46 raw diffs: every constant, the division/fmadds
 * math, both branch bodies, and the tail (+0x1c/+0x14/+0x1d + the
 * MaybePlayUISound(0x178) call) are all byte-identical to retail. The
 * residual is confined to the function's opening float-register
 * scheduling - retail hoists lbl_8029CA20's load far earlier (before
 * even reading src[1]) and orders the aspect/threshold comparison's
 * operands (f1,f0) opposite to what every source-level reordering
 * tried here produces (f0,f1) - a load-scheduling/operand-order
 * artifact, not a logic gap. RE-TRIED 2026-09-04: moving the
 * `d+0x8=constA20` store statement earlier (right after declaration,
 * before the `d+0x0=s[1]` store) regressed to 18 raw diffs - reverted.
 * Ran the permuter (~2480 iterations, base score 565): its best-scoring
 * candidate (415) actually regressed to 17 real raw diffs when
 * verified via raw_bytes_match - a scorer false positive (see
 * kero_permuter_setup memory's documented scorer-vs-correctness gap;
 * `difflib`'s text-similarity metric rewarded a reordering that isn't
 * actually closer). No genuine improvement found. Not chased further.
 */
void fn_8001013C(void *dst, void *src) {
    u8 *d = (u8 *) dst;
    f32 *s = (f32 *) src;
    f32 constA20 = lbl_8029CA20;
    f32 aspect;
    f32 threshold;

    *(f32 *) (d + 0x0) = s[1];
    threshold = lbl_8029C9AC;
    *(f32 *) (d + 0x4) = s[0] / s[1];
    *(f32 *) (d + 0x8) = constA20;
    aspect = *(f32 *) (d + 0x4);
    if (aspect > threshold) {
        *(f32 *) (d + 0xc) = lbl_8029C9D8 / (lbl_8029CA78 * (threshold - aspect) + lbl_8029CA74);
    } else {
        *(f32 *) (d + 0xc) = lbl_8029C9D8 / (lbl_8029CA7C * (threshold - aspect) + lbl_8029CA74);
    }
    d[0x1c] = 1;
    *(f32 *) (d + 0x14) = lbl_8029C9AC;
    d[0x1d] = 3;
    MaybePlayUISound(0x178);
}
