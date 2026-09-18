#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/GameState.h"
#include "game/HubTransition.h"
#include "game/SetScreenFadeOverlayEasingType.h"
#include "game/SetScreenFadeOverlayThresholds.h"

#include "game/ScreenFadeOverlay.h"
/* CONFIRMED via direct DOL byte read (.rodata:0x801436A0, 4 big-endian
 * u32 words): {0, 0, 0, 0} - an all-zero rect/threshold block. */
extern u32 lbl_801436A0[4];
/* CONFIRMED via direct DOL byte read (.rodata:0x801436B0, 8 big-endian
 * u32 words): {0, 0, 0, 0x3f800000, 0x40a00000, 0x40a00000, 0x40a00000, 0}
 * - i.e. as s32: {0, 0, 0, ...} for indices 0-2 (all zero, matching this
 * call's own w/h/mode-like args being 0/0/0 - consistent with "kind 2"
 * being a non-visual completion gate with no bar geometry), then as f32
 * from index 3 on: {1.0, 5.0, 5.0, 5.0, 0.0}. This call also passes
 * `lbl_801436B0` itself (the whole array) as SetScreenFadeOverlayThresholds's own `d`
 * pointer argument - since indices 0-2 are the only ones EITHER real
 * caller (this file and game/OptionsLanguageSetting.c's identical call)
 * reads directly, the trailing floats are most likely read internally by
 * SetScreenFadeOverlayThresholds through that same `d` pointer (not yet independently
 * landed/decompiled), not unused padding - symbols.txt's own 0x20-byte
 * size is confirmed correct either way (the next real symbol,
 * lbl_801436D0, starts exactly at +0x20 with no gap). */
extern u32 lbl_801436B0[8];
extern f32 kHalf2; /* 0.5f - a distinct .sdata2 literal-pool constant from the .sdata kHalf (RenderSlotItems.c etc.) - see game/HubTransitionUpdate.c's own extern comment */
extern f32 lbl_8029CC04;

/**
 * @note Address: 0x80023958
 * @note Size: 0x134
 * @note Match: 90.77% (fuzzy)
 *
 * HUB_PHASE_AWAIT_SAVE_SLOT_SELECT_LOAD of g_hubTransitionHandlers - see
 * game/HubTransition.c's own top comment for the full phases 1/4/5
 * identification writeup. CONFIRMED reachable (corrected 2026-09-12 - an
 * earlier pass here and in game/HubTransition.c had this as "no confirmed
 * entry point found yet"): game/HubTransitionUpdate.c's own exhaustive
 * return-value enumeration across all 10 g_hubTransitionHandlers entries
 * found `UpdateMainMenuState`'s own `(cursor < 2) ? 5 : 4` return
 * (game/MainMenuState.c, TRUE 100% match) is the sole real producer of
 * this phase. A ScreenFadeOverlay non-visual completion gate
 * (SCREEN_FADE_OVERLAY_KIND_TIMER, kind 2): runs the exact same
 * SetScreenFadeOverlayThresholds/SetScreenFadeOverlayEasingType setup call
 * as game/OptionsLanguageSetting.c's own phase 8 (identical
 * g_screenFadeOverlay/lbl_801436A0/lbl_801436B0 globals and argument
 * shape), then waits for that elapsed/duration timer to complete before
 * queuing a transition to
 * g_gameStates index 11 or 21 depending on the hub item's own byte 3 - both
 * indices hold byte-identical init/update/exit function pointers
 * (MaybeInitSaveSlotSelectState/MaybeUpdateSaveSlotSelectState/MaybeExitSaveSlotSelectState,
 * confirmed via a raw dump of the g_gameStates table itself). Keeps
 * returning -1 (stay) throughout, including after queuing the transition -
 * the actual state change happens via MainLoop's own pending-transition
 * flag, not this phase's return value.
 *
 * NonMatching (90.77% fuzzy, was 70.09%): retail copies lbl_801436A0/
 * lbl_801436B0's first 4 words each onto its OWN stack (same technique
 * as game/LevelState.c's colorStart/colorEnd, no `__attribute__((aligned(16)))`
 * needed here unlike that file - a plain `stwu r1,-0x40(r1)` prologue,
 * not a dynamic-align one) and passes pointers to those local copies as
 * SetScreenFadeOverlayThresholds's 3rd/4th args, instead of pointing at the globals
 * directly - closed most of a previously-unexplored gap (66 real diffs/
 * 304 vs retail's 308 bytes, was passing raw global pointers with a
 * completely different, too-small 236-byte compile). Filling
 * `colorEnd` before `colorStart` (opposite of their argument order)
 * measurably reduced the diff count further, matching retail's own
 * address-computation order. Remaining gap is register-choice/
 * instruction-scheduling ties in the copy sequence, not chased further.
 */
s32 MaybeHubTransitionAwaitSaveSlotSelectLoad(void *item) {
    if (M2C_FIELD(item, u8 *, 2) == 0) {
        /* Real stack-local copies (same technique as game/LevelState.c's
         * own colorStart/colorEnd), NOT the raw globals passed by pointer - see
         * this file's own top comment. */
        s32 colorStart[4];
        s32 colorEnd[4];

        colorEnd[0] = lbl_801436B0[0];
        colorEnd[1] = lbl_801436B0[1];
        colorEnd[2] = lbl_801436B0[2];
        colorEnd[3] = lbl_801436B0[3];
        colorStart[0] = lbl_801436A0[0];
        colorStart[1] = lbl_801436A0[1];
        colorStart[2] = lbl_801436A0[2];
        colorStart[3] = lbl_801436A0[3];

        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 2, colorStart, colorEnd,
                    lbl_801436B0[2], lbl_801436B0[1], lbl_801436B0[0], lbl_801436B0,
                    kHalf2, lbl_8029CC04);
        SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
        M2C_FIELD(item, u8 *, 2) = 1;
    }

    if (g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration) {
        switch (M2C_FIELD(item, u8 *, 3)) {
        case 0:
            g_nextGameStateIndex = GAME_STATE_SAVE_SLOT_SELECT;
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            break;
        case 1:
            g_nextGameStateIndex = GAME_STATE_SAVE_SLOT_DELETE;
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            break;
        }
    }

    return -1;
}
