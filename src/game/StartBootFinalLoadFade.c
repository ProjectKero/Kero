#include <dolphin/types.h>
#include "game/StartBootFinalLoadFade.h"
#include "game/ScreenFadeOverlay.h"
#include "game/SetScreenFadeOverlayThresholds_6arg.h"
#include "game/SetScreenFadeOverlayEasingType.h"

extern s32 lbl_801436A0[4]; /* CONFIRMED via direct DOL byte read - see game/HubTransitionAwaitSaveSlotSelectLoad.c's own comment: {0, 0, 0, 0} */
extern s32 lbl_801436B0[8]; /* CONFIRMED via direct DOL byte read - see game/HubTransitionAwaitSaveSlotSelectLoad.c's own comment: {0, 0, 0, 0x3f800000, 0x40a00000, 0x40a00000, 0x40a00000, 0} */
extern f32 kHalf2;
extern f32 lbl_8029CC04;

/**
 * @note Address: 0x80024BA0
 * @note Size: 0xBC
 * @note Match: 90.21277% (fuzzy)
 *
 * game/GameBoot.c's own BOOT_STAGE_UNKNOWN_9 handler - starts a
 * black-screen fade-out ({0,0,0,0} transparent to {0,0,0,1.0} opaque
 * black) with a fixed hold duration, the exact same "kind=2"
 * completion-gate call game/HubTransitionAwaitSaveSlotSelectLoad.c's own
 * top comment already documents (SetScreenFadeOverlayThresholds's
 * reduced 6-register call shape with `kind=2` and the same
 * lbl_801436A0/lbl_801436B0/kHalf2/lbl_8029CC04 arguments), followed by
 * SetScreenFadeOverlayEasingType(overlay, 1). BOOT_STAGE_FINAL_LOAD
 * (stage 10, right after this one) then polls
 * `g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration` every
 * frame via AdvanceScreenFadeOverlay to end the boot sequence - this
 * function is what starts that timer. NOT a "loading bar": this project
 * has no loading-progress-bar visual anywhere (see game/
 * MaybeInitLoadingScreenState.c's own comment for the same correction on
 * an unrelated screen). What's actually on screen underneath this fade is
 * traceable directly from game/GameBoot.c's own per-frame draw block:
 * every stage but BOOT_STAGE_SPLASH (including this one and
 * BOOT_STAGE_FINAL_LOAD right after it) unconditionally calls
 * MaybeDrawLanguageSelectMenu every frame - so this is a plain
 * full-viewport fade-to-black over the still-visible (already-confirmed,
 * now idle) language-select menu screen, hiding it before the boot
 * sequence ends and control passes to whatever g_gameStates entry runs
 * next (game/LogoState.c's own comment describes that next entry as a
 * timed publisher-logo screen with no input handling, consistent with
 * this being its lead-in fade - not independently confirmed from this
 * function's own disasm alone).
 *
 * NonMatching (6/49 instructions differ): retail loads kHalf2/
 * lbl_8029CC04 earlier, interleaved with the color-word copy, while
 * this compile loads them right before the call - the same "one float
 * kept live earlier" scheduling residual already documented in game/
 * MaybeInitLoadingScreenState.c and game/StartBootSplashExitFade.c; plus the same
 * `_6arg`-relocation-name artifact every real caller of
 * SetScreenFadeOverlayThresholds_6arg in this project carries.
 */
void StartBootFinalLoadFade(void) {
    s32 colorStart[4] __attribute__((aligned(16)));
    s32 colorEnd[4] __attribute__((aligned(16)));

    colorStart[0] = lbl_801436A0[0];
    colorStart[1] = lbl_801436A0[1];
    colorStart[2] = lbl_801436A0[2];
    colorStart[3] = lbl_801436A0[3];
    colorEnd[0] = lbl_801436B0[0];
    colorEnd[1] = lbl_801436B0[1];
    colorEnd[2] = lbl_801436B0[2];
    colorEnd[3] = lbl_801436B0[3];

    SetScreenFadeOverlayThresholds_6arg(&g_screenFadeOverlay, SCREEN_FADE_OVERLAY_KIND_TIMER, colorStart, colorEnd, kHalf2, lbl_8029CC04);
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
}
