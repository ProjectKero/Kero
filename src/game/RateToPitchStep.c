#include <dolphin/types.h>
#include "game/RateToPitchStep.h"

extern u8 synthInfo[0x214];

/**
 * @note Address: 0x8011E078
 * @note Size: 0x5C
 * @note Match: 100% (fuzzy)
 *
 * Converts a sample rate in Hz to the 20.12 fixed-point pitch step at the
 * output rate (synthInfo +0x0).
 */
u32 hwFrq2Pitch(u32 arg0) {
    return (u32) ((4096.0f * (f32) arg0) / (f32) *(u32 *) synthInfo);
}
