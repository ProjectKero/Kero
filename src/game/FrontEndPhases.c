#include <dolphin/types.h>
#include "game/GameSettings.h"
#include "game/LanguageMenu.h"
#include "game/FrontEnd.h"
#include "game/SetLanguageStringTables.h"
#include "game/FrontEndPhase.h"
#include "game/FrontEndLayout.h"
#include "game/LocalizedText.h"
#include "game/FrontEndPhases.h"

/* `g_frontEndPhaseHandlers` (.data:0x80166658, a 10-entry function-pointer
 * table found via a raw pointer scan of .data - NOT the language menu
 * despite `FrontEndFirstBoot` calling `SetLanguageStringTables`
 * below) is the real per-item "phase" dispatcher for state 0's front-end
 * screen (see `UpdateFrontEndState`, .text:0x80024D28, not yet
 * ported to real C): each frame it reads a byte holding the current phase
 * index (0-9), calls `g_frontEndPhaseHandlers[phase](item, ...)`, and moves
 * to whatever phase the handler returns (-1 = stay). `InitFrontEndState`
 * seeds the very first item's phase to 7 (`FrontEndEntry`,
 * .text:0x80025874, not yet ported - loads a shared LZ asset archive and
 * picks the phase to enter next based on `g_prevGameStateIndex`: -1 (first
 * boot) -> phase 0, 16/Attract Mode or 19/Hole Preview -> phase 2/4
 * respectively i.e. resume without replaying the front end, anything else ->
 * starts ambient channel 1 and enters phase 3 -
 * `UpdateMainMenuState` (LANDED game/MainMenuState.c, TRUE 100%) -
 * CONFIRMED BY THE USER (screenshot) to be the game's real main menu,
 * with its exact 3 items: "Start a game" (cursor 0), "Delete a saved
 * game" (cursor 1), "Options" (cursor 2). D-pad navigation (move SFX),
 * a confirm button (SFX + phase 2 or 4/5 depending on cursor - see
 * game/MainMenuState.h's own writeup) and a back button (SFX + phase 3
 * or 4 depending on cursor position), plus a smooth highlight-scale
 * animation toward the selected item. Also holds the PAD_BUTTON_X
 * held-Help-overlay mechanic the user remembered from "the title
 * screen" (see the TITLE SCREEN note below - this may be the same
 * screen).
 *
 * CORRECTED 2026-09-10 (an earlier pass here had this backwards): phase 2
 * (`UpdateTitleScreenState`, game/TitleScreenState.c, .text:0x8002478C) is
 * NOT reached by confirming "Start a game"/"Delete a saved game" - per
 * game/MainMenuState.h's own confirmed writeup, PAD_BUTTON_A on cursor 0/1
 * goes to phase 5 (the save-slot-select loading gate) instead, a totally
 * separate path. Phase 2 is reached only 2 ways: the fresh-boot "press
 * START to continue" title gate (phase 0's loading-complete hand-off), and
 * `UpdateMainMenuState`'s own PAD_BUTTON_B "quick start" shortcut
 * (cursor-independent). Phase 2 itself never unconditionally starts a
 * game - it waits for PAD_BUTTON_START (-> phase 3, the interactive main
 * menu) and only calls `SeedNewGameRandomOrder`+`StartNewGameSetup`
 * (.text:0x800987B8/0x800985CC, not yet ported) once `g_titlePromptTimeoutSeconds`
 * (30.0f) of real time pass with NO press - a classic attract-mode idle
 * timeout, not a "confirm" action. `StartNewGameSetup` picks a random
 * entry from the 40-entry course/level table (`g_levelTable`, stride
 * 0x2C, index drawn from a 4-slot pre-shuffled buffer `SeedNewGameRandomOrder`
 * sets up), writes the picked entry's fields into `g_levelTransitionParams`
 * (player count HARDCODED to 1, course index = `g_pendingStageIndex`,
 * `g_pendingPlayMode` = 1), sets `g_gameStateFlags`'s pending-transition bit,
 * and sets `g_nextGameStateIndex = GAME_STATE_NOW_LOADING` - transitioning THROUGH state 1
 * (`LogoState`/the router in game/NowLoadingState.c), which then reads back the
 * exact `g_pendingStageIndex`/`g_pendingPlayMode` this function just wrote to pick the
 * real destination. `g_pendingPlayMode = 1` is set in EXACTLY this one place in
 * the whole game, so `UpdateNowLoadingState`'s own switch routing to state
 * 0x10 (`GAME_STATE_ATTRACT_MODE`) happens ONLY when the idle-timeout/
 * quick-start chain above ran - never from a deliberate "Start a game".
 *
 * RESOLVED 2026-09-05, RENAMED+CONFIRMED 2026-09-10 (decompiled
 * InitLevelStateAttractMode, UpdateLevelStateAttractMode,
 * ExitLevelStateAttractMode - see game/LevelStateAttractMode.c/
 * LevelStateUpdateAttractMode.c/LevelStateExitAttractMode.c, and
 * include/game/GameState.h's own updated enum comment for the full
 * writeup, now including the user's own 2026-09-10 confirmation from
 * having played retail Ribbit King): state 0x10 is a genuine Attract Mode
 * demo loop, not a competitive ruleset variant of any kind. Its `update` adds one
 * mechanism Champion mode has nothing like - every elapsed frame, on ANY
 * of the 4 pad slots, ANY of A/B/X/Y/START/Z/R/L newly pressed INSTANTLY
 * queues an unconditional transition back to GAME_STATE_FRONT_END (confirmed
 * via ground-truth disasm) - a real player can skip the demo with almost
 * any press, exactly like a classic GameCube attract loop.
 *
 * CAVEAT RESOLVED 2026-09-05: state 0x10's own separate 10-entry per-state
 * dispatch table (`g_attractModePhaseHandlers`) has now been decoded enough (ground-truth
 * disasm of all 10 real targets - see include/game/GameState.h's own
 * updated enum comment for the full per-slot writeup) to confirm it does
 * NOT hide real hole-by-hole scoring: every entry is the same generic
 * "claim a lily-pad target, aim, resolve the throw's score/combo, show a
 * caption+SFX pair" mini state machine already independently characterized
 * elsewhere in this codebase (the `g_strokePlayPhaseHandlers` table family in
 * StrokePlay.c and AttractMode.c, shared with Champion mode's own per-item
 * dispatch), not anything Attract-Mode-specific or match-level. This
 * conclusion is now closed, not just the best-supported reading. */

/* Phase 0 (`RunFrontEndLoadSequence`, .text:0x80024858, not yet
 * ported - the phase entered on a genuine first boot, per
 * `FrontEndEntry` above) was investigated as a language-menu
 * candidate and RULED OUT: its own internal 15-step sub-state machine
 * (switched on the item's OWN byte 2, a second state var independent of
 * the outer phase index here) reconstructs to 2 distinct steps repeated in
 * a group of 5 - each step just re-runs the same `SetScreenFadeOverlayThresholds`/
 * `SetScreenFadeOverlayEasingType` overlay setup `InitFrontEndState`
 * itself already runs (same globals: `g_screenFadeOverlay`, the `kFadeColorOpaqueBlack`/
 * `kFadeColorTransparentBlack` fade colors), or waits for that fade's
 * elapsed/duration timer to complete before advancing. No pad/button reads
 * anywhere in it. This is a genuine multi-stage LOADING sequence (several
 * sequential asset streams, each gated by its own fade-timer segment),
 * matching the state's existing "loading screen" name exactly - not a menu
 * of any kind. The real
 * language-select screen the user remembers is therefore NOT anywhere in
 * this front-end phase machine; it must run even
 * earlier - before `g_gameStates` dispatch starts at all (i.e. somewhere
 * in `GameBoot.c`/`MainLoop.c`'s own boot sequence) - and hasn't been
 * located yet. */

/* Phases 1/4/5 identified (full session writeup - see also game/GameBoot.c's
 * own top comment for the separate title-screen conclusion below):
 *
 * TITLE SCREEN: still genuinely unresolved as a SEPARATE screen/state,
 * but `UpdateMainMenuState` (now landed, TRUE 100%, see above) turned
 * out to hold the EXACT held-X-Help-overlay mechanic the user remembered
 * from "the title screen" (X held -> Help-overlay flag set, skips all
 * other input that frame; released -> cleared instantly - same idiom,
 * same struct offset 0x24, as game/OptionsMenu.c's own xHeld). No
 * internal "waiting for START" sub-state exists inside it though - the
 * cursor is live from frame one, no separate press-to-continue gate.
 * Checked and ruled out: none of phases 0-9 here, none of
 * `GameBoot.c`'s 11 boot stages, and no separate press-start code
 * anywhere else found via disasm. Leading conclusion: either this main
 * menu doubles as what the user remembers as "the title screen" (same
 * screen, title-card background + Help overlay + live cursor from the
 * first frame, no separate press-start step), or a genuinely separate
 * title screen exists somewhere not yet found. A DOL string-sweep ruled
 * out a plain-text "PRESS START" (likely a texture asset instead, not
 * findable via string search). See kero_mainloop_exoskeleton memory for
 * the full trail.
 *
 * Phase 1 (`FrontEndForwardToTitleScreen`,
 * game/FrontEndForwardToTitleScreen.c) is a trivial unconditional
 * `return 2` - immediately forwards to phase 2 (`ConfirmMainMenuSelection`'s
 * post-confirm delay). Like phase 5, no `return 1` has been found anywhere
 * in phases 0/2/3/6/7/8/9 or the outer `Init/Update/ExitFrontEndState`
 * trio, so its own entry point is still unconfirmed - it may be dead code,
 * or reached from phase 0's still-unported internal sub-state machine.
 *
 * Phase 4 (`UpdateSoundOptionsMenu`, game/OptionsMenu.c,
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
 * `FrontEndEntry` (phase 7) when resuming the front end from a paused
 * Hole Preview (state 19/0x13) - and its OWN exit logic cross-confirms
 * that 2nd path independently: pressing the confirm button always exits
 * to phase 3 (main menu), but pressing back checks
 * `g_prevGameStateIndex == 0x13` (GAME_STATE_HOLE_PREVIEW) and, if true,
 * re-requests state 19 to resume the paused round instead of falling
 * through to the main menu.
 * See game/OptionsMenu.h for the full struct/field writeup.
 *
 * Phase 5 (`FrontEndAwaitSaveSlotSelectLoad`,
 * game/FrontEndAwaitSaveSlotSelectLoad.c) is a ScreenFadeOverlay
 * non-visual completion gate (SCREEN_FADE_OVERLAY_KIND_TIMER) - once its
 * elapsed/duration timer completes, it queues a transition to
 * `g_gameStates` index 11 or 21 (`GAME_STATE_SAVE_SLOT_SELECT`/
 * `GAME_STATE_SAVE_SLOT_DELETE`, selected by the front-end state's own byte 3;
 * both indices hold byte-identical init/update/exit function pointers -
 * `InitSaveSlotSelectState`/`UpdateSaveSlotSelectState`/`ExitSaveSlotSelectState`,
 * confirmed via a raw dump of the g_gameStates table itself, not a name
 * coincidence) - RESOLVED 2026-09-05: this phase's real job is "show the
 * PLAY WHICH GAME? save-slot-select screen after this load finishes", not
 * playing a movie - see game/SaveSlotSelectDraw.c's own top comment
 * (DrawSaveSlotSelectScreen/DrawSaveSlotBox, the real draw
 * routines this state's own update function calls) and include/game/
 * SaveSlotSelectState.h for the full writeup. Not a title screen either
 * (it's mid-game, gated behind the shared ScreenFadeOverlay non-visual
 * completion timer, using the same setup call as
 * game/OptionsLanguageSetting.c's phase 8).
 *
 * CORRECTED 2026-09-12 (this paragraph's own "no confirmed entry point"
 * claim, below, was stale): game/FrontEnd.c's own later,
 * exhaustive return-value enumeration across all 10 g_frontEndPhaseHandlers
 * entries found phase 5 IS real - reached exclusively via
 * `UpdateMainMenuState`'s own `(cursor < 2) ? 5 : 4` return
 * (UpdateMainMenuState) - so this phase is confirmed
 * reachable, unlike phase 1 (see include/game/FrontEndPhase.h's FrontEndPhase
 * enum for the current status of every phase). */

/**
 * @note Address: 0x80022DB0
 * @note Size: 0x8
 * @note Match: 100% (fuzzy)
 *
 * Phase 9 of g_frontEndPhaseHandlers: an always-idle placeholder ("stay in
 * place", never used as an entry phase by anything found so far).
 */
s32 FrontEndIdle(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds) {
    return -1;
}

/**
 * @note Address: 0x80022DB8
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Phase 6 of g_frontEndPhaseHandlers: runs exactly once on a genuine first
 * boot (`g_prevGameStateIndex == -1`, via `FrontEndEntry`'s
 * phase-0 path - the chain isn't fully traced from 0 to 6 yet). Sets a
 * byte flag and the default language, then returns to phase 7 (the same
 * "waiting" entry state) - a one-time default-language bootstrap, not a
 * menu selection itself.
 */
s32 FrontEndFirstBoot(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds) {
    g_gameSettings.language = GAME_LANGUAGE_ENGLISH;

    SetLanguageStringTables(GAME_LANGUAGE_ENGLISH);

    return FRONT_END_PHASE_ENTRY;
}
