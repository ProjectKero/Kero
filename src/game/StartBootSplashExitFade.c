#include <dolphin/types.h>
#include "game/StartBootSplashExitFade.h"
#include "game/ScreenFadeOverlay.h"
#include "game/FadeState.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/SetScreenFadeOverlayEasingType.h"
#include "game/FadeColors.h"

extern f32 kHalf2; /* 0.5f - see game/HubTransitionUpdate.c's own extern comment */

/**
 * @note Address: 0x80024C5C
 * @note Size: 0xCC
 * @note Match: 63.2% (fuzzy)
 *
 * game/GameBoot.c's BOOT_STAGE_SPLASH_EXIT handler: starts the
 * full-screen fade from opaque to transparent black on g_screenFadeOverlay
 * once RunBootSequence advances past the boot splash.
 *
 * Remaining gap: retail keeps `colorStart`'s first word in callee-saved r31
 * (0x10 larger frame, extra save/restore) and computes both argument
 * addresses before the copy - the same residual as
 * game/MaybeInitLoadingScreenState.c. Swapping the declaration or copy
 * order makes it worse.
 */
void StartBootSplashExitFade(void) {
    Color4f colorStart __attribute__((aligned(16)));
    Color4f colorEnd __attribute__((aligned(16)));

    colorStart = kFadeColorOpaqueBlack;
    colorEnd = kFadeColorTransparentBlack;

    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, SCREEN_FADE_OVERLAY_KIND_VISUAL, &colorStart, &colorEnd, kHalf2, kHalf2);
    g_screenFadeOverlay.flags |= 1;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;
}
