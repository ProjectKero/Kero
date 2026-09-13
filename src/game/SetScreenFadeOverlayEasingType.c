#include <dolphin/types.h>
#include "game/SetScreenFadeOverlayEasingType.h"

/**
 * @note Address: 0x80140098
 * @note Size: 0x8
 *
 * Sets the overlay's own `+1` easing-type byte to `easingType`. Confirmed
 * callers (game/HubTransitionAwaitSaveSlotSelectLoad.c,
 * game/OptionsLanguageSetting.c, game/LevelStateUpdate.c, all
 * cross-referenced against game/HubTransition.c's own writeup) always pass
 * the shared `g_screenFadeOverlay`, immediately after a
 * SetScreenFadeOverlayThresholds(_6arg) setup call - overriding that
 * call's own `+1 = 0` reset. Real field meaning CONFIRMED via
 * game/DrawScreenFadeOverlay.c's own body: this same `+1` byte is read
 * back there as `easingType`, selecting one of 4 easing curves (linear /
 * smoothstep / 2 trig-shaped curves) applied to the fade's `elapsed/duration`
 * ratio before it lerps between the overlay's threshold colors - i.e. this
 * function picks the fade-in/fade-out easing curve, not a generic "mode"
 * byte. True 100%. Graduated out of the sweep pile.
 */
void SetScreenFadeOverlayEasingType(ScreenFadeOverlay *overlay, s32 easingType) {
    overlay->easingType = easingType;
}
