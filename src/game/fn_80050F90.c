#include <dolphin/types.h>
#include "game/MTRandomFloat.h"

extern const f32 kFadeZero; /* 0.0f */
extern const f32 kFadeJitterScale; /* 0.2f */
extern const f32 kFadeOne; /* 1.0f */
extern const f32 kFade095; /* 0.95f */
extern const f32 kFade085; /* 0.85f */
extern const f32 kFade080; /* 0.8f */
extern const f32 kFadeRateA; /* -0.19999999f */
extern const f32 kFade070; /* 0.7f */
extern const f32 kFade090; /* 0.9f */
extern const f32 kFade060; /* 0.6f */
extern const f32 kFadeRateB; /* -0.20000002f */

/**
 * @note Address: 0x80050F90
 * @note Size: 0xF4
 * @note Match: 100% (fuzzy)
 *
 * Fills `arg1`'s own 8 f32 fields (+0x40/+0x44/+0x48/+0x4C = 3 fade
 * thresholds + a fixed "hold" level, +0x50/+0x54/+0x58/+0x5C = 3 zeros +
 * a rate scaled by `farg0`) from 2 fixed presets, selected by whether
 * `arg0`'s own +0x74 substruct's +0x1F byte equals 1. Both presets
 * subtract a shared `0.2f * MTRandomFloat()` jitter term from the first 3
 * thresholds. Real struct/field names and function name unconfirmed; no
 * caller found yet.
 */
void fn_80050F90(void *arg0, void *arg1, f32 farg0) {
    void *sub = *(void **) ((u8 *) arg0 + 0x74);
    f32 jitter = kFadeJitterScale * MTRandomFloat();

    if (*(u8 *) ((u8 *) sub + 0x1F) == 1) {
        *(f32 *) ((u8 *) arg1 + 0x40) = kFadeOne - jitter;
        *(f32 *) ((u8 *) arg1 + 0x50) = kFadeZero;
        *(f32 *) ((u8 *) arg1 + 0x44) = kFade095 - jitter;
        *(f32 *) ((u8 *) arg1 + 0x54) = kFadeZero;
        *(f32 *) ((u8 *) arg1 + 0x48) = kFade085 - jitter;
        *(f32 *) ((u8 *) arg1 + 0x58) = kFadeZero;
        *(f32 *) ((u8 *) arg1 + 0x4C) = kFade080;
        *(f32 *) ((u8 *) arg1 + 0x5C) = kFadeRateA * farg0;
        return;
    }

    *(f32 *) ((u8 *) arg1 + 0x40) = kFade070 - jitter;
    *(f32 *) ((u8 *) arg1 + 0x50) = kFadeZero;
    *(f32 *) ((u8 *) arg1 + 0x44) = kFade090 - jitter;
    *(f32 *) ((u8 *) arg1 + 0x54) = kFadeZero;
    *(f32 *) ((u8 *) arg1 + 0x48) = kFadeOne - jitter;
    *(f32 *) ((u8 *) arg1 + 0x58) = kFadeZero;
    *(f32 *) ((u8 *) arg1 + 0x4C) = kFade060;
    *(f32 *) ((u8 *) arg1 + 0x5C) = kFadeRateB * farg0;
}
