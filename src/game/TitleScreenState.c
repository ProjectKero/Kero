#include <dolphin/types.h>
#include <dolphin/pad.h>
#include "game/MainMenuState.h"
#include "game/AmbientSoundChannel.h"
#include "game/PlayUISound.h"
#include "game/NewGameSetup.h"
#include "game/HubTransition.h"

extern f32 g_menuCursorScaleMin; /* shared "dimmed" animation target, see game/LanguageSelectMenu.c's own comment */

/* Real 30-second real-time idle threshold (.sdata2:0x8029CC0C, confirmed
 * float 30.0f) - see this function's own comment. */
extern f32 g_titlePromptTimeoutSeconds;


/**
 * @note Address: 0x8002478C
 * @note Size: 0xC4
 * @note Match: 95.51% (fuzzy)
 *
 * Phase 2 of g_hubTransitionHandlers (game/HubTransition.c) - was named
 * "ConfirmMainMenuSelection" from an earlier, incomplete reading (only its
 * reachability from UpdateMainMenuState's PAD_BUTTON_B "quick start"
 * shortcut had been traced). Renamed once its OTHER, primary entry point
 * was found: MaybeRunHubTransitionLoadSequence (phase 0) itself transitions
 * here once its own internal loading-progress-bar sequence completes (its
 * step counter, `item`'s own byte 2, reaching 9) - i.e. THIS is the real
 * "press START to continue" title-screen gate the user remembered seeing
 * right after the boot/loading sequence and before the interactive 3-item
 * main menu, resolving the long-open "where's the title screen" investigation
 * (see kero_mainloop_exoskeleton memory for the full prior trail).
 *
 * Reuses the exact same shared hub `item` blob/struct as UpdateMainMenuState
 * (`MainMenuState`, game/MainMenuState.h) - byte 2 (`initialized`) is reset
 * to 0 by this state machine's own outer dispatcher (MaybeUpdateLoadingScreenState,
 * .text:0x80024D28, not yet ported) every time the current phase changes,
 * so it doubles here as "just entered this phase" exactly like it does for
 * UpdateMainMenuState. On a fresh entry, starts ambient sound channel 0 and
 * resets `promptScale` (offset 0x4) to `g_menuCursorScaleMin`.
 *
 * Every frame after that, `promptScale` grows by real elapsed time
 * (`elapsedSeconds`) - this is the confirmed source of the continuous
 * sinusoidal "Press Start" pulse the user remembered: this phase's own
 * still-unported DRAW routine (case 2 of MaybeUpdateLoadingScreenState's
 * `jumptable_80166C30` draw dispatch, .text:0x80024FD8-0x80025134) computes
 * `0.05f * sin(2.0f * promptScale) + g_menuCursorScaleMax` every single
 * frame (no gating condition at all, unlike the analogous one-shot
 * computation in the main-menu's own draw case) and uses it to scale a
 * decorative quad about its own center - the literal grow/shrink breathing
 * effect. `MaybeUpdateLoadingScreenState`'s own outer loop separately wraps
 * `promptScale` by 24*pi (.sdata2:0x8029CC18) whenever it grows past that,
 * keeping the sine's argument bounded during an arbitrarily long idle title
 * screen without ever visibly resetting the animation (24*pi is exactly 24
 * whole periods of `sin(2x)`).
 *
 * PAD_BUTTON_START (checked as `pad->trg`, i.e. pressed THIS frame) plays
 * the "confirm" SFX (0x179), clears `initialized` back to 0 (so the NEXT
 * time this phase is entered - e.g. after backing out of the main menu with
 * PAD_BUTTON_B - it resets `promptScale` again, restarting the pulse from
 * its dimmest point) and returns phase 3 (`UpdateMainMenuState`, the
 * interactive cursor menu) - `promptScale` itself is deliberately left as-is
 * across this transition, so the main menu's own draw case's one-shot
 * pulse-quad computation picks up and freezes the SAME box already mid-
 * pulse rather than visibly snapping it, matching the 2 screenshots'
 * confirmed identical background.
 *
 * If PAD_BUTTON_START is never pressed, `promptScale` (never reset by
 * anything else in this branch) reaches `g_titlePromptTimeoutSeconds`
 * (confirmed float 30.0f) after 30 real seconds of showing this screen -
 * at which point this function auto-starts a new game itself
 * (`SeedNewGameRandomOrder`+`StartNewGameSetup`, the exact same pair
 * UpdateMainMenuState's own PAD_BUTTON_B shortcut eventually reaches via
 * this same phase) and resets `promptScale` back to the minimum - a classic
 * GameCube-era attract-mode/idle-timeout fallback, not documented anywhere
 * before this. This single function is genuinely reused for 2 real
 * purposes depending purely on which phase transitioned into it (a fresh
 * boot's loading-complete hand-off, or the main menu's own "back"/quick-
 * start shortcut) - both share the identical "show this decorative pulse,
 * wait for START or a 30s timeout" behavior, so one function correctly
 * covers both call sites without any special-casing.
 *
 * CONFIRMED 2026-09-10: this really is THE attract-mode trigger, not just
 * an analogous mechanism - `StartNewGameSetup` is the ONLY function in the
 * whole game that sets `lbl_8029C090 = 1`, the byte game/LogoState.c's own
 * router switches on to reach `GAME_STATE_ATTRACT_MODE` (formerly named
 * `GAME_STATE_SUDDEN_DEATH`, renamed once the user confirmed from having
 * played retail Ribbit King that this is really its single-player,
 * unmotivated-random-shots "DEMO"-watermarked attract loop - see
 * include/game/GameState.h's own updated enum comment for the full
 * writeup). PAD_BUTTON_A on the main menu's "Start a game"/"Delete a saved
 * game" items never reaches this branch at all (see game/MainMenuState.h's
 * own writeup) - so THIS 30-second idle timeout, and the PAD_BUTTON_B
 * quick-start shortcut that funnels into it, are the only 2 ways attract
 * mode is ever entered.
 *
 * NonMatching, 5/50 instructions differ (raw_bytes_match). CORRECTED
 * 2026-09 (prior wording here had this backwards): both compiles reload
 * `item->promptScale` fresh once after the store (that instruction is
 * byte-identical in both, unmarked in the diff) - the real difference is
 * WHEN `g_titlePromptTimeoutSeconds` gets loaded: retail hoists that one
 * `lfs` to right after the first `promptScale` read (before the add),
 * this compile defers the same single load to right before the compare
 * (after the reload) - a pure load-scheduling tie (same class as
 * dolphin/gx/GXAttr.c's __GXSetVCD), which also flips f0/f1's role
 * between the two values. Tried hoisting `g_titlePromptTimeoutSeconds`
 * into its own local ahead of the add (several declaration/statement
 * orders) - matches retail's early-load timing exactly but the f0/f1
 * roles come out swapped instead, net same 5-6 word gap either way; not
 * a logic gap regardless (every other instruction, including the exact
 * PAD_BUTTON_START bit test and the auto-start timeout's operand order,
 * matches byte-for-byte). RE-VERIFIED 2026-09-04: ran the permuter
 * (single-function extracted base.c, ~180s/6 workers, base score 235) -
 * its own best candidate (score 40) was the exact same "hoist timeout
 * into a local" idea already tried by hand above; ported back and
 * re-verified via raw_bytes_match, confirming it's still 6 raw diffs
 * (worse, not better) despite the lower permuter score - a scorer/
 * raw-bytes mismatch, not a real improvement (see
 * kero_permuter_setup memory's scorer-false-positive caution). RE-RAN
 * 2026-09-06 for a longer ~5200-iteration session testing for the
 * false-negative-short-run pattern - this time it found a "zero score"
 * candidate, but it's semantically broken: it discards the real
 * `g_titlePromptTimeoutSeconds` comparison value entirely, replacing
 * it with the literal `-1` reinterpreted as `unsigned int` (effectively
 * disabling the 30s attract-mode timeout). Discarded without landing
 * regardless of score. Not chased further.
 */
s32 UpdateTitleScreenState(MainMenuState *item, PadSlot *pad, f32 elapsedSeconds) {
    if (item->initialized == 0) {
        SetAmbientSoundChannel(0, 1);
        item->promptScale = g_menuCursorScaleMin;
        item->initialized = 1;
    }

    if (pad->trg & PAD_BUTTON_START) {
        MaybePlayUISound(0x179);
        item->initialized = 0;
        return HUB_PHASE_MAIN_MENU;
    }

    item->promptScale += elapsedSeconds;
    if (item->promptScale > g_titlePromptTimeoutSeconds) {
        SeedNewGameRandomOrder();
        StartNewGameSetup();
        item->promptScale = g_menuCursorScaleMin;
    }

    return -1;
}
