#ifndef _GAME_GAMESTATE
#define _GAME_GAMESTATE

#include <dolphin/types.h>
#include "game/CharacterStats.h"
#include "game/LevelTransitionParams.h"
#include "game/Actor.h"
#include "game/MotionSweep.h"
#include "game/CatalogDisplay.h"
#include "game/ThrowResultScreen.h"
#include "game/TextureCacheEntry.h"
#include "game/ActorSnapshot.h"

/* Per-slot function-pointer types for g_gameStates' entries - one per
 * dispatch slot, each matching the real per-slot calling convention
 * (resolved from MainLoop's dispatch disasm cross-checked against every
 * entry function's decompiled body): init = void, update = (s32
 * elapsedTicks), exit = void. MainLoop's apparent 2/4-argument dispatch
 * shapes are register artifacts of the indirect-call pointer loads and the
 * 30Hz (elapsed+1)/2 division, not real arguments (no entry function reads
 * them) - so MainLoop still casts each pointer to the exact dispatch shape
 * it issues at each call site (see src/game/MainLoop.c). The one table
 * entry whose stored function doesn't fit its slot's type is the sentinel:
 * all 3 of its slots alias the same `void(void)` no-op stub, so its own
 * update slot keeps a single cast (see src/game/GameStates.c's table). */
typedef void (*GameStateInitFunc)(void);
typedef void (*GameStateUpdateFunc)(s32 elapsedTicks);
typedef void (*GameStateExitFunc)(void);

/* Real Dolphin/Kero game-state dispatch table (0x80164600, size 0x114 = 23
 * entries * 0xC bytes), confirmed via disasm of MainLoop/RunBootSequence
 * (the latter formerly fn_800059C0, the two adjacent functions this table
 * was originally identified from): each entry is 3 function pointers
 * (init/update/exit) for one top-level game state (title, menus, gameplay,
 * etc). Entry 22 (the last) is a sentinel whose init/update/exit all point
 * at the same address (0x80006238, Nop_80006238 - a real no-op stub, not
 * an unclaimed function) - not a real state. The per-slot calling
 * convention is uniform (init: void, update: (s32 elapsedTicks), exit:
 * void) - see the three slot typedefs above and src/game/GameStates.c's
 * resolved note; MainLoop's 2/4-argument dispatch shapes are register
 * artifacts of the pointer loads / 30Hz division, not real arguments. These
 * are typed per-slot function pointers (not void*, since object pointer <->
 * function pointer conversion isn't guaranteed by the language even on this
 * ABI), cast to the exact dispatch shape at each call site - same
 * convention as GXInit.h's other dispatch tables. */
typedef struct GameStateEntry {
    GameStateInitFunc init;
    GameStateUpdateFunc update;
    GameStateExitFunc exit;
} GameStateEntry;

extern GameStateEntry g_gameStates[23];

/* Top-level game-state indices for g_gameStates (0-21 = the 22 real states,
 * 22 = the sentinel entry documented above). Full identification writeup
 * (DVD asset string per state's init, the language-string mode-name table,
 * states 11/21's shared function-pointer identity) lives in the
 * kero_mainloop_exoskeleton memory - not repeated here. States 9/13/15/19/20
 * were confirmed 2026-09-05 via real screenshots and/or decompiled scoring
 * logic (see each state's own comment below) - state 12 is the Japanese release's title/mode-select screen, left
 * unreachable in this build. */
typedef enum GameStateIndex {
    GAME_STATE_FRONT_END = 0,           /* loading screen / boot screen-fade overlay, shared with GameBoot.c */
    GAME_STATE_LOGO = 1,              /* logo/splash router (game/LogoState.c) - NOT a menu */
    GAME_STATE_CHAMPION = 2,          /* Champion mode / single-player - InitLevelState, UpdateLevelState, ExitLevelState */
    GAME_STATE_WORLD_HUB = 3,         /* The hub between courses (its planet carousel also
                                       * appears in VS mode): a 12-phase state (include/game/WorldHubState.h). It
                                       * includes the FUV room (the mirrored floor UpdateWorldHubState
                                       * draws outside phases 7-10), hint menus (phases 1-3) and the
                                       * 5-planet carousel (UpdateCourseSelectSelection, phase 7). */
    GAME_STATE_PICWICK = 4,         /* 3-tab FROGS/ITEMS/OPTIONS management screen, shown by the hub-world companion character "Basket-kun" (English localization: Picwick, whose avatar appears in the screen's own corner) - loads basket%s.db. NOT a minigame - CORRECTED, was misidentified as "Basketball" from the asset filename alone; confirmed via the user's own game knowledge plus a real screenshot of the menu. */
    GAME_STATE_SHOP = 5,              /* item Shop (loads shop%s.db) - "Shop" is OUR name inferred from the
                                       * DVD filename, per this project's usual convention. A real screenshot
                                       * (PS2 version, not GC-confirmed - but PS2/GC menu screens have matched
                                       * closely everywhere else checked this session) shows the actual on-screen
                                       * title/background watermark reads "Vending Machine" instead, with a
                                       * "Buy an item"/"Stock it"/"Open Picwick" UI - real confirmed item
                                       * description shown ("Power-Fuel - Doubles the energy frogs get from
                                       * Frog-Fuel.") matches this session's already-landed item table
                                       * (sweep_data_8024B138.c's g_stockedItemTableEnglish) word-for-word. Kept the enum
                                       * name as-is (Shop/vending-machine are the same real concept, unlike the
                                       * Bocap/Bottle-Cap case), but the real in-universe framing is a vending
                                       * machine, not a staffed shop. */
    GAME_STATE_SOUND_TEST = 6,        /* Sound Test debug menu (confirmed via "SFX %3d:%s"/"VOX %3d:%s" strings) */
    GAME_STATE_RESULTS = 7,           /* RECONCILED 2026-09-05 (decompiled Init/Update/ExitResultsState,
                                       * see game/ResultsState.c/game/ResultsStateUpdate.c/
                                       * game/ResultsStateExit.c): results/ranking screen, but NOT where the
                                       * real hole-by-hole win-condition logic lives - all 3 confirmed real,
                                       * NonMatching landings (71%/88%/67% fuzzy match).
                                       *
                                       * `init` allocates the results-screen context blob and builds the
                                       * 3D character scene from the course's own scenery data, positioning
                                       * per-player UI records via ALREADY-COMPUTED rank/score bytes read
                                       * straight out of `g_levelTransitionParams` (`[0xA8+i]`/`+4+i*0x24`) -
                                       * it never computes a ranking itself, only displays one. `update` is a
                                       * pure per-frame UI tick (pad input routed through this screen's own
                                       * `g_resultsPhaseHandlers` substate dispatch table, widget animation, shared
                                       * screen-fade overlay/fade-state ticks) - no score/hole-count field anywhere. `exit`
                                       * is real post-round REWARD/unlock bookkeeping (course-completion
                                       * counters, sound-test/gallery unlock flags, a persistent points/money
                                       * total on `g_currentSaveSlot+0x70`) gated on the already-known rank
                                       * byte - converts a known outcome into save-file rewards, doesn't
                                       * determine the outcome.
                                       *
                                       * THE REAL ANSWER: see GAME_STATE_SCORECARD (9) below - the actual
                                       * "highest total wins" / "most holes won" win-condition computations
                                       * were found there, not here. This state is purely a results/rewards
                                       * DISPLAY screen. */
    GAME_STATE_GASHAPON = 8,          /* Gashapon capsule-toy minigame (loads gashpong%s.db) */
    GAME_STATE_SCORECARD = 9,         /* RESOLVED 2026-09-05 (decompiled UpdateScorecardState/
                                       * InitScorecardState, see game/ScorecardStateUpdate.c/
                                       * game/ScorecardStateInit.c - ExitScorecardState was already landed
                                       * in game/ScorecardState.c): golf scorecard/round-summary (9-row x
                                       * 6-column tile grid, confirmed via `update`'s own draw loop) - THIS IS
                                       * WHERE THE REAL HOLE-BY-HOLE WIN-CONDITION LOGIC LIVES, for BOTH
                                       * remaining string-table rulesets. Both functions are real, honest
                                       * NonMatching landings (45%/47% fuzzy match - lower than most of this
                                       * project's landings; several field names are working guesses, see each
                                       * file's own comment) but the CONTROL FLOW and every global/field this
                                       * writeup cites is confirmed via direct disasm, not guessed.
                                       *
                                       * `init`'s exit-reason byte (`g_levelTransitionParams[0]`) selects one of
                                       * 2 completely different code paths depending on whether this is a
                                       * 2-player head-to-head round (reason 4 or 5) or a normal round (Champion
                                       * or Stroke Play):
                                       *
                                       * - STROKE PLAY ranking ("highest total after 4 holes wins",
                                       *   `kVsRuleTotalScoreDescEn`): the normal-round path runs a real descending
                                       *   SELECTION SORT of every player by their own `+0x10` field (the same
                                       *   `field0x7C` "score/time value" `game/LevelStateExit.c`'s own
                                       *   per-player copy-out already writes), correctly giving tied scores the
                                       *   SAME rank number (only advancing the rank counter when the running
                                       *   best value actually changes between picks) - a genuine "who has the
                                       *   higher total" computation, not just a display copy.
                                       *
                                       * - MATCH PLAY tally ("most holes won, 2-player", `kVsRuleMostHolesDescEn`): the
                                       *   head-to-head path compares the 2 players' own RUNNING CUMULATIVE
                                       *   hole-win counts (`g_levelTransitionParams[0x10]` vs `[0x34]` - the
                                       *   SAME 2 byte offsets, reused for a completely different purpose than
                                       *   the Stroke Play path above) and stamps the CURRENT hole (indexed by
                                       *   `g_currentSaveSlot+0x41`, a 0-based current-hole counter) with a
                                       *   win/lose/tie marker into 2 persistent 4-byte per-hole history arrays
                                       *   living inside `g_levelTransitionParams` itself (`+0x14..0x17`/
                                       *   `+0x38..0x3B`). Those same 2 running-total fields are THEN
                                       *   RECOMPUTED later in the SAME function from that 4-hole history
                                       *   (counting actual wins so far) - i.e. `InitScorecardState` is
                                       *   both the reader and the writer of the real cumulative tally, called
                                       *   once each time the scorecard is shown between holes.
                                       *
                                       * `update` independently confirms the SAME 2 fields are live match-state:
                                       * it checks `g_levelTransitionParams[0x10] == [0x34]` (an exact tie) and,
                                       * gated on the current hole/round reaching 4, draws a highlight quad and
                                       * draws a text line (`DrawMultilineText(0x56, ...)`) - a "the match is
                                       * tied" banner. This is the ONLY place found anywhere in this whole
                                       * investigation (across every LevelState/LevelStateAttractMode/
                                       * LevelStateStrokePlay/ResultsState function) where 2 players' own
                                       * totals are read back and compared against EACH OTHER.
                                       *
                                       * Both computations consume values `game/LevelStateExit.c`'s own
                                       * per-player copy-out already produces (`field0x7C`) - neither is a NEW
                                       * raw-throw-scoring computation - but this is where those values are
                                       * actually turned into a WIN DETERMINATION (a sorted placement, or a
                                       * head-to-head ahead/behind/tied comparison), closing the open question
                                       * both GAME_STATE_ATTRACT_MODE (16) and GAME_STATE_STROKE_PLAY (17)'s own
                                       * enum comments left open. */
    GAME_STATE_SAVE_SCREEN = 10,      /* RENAMED 2026-09-11 from "GAME_STATE_MOVIE" - that name described the
                                       * mechanism (a real short looping background FMV, confirmed via disasm)
                                       * but not the actual screen: user-confirmed (from playing the game) this
                                       * is the SAVE GAME screen - looping FMV + Yes/No "save your progress?"
                                       * prompt, then a 2nd Yes/No "quit to title?" prompt. Also confirms a real
                                       * secret achievement: `UpdateSaveScreenActorState` (game/UpdateSaveScreenActorState.c, dispatch slot 0)
                                       * increments a u16 counter at `g_currentSaveSlot+0x84` (currently unnamed,
                                       * inside SaveSlotState.h's pad80 gap) every time the player saves, capped
                                       * at 50, firing a shared "game-progress event" notifier (`UnlockBottleCap`)
                                       * once it hits the cap - almost certainly the trigger for the secret
                                       * bonus playable character the user described unlocking after 50 saves.
                                       *
                                       * NOTE on save.db (revised - an earlier version of this comment overclaimed
                                       * a proven link): `InitSaveScreenState` (0x8009F668, not yet landed)
                                       * DOES compute `&g_stateAssetTable[0x1c/4]` (the table slot holding the literal
                                       * string "save.db") and pass it to `LoadStateScene` - but LoadStateScene's own
                                       * already-landed doc comment (game/LoadStateScene.c) confirms that argument is
                                       * NEVER read by its body, at all. The real DVD load this same function DOES
                                       * perform, via the already-landed `LoadDvdAssetEntry`, is for `savetex.cat`
                                       * (a different, already-known 12-slot texture-catalog table) - the save
                                       * screen's TEXTURE pack, not save.db. Where save.db (the dialogue/message
                                       * pack) actually gets loaded is NOT yet found - the filename/content match
                                       * to this screen (see kero_save_screen_bathroom_easter_egg memory) remains
                                       * real and strong, but is not proven at the code level. Don't restate the
                                       * "proven" framing from that memory's own stale first pass. */
    GAME_STATE_SAVE_SLOT_SELECT = 11, /* RENAMED 2026-09-05 from the historical "GAME_STATE_MOVIE2" - that name
                                       * was never based on decompiled content, just a guessed label for "the
                                       * other half of a byte-identical function-pointer pair" (see
                                       * GAME_STATE_SAVE_SLOT_DELETE below). Ground-truth disasm of this whole
                                       * cluster (game/SaveSlotSelectDraw.c's DrawSaveSlotSelectScreen/
                                       * DrawSaveSlotBox, was fn_8009AA44/fn_8009AFFC) shows no movie/FMV
                                       * playback anywhere - it reads g_saveDataBuffer's 4 real save-slot records
                                       * directly and draws each one's localized "Play Time"/"Money"/"NEW" labels,
                                       * CONFIRMING this is the user-identified "PLAY WHICH GAME?" 4-save-slot
                                       * picker screen. Its own init/update/exit trio (Init/Update/
                                       * ExitSaveSlotSelectState, game/SaveSlotSelectState.c) is reached from at least 3
                                       * confirmed real call sites: UpdateMainMenuState's "Start a game" confirm
                                       * (via g_frontEndPhaseHandlers phase 5, game/FrontEndAwaitSaveSlotSelectLoad.c),
                                       * UpdateHolePreviewLogic's own B-button "quit this round" path (game/
                                       * UpdateHolePreviewLogic.c), and UpdateCourseSelectTransitionOut's
                                       * own post-course "pendingTransitionKind == 1" dispatch (game/
                                       * UpdateCourseSelectTransitionOut.c) - all 3 read as genuine "return to
                                       * the top-level save/profile picker" exits, a coherent single role, not a
                                       * generic reusable "fade bridge". See GAME_STATE_SAVE_SLOT_DELETE below for
                                       * the shared-implementation "Delete a saved game" sibling. */
    GAME_STATE_JP_TITLE = 12,         /* The Japanese release's title/mode-select screen (user-confirmed).
                                       * Unreachable here: no code sets the next state to 12. It loads
                                       * "modesel.cat" (no language suffix; the US disc only has
                                       * modesel_en.cat), draws the JP menu atlas, plays movies in two of
                                       * its phases, and can still leave for VS setup (13), which checks
                                       * for a previous state of 12. */
    GAME_STATE_VS_SETUP = 13,         /* CONFIRMED 2026-09-05 - this IS the real "VS SETTINGS" ruleset-picker
                                       * screen (Stroke vs Match Play), the one screen shown between SELECT MODE's
                                       * "VS Mode" choice and the ENTRY/ASSIGN PLAYERS screens, per a real
                                       * screenshot walkthrough of the shipped game. Loads vsset.db. Reached via
                                       * RequestVsSetupTransition (game/RequestVsSetupTransition.c,
                                       * 0x8002A7E8), which is wired as ActorEvent opcode 369
                                       * (ActorInitValueHandlers.c) - i.e. fired from the SELECT MODE screen's own
                                       * scripted menu bytecode when "VS Mode" is confirmed, not from a plain C
                                       * call site. Per-frame update is UpdateVsSetupState
                                       * (game/VsSetupState.c, 0x8007D6CC, true 100%), which for each active
                                       * player calls UpdateVsSetupWizard (0x8007F544, see that function's
                                       * own header comment for the full real state-machine breakdown) - a single
                                       * state byte at +0x30 there drives not just the VS SETTINGS ruleset picker
                                       * itself (states 1/2, confirmed via the exact real Stroke/Match Play rule
                                       * description strings kVsRuleTotalScoreDescEn/kVsRuleMostHolesDescEn) but the entire rest of the
                                       * VS setup flow after it too (Assign Players/Character+Frog select/Get
                                       * Ready item shop - states 3-6). Not yet decompiled byte-for-byte (real
                                       * address/size/behavior confirmed via m2c + ground-truth disasm only - an
                                       * honest partial landing given the function's size, ~7KB with dozens of
                                       * still-unnamed struct fields). */
    GAME_STATE_CHARACTER_SELECT = 14, /* RESOLVED 2026-09-05 (decompiled InitCharacterSelectState,
                                       * UpdateCharacterSelectState, ExitCharacterSelectState,
                                       * game/CharacterSelectState.c,
                                       * 63/76/57% fuzzy respectively): CONFIRMED via real code
                                       * (not assumed) to be Champion mode's own single-player
                                       * character-selection screen - a SEPARATE implementation
                                       * from VS Mode's own "SELECT A CHARACTER AND FROG" screen
                                       * (game/UpdateVsArenaSetupState.c / GAME_STATE_VS_SETUP's
                                       * own UpdateVsSetupWizard). Real evidence for "separate,
                                       * not shared": a completely different struct (0x230-byte
                                       * CharacterSelectState blob at global `g_selectScreenState`, vs
                                       * VsArenaSetupState's own much larger/differently-shaped
                                       * blob) and a completely different state-machine mechanism -
                                       * this screen dispatches every per-catch-up-tick pad update
                                       * through a real, tiny 2-entry function-pointer table
                                       * (`g_characterSelectPhaseHandlers`: [0]=CharacterSelectPickPhase, the
                                       * main flat 5-entry selection cursor (NOT a rotating
                                       * carousel - see that function's own comment), 0x620 bytes;
                                       * [1]=CharacterSelectConfirmPhase, the shared loading-
                                       * bar "confirm and transition to GAME_STATE_LOGO" gate,
                                       * 0x110 bytes - both landed 2026-09-05), not VS's
                                       * own inline cursor/exclusion-bitmask switch. `init`
                                       * allocates/zeroes the blob, resets the scene/font
                                       * atlases, loads this screen's own DVD asset
                                       * (`g_mapSelCatPath`) into 2 message-texture-cache slots, and
                                       * seeds the shared screen-fade overlay via SetScreenFadeOverlayThresholds. `update`
                                       * advances a wrapping `highlightPulsePhase` float (a 2D
                                       * highlight-glow pulse, not a rotation angle) by real elapsed
                                       * time (not a catch-up-tick count), polls up to 4 controllers
                                       * per catch-up tick, ORs every active player's own `trg`
                                       * (from `g_levelTransitionParams`' own stride-0x24 per-
                                       * player array) into the input the phase table receives,
                                       * lazily allocates/frees a help-overlay handle (SetupHelpPopupWidget/
                                       * ReleasePadTriggerPopupRecord) gated on a `state->unk154` flag the phase
                                       * handlers themselves control, then draws 2 texture-bound
                                       * quad groups (a highlight-glow crossfade pair and a single
                                       * confirm-panel quad) each frame. `exit` tears the blob back
                                       * down (ambient sound channel reset, help-overlay/DVD-asset
                                       * free, scene reset). See
                                       * include/game/CharacterSelectState.h for the full field-by-
                                       * field struct writeup and include/game/
                                       * UpdateVsSetupWizard.h for the full 13->14->19->20
                                       * chain evidence this confirms from the OTHER direction (VS
                                       * Setup's own wizard hands off to this state on completion,
                                       * per that header's own real-relocation scan).
                                       *
                                       * OPEN WRINKLE FOUND 2026-09-18: UpdateVsArenaSetupState's OWN
                                       * case 10 ("GET READY all done", GAME_STATE_VS_ARENA's per-hole
                                       * re-setup, see include/game/UpdateVsArenaSetupState.h's unk55
                                       * field comment) ALSO stores this same literal 14 into
                                       * g_nextGameStateIndex - a 3rd confirmed real call site beyond
                                       * the wizard's 2 (state 5's "someone still unassigned" bail).
                                       * CharacterSelectState.c's own decompiled source has no
                                       * VS-mode-aware branch that would skip its own Champion-style
                                       * pick UI when arriving this way, so it's unresolved whether the
                                       * player genuinely sees that screen again after a VS Mode
                                       * per-hole re-setup completes, whether this case is rare/
                                       * unreachable in normal play, or whether there's an un-modeled
                                       * early-out - flagged as an open lead, not guessed at. */
    GAME_STATE_BOTTLE_CAP = 15,        /* RESOLVED 2026-09-05: the real Bottle Cap collectible gallery (internal DVD asset/state name "bocap", loads bocap%s.db) - user identified the in-game name from a screenshot session; confirmed in code via g_currentSaveSlot+0x32's 50-bit unlock bitmask and the real OpUnlockBottleCapAndAdvanceMilestone/OpTestBottleCapUnlocked/OpClearBottleCapUnlocked trigger functions (game/ActorEventHandlerCluster_80026A30.c), plus the full #1-50 name/description string table (game/sweep_data/sweep_data_8024B138.c). See game/BottleCapState.c/BottleCapState_2.c for the state's init/exit/per-frame-dispatch shell, and game/UpdateBottleCapGallery.c (was fn_8008BA30, NonMatching first-cut - hover-rotation/flash/cursor-pulse/reveal-sparkle orchestrator) + game/DrawBottleCapGalleryPanel.c (was fn_8008BEFC, NonMatching first-cut - background chrome/highlight/name-or-tagline-label/detail-panel draw pass) for the gallery screen's own real draw/logic, confirming the unlocked-name-vs-locked-tagline display mechanism exactly. */
    GAME_STATE_ATTRACT_MODE = 16,     /* RENAMED 2026-09-10 from GAME_STATE_SUDDEN_DEATH: CONFIRMED by the user
                                       * (own memory of playing retail Ribbit King, 2026-09-10) that what this
                                       * cluster had been calling "Attract Mode" is really the game's Attract
                                       * Mode - a single-player, unmotivated-random-shots demo loop with a
                                       * pulsing "DEMO" watermark, always shown as Hole 1/Turn 1 (the turn
                                       * counter never advances even across many throws), and a noticeably
                                       * quicker shot-to-shot pace than real play. Every one of these behavioral
                                       * claims now has a concrete mechanism in the decompiled code (see below).
                                       *
                                       * REAL TRIGGER MECHANISM (2026-09-10, was previously unresolved - see the
                                       * now-corrected game/FrontEndPhases.c top comment): `g_pendingPlayMode` (the
                                       * byte game/LogoState.c's own router switches on to pick this state vs
                                       * GAME_STATE_CHAMPION/GAME_STATE_STROKE_PLAY) is set to 1 in EXACTLY ONE
                                       * place in the whole game - `StartNewGameSetup` (game/NewGameSetup.c). That
                                       * function is reachable ONLY 2 ways, both classic attract-mode idioms, NOT
                                       * through the real "Start a game"/"Delete a saved game" menu items (cursor
                                       * 0/1 + A on the main menu goes to phase 5, the save-slot-select loading
                                       * gate, an entirely different path that never touches `StartNewGameSetup`
                                       * at all):
                                       *   1) `UpdateTitleScreenState` (game/TitleScreenState.c, phase 2 of
                                       *      `g_frontEndPhaseHandlers`) auto-calls `SeedNewGameRandomOrder`+
                                       *      `StartNewGameSetup` itself once `g_titlePromptTimeoutSeconds`
                                       *      (30.0f) of real time elapse with no PAD_BUTTON_START press - the
                                       *      literal 30-second idle-timeout attract-mode fallback.
                                       *   2) `UpdateMainMenuState`'s own PAD_BUTTON_B "quick start" shortcut
                                       *      (cursor-independent, see game/MainMenuState.h) forwards to the SAME
                                       *      phase 2 gate, which reaches the SAME 30-second timeout path if
                                       *      START still isn't pressed (or immediately re-triggers it on a
                                       *      repeat B/idle cycle).
                                       * So this state is NEVER reached by deliberately starting a real game -
                                       * it is a genuine, dedicated demo loop, resolving the "ordinary new-game
                                       * start can randomly land here" mystery the old FrontEndPhases.c comment
                                       * flagged as unexplained: there is no such thing as an "ordinary" landing
                                       * here at all.
                                       *
                                       * WHY IT LOOKS LIKE A DEMO (2026-09-10, mechanisms behind each user-
                                       * reported symptom):
                                       *  - Single player: `StartNewGameSetup` hardcodes
                                       *    `g_levelTransitionParams[2] = 1` (player count) unconditionally.
                                       *  - "Random" character: this state's own `InitLevelStateAttractMode`
                                       *    picks each player's costume via
                                       *    `lbl_8016E728[g_levelTransitionParams[4 + i]]`. For this path,
                                       *    `g_levelTransitionParams[4]` was set by `StartNewGameSetup` to a
                                       *    weighted-random 0-16 "starting hole" value
                                       *    (`lbl_8016E73C[MTRandomSmall() % 0x1B]`) - a field genuinely meant
                                       *    as a hole index in Champion's own flow, reused here (there is no
                                       *    real character-select step anywhere in the auto-start chain) as a
                                       *    costume lookup index instead. The "randomized" character the user
                                       *    remembers is this reused, randomly-seeded byte, not a deliberate
                                       *    demo character picker.
                                       *  - Always Hole 1/Turn 1, never advancing: nothing in this state's own
                                       *    update loop or its 10-entry `g_attractModePhaseHandlers` dispatch table (see
                                       *    game/LevelStateUpdateAttractMode.c's own extern comment) increments a
                                       *    hole/turn counter. The table's own slot 4 (`UpdateAttractModeRetryPhase`) "advances"
                                       *    by calling `StartNewGameSetup` AGAIN and re-entering this whole state
                                       *    from scratch (or bailing to `GAME_STATE_FRONT_END` on failure) - i.e.
                                       *    the demo loop cycles to a brand-new random preview, it never
                                       *    progresses hole-to-hole within one session, so any on-screen hole/turn
                                       *    display is left at its zeroed init value forever.
                                       *  - Pulsing "DEMO" watermark: CONFIRMED 2026-09-10.
                                       *    `UpdateLevelStateAttractMode`'s own draw path has one quad draw
                                       *    with NO Champion-mode equivalent at all - a fixed-position corner quad
                                       *    (`lbl_8029EA80..8029EA8C`) whose half-size pulses every frame as
                                       *    `pulse = 1.0f - shakeScale * fabsf(SinPoly(timeAccum, dt))`,
                                       *    i.e. exactly the `base + constant*abs(sin(timer))` pulsing shape the
                                       *    user independently described watching in-game, BEFORE being told this
                                       *    formula. `SinPoly` itself isn't decompiled yet, but its 2-float
                                       *    "phase, delta" signature and monotonically-accumulating 1st argument
                                       *    (`g_attractModeTime`, ticked every elapsed frame) are consistent with a
                                       *    sine-style oscillator. The quad's own real screen position, worked out
                                       *    from the 4 real retail float constants read directly from orig/
                                       *    GKREB2's DOL (`lbl_8029EA88`=150.0/`lbl_8029EA8C`=370.0 center,
                                       *    `lbl_8029EA80`=32.0/`lbl_8029EA84`=128.0 max pulse half-extents), comes
                                       *    out to screen X~22-278 / Y~338-402 (assuming 640x480 - left ~3-43%
                                       *    across, ~70-84% down) - matching the user's own independent
                                       *    description (given before being told these numbers) of the watermark
                                       *    sitting "on the left side of the screen near the bottom" exactly. The
                                       *    quad's own bound texture (`BindTextTexture` off a fixed render-slot
                                       *    handle, `g_actorTable[0x256]`) is DVD asset data, so the literal
                                       *    "DEMO" text itself can't be verified pixel-for-pixel by static
                                       *    analysis alone, but the draw mechanism/position/pulse-formula match is
                                       *    conclusive enough to treat this as closed. Checked the actual retail
                                       *    ISO data too (`orig/GKREB2/files/demo0-22.cat`, the real per-course
                                       *    attract-mode DVD assets `LoadStateScene` streams): each is a 6-entry
                                       *    zlib archive (matches this project's already-confirmed real zlib 1.1.3
                                       *    decompressor), and 2 of the 6 sub-assets are BYTE-IDENTICAL across
                                       *    every `demo*.cat` checked (course-independent, unlike the other 4) -
                                       *    consistent with a shared, persistent overlay asset rather than
                                       *    per-course level content. Decoding those bytes into an actual image
                                       *    needs `LoadStateScene`'s own container/texture-header format decompiled
                                       *    first (not done anywhere in this project yet, no existing GX-texture
                                       *    tooling to lean on) - flagged as a real follow-up lead, not chased
                                       *    further this pass.
                                       *  - Quicker shot-to-shot pacing: this state's `update` already runs a
                                       *    structurally simpler per-frame path than Champion's (no "message
                                       *    pending" gate at all - `AccumulateLevelTickAndCStickDelta`/`fn_8006E1CC` and the per-state
                                       *    dispatch always take Champion's "no message pending" fast path, see
                                       *    game/LevelStateUpdateAttractMode.c's own top comment) - a real,
                                       *    already-documented mechanism that plausibly contributes to the
                                       *    quicker pacing the user noticed, though no specific SKIPPED state has
                                       *    been pinned down yet; open lead for a future pass.
                                       *  - Unmotivated, random-looking shots: PARTIALLY CONFIRMED, PARTIALLY
                                       *    RETRACTED 2026-09-10. Slot 0 of this table (`SetupBallisticPowerTurnState`) computes
                                       *    the SAME ballistic "power" value via
                                       *    `CalcProjectileRange`/`ComputeXZDistance`/`SinCosPoly` that Champion
                                       *    mode's own per-turn setup (`SetupLevelStateTurn`) uses to aim toward the real
                                       *    target distance - this part stands: Attract Mode shares the real
                                       *    smart-targeting math, it doesn't run a randomized one. Slot 1
                                       *    (`SetupAimTurnState`) delegates further power/aim logic to `ApplyAttractAimInput`
                                       *    (now landed, 76.4% fuzzy match, same 1632-byte size as retail) - but
                                       *    an EARLIER PASS of this comment wrongly characterized that function as
                                       *    a "hold the stick to charge power" mechanic and used it to explain the
                                       *    unmotivated-shots behavior. THE USER, who has actually played retail
                                       *    Ribbit King, corrected this: real shot power comes from a bar that
                                       *    auto-moves left-to-right, stopped by a button press (stop position =
                                       *    power, with a special powered-up animation at the far right and a
                                       *    weak "tripping" animation at the far left) - NOT from holding an
                                       *    analog stick. That auto-moving-bar/stop-button mechanic has NOT been
                                       *    located in the code yet, so `ApplyAttractAimInput`'s real field semantics (what
                                       *    `ctx->388`/`padEvent->0xE`/`0xF` actually represent) are open again -
                                       *    see that file's own corrected top comment. The "unmotivated shots"
                                       *    explanation is back to an open lead, not a confirmed mechanism. Also
                                       *    noted by the user: a "shake the stick left/right" minigame triggers
                                       *    when caught by a snake, and a separate "3-2-1-press" countdown
                                       *    minigame triggers near an elephant - neither obviously connects to
                                       *    this dispatch-table cluster, but worth keeping in mind as OTHER real
                                       *    stick/button-timing mechanics exist in this game, should either
                                       *    surface while chasing the real power-bar code. `UpdateAttractModeRetryPhase` (slot 4)
                                       *    is now landed too (game/UpdateAttractModeRetryPhase.c, 84.4% fuzzy match) - confirms
                                       *    the "auto-cycle to another random preview" mechanism cited above, no
                                       *    new leads on the power bar. `UpdateAttractModePowerPhase` (slot 2) is landed too
                                       *    (game/UpdateAttractModePowerPhase.c, 87.2% fuzzy match) - a generic sub-state advance
                                       *    gate, also no new power-bar lead. `UpdateAttractModeDialogPhase` (slot 5) is landed too
                                       *    (game/UpdateAttractModeDialogPhase.c, 94.0% fuzzy match) - a UI dialog setup/poll/
                                       *    teardown state, no new power-bar lead. `UpdateAttractModeCameraPhase` (slot 6) is
                                       *    landed too (game/UpdateAttractModeCameraPhase.c, 74.4% fuzzy match) - a small render/
                                       *    link-chain sub-state machine, also no new power-bar lead. `DispatchAttractModeAimReaction`
                                       *    (slot 3, by far the largest of this table's 10 entries) is landed too
                                       *    (game/DispatchAttractModeAimReaction.c, 82.2% fuzzy match) - it hosts its OWN internal
                                       *    31-entry jump table dispatching on the currently-thrown target's own
                                       *    animation-state byte, i.e. the real per-target-"kind" AIM/FLIGHT-
                                       *    REACTION resolve step (syncing a trailing marker's position/rotation
                                       *    to the target via a real 3D dot-product+cross-product axis-angle
                                       *    computation as it flies, plus assorted landing/bounce sound-and-VFX
                                       *    reactions) - confirms this cluster's shared "claim/aim/resolve" shape
                                       *    yet again, no new power-bar lead (no auto-moving-bar/stop-button logic
                                       *    anywhere in it either). ALL 10 of `g_attractModePhaseHandlers`'s dispatch slots are
                                       *    now landed as real source - none of them hide the real power-bar/
                                       *    stop-button mechanic (see the RETRACTED note above for the "hold the
                                       *    stick" false lead).
                                       *
                                       * REAL POWER-BAR MECHANIC FOUND 2026-09-10 (in Champion mode's own per-turn
                                       * flow, not this Attract Mode cluster - confirmed via disasm + raw retail
                                       * DOL byte reads, not a guess): Champion mode's real per-turn dispatch table
                                       * (`g_championStateHandlers`, see game/ChampionLevel.c) has
                                       * states 1->2->3 implementing exactly the mechanic the user described. State
                                       * 1 (`UpdateChampionAimPhase`, landed 2026-09-10, game/UpdateChampionAimPhase.c, 79.6% fuzzy
                                       * match) is the AIM phase - confirmed via full ground-truth disasm: resets
                                       * the meter value (`g_levelData+0x468`) to 0.0 and fades the meter widget
                                       * in via the already-landed `SetSlotModeFlag`, then lets the active
                                       * player steer a real paired-single tilt-blended aim reticle (D-pad/stick
                                       * tilt -> a `ps_madds0` blend toward the marker's own waypoint fields,
                                       * clamped so the new position can't cross a real hole/target reference
                                       * point via `GetSkyDomePosition` + a `ComputeDistance3D` threshold gate) before a
                                       * confirm press advances to state 2. Also has a "pause requested" early-out
                                       * (any pad's `trg` bit 0x1000 while `g_levelTransitionParams[0] != 7`
                                       * advances to state 5) not present in any sibling state. State 2
                                       * (`UpdateChampionPowerPhase`, landed 2026-09-10, game/UpdateChampionPowerPhase.c, 98.4% fuzzy match)
                                       * is the POWER phase - arms the meter's oscillation via the already-landed
                                       * `InitAspectRatioStructAndPlaySound` (game/InitAspectRatioStructAndPlaySound.c), then either waits for a real confirm
                                       * button press or (no active pad - the AI/no-controller path) auto-stops
                                       * once the live meter crosses a per-round threshold (`g_levelData+0x710`).
                                       * The oscillator itself is the already-
                                       * landed `UpdateSlotModeIntegrator` (game/UpdateSlotModeIntegrator.c), called unconditionally every
                                       * frame from `UpdateLevelState` regardless of per-turn state: its own
                                       * `case 3` genuinely ping-pongs `g_levelData+0x468` between confirmed real
                                       * bounds `lbl_8029CA20` (0.0f) and `lbl_8029C9AC` (1.0f), flipping direction
                                       * at each bound - a real bounded bidirectional bar, not a one-shot ramp.
                                       * The stop button freezes it via the already-landed, TRUE-100%-confirmed
                                       * `fn_80010130` (`src/game/sweep/sweep_80010130.c` - a trivial 3-instruction
                                       * function, `ctx[0x1D] = 4;`, switching the widget out of its oscillating
                                       * sub-state). So the bar's live 0.0-1.0 position lives at `g_levelData+
                                       * 0x468`, matching the user's own description (0.0 = left/"tripping",
                                       * 1.0 = right/"powered-up") exactly.
                                       *
                                       * CONFIRMED 2026-09-10: all 3 turn states (1/AIM, 2/POWER, 3/SWING) are
                                       * now landed as real source, tracing the power-bar mechanic end to end.
                                       * State 3 (`UpdateChampionSwingPhase`, 0x8000A10C, 0xA00 bytes, landed as
                                       * game/UpdateChampionSwingPhase.c, 84.1% fuzzy match) IS the SWING phase (renamed from
                                       * "RESOLVE" per the user's own naming call - this is the actual throw/
                                       * swing action, not just internal outcome bookkeeping) - on its own
                                       * first entry, it resolves the captured `g_levelData+0x468` power value
                                       * into one of 4 real outcome "kinds" via disasm-confirmed thresholds (both
                                       * compile as `fcmpo`+`cror eq,gt,eq`, i.e. real `>=` tests, cross-checked
                                       * at 0x8000A2E8/0x8000A2F4):
                                       *   - power < 0.25 (`lbl_8029C92C`): THE REAL "TRIPPING/WEAK" OUTCOME -
                                       *     kind 4, sound event 0x12F, `StartRandomLob`.
                                       *   - power >= 0.98 (`lbl_8029C940`, or >= 0.95/`lbl_8029C944` for a
                                       *     costume variant where `g_levelData+0x29C == 8`) AND a 2nd gate
                                       *     (`+0x300 >= +0x304`, target already resolved): THE REAL
                                       *     "POWERED-UP" OUTCOME - kind 0, sound event 0x130, `+0x468` clamped
                                       *     to 1.0, `StartWalkerSweepUnscaled`.
                                       *   - a pre-set "full power" flag (`+0x4 & 1`, set by an earlier state):
                                       *     kind 6, sound event 0x12E, `StartWalkerSweep`.
                                       *   - otherwise (0.25 <= power < threshold): a real "default/mid-power"
                                       *     outcome - kind 2, sound event 0x12E, `StartWalkerSweepUnscaled`.
                                       * Each kind picks a per-target animation/flag pair from the SAME
                                       * `lbl_801693F4` row table game/DispatchAttractModeAimReaction.c's own per-target-"kind"
                                       * dispatch uses. After this first-frame resolve, the rest of the function
                                       * is a per-frame 31-way switch on the target's own animation-controller
                                       * state byte (`jumptable_80164908`) that is a structural TWIN of
                                       * game/DispatchAttractModeAimReaction.c's own internal 31-entry dispatch (same case
                                       * groupings, same callees) - the real per-target flight/landing-reaction
                                       * step, confirming this "claim/aim/resolve" shape is shared between
                                       * Champion and Attract Mode, not two separate mechanisms. State 1
                                       * (`UpdateChampionAimPhase`, 0x8000AC44, 0xA34 bytes, landed as game/UpdateChampionAimPhase.c,
                                       * 79.6% fuzzy match) is the AIM phase, described above. The power-bar
                                       * mechanic itself (arm/oscillate/stop/resolve) is now fully traced end to
                                       * end through real landed source - this investigation is CLOSED.
                                       *
                                       * Also found in passing: `StartNewGameSetup` stores its "auto-started"
                                       * marker as `g_levelTransitionParams[0x96] = 1` - a plain BYTE store, but
                                       * every other site (game/CharacterSelectState.c, game/
                                       * ForwardLevelTransitionFlagBits.c, etc.) treats offset 0x96 as a big-
                                       * endian `u16` flags field and only ever touches its bit 0 (mask 1). A
                                       * byte store to the field's first byte therefore sets bit 8 (0x100) of
                                       * that u16, NOT bit 0 - a genuinely distinct flag bit from every other
                                       * known user of this field. No reader of bit 8 has been found yet (not
                                       * copied into `g_levelData` by this state's own `init`) - plausibly an
                                       * "this session was auto-started" marker consumed by one of the
                                       * still-undecompiled callees above, but unconfirmed; flagged for a future
                                       * pass rather than guessed at.
                                       *
                                       * Aside from the trigger/framing correction above, this state's `init`/
                                       * `exit` remain near-verbatim siblings of Champion mode's own
                                       * (game/LevelState.c/LevelStateExit.c) - same g_levelData blob, same
                                       * per-player copy-out on exit, keyed to the SAME 40-course pool (its own
                                       * background color is picked via the identical "0x1D/0x1C special-case,
                                       * else (courseIndex-8)/4" mapping Champion's DVD-asset-table indexing
                                       * uses) - and its `update` still has the universal "any button instantly
                                       * bails to GAME_STATE_FRONT_END" check documented below, which independently
                                       * corroborates the attract-mode conclusion (a real player can skip the demo
                                       * with almost any press, exactly like a classic GameCube attract loop):
                                       * every single elapsed frame, for ALL 4 pad slots (not just the active
                                       * player), if that pad has ANY of A/B/X/Y/START/Z/R/L newly pressed
                                       * (mask 0x1F70 - everything except the D-pad), this INSTANTLY queues an
                                       * unconditional transition back to GAME_STATE_FRONT_END (state 0) -
                                       * confirmed via ground-truth disasm, not a guess. Champion's own analogous
                                       * "reset" check requires a SPECIFIC held combo (START+B+X) by the ACTIVE
                                       * player only, and even then just sets a flag rather than forcing an
                                       * immediate exit.
                                       *
                                       * CAVEAT RESOLVED 2026-09-05: state 0x10's own separate 10-entry per-state
                                       * dispatch table (`g_attractModePhaseHandlers`, see game/LevelStateUpdateAttractMode.c's
                                       * own extern comment and game/sweep_data/sweep_data_8016A5F8.c's own
                                       * definition/comment for the full disasm writeup) is now decoded enough to
                                       * answer the open question: NONE of its 10 entries implement hole-by-hole
                                       * win detection or any player-vs-player score comparison. All 10 are the
                                       * SAME generic "per-target-kind" claim/aim/resolve mini state machine
                                       * already independently characterized elsewhere in this codebase (the
                                       * `g_strokePlayPhaseHandlers`/`lbl_8016C458` table family in sweep_data_8016A5F8.c,
                                       * confirmed reused by Champion mode's own per-item dispatch too) - i.e. the
                                       * generic "claim a lily-pad target, aim, resolve the throw's score/combo
                                       * bonus, show a caption+SFX pair, then move on" mechanic every mode shares,
                                       * not something Attract-Mode-specific. Ground-truth disasm of all 10 real
                                       * targets (SetupBallisticPowerTurnState/800966BC/80096540/80095BFC/80095B94/80095194/
                                       * 80094F40/80069BE0/TryClaimFlaggedSlot2/80094BFC) found: slot 8
                                       * (already-landed `TryClaimFlaggedSlot2`) is the generic slot-claim
                                       * primitive; slot 7 (0x80069BE0, the largest at 0x1494 bytes) computes a
                                       * per-throw score/combo value and picks one of 14 caption+SFX pairs via a
                                       * jump table keyed off a small "outcome kind" byte - real per-throw
                                       * scoring feedback, not match-level bookkeeping; slot 9 (0x80094BFC) is a
                                       * "wait for the throw to land, then pick the next per-kind table via the
                                       * shared `lbl_8016E7A4` row/col remap" step; slot 4 (0x80095B94) is
                                       * genuinely interesting - it calls `StartNewGameSetup` (the SAME
                                       * attract-mode auto-start entry point documented above) again from INSIDE
                                       * this state, and on failure directly sets the
                                       * real global transition bits (`g_gameStateFlags |= 0x1000`,
                                       * `g_nextGameStateIndex = GAME_STATE_FRONT_END`, `g_pendingStageIndex = 0`) to bail
                                       * back to the loading screen - i.e. this is the mechanism that lets the
                                       * "quick look at your course" scene auto-cycle to another random preview
                                       * (or bail out) entirely on its own, with no player input, reinforcing
                                       * (not undermining) the "skippable preview/bumper, not real competitive
                                       * play" conclusion above. No field resembling a per-player hole-win
                                       * counter, no comparison against a small cap (e.g. "first to 1", "up to
                                       * 4"), and no call into anything resembling the results/scorecard states
                                       * (7/9) was found anywhere in this table. Also checked and ruled out as
                                       * alternate homes for the real hole-scoring text: game/LevelStateAttractMode.c's
                                       * own `init` (no win-tracking setup) and game/LevelStateExitAttractMode.c's
                                       * own `exit` (a pure per-player placement/score COPY-OUT into
                                       * `g_levelTransitionParams`, structurally identical to Champion's own exit
                                       * - no player-vs-player comparison), and game/LogoState.c's own routing
                                       * into this state (a random course-index check only, no win-count read).
                                       * GAME_STATE_STROKE_PLAY (17) - the one other state sharing this same
                                       * "kind" dispatch-table family - has now ALSO been decompiled (2026-09-05,
                                       * see game/LevelStateStrokePlay.c/LevelStateUpdateStrokePlay.c/
                                       * LevelStateExitStrokePlay.c). "Genuine Attract Mode demo loop, not real
                                       * competitive gameplay" is the CLOSED conclusion for THIS state (0x10),
                                       * user-confirmed 2026-09-10; state 17's own, separate conclusion is
                                       * written on its own enum entry below. */
    GAME_STATE_STROKE_PLAY = 17,      /* RESOLVED 2026-09-05 (decompiled InitLevelStateStrokePlay,
                                       * UpdateLevelStateStrokePlay, ExitLevelStateStrokePlay,
                                       * see game/LevelStateStrokePlay.c/LevelStateUpdateStrokePlay.c/
                                       * LevelStateExitStrokePlay.c): the enum name "Stroke Play" is CONFIRMED
                                       * correct, not "Match Play" - real, strong evidence this is a deliberately
                                       * selectable alternate mode, not misassigned/cut content:
                                       * game/LogoState.c's own real `UpdateLogoState` explicitly
                                       * `switch`es on `g_pendingPlayMode` (0 = Champion, 1 = Attract Mode, 2 = Stroke
                                       * Play) to pick `g_nextGameStateIndex`, and
                                       * game/ActorEventHandlerCluster_8002A358.c's own already-decompiled
                                       * `fn_8002A3EC` (a real `g_actorEventOpcodeTable` entry, i.e. genuine
                                       * scripted in-game trigger content, not test/debug code) explicitly sets
                                       * `g_pendingPlayMode = (lbl_8029C156 != 0) ? 2 : 0` - choosing between starting a
                                       * Champion run or a Stroke Play run via one parameter. This is a single
                                       * binary mode selector (Champion vs Stroke Play), not anything requiring a
                                       * 2-player-only comparison - which is one real piece of evidence against
                                       * "Match Play" (`kVsRuleMostHolesDescEn`'s own 2-player-only wording) being the
                                       * better name here.
                                       *
                                       * Real behavior: `init` (game/LevelStateStrokePlay.c) is a near-verbatim
                                       * sibling of Attract Mode's own init, with 5 confirmed real differences
                                       * (a UI-rect setup call, `WriteS16RecordFields`, that is its ONLY call site in the
                                       * entire retail binary; an extra ambient-sound-channel 7..4 reset that runs
                                       * at INIT time, not just exit; a `g_currentSaveSlot->0xC8` propagation into
                                       * 2 `g_levelTransitionParams` fields; no
                                       * "already-shuffled round-data" special case; and a `SpawnGlowRingNode()`
                                       * registration) - see that file's own top comment for the full writeup.
                                       *
                                       * `update` (game/LevelStateUpdateStrokePlay.c) is structurally the CLOSEST
                                       * match anywhere in the project to Champion mode's own real
                                       * `UpdateLevelState` - it has the SAME "message pending" branch
                                       * Champion has (Attract Mode's own update has none at all), and the
                                       * "should this frame's dispatch run" decision (Champion's own inlined
                                       * reset-combo/terminal-state check) is factored into a real shared helper,
                                       * `IsLevelMessageHoldingDispatch` (same reset-combo mask 0x1600, same 5 terminal states -
                                       * now decompiled, in that same file). There is NO universal "any button
                                       * exits to the loading screen" mechanic anywhere (confirmed: no
                                       * `g_nextGameStateIndex`/`g_gameStateFlags` write anywhere in this
                                       * function) - unlike Attract Mode, this state does NOT auto-bail on input,
                                       * i.e. it runs real, played-out gameplay rather than a skippable preview.
                                       * The per-frame substate dispatch goes through `g_strokePlayPhaseHandlers`, the SAME
                                       * generic "claim a lily-pad target, aim, resolve the throw's score/combo,
                                       * show a caption+SFX pair" mini state machine family Attract Mode's own
                                       * separate `g_attractModePhaseHandlers` table is a documented sibling of - i.e. the
                                       * actual per-throw gameplay tick is the SAME shared mechanic every mode
                                       * uses, not something StrokePlay-specific.
                                       *
                                       * `exit` (game/LevelStateExitStrokePlay.c) is EVEN MORE stripped down than
                                       * Attract Mode's own exit: it has NO finisher-list-driven rank copy at all
                                       * (no read of `ctx[0xD]`/`ctx[0x10+j]` anywhere, confirmed via disasm) -
                                       * only the generic "same address every retry" fallback loop, bounded by the
                                       * plain player count. Despite `update` being the closest-to-Champion
                                       * gameplay tick found anywhere in this investigation, `exit` carries LESS
                                       * per-hole bookkeeping than even Attract Mode's.
                                       *
                                       * THE SPECIFIC QUESTION THIS INVESTIGATION SET OUT TO ANSWER: does state 17
                                       * implement EITHER remaining unimplemented string-table ruleset - Stroke
                                       * Play's own "highest total score after 4 holes wins" (`kVsRuleTotalScoreDescEn`) or
                                       * Match Play's "2-player, most holes won" (`kVsRuleMostHolesDescEn`)? NEITHER was
                                       * found in these 3 functions: no per-player running-total-score field, no
                                       * "have we played 4 holes yet" check, no highest-score/most-holes-won
                                       * comparison, and no 2-player-only gating anywhere in init/update/exit.
                                       * The per-throw dispatch table (`g_strokePlayPhaseHandlers`) was independently confirmed
                                       * (same method as Attract Mode's own `g_attractModePhaseHandlers`) to hold only the
                                       * generic per-throw scoring/feedback mini state machine, not match-level
                                       * bookkeeping. Best-supported conclusion: whatever real per-hole win/total
                                       * tallying exists for ANY mode (Champion included - Champion's own exit,
                                       * game/LevelStateExit.c, has real finisher-list copy-out but likewise no
                                       * cross-hole total/comparison logic) most plausibly lives in shared,
                                       * outside-the-3-functions bookkeeping - the prime remaining candidates being
                                       * GAME_STATE_RESULTS (7) and GAME_STATE_SCORECARD (9), both still
                                       * substantially undecompiled (only game/ScorecardState.c's tiny exit handler
                                       * is landed for state 9; state 7 has no decompiled functions at all) - a
                                       * good next target for whoever picks this up, not pursued further here per
                                       * this investigation's own scope/time budget.
                                       *
                                       * RESOLVED 2026-09-05: GAME_STATE_RESULTS (7) is a pure results/rewards
                                       * DISPLAY screen (no win computation - see its own enum comment).
                                       * GAME_STATE_SCORECARD (9)'s own `init` IS where both remaining rulesets'
                                       * real win-condition logic lives - a descending selection-sort-by-score
                                       * for Stroke Play's "highest total wins", and a running cumulative
                                       * hole-win-count comparison (`g_levelTransitionParams[0x10]` vs `[0x34]`)
                                       * for Match Play's "most holes won" - see that enum entry's own detailed
                                       * writeup for the full disasm-confirmed mechanism. The enum name "Stroke Play" is
                                       * kept (not renamed to "Match Play"): every piece of real evidence found
                                       * (the single Champion-vs-StrokePlay selector, no 2-player-only logic
                                       * anywhere) favors it over Match Play, even though neither ruleset's own
                                       * explicit win-check was located. */
    GAME_STATE_ENDING = 18,           /* ending sequence (loads ending.db/ending2.db) */
    GAME_STATE_HOLE_PREVIEW = 19,     /* hole-preview/course-layout transition - CONFIRMED 2026-09-05 via a
                                       * real screenshot: an aerial course-layout map labeled "<World> / Hole N"
                                       * (e.g. "Ribbetopia / Hole 1"), shown right after picking a planet/course,
                                       * before the "Now Loading" screen. DECOMPILED 2026-09-05
                                       * (UpdateHolePreviewState, 0x800C5ABC, 97.5% fuzzy, and its own real
                                       * per-catch-up-tick driver UpdateHolePreviewLogic - was fn_800C6080,
                                       * 0x800C6080, 91.1% fuzzy - see game/UpdateHolePreviewState.c/
                                       * game/UpdateHolePreviewLogic.c and include/game/HolePreviewState.h for
                                       * the full struct/mechanism writeup). CONFIRMED as the real trigger into
                                       * GAME_STATE_VS_ARENA (20): UpdateHolePreviewLogic's per-tick "mode"
                                       * byte dispatch is the ONLY place in the whole retail binary that stores
                                       * literal 20 into g_nextGameStateIndex (mode 1's A-button confirm branch) -
                                       * see include/game/UpdateVsSetupWizard.h's own comment for the full
                                       * evidence chain (also confirmed from the reverse direction: state 20's own
                                       * ENTRY screen returns here on cancel). The same "mode" byte is a simple
                                       * 2-choice (0/1) cursor toggled by D-pad/stick up-down: mode 0 is a "Course
                                       * Select" choice (confirm inspects the active save slot's own world-cleared
                                       * bitmask/tutorial-gate fields before requesting GAME_STATE_WORLD_HUB,
                                       * or setting an internal one-shot "not ready yet" flag when no world is
                                       * cleared yet or the tutorial still needs nudging), mode 1 is the "VS Arena"
                                       * choice (confirms straight to state 20) - i.e. THIS is the real "which mode
                                       * to enter/continue" chooser between holes, not a VS-only screen; a fresh
                                       * B press unconditionally requests nextState 11 (GAME_STATE_SAVE_SLOT_SELECT -
                                       * RESOLVED 2026-09-05: this is the real save-slot-select screen, not a
                                       * generic transition/fade bridge - see that enum value's own updated
                                       * comment; a mid-round "quit" naturally returns to the top-level save/
                                       * profile picker). The aerial
                                       * map overlay itself is drawn ONLY while PAD_BUTTON_X is held on pad 0 -
                                       * confirmed via the exact bit this session's disasm decoded (bit 21 MSB-
                                       * numbering = 0x400 = PAD_BUTTON_X) gating a 15-quad UV atlas draw
                                       * (`g_holePreviewMapRects`, a real `TexturedRect[18]`) plus the active player's own
                                       * render-slot portrait texture and a "Hole N" text label - i.e. holding X
                                       * reveals the map, releasing it shows the mode-choice UI instead (2 crossfade-
                                       * animated panels, one per mode, ticked every catch-up frame regardless of
                                       * which is currently visible). */
    GAME_STATE_VS_ARENA = 20,         /* VS arena setup: Entry/Assign Players/Character+Frog select/Get Ready
                                       * item-loadout wizard - CONFIRMED 2026-09-05 via real screenshots and a
                                       * landed decompile (game/UpdateVsArenaSetupState.c, 75.7% fuzzy). Its
                                       * RELATIONSHIP to GAME_STATE_VS_SETUP (13) is RESOLVED: sequential stages
                                       * of one VS Mode session, not duplicates/dead-code/different modes. 13 is
                                       * the one-time initial ruleset+setup wizard run from SELECT MODE; 20 is
                                       * the recurring per-hole re-setup reached only via this state (19)'s own
                                       * dispatch - see include/game/UpdateVsSetupWizard.h for the evidence. */
    GAME_STATE_SAVE_SLOT_DELETE = 21, /* RENAMED 2026-09-05 (was "GAME_STATE_MOVIE2_ALIAS") - byte-identical
                                       * init/update/exit pointers to GAME_STATE_SAVE_SLOT_SELECT (11), confirmed
                                       * via a raw g_gameStates table dump; per UpdateMainMenuState's own reachability
                                       * (see include/game/MainMenuState.h), this is the "Delete a saved game" main-
                                       * menu entry's own destination, reusing the exact same save-slot-select
                                       * screen/init/update/exit implementation as index 11. InitSaveSlotSelectState
                                       * sets `SaveSlotSelectState.deleteMode` (include/game/SaveSlotSelectState.h)
                                       * when entered through this index. */
    GAME_STATE_COUNT = 22             /* g_gameStates' own sentinel/terminator entry - init/update/exit all alias the same no-op function (0x80006238), never a real transition target */
} GameStateIndex;

/* MainLoop's own state-transition bookkeeping: g_gameStateFlags'
 * GAME_STATE_FLAG_TRANSITION_PENDING (0x1000) bit means "a transition to
 * g_nextGameStateIndex is pending" (set by every RequestXxxTransition
 * function); MainLoop then calls the old state's
 * `exit`, advances g_gameStateIndex to g_nextGameStateIndex (saving the old
 * value into g_prevGameStateIndex first), and calls the new state's
 * `init`. Stay declared `s16` (NOT `GameStateIndex`) despite holding these
 * enum values: this project builds with `-enum int` project-wide
 * (configure.py's cflags_base), so any enum-TYPED object is 4 bytes
 * regardless of value range - but symbols.txt has these 3 globals packed at
 * real 2-byte width with zero padding (g_gameStateIndex @ 0x8029C020 size 2,
 * g_nextGameStateIndex @ 0x8029C028 size 2, g_prevGameStateIndex @
 * 0x8029C02A size 2, immediately followed by the next real symbol) -
 * widening them to 4 bytes would shift every symbol after them and break
 * the link entirely. Same convention as MetroTRK's TRKStepStatus.type
 * (real storage a u8, not the 4-byte DSMessageStepOptions enum). GameStateIndex exists purely to name the integer
 * constants read/written/compared at every real call site - enumerator
 * constants are always plain `int` in C regardless of `-enum int` (that flag
 * only affects enum-typed variables/objects), so using them here changes no
 * codegen versus the raw integer literals they replace. */
extern s16 g_gameStateIndex;
extern s32 g_gameStateFlags;
extern s16 g_nextGameStateIndex;
/* The stage the next level/results state loads, a g_stateAssetTable index;
 * UpdateLogoState routes on it (0 = the world hub, 7 = the save screen,
 * 0x20-0x24 = the award screens, 8 and up = a course). */
extern u16 g_pendingStageIndex;
/* How UpdateLogoState starts a course: 1 = attract mode, 2 = Stroke Play,
 * anything else = Champion. */
extern u8 g_pendingPlayMode;
extern s16 g_prevGameStateIndex;

#define GAME_STATE_FLAG_TRANSITION_PENDING 0x1000

/* One of 15 per-kind player presets (lbl_80168990). */
typedef struct PlayerKindPreset {
    f32 params[9]; /* 0x00: params[0] also seeds the actor target's +0x18 */
    u8 unk24;
    u8 unk25;
    u8 unk26;
    /* 0x27: 0 in the table; SwapActivePlayerActor sets the player's copy to 3 (kind
     * 0xB keeps a byte from the record instead) and AdvanceThrowResultOutcome counts it
     * down, indexing the 8-entry g_throwSpeedScales scale table with it. */
    u8 unk27;
} PlayerKindPreset;

extern PlayerKindPreset lbl_80168990[15];

/* Level/gameplay session data (state 2's own state, InitLevelState /
 * UpdateLevelState / ExitLevelState in game/LevelState.c): a
 * Z_Malloc'd 0x86B0-byte blob holding per-player records (0xA0 bytes
 * each, up to the count at g_levelData[0xC]) plus camera/render/audio
 * scratch fields - allocated in InitLevelState, freed in
 * ExitLevelState. Confirmed via MWCC's addressing-mode codegen (a
 * struct-typed array subscript is what makes indexed accesses match
 * retail's plain immediate-offset load/store - see
 * kero_indexed_load_store_plateau memory) that the per-player array
 * starts at g_levelData+0 (index 0's own record occupies the same bytes
 * that also hold the header-looking count/index fields at +0xC/+0xE -
 * exact relationship between the "header" and the array not yet
 * resolved).
 *
 * Fields below +0x15..+0x94 confirmed via game/LevelStateUpdate.c
 * (UpdateLevelState) and game/LevelStateExit.c (ExitLevelState)
 * disasm cross-check: +0x15/+0x16 are a pair of per-player flags gating
 * the "draw other players" visibility loop (UpdateLevelState checks
 * `field0x15 != 0 && field0x16 == 0` before calling fn_80088198 for a
 * non-active player); +0x17 is a small placement/rank byte copied into
 * g_levelTransitionParams on exit; +0x24 is a pointer to that player's
 * actor object (its own +0x10 field holds a bitflag word, bit 0x40
 * checked by the same visibility loop); +0x7C is an s32 (likely a score
 * or elapsed-time value - copied into g_levelTransitionParams by BOTH of
 * ExitLevelState's finisher-list and exit-reason-7 branches, and
 * also into the "same address every retry" fallback loop, real semantic
 * meaning not independently confirmed); +0x85..+0x89 are the 5-entry
 * `throwOutcomeCode` array also copied out on exit (see that field's own
 * comment below - CONFIRMED 2026-09-10 via game/ResetThrowResultLayoutPhase1.c/
 * game/DrawAttractModeThrowMarkerBoard.c/game/UpdateSuddenDeathThrowResult.c, not just
 * "copied out" - a real per-throw outcome/item code, not appearance
 * indices); +0x91 is
 * the per-player pad-slot index UpdateLevelState uses to look up
 * that player's live PadSlot* in g_levelData+0x2BC..0x2C8 (-1 = no pad
 * assigned).
 *
 * RESOLVED 2026-09-10 (was flagged as a "field0x24 conflict" - a sibling
 * pass found game/SwapActivePlayerActor.c's own comment calling the object at this
 * exact address a "sound channel", apparently contradicting the "actor
 * object" reading above): it is NOT a conflict, and NOT a union of two
 * real meanings - `field0x24` genuinely is this player's own actor-object
 * pointer, full stop. game/SwapActivePlayerActor.c/game/AdvanceThrowResultOutcome.c/
 * game/UpdateChampionAimPhase.c/game/SetupAimTurnState.c/game/UpdateChampionSwingPhase.c all reach the
 * SAME address (`g_levelData + activePlayer*0xA0 + 0x14 + 0x10`, i.e.
 * this struct's own `+0x14+0x10 == +0x24`) and use it as a live actor
 * pointer with the exact same "+0x10 is a bitfield word, bit 0x40 is the
 * visibility flag" convention game/fn_80088198.c and
 * game/LevelStateUpdate.c already establish, and the exact same "+0x74 is
 * a lazily-(re)allocated extra-data buffer" convention
 * game/AllocExtraBuffer.c defines project-wide (SwapActivePlayerActor's own
 * `newTarget`/`oldTarget` read straight out of `+0x74`, and even write a
 * `scale` float to `+0x18` on it, matching
 * game/AllocActorFromKey.c's own `obj+0x18 = kRenderSlotDefaultScale`
 * for a freshly-allocated actor's extra-data buffer). Those 5 files' own
 * local variable names for this pointer ("channel"/"anim"/"childA") are
 * informal per-file choices, not evidence of a second real struct - this
 * project's own vocabulary for these lightweight linked game-object
 * pointers is genuinely overloaded across at least 3 unrelated
 * subsystems (DSP/audio "channels" - see game/salActivateVoice.c/
 * include/game/SlotRecord.h; animation "channels" - see
 * game/AnimSkeleton.c; and this generic Actor-object pointer),
 * and whoever wrote SwapActivePlayerActor.c's comment picked the wrong one (there is
 * nothing audio-related anywhere in that function - it swaps which actor
 * is currently installed as this player's own actor, forwarding some of
 * the old actor's +0x38..+0x64 state and re-parenting the new one via
 * SwitchAnimChannel). SwapActivePlayerActor.c's own comment has been corrected to stop
 * calling this a "sound channel".
 *
 * +0x18..+0x23 (3 pointers) and +0x28 (1 more pointer) are 4 MORE actor
 * pointers of this exact same kind, immediately surrounding `field0x24` -
 * confirmed via 3 independently-written (all NonMatching, so treat with
 * matching caution) per-turn-setup functions that all touch the identical
 * 5-pointer group at once: game/UpdateChampionAimPhase.c, game/SetupAimTurnState.c and
 * game/UpdateChampionSwingPhase.c each compute `rec = player+0x14` then read
 * `rec+0x4/0x8/0xC/0x10/0x14` (== `player+0x18/0x1C/0x20/0x24/0x28`) as 5
 * actor pointers and apply an identical operation across all 5 (forward a
 * render/anim priority via SetActorReactionKindAndSwitchAnim, or - the loop version in
 * game/SetupBallisticPowerTurnState.c - set/clear the shared +0x10 visibility bitfield);
 * +0x1C/+0x20 (array indices 1/2) are the only two of the 5 ever
 * NULL-checked before dereferencing, +0x18/+0x24/+0x28 are always
 * dereferenced unconditionally, suggesting the first/4th/5th slots are
 * always-populated actor sub-objects and the middle two are
 * optional/conditionally-spawned ones. Real per-slot role (which visible
 * part of the player/frog each slot represents) not identified.
 *
 * +0x28..+0x7B was also flagged (by the same sibling pass) as possibly
 * holding a "per-throw sound channel sub-record" SwapActivePlayerActor.c reads -
 * that specific claim does not hold up either: SwapActivePlayerActor.c never
 * touches the first 4 bytes of this range at all (that's the +0x28
 * actor pointer above, a separate finding); what it DOES do inside this
 * range is copy a whole 0x28-byte per-"kind" preset entry from
 * `lbl_80168990[kind]` (a file-local, 15-entry preset table of per-kind
 * float parameters - see that file's own top comment) into
 * `+0x54..+0x7B`, i.e. a per-player CACHE of the currently-active preset,
 * not a channel/audio record. The cache's own last byte (+0x7B) is
 * subsequently read/written completely independently of the rest of the
 * copied preset by game/AdvanceThrowResultOutcome.c's own case 1/2/3 (decremented as a
 * "countdown", also used to index an 8-entry `g_throwSpeedScales` fade-scale
 * table) - real enough to split out as its own field. +0x2C..+0x37 (12
 * bytes) and +0x40..+0x53 (20 bytes) still have no confirmed reader/writer
 * found and are left as padding.
 *
 * +0x38 (f32) and +0x3C (f32) - 2 adjacent floats found via a follow-up
 * pass over already-decompiled functions that use the SAME "+0x14 working
 * sub-record" pointer (`rec`/`ctx` = `g_levelData + activePlayer*0xA0 +
 * 0x14`, the identical convention this struct's own top comment already
 * documents for `field0x24`/`field0x7B`/etc.):
 *  - `+0x38`: read as `rec+0x24` (5 confirmed call sites, 2 files) -
 *    game/AdvanceThrowResultOutcome.c's case 1/2/3 bodies and its pending-outcome-4/12
 *    restore block, plus game/SetupLevelStateTurn.c's own newly-active-slot setup
 *    - all 5 sites compute the IDENTICAL expression
 *    `lbl_8029C8CC * *(f32*)(rec+0x24)` and feed it as the first
 *    (`target`) argument to `CalcProjectileSpeed(target, durationA, durationB)`
 *    (not yet decompiled), whose result is then scaled by the
 *    `g_throwSpeedScales[field0x7B]` fade-table and stored into
 *    `g_levelData+0x300` (SetupLevelStateTurn's own top comment independently
 *    identifies `g_levelData+0x300` as a ballistic "power" value elsewhere
 *    in that same function). Left as a raw offset cast at all 5 call
 *    sites rather than converted to a named-field access: `rec` is the
 *    "+0x14 sub-record" pointer, not a `PlayerRecord*` at this struct's
 *    own base, and game/AdvanceThrowResultOutcome.c is already TRUE 100% (byte-
 *    identical) - introducing a 2nd, separately-computed `PlayerRecord*`
 *    to reach this field risks perturbing that function's already-tuned
 *    codegen for no verifiable gain, same caution this project applies to
 *    every other already-matched call site.
 *  - `+0x3C`: read directly off the TRUE PlayerRecord base (no `+0x14`
 *    sub-record offset) in game/ApplyAttractAimInput.c as the clamp "cap" for the
 *    2nd aim-angle axis delta (`g_levelData+0x38C`) during Attract Mode's
 *    aim/turn refine, overridden to `lbl_8029EA28` when a specific
 *    pending-level-event id (5) is active. Single confirmed call site
 *    (that function is NOT byte-matched, "NonMatching first pass" per its
 *    own top comment) - real game-facing meaning of the cap beyond this
 *    one confirmed mechanism is not independently cross-checked elsewhere,
 *    flagged honestly rather than guessed. Converted to a named-field
 *    access at its one call site since it already uses this struct's own
 *    true base pointer (the same `PlayerRecord *player = (PlayerRecord*)
 *    (ctx + idx*0xA0)` convention game/LevelStateUpdate.c and siblings
 *    already establish), so no new/duplicate address computation was
 *    introduced.
 *
 * +0x8C..+0x8E (3 bytes) is a second, shorter throw-outcome-style array,
 * confirmed via game/DrawAttractModeThrowMarkerBoard.c: its case-2 arm reads
 * `g_levelData+activePlayer*0xA0+slot+0x8C` (`slot` = the SAME "3-slot
 * cursor" byte the `+0x90` field's own comment below already references)
 * as a 1-based frog ID, looking it up in the language-selected 15-frog
 * roster table (`g_activeFrogRosterTable`) - i.e. this stores which frog was thrown
 * for each of (at least) 3 "recent throw" slots, parallel to
 * `throwOutcomeCode` but frog identity instead of outcome/item code. The
 * same file's own "+0x73.." loop (`code2 = player[i+0x73]` for i=5..7,
 * relative to the +0x14 sub-base, i.e. absolute +0x8C..+0x8E)
 * independently reaches the identical 3 bytes. +0x8F has no confirmed
 * reader/writer and is left as padding (no evidence found for a 4th
 * array slot or a paired count byte there, unlike `thrownCount` pairing
 * with `throwOutcomeCode`).
 *
 * IMPORTANT CAVEAT: ExitLevelState's unconditional per-player copy
 * ALSO reads +0xA4/+0xA8 (f32 x2), +0xAC/+0xAE/+0xB0 (s16 x3) from each
 * `player` pointer (`ctx + j*0xA0`) - these offsets are PAST this
 * struct's own confirmed 0xA0-byte stride, meaning they either spill into
 * the NEXT player's record or the real per-player stride/struct is larger
 * than 0xA0 for some purposes. Deliberately NOT added as struct fields
 * here (unlike +0x15..+0x94 above) to avoid baking in a wrong stride
 * assumption that would silently corrupt every other `PlayerRecord[]`
 * indexed access in this file and UpdateLevelState - left as raw
 * offset casts at their own call sites, flagged honestly, same open
 * question as the header/array relationship above.
 *
 * ADDITIONAL EVIDENCE (2026-09-10, still not resolved to a struct field):
 * game/AddPlayerSlotFloatDelta.c's own 2 TRUE 100% functions independently
 * reach these exact same bytes through the SAME `+0x14` "rec" sub-base
 * convention this struct's own top comment already establishes -
 * `AddPlayerSlotFloatDelta` adds a delta to a 2-element f32 array at
 * `rec+0x90` (== this struct's own +0xA4/+0xA8, `index` selects which),
 * `AddPlayerSlotCounterDelta` adds one to a 3-element (clamped, no-op past
 * 0xFFFF) s16 array at `rec+0x98` (== +0xAC/+0xAE/+0xB0) - matching
 * game/UpdateChampionSwingPhase.c's own independently-confirmed "+0xAE hit counter"
 * finding (case 6's own `slot+0x9A` where `slot` is that same `rec`). This
 * confirms the 5 values are real, deliberately-indexed per-player arrays
 * (not incidental reads), but still doesn't settle whether they live past
 * a larger-than-0xA0 real stride or spill into the next player's leading
 * pad bytes - left exactly as before, raw offset casts only, no field
 * added. */
typedef struct PlayerRecord {
    u8 pad_0x00[0x14];
    u8 field0x14;   /* read by GetLevelDataValue as event script kind 11 */
    u8 field0x15;   /* visibility/active flag, see comment above */
    u8 field0x16;   /* visibility/active flag, see comment above */
    u8 field0x17;   /* PlayerState.character */
    /* 3 more actor-object pointers of the exact same kind as `field0x24`
     * below (see this struct's own top comment for the full writeup) -
     * index 0 (+0x18) is dereferenced unconditionally everywhere it's
     * read; indices 1/2 (+0x1C/+0x20) are always NULL-checked first,
     * suggesting they're optional/conditionally-spawned sub-actors while
     * index 0 is always populated. Evidence: game/UpdateChampionAimPhase.c,
     * game/SetupAimTurnState.c, game/UpdateChampionSwingPhase.c (all NonMatching). */
    struct Actor *field0x18[3]; /* +0x18..+0x23 */
    struct Actor *field0x24; /* this player's actor object; +0x10 on it is a bitflag word (bit 0x40 checked in the visibility loop) - see this struct's own top comment for the full "not a sound channel" writeup */
    /* A 5th actor-object pointer of the same kind, immediately after
     * `field0x24` - the 2 are paired/toggled together (shown vs.
     * hidden+re-parented) in game/UpdateChampionAimPhase.c/game/SetupAimTurnState.c's own
     * `ctx+4 & 1` branch, where this pointer is locally called "childB".
     * See this struct's own top comment. */
    struct Actor *field0x28; /* +0x28..+0x2B */
    u8 pad_0x2C[0x38 - 0x2C]; /* +0x2C..+0x37, no confirmed reader/writer found */
    /* Read as `rec+0x24` (rec = this struct's base + 0x14) by 5 confirmed
     * call sites across game/AdvanceThrowResultOutcome.c/game/SetupLevelStateTurn.c - see this
     * struct's own top comment for the full writeup. Left as a raw offset
     * cast at every call site (not converted to `->field0x38`):
     * game/AdvanceThrowResultOutcome.c is TRUE 100% and all 5 sites go through the
     * shared, not-independently-based `rec` sub-record pointer rather than
     * this struct's own base. */
    f32 field0x38; /* +0x38..+0x3B */
    /* Read directly off this struct's own base (no `+0x14` sub-record
     * offset) by game/ApplyAttractAimInput.c as an aim-angle-axis clamp "cap" -
     * see this struct's own top comment for the full writeup. Single
     * confirmed call site; that function is not yet byte-matched. */
    f32 field0x3C; /* +0x3C..+0x3F */
    u8 pad_0x40[0x54 - 0x40]; /* +0x40..+0x53, no confirmed reader/writer found */
    /* The active player kind's preset, copied in by SwapActivePlayerActor when the
     * player's actor is swapped. */
    PlayerKindPreset preset; /* +0x54..+0x7B */
    s32 field0x7C;  /* score/time value copied to g_levelTransitionParams on exit, real meaning unconfirmed */
    f32 targetDistance; /* +0x80: to the level's target (AimPlayerAtTarget) */
    u8 pad_0x84[0x85 - 0x84];
    /* Per-throw outcome/item code, one byte per throw this round (index =
     * "slot", 0-4; see below) - values 0 (empty/not thrown yet) or 1-17.
     * CONFIRMED via cross-referencing 4 already-decompiled functions:
     *  - game/ResetThrowResultLayoutPhase1.c (ResetThrowResultLayoutPhase1, own local `recSlot`) reads
     *    `*(u8*)(playerBase+slot+0x85)` directly (no +0x14 sub-offset) -
     *    the same "kind 0-4" classification game/UpdateSuddenDeathThrowResult.c's
     *    own PAD_BUTTON_A case independently re-derives via the equivalent
     *    `(rec+slot)[0x85]` expression, confirming both the offset and the
     *    "0 means empty, else code-1 selects something" value convention.
     *  - game/DrawAttractModeThrowMarkerBoard.c's case-1 arm reads the SAME bytes as
     *    `p2[slot+0x85]` and uses `code-1` BOTH as a 0-based index into a
     *    14-entry outcome-icon TexturedRect atlas AND (case 1 specifically)
     *    as a 0-based index into the 17-entry "STOCKED item" name/desc
     *    table - i.e. these codes double as "which item/outcome this throw
     *    produced".
     *  - game/LevelStateExit.c/LevelStateExitAttractMode.c/
     *    LevelStateExitStrokePlay.c all copy exactly these 5 bytes
     *    (`dst[7..0xB] = player->field0x85..0x89`) into
     *    g_levelTransitionParams on level exit.
     *  - game/UpdateSuddenDeathThrowResult.c's own "undo a throw" path
     *    (case 1, PAD_BUTTON_A, kind 0) proves the array is exactly 5
     *    elements long and removable-by-shift: `player[i+0x71] =
     *    player[i+0x72]` for i in [idx,4) (relative to the +0x14 sub-base,
     *    i.e. absolute [0x85+idx, 0x89)), followed by zeroing the vacated
     *    last slot (`player[0x75] = 0`, absolute 0x89) - a textbook
     *    remove-at-index array shift, bounding the array to exactly 5
     *    bytes starting at +0x85. */
    u8 throwOutcomeCode[5]; /* +0x85..+0x89 */
    u8 pad_0x8A[0x8B - 0x8A];
    /* Count of populated entries in `throwOutcomeCode` (0-5) - CONFIRMED
     * by game/ResetThrowResultLayoutPhase1.c's own local variable name for this exact
     * offset (`u8 thrownCount = *(u8*)(rec+0x8B);`), and independently by
     * game/UpdateSuddenDeathThrowResult.c's "undo a throw" path
     * (`player[0x77]` = the same offset via the +0x14 sub-base,
     * decremented in lockstep with the `throwOutcomeCode` shift-removal
     * above) and game/SetupAimTurnState.c's own `> 5U` bounds check on the same
     * offset (array-full guard). */
    u8 thrownCount; /* +0x8B */
    /* Secondary, shorter throw-outcome-style array: stores a 1-based frog
     * ID per "recent throw" slot (parallel to `throwOutcomeCode` above,
     * but frog identity instead of outcome/item code) - CONFIRMED via
     * game/DrawAttractModeThrowMarkerBoard.c, 2 independent readers of the identical 3 bytes:
     * its case-2 arm reads `g_levelData+activePlayer*0xA0+slot+0x8C`
     * (`slot` = the same "3-slot cursor" byte `highlightedThrowSlot`'s own
     * comment below references) as `frogId-1`, indexing the
     * language-selected 15-frog "select a frog" roster table
     * (`g_activeFrogRosterTable`); the same file's own "+0x73.." loop
     * (`code2 = player[i+0x73]` for i=5..7, relative to the +0x14
     * sub-base, i.e. absolute +0x8C..+0x8E) reaches the same 3 bytes to
     * pick a per-index render-slot texture instead. */
    u8 field0x8C[3]; /* +0x8C..+0x8E */
    u8 pad_0x8F[1]; /* +0x8F, no confirmed reader/writer found */
    /* The throw-board "slot" index that should render highlighted,
     * compared against the live UI cursor in every reader (never itself a
     * cursor here) - CONFIRMED via 3 independent already-decompiled call
     * sites all doing the identical `cursor == *(this field)` compare to
     * choose a highlight vs. normal color pair:
     * game/ResetThrowResultLayoutPhase2.c (`s[0xD] == ctx[...+0x90]`),
     * game/UpdateSuddenDeathThrowResult.c (4 separate compares, both
     * the 5-slot cursor `sub[0xC]`/`sub[0xD]` and the 3-slot cursor
     * against this same byte), and game/DrawAttractModeThrowMarkerBoard.c's case-2 arm (reads
     * it as `par1`, derives a left/right "which way to the highlighted
     * slot" arrow direction from `slot - par1`). Real game-facing meaning
     * (e.g. "this round's best throw" vs. "the throw currently being
     * compared for sudden death") not pinned down beyond this mechanism -
     * left descriptively named rather than guessed. */
    u8 highlightedThrowSlot; /* +0x90 */
    s8 padSlotIndex;   /* +0x91: this player's own index into g_levelData+0x2BC..0x2C8's live PadSlot* array, -1 = none (see UpdateLevelState) */
    u8 field0x92;
    /* Read only when `padSlotIndex == -1` (no real controller assigned to
     * this player, e.g. a CPU/attract-mode player) by game/ResetConfigState.c:
     * `(arg1 * field0x93) / 100` (a real magic-multiply /100 division,
     * confirmed via disasm) is stored as a "threshold" into the shared
     * lbl_80263D90 config-state blob. Reads as a 0-100-ish percentage
     * scaling some caller-supplied amount specifically for AI-controlled
     * players; exact game-facing meaning (e.g. a reaction-time or
     * accuracy percent) not pinned down beyond this mechanism. */
    u8 field0x93;
    u8 field0x94;
    u8 pad_0x95[0x98 - 0x95]; /* +0x95..+0x97, no confirmed reader/writer found */
    /* Per-player input-mapping variant, CONFIRMED via 5 independent
     * already-decompiled call sites across 3 files (all read this exact
     * `player+0x98` byte, never the +0x14 "rec" sub-base):
     *  - game/SetupStrokePlayAimTurnState.c's own case-4 throw-angle-descriptor switch:
     *    `== 1` picks one D-pad-key-to-buf-byte mapping, else another
     *    (both keyed by the separate `lbl_8029C155` cursor) - see that
     *    function's own top comment ("kind" tag).
     *  - game/SetupStrokePlayAimTurnState.c's shared pad-mask tail: `== 2` remaps 2 raw
     *    trigger bits (0x40/0x20) into the synthesized confirm/cancel
     *    mask bits (0x100/0x200) this whole aim/turn subsystem shares;
     *    separately, `== 1` selects `pad->prevStickX/Y` as the tilt
     *    source instead of the default `pad->prevSubstickX/Y`.
     *  - game/UpdateChampionAimPhase.c's identical trigger-bit remap (`== 2`) and
     *    identical tilt-source selection (`== 1`, its own top comment
     *    calls this "control-scheme 1").
     *  - game/UpdateChampionPowerPhase.c's identical trigger-bit remap (`== 2`) gating
     *    Champion mode's power-meter confirm/cancel read.
     * Real values confirmed: 0 = default (substick tilt, no trigger
     * remap), 1 = main-stick tilt source, 2 = raw-trigger-to-confirm/
     * cancel remap. Whether 1/2 are mutually exclusive selections of the
     * same physical control scheme or independent toggles is not pinned
     * down beyond this mechanism (every confirmed reader tests one value
     * at a time, never combines them) - real enum meaning beyond "which
     * button layout this player's controller uses" not further chased. */
    u8 controlScheme; /* +0x98 */
    u8 pad_0x99[0x9C - 0x99]; /* +0x99..+0x9B, no confirmed reader/writer found */
    s32 field0x9C;
    u8 pad_0xA0[0xA0 - 0x9C - 4];
} PlayerRecord;

/* A player's state in LevelData: the records start after the 0x14-byte
 * session header, 0xA0 apart (0x14 + 4 * 0xA0 is LevelData.player at 0x294).
 * PlayerRecord is the older view of the same bytes based 0x14 earlier, so its
 * field0xNN is PlayerState offset NN - 0x14. */
typedef struct PlayerState {
    u8 field00;              /* 0x00: read by GetLevelDataValue as event script kind 11 */
    u8 active;               /* 0x01 */
    u8 finished;             /* 0x02: set once the player has holed out */
    u8 character;            /* 0x03: the character id (LevelTransitionPlayerRecord.id); the
                              * exit functions copy it into g_levelTransitionParams.rank */
    struct Actor *parts[3];  /* 0x04: [0] the character model, [1]/[2] its optional gimmick models */
    struct Actor *frog;      /* 0x10 */
    struct Actor *catapult;  /* 0x14 */
    struct Actor *frogs[3];  /* 0x18: [0] the frog, [1]/[2] the companion frogs */
    union {
        CharacterStats stats; /* 0x24: the character's lbl_80168BE8 row */
        struct {
            f32 field24;     /* 0x24 */
            f32 aimCap;      /* 0x28: the aim angle clamp (ApplyAttractAimInput) */
        };
    };
    PlayerKindPreset preset; /* 0x40 */
    s32 score;               /* 0x68: score or time, copied to g_levelTransitionParams on exit */
    f32 targetDistance;      /* 0x6C */
    u8 field70;              /* 0x70: preset.unk27 or 3 when the turn starts */
    u8 throwOutcomeCode[5];  /* 0x71 */
    u8 field76;              /* 0x76 */
    u8 thrownCount;          /* 0x77 */
    u8 field78[3];           /* 0x78 */
    u8 pad7B;
    u8 highlightedThrowSlot; /* 0x7C */
    s8 padSlotIndex;         /* 0x7D: index into LevelData's pad slots, -1 for none */
    u8 field7E;              /* 0x7E */
    u8 field7F;              /* 0x7F */
    u8 field80;              /* 0x80 */
    u8 pad81[3];
    u8 controlScheme;        /* 0x84 */
    u8 pad85[3];
    s32 field88;             /* 0x88 */
    s32 field8C;             /* 0x8C: -1 at spawn */
    f32 field90;             /* 0x90 */
    f32 field94;             /* 0x94 */
    s16 field98;             /* 0x98 */
    s16 field9A;             /* 0x9A */
    s16 field9C;             /* 0x9C */
    u8 pad9E[2];
} PlayerState; /* 0xA0 */

/* The level session (state 2, 0x86B0 bytes, Z_Malloc'd by InitLevelState):
 * the per-player records at the start (whose first bytes also hold the
 * session header) followed by the camera, aim and scoring scratch. Only the
 * fields shared by several files are named; the rest are still read through
 * raw offsets. */
typedef struct LevelData {
    union {
        PlayerRecord players[4];
        struct {
            u8 header[0x14];
            PlayerState playerStates[4]; /* 0x14 */
        };
        struct {
            u8 subState;        /* 0x00: the phase table slot (g_strokePlayPhaseHandlers etc.) the level is in */
            u8 prevSubState;    /* 0x01: subState before the last change */
            u8 phaseFrames;     /* 0x02: frames in the phase; 0 on its first call */
            u8 pad03;
            u32 flags;          /* 0x04: 0x800 force the advance, 0x820 no input, 0x08000000 no pending event */
            u8 pad08[4];
            u8 playerCount;     /* 0x0C */
            u8 finishedCount;   /* 0x0D */
            u8 activePlayer;    /* 0x0E */
            u8 turnsTaken;      /* 0x0F: turns taken this round, up to playerCount */
            u8 finishOrder[4];  /* 0x10: the players in the order they finished */
        };
    };
    struct Actor *player;       /* 0x294: the level player (the frog everything chases); NULL between turns */
    struct Actor *partner;      /* 0x298: the second player's actor (valid while pendingEvent is not -1) */
    s32 pendingEvent;           /* 0x29C: the pending event id, -1 for none */
    struct Actor *sparkNode;    /* 0x2A0: SpawnSparkleNode's particle node; its first item is the SparkPool */
    struct Actor *glowRingNode; /* 0x2A4: SpawnGlowRingNode's particle node (DrawGlowRings) */
    struct Actor *effectActors[4]; /* 0x2A8: GetLevelEffectActor's lazily allocated actors */
    struct WorkerThreadBlock *workerThread; /* 0x2B8: the loader thread (CreateWorkerThread) */
    struct PadSlot *pads[4];    /* 0x2BC: by PlayerState.padSlotIndex */
    u16 field2CC;               /* 0x2CC: GetLevelDataValue kind 0; set to 1000 by SetupLevelStateTurn */
    u8 startZone;               /* 0x2CE: which CourseZone the level starts at */
    u8 aimZone;                 /* 0x2CF: which one aimTarget starts at */
    Vec startPos;               /* 0x2D0: that start zone's position */
    Vec aimTarget;              /* 0x2DC: where the aim looks; the player is turned to face it */
    u8 pad2E8[0x2F4 - 0x2E8];
    f32 field2F4;               /* 0x2F4 */
    u8 pad2F8[0x300 - 0x2F8];
    union {
        MotionSweep sweep;      /* 0x300: the throw's arc (retail copies all 0x160 bytes) */
        struct {
            u8 pad300[0x318 - 0x300];
            Vec aimFrom;        /* 0x318: sweep.origin, the point the aim line starts from */
            Vec aimDir;         /* 0x324: sweep.anchor, the flat unit direction from aimFrom to aimPoint */
            u8 pad330[0x36C - 0x330];
            Vec aimPoint;       /* 0x36C: where the aim was last pointed */
            u8 pad378[0x384 - 0x378];
            f32 field384;       /* 0x384: counted down by 0.02 a frame */
            f32 aimCharge;      /* 0x388: ramps to 1 while aiming */
            u8 pad38C[0x440 - 0x38C];
            f32 fadeColor[4];   /* 0x440: the level-end fade (LerpScreenFadeOverlay), over the sweep's last contacts */
            f32 fadeTime;       /* 0x450 */
        };
    };
    u8 pad460[0x468 - 0x460];
    f32 shotPower;              /* 0x468: the power meter, 0 to 1 */
    f32 field46C;               /* 0x46C */
    f32 field470;               /* 0x470: the player preset's params[1] for the turn */
    f32 hudSlide;               /* 0x474: the shot HUD's slide-in, while flags bit 31 is set */
    f32 highlightPulse;         /* 0x478: grows highlightUp's icon and shrinks highlightDown's */
    u8 field47C;                /* 0x47C */
    u8 field47D;                /* 0x47D */
    u8 highlightUp;             /* 0x47E: 0xFF for none */
    u8 highlightDown;           /* 0x47F: 0xFF for none */
    struct IndexedElementArray *aimTrail; /* 0x480: the aim trail's points */
    f32 aimDistance;            /* 0x484: from the aim to the target, which locks below a threshold */
    TextureCacheEntry textures[29]; /* 0x488: the level's HUD textures */
    void *textureCatalog;       /* 0x5E4: the file they were loaded from */
    void *variantCatalog;       /* 0x5E8: the planet's variant textures */
    struct ChampionBanner *bannerTexCache; /* 0x5EC: the results banner's textures and timers */
    void *bannerTexData;        /* 0x5F0: the data it is built from */
    u8 pad5F4[0x704 - 0x5F4];
    struct WidgetRecord *messageWidget; /* 0x704 */
    struct PadTriggerPopupRecord *popup; /* 0x708: the phase's prompt popup */
    f32 phaseTime;              /* 0x70C: seconds in the current phase, zeroed on every change */
    f32 field710;               /* 0x710: a random 0.93-0.98 the shot power is compared with */
    s32 sceneActorCount;        /* 0x714: course entities spawned into sceneActors */
    struct Actor *sceneActors[24]; /* 0x718: 24 at most, as the phase fields from 0x778 on show */
    u8 field778;                /* 0x778 */
    s8 field779;                /* 0x779 */
    u8 field77A;                /* 0x77A */
    u8 field77B;                /* 0x77B: a counter the scripts read */
    f32 field77C;               /* 0x77C */
    Vec swingStartPos;          /* 0x780: the thrown frog's position when the swing began */
    Vec swingStartRot[3];       /* 0x78C: and its rotation rows */
    struct ActorSnapshot *snapshots; /* 0x7B0: a ring of 64 (Z_Malloc), filled by PushActorSnapshot */
    u8 pad7B4[0x7C0 - 0x7B4];
    ActorSnapshot fallbackSnapshot; /* 0x7C0: restored when the ring has nothing to give back */
    u8 snapshotHead;            /* 0x800: where PushActorSnapshot writes next */
    u8 snapshotTail;            /* 0x801: where AllocSnapshotRingSlot takes the next one back */
    u8 snapshotCount;           /* 0x802: how many are held, at most 64 */
    u8 field803;                /* 0x803 */
    u8 pad804[0x808 - 0x804];
    ThrowResultScreen throwResult; /* 0x808 */
    CatalogDisplay catalog;     /* 0x1164: frog and item texts for the level's panels */
    u8 courseIndex;             /* 0x85F0: the selected course/state index (see LevelTransitionParams.h); gadgets pick their sound set by it */
    u8 pad85F1;
    u8 field85F2;               /* 0x85F2 */
    u8 pad85F3;
    struct ScaleRecord *scaleRecord; /* 0x85F4 */
    void **field85F8;           /* 0x85F8 */
    s32 *field85FC;             /* 0x85FC: a curve key table: a word count, then 11 words per key */
    f32 field8600;              /* 0x8600 */
    f32 field8604;              /* 0x8604 */
    f32 field8608;              /* 0x8608 */
    f32 field860C;              /* 0x860C */
    f32 field8610;              /* 0x8610 */
    f32 field8614;              /* 0x8614 */
    u8 field8618;               /* 0x8618 */
    u8 field8619;               /* 0x8619 */
    u8 field861A;               /* 0x861A */
    u8 pad861B;
    u32 *searchTable;           /* 0x861C: StartTableSearch's table (its first word is its size in words) */
    u16 searchCount;            /* 0x8620: records in it */
    u16 searchHitCount;         /* 0x8622 */
    u16 searchStride;           /* 0x8624: words per record */
    u16 searchCursor;           /* 0x8626: the next hit NextTableSearchHit returns */
    u16 searchHits[64];         /* 0x8628: the records ahead of the actor, 1-based */
    u8 pad86A8[0x86B0 - 0x86A8];
} LevelData;

struct PadSlot;

/* One phase of a level mode, an entry of the Champion, Stroke Play and
 * Attract Mode phase tables: called every frame with the level, the active
 * player's pad (NULL for none) and the frame time; returns the phase to run
 * next. */
typedef s32 (*LevelPhaseHandler)(LevelData *level, struct PadSlot *pad, f32 dt);

extern LevelData *g_levelData;

/* Small persistent struct carrying stage-select input into
 * InitLevelState (bytes 0/1) and receiving each player's final
 * position/rotation/customization + placement once ExitLevelState
 * tears the level down - a level-transition parameter/results block shared
 * across state transitions, not itself part of g_levelData's blob. Real
 * struct definition: include/game/LevelTransitionParams.h. */

#endif
