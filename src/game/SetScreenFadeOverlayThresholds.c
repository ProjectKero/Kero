#include <dolphin/types.h>
#include "game/SetScreenFadeOverlayThresholds.h"

extern f32 kScreenFadeOverlayZero;
extern f32 kScreenFadeOverlayPointZeroZeroOneEpsilon;

/**
 * @note Address: 0x801400A0
 * @note Size: 0x80
 * @note Match: 93.75% (fuzzy)
 *
 * Arms the screen-fade overlay: stores `kind`, the start/end RGBA colors,
 * the fade `duration`, and the quad depth `z` (clamped up to a small
 * epsilon when <= 0), and resets elapsed/easingType/flags.
 *
 * Remaining 2-word gap: `lfs f0,minVal` and `li r0,0` (the easingType
 * store's value) are scheduled in the opposite order from retail - an
 * independent-instruction scheduling tie; every store-order variant tried
 * kept or worsened it.
 */
void SetScreenFadeOverlayThresholds(ScreenFadeOverlay *overlay, s32 kind, Color4f *colorStart, Color4f *colorEnd, f32 duration, f32 z) {
    f32 minVal;
    f32 clamped;

    overlay->kind = kind;

    minVal = kScreenFadeOverlayZero;
    overlay->unk2 = 2;
    clamped = z;

    overlay->easingType = 0;
    overlay->duration = duration;
    overlay->elapsed = minVal;

    overlay->colorStart = *colorStart;
    overlay->colorEnd = *colorEnd;

    if (clamped <= minVal) {
        clamped = kScreenFadeOverlayPointZeroZeroOneEpsilon;
    }
    overlay->z = clamped;
    overlay->flags = 0;
}
