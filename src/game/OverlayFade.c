#include <dolphin/types.h>
#include "game/OverlayFade.h"
#include "game/PortHooks.h"

/**
 * @note Address: 0x800C5A74
 * @note Size: 0x48
 *
 * Fades `fade` up by `step`, stopping at 1, and updates its alpha.
 */
void FadeUpOverlay(OverlayFade *fade, f32 step) {
    f32 maxVal = 1.0f;

    KERO_TWEEN_FADE(fade);
    fade->level += step;
    if (fade->level > maxVal) {
        fade->level = maxVal;
    }
    fade->alpha = (255.0f * fade->level);
}

/**
 * @note Address: 0x800C5A2C
 * @note Size: 0x48
 *
 * Fades `fade` down by `step`, stopping at 0, and updates its alpha.
 */
void FadeDownOverlay(OverlayFade *fade, f32 step) {
    f32 minVal = 0.0f;

    KERO_TWEEN_FADE(fade);
    fade->level -= step;
    if (fade->level < minVal) {
        fade->level = minVal;
    }
    fade->alpha = (255.0f * fade->level);
}
