#include <dolphin/types.h>
#include "game/StartBootFinalLoadFade.h"
#include "game/ScreenFadeOverlay.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/SetScreenFadeOverlayEasingType.h"
#include "game/FadeColors.h"
#include "game/Color4f.h"

extern f32 kHalf2;
extern f32 lbl_8029CC04;

/**
 * @note Address: 0x80024BA0
 * @note Size: 0xBC
 * @note Match: 90.21% (fuzzy)
 *
 * game/GameBoot.c's BOOT_STAGE_UNKNOWN_9 handler: arms g_screenFadeOverlay
 * as a fade from transparent to opaque black, the same kind-2 setup as
 * game/HubTransitionAwaitSaveSlotSelectLoad.c. BOOT_STAGE_FINAL_LOAD then
 * polls its elapsed/duration timer to end the boot sequence. The fade
 * covers the idle language-select menu, which game/GameBoot.c draws every
 * frame in every stage but BOOT_STAGE_SPLASH.
 *
 * Remaining gap: retail loads kHalf2/lbl_8029CC04 before the r30 save in
 * the prologue; this compile loads them after it.
 */
void StartBootFinalLoadFade(void) {
    AlignedColor4f colorStart;
    AlignedColor4f colorEnd;

    colorStart.c = lbl_801436A0;
    colorEnd.c = lbl_801436B0.color;

    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, SCREEN_FADE_OVERLAY_KIND_TIMER, &colorStart.c, &colorEnd.c, kHalf2, lbl_8029CC04);
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
}
