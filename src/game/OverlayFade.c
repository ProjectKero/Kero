#include <dolphin/types.h>
#include "game/OverlayFade.h"

/**
 * @note Address: 0x800C5A74
 * @note Size: 0x48
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 2 (rawdiff)
 *
 * Fades `fade` up by `step`, stopping at 1, and updates its alpha.
 */
void FadeUpOverlay(OverlayFade *fade, f32 step) {
    f32 maxVal = 1.0f;

    fade->level += step;
    if (fade->level > maxVal) {
        fade->level = maxVal;
    }
    fade->alpha = (s8) (255.0f * fade->level);
}

/**
 * @note Address: 0x800C5A2C
 * @note Size: 0x48
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 2 (rawdiff)
 *
 * Fades `fade` down by `step`, stopping at 0, and updates its alpha.
 */
void FadeDownOverlay(OverlayFade *fade, f32 step) {
    f32 minVal = 0.0f;

    fade->level -= step;
    if (fade->level < minVal) {
        fade->level = minVal;
    }
    fade->alpha = (s8) (255.0f * fade->level);
}
