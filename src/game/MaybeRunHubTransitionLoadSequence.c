#include <dolphin/types.h>
#include "game/MaybeRunHubTransitionLoadSequence.h"
#include "game/HubItem.h"
#include "game/HubTransition.h"
#include "game/GameSystem.h"
#include "game/Message.h"
#include "game/SetScreenFadeOverlayThresholds_6arg.h"

#include "game/ScreenFadeOverlay.h"
#include "game/FadeState.h"
extern void SetScreenFadeOverlayEasingType(void *overlay, s32 easingType); /* no shared header exists project-wide for this one yet - see game/WaitAndFadeSaveScreenTransition.c's own copy of this same extern */
extern s32 kFadeColorOpaqueBlack[4];      /* {0,0,0,1.0f} - real pooled .rodata array, see game/MaybeInitLoadingScreenState.c's own copy */
extern s32 kFadeColorTransparentBlack[4]; /* {0,0,0,0} */
extern s32 lbl_801436A0[4]; /* {0,0,0,0} - a SECOND, reversed thresholds pair (start=transparent, end=opaque - a fade TO black between asset segments) */
extern s32 lbl_801436B0[4]; /* {0,0,0,1.0f} */
extern f32 lbl_801436C0[3]; /* {5.0f,5.0f,5.0f} - per-substep wait-duration thresholds, indexed by item->cursor */
extern void *lbl_8029C05C; /* real meaning unconfirmed - gates the PAD_BUTTON_START "skip this wait step" shortcut below */

/**
 * @note Address: 0x80024858
 * @note Size: 0x348
 * @note Match: 50.53% (fuzzy)
 *
 * GAME_STATE hub-transition phase 0 handler (g_hubTransitionHandlers[0],
 * see game/HubTransitionHandlers.c) - a multi-segment loading-screen
 * fade sequencer, confirmed NOT a menu (see game/HubTransition.c's
 * own top comment, which already investigated and ruled this out as the
 * remembered language-select screen: "internal 15-step sub-state machine
 * ... reconstructs to [a repeating] 2 distinct steps ... re-runs the same
 * SetScreenFadeOverlayThresholds/SetScreenFadeOverlayEasingType overlay setup
 * ... or waits for that fade's elapsed/duration timer to complete before
 * advancing. No pad/button reads anywhere in it" - this landing
 * additionally found one real pad read, see below).
 *
 * Real 3-arg signature (HubItem *item, PadSlot *pad, f32 elapsedSeconds) -
 * was void(void), a stale placeholder that dropped ALL 3 real arguments;
 * matches the sibling MaybeUpdateLanguageSettingScreen's own confirmed
 * signature shape. `elapsedSeconds` is genuinely unused - every timer
 * advance here uses this function's own fixed 0.5-per-tick sdata2 rate
 * constant instead. `item->initialized` (0-14) is this phase's own real
 * internal sub-state (the "own byte 2" convention every other hub-
 * transition phase also reuses per game/HubItem.h's own field comment),
 * dispatched via a real 15-entry jump table (jumptable_80166BF4,
 * game/sweep_data/sweep_data_80166828.c - already landed as data, not
 * reproduced byte-for-byte here since this function's own freshly-
 * compiled switch necessarily emits its own separate jump table, same
 * accepted gap class as dolphin/dvd/dvd_2.c's own stateBusy). Retail
 * jumps into the MIDDLE of 2 other cases' own bodies for several sub-
 * states (5/10 share case 0's tail, 6/11 share case 1's tail) rather than
 * having independent bodies - reproduced here via shared `goto` labels.
 *
 * Real per-substate behavior: 0 = one-time setup (fades g_screenFadeOverlay
 * in from opaque black, resets item->cursor/promptScale); 1/6/11 = wait
 * for item->promptScale (advanced by a fixed rate each call) to reach a
 * per-cursor threshold (lbl_801436C0[item->cursor], all 5.0f) OR for the
 * player to hold PAD_BUTTON_START (a real "hold Start to skip" shortcut,
 * gated by the still-unconfirmed lbl_8029C05C); 2/7/12 = a SECOND widget
 * setup, this time fading TO black (lbl_801436A0->lbl_801436B0);
 * 3/8/13 = wait for g_screenFadeOverlay's own elapsed>=duration, then reset
 * promptScale; 4/9/14 = advance promptScale toward a fixed 1.0f
 * threshold, then re-fade FROM black (same as substate 0) and either
 * advance to the next substate or - once item->initialized reaches 9 at
 * this exact point - return HUB_PHASE_TITLE_SCREEN (the sequence's own
 * "finished" sentinel, every other path returns -1 "still running"); 5/10 = just reset
 * item->cursor/promptScale and advance (no widget setup).
 *
 * NonMatching: real control-flow/branch-conditions/every named callee and
 * global confirmed against ground-truth disasm (including the genuine
 * PAD_BUTTON_START skip-shortcut finding above); the switch's own
 * compiled jump table doesn't land at the real jumptable_80166BF4
 * address, and several duplicated wait/setup blocks that retail keeps as
 * textually-separate copies (see kero_branch_duplication_pattern) are
 * shared via goto here instead - not chased to byte-exact given the size
 * of the 15-function batch this landed alongside.
 */
s32 MaybeRunHubTransitionLoadSequence(HubItem *item, PadSlot *pad, f32 elapsedSeconds) {
    switch (item->initialized) {
    case 0:
        SetScreenFadeOverlayThresholds_6arg(&g_screenFadeOverlay, 1, kFadeColorOpaqueBlack, kFadeColorTransparentBlack, 0.5f, 0.5f);
        g_screenFadeOverlay.flags |= 1;
        SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
        g_fadeState.phase = 0;
    reset_and_advance:
        item->cursor = 0;
        item->promptScale = 0.0f;
        item->initialized++;
        return -1;

    case 1:
    case 6:
    case 11:
        item->promptScale += 0.5f;
        if (item->promptScale > lbl_801436C0[item->cursor]) {
            goto advance_substep;
        }
        if (lbl_8029C05C != NULL && (pad->held & PAD_BUTTON_START)) {
            goto advance_substep;
        }
        return -1;

    case 2:
    case 7:
    case 12:
        SetScreenFadeOverlayThresholds_6arg(&g_screenFadeOverlay, 2, lbl_801436A0, lbl_801436B0, 0.5f, 0.5f);
        SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    advance_substep:
        item->initialized++;
        return -1;

    case 3:
    case 8:
    case 13:
        if (g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration) {
            item->initialized++;
            item->promptScale = 0.0f;
        }
        return -1;

    case 4:
    case 9:
    case 14:
        item->promptScale += 0.5f;
        if (item->promptScale >= 1.0f) {
            SetScreenFadeOverlayThresholds_6arg(&g_screenFadeOverlay, 1, kFadeColorOpaqueBlack, kFadeColorTransparentBlack, 0.5f, 0.5f);
            g_screenFadeOverlay.flags |= 1;
            SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
            g_fadeState.phase = 0;

            if (item->initialized < 9) {
                item->cursor++;
                item->initialized++;
                return -1;
            }
            return HUB_PHASE_TITLE_SCREEN;
        }
        return -1;

    case 5:
    case 10:
        goto reset_and_advance;

    default:
        return -1;
    }
}
