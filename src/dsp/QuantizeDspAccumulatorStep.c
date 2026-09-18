#include <dolphin/types.h>

/**
 * @note Address: 0x801158E0
 * @note Size: 0xAC
 * @note Match: 100% (fuzzy)
 *
 * Reads a signed accumulator (`*accum`), turns any excursion outside the
 * dead-zone [-0xA0, 0xA0) into a signed "step" written to `*stepOut`
 * (clamped to +-0x14, division by 160 only used inside that range),
 * saves the accumulator's pre-update value to `*oldValueOut`, then
 * subtracts `step * 0xA0` back out of the accumulator so only the
 * sub-160 remainder is left for next call - "extract an integer step
 * from a fractional accumulator, keep the remainder."
 */
void QuantizeDspAccumulatorStep(s32 *oldValueOut, s16 *stepOut, s32 *accum) {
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
