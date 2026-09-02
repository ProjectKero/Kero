#include <dolphin/types.h>

/**
 * @note Address: 0x801158E0
 * @note Size: 0xAC
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Reads a signed accumulator (`*accum`), turns any excursion outside the
 * dead-zone [-0xA0, 0xA0) into a signed "step" written to `*stepOut`
 * (clamped to +-0x14, real division by 160 only used inside that range -
 * confirmed the exact divisor via the mulhw magic constant 0x66666667 with
 * a post-shift of 6, which decodes to divide-by-160, i.e. exactly the
 * dead-zone width, not 320 as a naive guess from the outer thresholds
 * alone would suggest), saves the accumulator's pre-update value to
 * `*oldValueOut`, then subtracts `step * 0xA0` back out of the
 * accumulator (by adding `*stepOut * 0xA0`, since step's sign already
 * opposes the excursion's sign) so only the sub-160 remainder is left for
 * next call. Called 9 times in a row from fn_80115EC0 (each call's
 * `accum` pointed into a 9-entry s32 array that `fn_8011598C` had just
 * finished integrating deltas into, and each call's `oldValueOut`/
 * `stepOut` pointed into a packed {s32,s16} struct that gets DC-flushed
 * to the DSP right after - see that function's own comment), so this is
 * the "extract an integer step from a fractional accumulator, keep the
 * remainder" half of what looks like a per-parameter (pitch/volume/pan-
 * style) DSP command quantizer. Exact SDK name/domain unconfirmed, hence
 * the Maybe prefix.
 *
 * raw_bytes_match: TRUE 100% (0 diffs). Needed 2 separate s16 locals (one
 * per branch, each stored to `*stepOut` directly inside its own branch)
 * rather than a single shared local funneled through one post-if store -
 * the shared-local form (tried first) merges the 2 real `sth` sites into
 * one at the common label and desyncs every following branch offset.
 */
void MaybeQuantizeDspAccumulatorStep(s32 *oldValueOut, s16 *stepOut, s32 *accum) {
    s16 negStep;
    s16 posStep;
    s32 value;

    value = *accum;
    if (value <= -0xA0) {
        if (value <= -0xC80) {
            negStep = 0x14;
        } else {
            negStep = (s16) (-value / 160);
        }
        *stepOut = negStep;
    } else if (value >= 0xA0) {
        if (value >= 0xC80) {
            posStep = -0x14;
        } else {
            posStep = (s16) (-value / 160);
        }
        *stepOut = posStep;
    } else {
        *stepOut = 0;
    }

    *oldValueOut = *accum;
    *accum += *stepOut * 0xA0;
}
