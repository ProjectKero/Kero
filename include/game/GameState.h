#ifndef _GAME_GAMESTATE
#define _GAME_GAMESTATE

#include <dolphin/types.h>

/* Opaque function-pointer type for g_gameStates' entries: storage-only, cast
 * to whatever real signature each call site needs (see below) - never
 * called through this type directly. */
typedef void (*GameStateFunc)(void);

/* Real Dolphin/Kero game-state dispatch table (0x80164600, size 0x114 = 23
 * entries * 0xC bytes), confirmed via disasm of MainLoop/MaybeRunBootSequence
 * (the latter formerly fn_800059C0, the two adjacent functions this table
 * was originally identified from): each entry is 3 function pointers
 * (init/update/exit) for one top-level game state (title, menus, gameplay,
 * etc). Entry 22 (the last) is a sentinel whose init/update/exit all point
 * at the same address (0x80006238, Nop_80006238 - a real no-op stub, not
 * an unclaimed function) - not a real state. Call signatures are NOT
 * confirmed to be uniform across states
 * (MainLoop calls the same update slot with 2 different argument shapes
 * depending on g_use60HzUpdate - which shape maps to which rate is still
 * unconfirmed), so these stay untyped/opaque function pointers
 * (GameStateFunc, not void*, since object pointer <-> function pointer
 * conversion isn't guaranteed by the language even on this ABI) cast to
 * whatever real signature each call site needs rather than a single typed
 * signature - same convention as GXInit.h's other opaque dispatch tables. */
typedef struct GameStateEntry {
    GameStateFunc init;
    GameStateFunc update;
    GameStateFunc exit;
} GameStateEntry;

extern GameStateEntry g_gameStates[23];

/* Top-level game-state indices for g_gameStates (0-21 = the 22 real states,
 * 22 = the sentinel entry documented above). Full identification writeup
 * (DVD asset string per state's init, the language-string mode-name table,
 * states 11/21's shared function-pointer identity) lives in the
 * kero_mainloop_exoskeleton memory - not repeated here. States 9/12/13/15/
 * 19/20 have real supporting evidence but only moderate confidence in their
 * exact framing per that memory's own per-state basis; kept as named below,
 * revisit if new evidence surfaces. */
typedef enum GameStateIndex {
    GAME_STATE_LOADING = 0,           /* loading screen / boot progress-bar widget, shared with GameBoot.c */
    GAME_STATE_LOGO = 1,              /* logo/splash router (game/LogoState.c) - NOT a menu */
    GAME_STATE_CHAMPION = 2,          /* Champion mode / single-player - MaybeInit/Update/ExitLevelState */
    GAME_STATE_COURSE_SELECT = 3,     /* course/stage select menu */
    GAME_STATE_PICWICK = 4,         /* 3-tab FROGS/ITEMS/OPTIONS management screen, shown by the hub-world companion character "Basket-kun" (English localization: Picwick, whose avatar appears in the screen's own corner) - loads basket%s.db. NOT a minigame - CORRECTED, was misidentified as "Basketball" from the asset filename alone; confirmed via the user's own game knowledge plus a real screenshot of the menu. */
    GAME_STATE_SHOP = 5,              /* item Shop (loads shop%s.db) */
    GAME_STATE_SOUND_TEST = 6,        /* Sound Test debug menu (confirmed via "SFX %3d:%s"/"VOX %3d:%s" strings) */
    GAME_STATE_RESULTS = 7,           /* results/ranking screen */
    GAME_STATE_GASHAPON = 8,          /* Gashapon capsule-toy minigame (loads gashpong%s.db) */
    GAME_STATE_SCORECARD = 9,         /* golf scorecard/round-summary (9-column tile grid) - moderate confidence */
    GAME_STATE_MOVIE = 10,            /* movie/FMV playback */
    GAME_STATE_MOVIE2 = 11,           /* movie playback #2 - real duplicate of GAME_STATE_MOVIE2_ALIAS's function pointers */
    GAME_STATE_SLIDESHOW = 12,        /* cycling slideshow (same decode cluster as GAME_STATE_MOVIE) - moderate confidence */
    GAME_STATE_VS_SETUP = 13,         /* VS mode setup (loads vsset.db) - moderate confidence */
    GAME_STATE_CHARACTER_SELECT = 14, /* character select */
    GAME_STATE_BOCAP = 15,            /* "bocap" feature (loads bocap%s.db, real meaning never found) - moderate confidence */
    GAME_STATE_SUDDEN_DEATH = 16,     /* RECONCILED 2026-09-05 (decompiled MaybeInit/Update/ExitLevelStateSuddenDeath,
                                       * see game/LevelStateSuddenDeath.c/LevelStateUpdateSuddenDeath.c/
                                       * LevelStateExitSuddenDeath.c): real behavior does NOT support "competitive
                                       * Sudden Death tie-breaker" - kept the enum name (still widely referenced,
                                       * and no confirmed better name exists yet) but the framing was wrong. This
                                       * state's `init`/`exit` are near-verbatim siblings of Champion mode's own
                                       * (game/LevelState.c/LevelStateExit.c) - same g_levelData blob, same
                                       * per-player copy-out on exit, keyed to the SAME 40-course pool (its own
                                       * background color is picked via the identical "0x1D/0x1C special-case,
                                       * else (courseIndex-8)/4" mapping Champion's DVD-asset-table indexing
                                       * uses) - but its `update` adds a mechanism Champion mode has nothing like:
                                       * every single elapsed frame, for ALL 4 pad slots (not just the active
                                       * player), if that pad has ANY of A/B/X/Y/START/Z/R/L newly pressed
                                       * (mask 0x1F70 - everything except the D-pad), this INSTANTLY queues an
                                       * unconditional transition back to GAME_STATE_LOADING (state 0) -
                                       * confirmed via ground-truth disasm, not a guess. Champion's own analogous
                                       * "reset" check requires a SPECIFIC held combo (START+B+X) by the ACTIVE
                                       * player only, and even then just sets a flag rather than forcing an
                                       * immediate exit. This "press almost any button to instantly bail to the
                                       * loading screen, checked unconditionally regardless of what's happening
                                       * on screen" behavior reads as a short, universally-skippable course
                                       * preview/bumper screen, not real head-to-head competitive gameplay - which
                                       * also reconciles the "ordinary new-game start can randomly land here"
                                       * mystery flagged in game/HubTransition.c's own comment: that's completely
                                       * unremarkable if this state is just a skippable "quick look at your
                                       * course" scene rather than an actual ruleset variant.
                                       *
                                       * CAVEAT RESOLVED 2026-09-05: state 0x10's own separate 10-entry per-state
                                       * dispatch table (`lbl_8016E77C`, see game/LevelStateUpdateSuddenDeath.c's
                                       * own extern comment and game/sweep_data/sweep_data_8016A5F8.c's own
                                       * definition/comment for the full disasm writeup) is now decoded enough to
                                       * answer the open question: NONE of its 10 entries implement hole-by-hole
                                       * win detection or any player-vs-player score comparison. All 10 are the
                                       * SAME generic "per-target-kind" claim/aim/resolve mini state machine
                                       * already independently characterized elsewhere in this codebase (the
                                       * `lbl_8016E4BC`/`lbl_8016C458` table family in sweep_data_8016A5F8.c,
                                       * confirmed reused by Champion mode's own per-item dispatch too) - i.e. the
                                       * generic "claim a lily-pad target, aim, resolve the throw's score/combo
                                       * bonus, show a caption+SFX pair, then move on" mechanic every mode shares,
                                       * not something Sudden-Death-specific. Ground-truth disasm of all 10 real
                                       * targets (fn_80096EE4/800966BC/80096540/80095BFC/80095B94/80095194/
                                       * 80094F40/80069BE0/MaybeTryClaimFlaggedSlot2/80094BFC) found: slot 8
                                       * (already-landed `MaybeTryClaimFlaggedSlot2`) is the generic slot-claim
                                       * primitive; slot 7 (0x80069BE0, the largest at 0x1494 bytes) computes a
                                       * per-throw score/combo value and picks one of 14 caption+SFX pairs via a
                                       * jump table keyed off a small "outcome kind" byte - real per-throw
                                       * scoring feedback, not match-level bookkeeping; slot 9 (0x80094BFC) is a
                                       * "wait for the throw to land, then pick the next per-kind table via the
                                       * shared `lbl_8016E7A4` row/col remap" step; slot 4 (0x80095B94) is
                                       * genuinely interesting - it calls `StartNewGameSetup` (the SAME "Start a
                                       * game" entry point game/HubTransition.c's own top comment traces from the
                                       * main menu) again from INSIDE this state, and on failure directly sets the
                                       * real global transition bits (`g_gameStateFlags |= 0x1000`,
                                       * `g_nextGameStateIndex = GAME_STATE_LOADING`, `lbl_8029C070 = 0`) to bail
                                       * back to the loading screen - i.e. this is the mechanism that lets the
                                       * "quick look at your course" scene auto-cycle to another random preview
                                       * (or bail out) entirely on its own, with no player input, reinforcing
                                       * (not undermining) the "skippable preview/bumper, not real competitive
                                       * play" conclusion above. No field resembling a per-player hole-win
                                       * counter, no comparison against a small cap (e.g. "first to 1", "up to
                                       * 4"), and no call into anything resembling the results/scorecard states
                                       * (7/9) was found anywhere in this table. Also checked and ruled out as
                                       * alternate homes for the real hole-scoring text: game/LevelStateSuddenDeath.c's
                                       * own `init` (no win-tracking setup) and game/LevelStateExitSuddenDeath.c's
                                       * own `exit` (a pure per-player placement/score COPY-OUT into
                                       * `g_levelTransitionParams`, structurally identical to Champion's own exit
                                       * - no player-vs-player comparison), and game/LogoState.c's own routing
                                       * into this state (a random course-index check only, no win-count read).
                                       * GAME_STATE_STROKE_PLAY (17) - the one other state sharing this same
                                       * "kind" dispatch-table family per sweep_data_8016A5F8.c's own comments -
                                       * remains entirely undecompiled (still raw asm under its real symbols.txt
                                       * names) and is the most plausible remaining home for a REAL "first to win
                                       * N holes" match-level ruleset if one exists in code at all; this was not
                                       * pursued further here (out of scope: decompiling all of Stroke Play is a
                                       * separate, much larger undertaking). Equally plausible: the rule text is
                                       * simply unused/vestigial - descriptive flavor text surviving in the
                                       * DVD asset table for a simplified or cut ruleset that was never wired to
                                       * any state's actual code. Either way: "skippable preview, not real
                                       * competitive Sudden Death" is now the CLOSED conclusion for state 0x10
                                       * itself - no further caveat remains for THIS state. */
    GAME_STATE_STROKE_PLAY = 17,      /* Stroke Play multiplayer level-state variant */
    GAME_STATE_ENDING = 18,           /* ending sequence (loads ending.db/ending2.db) */
    GAME_STATE_HOLE_PREVIEW = 19,     /* hole-preview/course-layout transition - moderate confidence */
    GAME_STATE_VS_ARENA = 20,         /* VS arena/effect screen (loads vsset2%s.db) - moderate confidence */
    GAME_STATE_MOVIE2_ALIAS = 21,     /* alias of GAME_STATE_MOVIE2 - byte-identical init/update/exit pointers, confirmed via raw g_gameStates table dump */
    GAME_STATE_COUNT = 22             /* g_gameStates' own sentinel/terminator entry - init/update/exit all alias the same no-op function (0x80006238), never a real transition target */
} GameStateIndex;

/* MainLoop's own state-transition bookkeeping: g_gameStateFlags' 0x1000
 * bit means "a transition to g_nextGameStateIndex is pending" (set by every
 * MaybeRequestXxxTransition function); MainLoop then calls the old state's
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
 * the link entirely. Same convention as TRK_MINNOW_DOLPHIN/trk.h's
 * DSStepOptions field (real storage a u8, not the 4-byte enum type its own
 * values are named with). GameStateIndex exists purely to name the integer
 * constants read/written/compared at every real call site - enumerator
 * constants are always plain `int` in C regardless of `-enum int` (that flag
 * only affects enum-typed variables/objects), so using them here changes no
 * codegen versus the raw integer literals they replace. */
extern s16 g_gameStateIndex;
extern s32 g_gameStateFlags;
extern s16 g_nextGameStateIndex;
extern s16 g_prevGameStateIndex;

/* Level/gameplay session data (state 2's own state, MaybeInitLevelState /
 * MaybeUpdateLevelState / MaybeExitLevelState in game/LevelState.c): a
 * GameHeapAlloc'd 0x86B0-byte blob holding per-player records (0xA0 bytes
 * each, up to the count at g_levelData[0xC]) plus camera/render/audio
 * scratch fields - allocated in MaybeInitLevelState, freed in
 * MaybeExitLevelState. Confirmed via MWCC's addressing-mode codegen (a
 * struct-typed array subscript is what makes indexed accesses match
 * retail's plain immediate-offset load/store - see
 * kero_indexed_load_store_plateau memory) that the per-player array
 * starts at g_levelData+0 (index 0's own record occupies the same bytes
 * that also hold the header-looking count/index fields at +0xC/+0xE -
 * exact relationship between the "header" and the array not yet
 * resolved).
 *
 * Fields below +0x15..+0x94 confirmed via game/LevelStateUpdate.c
 * (MaybeUpdateLevelState) and game/LevelStateExit.c (MaybeExitLevelState)
 * disasm cross-check: +0x15/+0x16 are a pair of per-player flags gating
 * the "draw other players" visibility loop (MaybeUpdateLevelState checks
 * `field0x15 != 0 && field0x16 == 0` before calling fn_80088198 for a
 * non-active player); +0x17 is a small placement/rank byte copied into
 * g_levelTransitionParams on exit; +0x24 is a pointer to that player's
 * actor object (its own +0x10 field holds a bitflag word, bit 0x40
 * checked by the same visibility loop); +0x7C is an s32 (likely a score
 * or elapsed-time value - copied into g_levelTransitionParams by BOTH of
 * MaybeExitLevelState's finisher-list and exit-reason-7 branches, and
 * also into the "same address every retry" fallback loop, real semantic
 * meaning not independently confirmed); +0x85..+0x89 are 5 more bytes
 * (customization/appearance indices?) also copied out on exit; +0x91 is
 * the per-player pad-slot index MaybeUpdateLevelState uses to look up
 * that player's live PadSlot* in g_levelData+0x2BC..0x2C8 (-1 = no pad
 * assigned).
 *
 * IMPORTANT CAVEAT: MaybeExitLevelState's unconditional per-player copy
 * ALSO reads +0xA4/+0xA8 (f32 x2), +0xAC/+0xAE/+0xB0 (s16 x3) from each
 * `player` pointer (`ctx + j*0xA0`) - these offsets are PAST this
 * struct's own confirmed 0xA0-byte stride, meaning they either spill into
 * the NEXT player's record or the real per-player stride/struct is larger
 * than 0xA0 for some purposes. Deliberately NOT added as struct fields
 * here (unlike +0x15..+0x94 above) to avoid baking in a wrong stride
 * assumption that would silently corrupt every other `PlayerRecord[]`
 * indexed access in this file and MaybeUpdateLevelState - left as raw
 * offset casts at their own call sites, flagged honestly, same open
 * question as the header/array relationship above. */
typedef struct PlayerRecord {
    u8 pad_0x00[0x15];
    u8 field0x15;   /* visibility/active flag, see comment above */
    u8 field0x16;   /* visibility/active flag, see comment above */
    u8 field0x17;   /* placement/rank byte, copied to g_levelTransitionParams on exit */
    u8 pad_0x18[0x24 - 0x18];
    void *field0x24; /* this player's actor object; +0x10 on it is a bitflag word (bit 0x40 checked in the visibility loop) */
    u8 pad_0x28[0x7C - 0x28];
    s32 field0x7C;  /* score/time value copied to g_levelTransitionParams on exit, real meaning unconfirmed */
    u8 pad_0x80[0x85 - 0x80];
    u8 field0x85;
    u8 field0x86;
    u8 field0x87;
    u8 field0x88;
    u8 field0x89;
    u8 pad_0x8A[0x91 - 0x8A];
    s8 field0x91;   /* pad-slot index for this player, -1 = none (see MaybeUpdateLevelState) */
    u8 field0x92;
    u8 pad_0x93[0x94 - 0x92 - 1];
    u8 field0x94;
    u8 pad_0x95[0x9C - 0x94 - 1];
    s32 field0x9C;
    u8 pad_0xA0[0xA0 - 0x9C - 4];
} PlayerRecord;

extern void* g_levelData;

/* Small persistent struct carrying stage-select input into
 * MaybeInitLevelState (bytes 0/1) and receiving each player's final
 * position/rotation/customization + placement once MaybeExitLevelState
 * tears the level down - a level-transition parameter/results block shared
 * across state transitions, not itself part of g_levelData's blob. */
extern u8 g_levelTransitionParams[0xAC];

#endif
