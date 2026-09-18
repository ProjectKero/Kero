#include <dolphin/types.h>
#include "game/StartBootSplashExitFade.h"
#include "game/ScreenFadeOverlay.h"
#include "game/FadeState.h"
#include "game/SetScreenFadeOverlayThresholds_6arg.h"
#include "game/SetScreenFadeOverlayEasingType.h"

extern s32 kFadeColorOpaqueBlack[4];
extern s32 kFadeColorTransparentBlack[4];
extern f32 kHalf2; /* 0.5f - see game/HubTransitionUpdate.c's own extern comment */

/**
 * @note Address: 0x80024C5C
 * @note Size: 0xCC
 * @note Match: 63.19608% (fuzzy)
 *
 * game/GameBoot.c's own BOOT_STAGE_SPLASH_EXIT handler. Runs the exact
 * same shared g_screenFadeOverlay/g_fadeState overlay-setup sequence
 * game/MaybeInitLoadingScreenState.c's own comment already documents
 * verbatim (SetScreenFadeOverlayThresholds's reduced 6-register call
 * shape, `g_screenFadeOverlay.flags |= 1`, SetScreenFadeOverlayEasingType
 * (overlay, 1), `g_fadeState.phase = 0`) with the same
 * {0,0,0,1}->{0,0,0,0} opaque-to-transparent black colors - starts the
 * full-viewport black fade-out that hides the boot splash screen once
 * RunBootSequence advances past it.
 *
 * NonMatching, 196 vs retail's 204 bytes. `colorStart`/`colorEnd` require
 * `__attribute__((aligned(16)))` to reproduce retail's own dynamic
 * 16-byte stack-realignment prologue (same technique as game/
 * LevelState.c's own colorStart/colorEnd) - confirmed and applied.
 * Remaining 8-byte gap is the same register-tiebreak class already
 * documented in game/MaybeInitLoadingScreenState.c's own comment:
 * retail keeps `kFadeColorOpaqueBlack`'s element 0 live in a saved
 * register (r31 here, with a matching extra prologue/epilogue save/
 * restore) instead of a plain stack temp - declaration-order and
 * fill-order reordering both tried, neither closes it. The reduced-
 * 6-arg call itself also can't read as a byte-exact match against
 * disasm: it's genuinely the same real function as
 * SetScreenFadeOverlayThresholds (0x801400A0, see that header's own
 * note), but this project's own local `_6arg`-named extern for the
 * reduced call shape has no matching symbols.txt entry, so objdiff
 * reports every one of its call-site relocations as mismatched by name
 * even though the address is correct - the same accepted artifact
 * every other `_6arg` caller in this project already carries.
 */
void StartBootSplashExitFade(void) {
    s32 colorStart[4] __attribute__((aligned(16)));
    s32 colorEnd[4] __attribute__((aligned(16)));

    colorStart[0] = kFadeColorOpaqueBlack[0];
    colorStart[1] = kFadeColorOpaqueBlack[1];
    colorStart[2] = kFadeColorOpaqueBlack[2];
    colorStart[3] = kFadeColorOpaqueBlack[3];
    colorEnd[0] = kFadeColorTransparentBlack[0];
    colorEnd[1] = kFadeColorTransparentBlack[1];
    colorEnd[2] = kFadeColorTransparentBlack[2];
    colorEnd[3] = kFadeColorTransparentBlack[3];

    SetScreenFadeOverlayThresholds_6arg(&g_screenFadeOverlay, SCREEN_FADE_OVERLAY_KIND_VISUAL, colorStart, colorEnd, kHalf2, kHalf2);
    g_screenFadeOverlay.flags |= 1;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;
}
