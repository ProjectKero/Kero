#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/GameState.h"
#include "game/HubTransition.h"
#include "game/SetScreenFadeOverlayEasingType.h"
#include "game/SetScreenFadeOverlayThresholds.h"

#include "game/ScreenFadeOverlay.h"
#include "game/FadeColors.h"
extern f32 kHalf2; /* 0.5f - a distinct .sdata2 literal-pool constant from the .sdata kHalf (RenderSlotItems.c etc.) - see game/HubTransitionUpdate.c's own extern comment */
extern f32 lbl_8029CC04;

/**
 * @note Address: 0x80023958
 * @note Size: 0x134
 * @note Match: 100% (fuzzy)
 *
 * HUB_PHASE_AWAIT_SAVE_SLOT_SELECT_LOAD of g_hubTransitionHandlers - see
 * game/HubTransition.c's own top comment for the full phases 1/4/5
 * identification writeup. CONFIRMED reachable (corrected 2026-09-12 - an
 * earlier pass here and in game/HubTransition.c had this as "no confirmed
 * entry point found yet"): game/HubTransitionUpdate.c's own exhaustive
 * return-value enumeration across all 10 g_hubTransitionHandlers entries
 * found `UpdateMainMenuState`'s own `(cursor < 2) ? 5 : 4` return
 * (game/MainMenuState.c, TRUE 100% match) is the sole real producer of
 * this phase. Arms g_screenFadeOverlay as a non-visual timer
 * (SCREEN_FADE_OVERLAY_KIND_TIMER), the same setup as
 * game/OptionsLanguageSetting.c's phase 8, then waits for that elapsed/duration timer to complete before
 * queuing a transition to
 * g_gameStates index 11 or 21 depending on the hub item's own byte 3 - both
 * indices hold byte-identical init/update/exit function pointers
 * (MaybeInitSaveSlotSelectState/MaybeUpdateSaveSlotSelectState/MaybeExitSaveSlotSelectState,
 * confirmed via a raw dump of the g_gameStates table itself). Keeps
 * returning -1 (stay) throughout, including after queuing the transition -
 * the actual state change happens via MainLoop's own pending-transition
 * flag, not this phase's return value.
 *
 * Was NonMatching (8/77 insns: r0/r3 swap on the two
 * `g_nextGameStateIndex`/`g_gameStateFlags` transition stores) - fixed by
 * writing `g_gameStateFlags` BEFORE `g_nextGameStateIndex` in source
 * (retail loads the flags word first); statement order, not a register
 * hint, closed the gap. rawdiff IDENTICAL.
 */
s32 MaybeHubTransitionAwaitSaveSlotSelectLoad(void *item) {
    if (M2C_FIELD(item, u8 *, 2) == 0) {
        Color4f colorEnd;
        Color4f colorStart;

        colorStart = lbl_801436A0;
        colorEnd = lbl_801436B0.color;

        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 2, &colorStart, &colorEnd, kHalf2, lbl_8029CC04);
        SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
        M2C_FIELD(item, u8 *, 2) = 1;
    }

    if (g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration) {
        switch (M2C_FIELD(item, u8 *, 3)) {
        case 0:
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = GAME_STATE_SAVE_SLOT_SELECT;
            break;
        case 1:
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = GAME_STATE_SAVE_SLOT_DELETE;
            break;
        }
    }

    return -1;
}
