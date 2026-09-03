#include <dolphin/types.h>
#include "game/GameSettings.h"
#include "game/LanguageMenu.h"

/* `g_hubTransitionHandlers` (.data:0x80166658, a 10-entry function-pointer
 * table found via a raw pointer scan of .data - NOT the language menu
 * despite `MaybeHubTransitionFirstBoot` calling `MaybeSetLanguageStringTables`
 * below) is the real per-item "phase" dispatcher for state 0's loading/hub
 * screen (see `MaybeUpdateLoadingScreenState`, .text:0x80024D28, not yet
 * ported to real C): each frame it reads a byte holding the current phase
 * index (0-9), calls `g_hubTransitionHandlers[phase](item, ...)`, and moves
 * to whatever phase the handler returns (-1 = stay). `MaybeInitLoadingScreenState`
 * seeds the very first item's phase to 7 (`MaybeHubTransitionEntry`,
 * .text:0x80025874, not yet ported - loads a shared LZ asset archive and
 * picks the phase to enter next based on `g_prevGameStateIndex`: -1 (first
 * boot) -> phase 0, 16/Sudden Death or 19/Hole Preview -> phase 2/4
 * respectively i.e. resume without replaying the hub, anything else ->
 * starts ambient channel 1 and enters phase 3 -
 * `UpdateMainMenuState`, .text:0x800245C4, not yet ported - CONFIRMED
 * BY THE USER (screenshot) to be the game's real main menu, with its exact
 * 3 items: "Start a game" (cursor 0), "Delete a saved game" (cursor 1),
 * "Options" (cursor 2). D-pad navigation (move SFX), a confirm button (SFX
 * + phase 2) and a back button (SFX + phase 3 or 4 depending on cursor
 * position), plus a smooth highlight-scale animation toward the selected
 * item. Phase 2 (`ConfirmMainMenuSelection`, .text:0x8002478C, not yet
 * ported) is the brief post-confirm delay (with a cancel-back-to-phase-3
 * path), which on completion calls `StartNewGameSetup`
 * (.text:0x800985CC, not yet ported) - CONFIRMS the full chain end to end:
 * it picks a random entry from what looks like a 40-entry course/level
 * table (`lbl_8016E850`, stride 0x2C, index drawn from a 4-slot
 * pre-shuffled buffer set up by `SeedNewGameRandomOrder`, was
 * `fn_800987B8`, .text:0x800987B8, a real OSGetTime-seeded rejection-sample
 * shuffle), writes the picked entry's fields into `g_levelTransitionParams`
 * (player count = 1, course index = `lbl_8029C070`, `lbl_8029C090` = 1),
 * sets `g_gameStateFlags`'s pending-transition bit, and sets
 * `g_nextGameStateIndex = 1` - i.e. "Start a game" transitions THROUGH
 * state 1 (`LogoState`/the router in game/LogoState.c), which then reads
 * back the exact `lbl_8029C070`/`lbl_8029C090` this function just wrote to
 * pick the real destination. Open question worth chasing: with
 * `lbl_8029C090` hardcoded to 1 here, `MaybeUpdateLogoState`'s own switch
 * would route to state 0x10 (Sudden Death) whenever `lbl_8029C070`'s
 * random course index lands >=8 - surprising as a "Start a game" default
 * and not yet reconciled; may mean the Sudden Death state identification
 * needs revisiting, or that this is a "quick game" flow distinct from the
 * game's real Champion/Stroke Play/Match Play mode-select (not yet found -
 * `StartNewGameSetup` only runs once per menu confirm and doesn't
 * itself show a mode-select UI, so one may still exist elsewhere in the 4
 * of the loop's other lbl_8029BD80 ticks, or before this function ever
 * runs). */

/* Phase 0 (`MaybeRunHubTransitionLoadSequence`, .text:0x80024858, not yet
 * ported - the phase entered on a genuine first boot, per
 * `MaybeHubTransitionEntry` above) was investigated as a language-menu
 * candidate and RULED OUT: its own internal 15-step sub-state machine
 * (switched on the item's OWN byte 2, a second state var independent of
 * the outer phase index here) reconstructs to 2 distinct steps repeated in
 * a group of 5 - each step just re-runs the same `fn_801400A0`/
 * `fn_80140098` progress-bar-widget setup `MaybeInitLoadingScreenState`
 * itself already runs (same globals: `lbl_80262520`, the `lbl_80143680`/
 * `lbl_80143690` threshold-pair tables), or waits for that bar to fill
 * before advancing. No pad/button reads anywhere in it. This is a genuine
 * multi-stage LOADING sequence (several sequential asset streams, each
 * with its own progress bar segment), matching the state's existing
 * "loading screen" name exactly - not a menu of any kind. The real
 * language-select screen the user remembers is therefore NOT anywhere in
 * this hub-transition/loading-screen phase machine; it must run even
 * earlier - before `g_gameStates` dispatch starts at all (i.e. somewhere
 * in `GameBoot.c`/`MainLoop.c`'s own boot sequence) - and hasn't been
 * located yet. */

/* Phases 1/4/5 identified (full session writeup - see also game/GameBoot.c's
 * own top comment for the separate title-screen conclusion below):
 *
 * TITLE SCREEN: NOT in this hub-transition machine (phases 0-9 are all
 * either loading gates, the real main menu/Options submenu, or one-time
 * bootstrap steps - phase 3/UpdateMainMenuState is the 3-ITEM list,
 * confirmed via screenshot, not a single press-start gate). An earlier
 * version of this comment incorrectly concluded `MaybeDrawBootSplashBackground`
 * (game/DrawBootSplashBackground.c) was THE title screen - CORRECTED per
 * the user's own first-hand memory of the game: the real boot flow is a
 * "licensed by" screen -> language select (English/Espanol, confirmed -
 * this IS UpdateLanguageSelectMenu/GameBoot.c's stage 3) -> 2 publisher
 * logo screens (Bandai, Jamsworks) -> an INTERACTIVE title screen requiring
 * "press START to continue" (also lets you hold X for a minimal Help
 * overlay that disappears the instant X releases) -> the main menu.
 * `GameBoot.c`'s own `MaybeRunBootSequence` has exactly 11 stages and only
 * ever draws 2 things (`MaybeDrawBootSplashBackground` in stage 0,
 * `MaybeDrawLanguageSelectMenu` in every other stage) - no publisher-logo
 * stage and no press-start stage exist there either, so
 * `MaybeDrawBootSplashBackground` is at most ONE of the "licensed
 * by"/logo screens, not the interactive title screen. STILL NOT FOUND -
 * see kero_mainloop_exoskeleton memory for the current leading hypothesis
 * (an internal sub-phase inside `UpdateMainMenuState` itself, not yet
 * ported to real C) and the DOL string-sweep result that ruled out a
 * plain-text "PRESS START" (likely a texture asset instead).
 *
 * Phase 1 (`MaybeHubTransitionForwardToConfirm`,
 * game/HubTransitionForwardToConfirm.c) is a trivial unconditional
 * `return 2` - immediately forwards to phase 2 (`ConfirmMainMenuSelection`'s
 * post-confirm delay). Like phase 5, no `return 1` has been found anywhere
 * in phases 0/2/3/6/7/8/9 or the outer `MaybeInit/Update/ExitLoadingScreenState`
 * trio, so its own entry point is still unconfirmed - it may be dead code,
 * or reached from phase 0's still-unported internal sub-state machine.
 *
 * Phase 4 (`MaybeUpdateSoundOptionsMenu`, game/OptionsMenu.c,
 * .text:0x80023A8C) is the REAL interactive Options menu - CONFIRMED, not
 * a title/logo screen of any kind. Its 5 selectable rows read/write
 * `g_gameSettings.bgmVolume`/`seVolume`/`controllerType` directly (an exact
 * field-shape match, not a guess) plus 2 single-bit toggles packed into
 * `g_gameSettings.soundModeOffset` (bit 0 = Stereo/Mono, already
 * documented; bit 2, newly found here, is a 2nd on/off toggle -
 * game/GameSettings.h's own "possibly Vibration, in pad6" guess for that
 * toggle is now known WRONG about its storage location, though not about
 * its identity). Reachable 2 confirmed ways: from `UpdateMainMenuState`
 * (phase 3)'s own back-button-on-"Options" path, and directly from
 * `MaybeHubTransitionEntry` (phase 7) when resuming the hub from a paused
 * Hole Preview (state 19/0x13) - and its OWN exit logic cross-confirms
 * that 2nd path independently: pressing the confirm button always exits
 * to phase 3 (main menu), but pressing back checks
 * `g_prevGameStateIndex == 0x13` and, if true, re-requests state 19 to
 * resume the paused round instead of falling through to the main menu.
 * See game/OptionsMenu.h for the full struct/field writeup.
 *
 * Phase 5 (`MaybeHubTransitionAwaitMovieState`,
 * game/HubTransitionAwaitMovieState.c) is a loading-bar completion gate - once its bar fills, it queues a transition to
 * `g_gameStates` index 11 or 21 (selected by the hub item's own byte 3;
 * both indices hold byte-identical init/update/exit function pointers -
 * `MaybeInitMovieState2`/`MaybeUpdateMovieState2`/`MaybeExitMovieState2`,
 * confirmed via a raw dump of the g_gameStates table itself, not a name
 * coincidence) - i.e. this phase's whole job is "play a movie after this
 * load finishes". Not a title screen either (it's mid-game, gated behind
 * a real asset-streaming progress bar, using the same widget setup call
 * as game/OptionsLanguageSetting.c's phase 8). Like phase 1, no confirmed
 * entry point into this phase has been found yet. */

/* Phase 9: an always-idle placeholder ("stay in place", never used as an
 * entry phase by anything found so far). */
s32 MaybeHubTransitionIdle(void) {
    return -1;
}

/* Phase 6: runs exactly once on a genuine first boot (`g_prevGameStateIndex
 * == -1`, via `MaybeHubTransitionEntry`'s phase-0 path - the chain isn't
 * fully traced from 0 to 6 yet). Sets a byte flag and the default language,
 * then returns to phase 7 (the same "waiting" entry state) - a one-time
 * default-language bootstrap, not a menu selection itself. */
s32 MaybeHubTransitionFirstBoot(void) {
    g_gameSettings.language = 1;

    MaybeSetLanguageStringTables(1);

    return 7;
}
