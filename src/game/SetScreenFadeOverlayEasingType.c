#include <dolphin/types.h>
#include "game/SetScreenFadeOverlayEasingType.h"

/**
 * @note Address: 0x80140098
 * @note Size: 0x8
 * @note Match: 100% (fuzzy)
 *
 * Sets the overlay's `easingType` byte, selecting which of the 4 easing
 * curves DrawScreenFadeOverlay applies to the fade's `elapsed/duration`
 * ratio before lerping between the overlay's threshold colors.
 */
void SetScreenFadeOverlayEasingType(ScreenFadeOverlay *overlay, s32 easingType) {
    overlay->easingType = easingType;
}
