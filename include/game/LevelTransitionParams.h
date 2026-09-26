#ifndef GAME_LEVELTRANSITIONPARAMS_H
#define GAME_LEVELTRANSITIONPARAMS_H

#include <dolphin/types.h>

/**
 * One per-player "candidate/result" record inside g_levelTransitionParams'
 * own 4-entry array (see LevelTransitionParams below). 0x24 bytes, real
 * absolute base +0x4 (i.e. `players[0]` is g_levelTransitionParams+0x4) -
 * CONFIRMED via game/MaybeExitVsSetupState.c's own extern comment ("own
 * stride-0x24 per-player array starts at +4") and independently
 * cross-checked via game/fn_80085054.c's qsort call (`qsort(&params[4],
 * params[2], 0x24, CompareLevelTransitionParamRecords)` with comparator `arg0[3] - arg1[3]`, i.e.
 * comparing the s32 at record-relative +0xC = absolute +0x10 - the exact
 * same absolute address game/ScorecardStateInit.c/game/CharacterSelectState.c
 * independently treat as player 0's own running score/hole-win-count
 * field).
 *
 * This same 0x24-byte region is genuinely multi-purpose across the game's
 * lifecycle - written as a "candidate" scratch array by
 * OpSelectLevelTransitionCandidates (game/ActorEventHandlerCluster_80026630.c)
 * and OpStartChampionOrStrokePlayPreset (game/ActorEventHandlerCluster_8002A358.c)
 * BEFORE a level starts, then overwritten as a per-player RESULT record by
 * game/LevelStateExit.c/LevelStateExitAttractMode.c/LevelStateExitStrokePlay.c/
 * game/MaybeExitVsArenaState.c when a level ENDS, then read back by
 * game/ScorecardStateInit.c/ScorecardStateUpdate.c/ResultsState.c/
 * ResultsStateExit.c/MaybeDrawScrollingNameBannerPair.c for scoring/display -
 * several fields below are named for their most-confirmed/most-semantic use,
 * with other confirmed uses noted in each field's own comment.
 */
typedef struct {
    u8 id;    /* +0x0 - a per-record "player/rank" identifier: read as a
               * plain byte at nearly every confirmed site (NewGameSetup.c's
               * own `startHole`/costume-index write; CharacterSelectState.c's
               * own per-player costume read; MaybeDrawScrollingNameBannerPair.c's
               * own "1st/2nd place player index" read; MaybeExitVsArenaState.c's
               * own `holeInfo[0x6c]` copy; ResultsStateExit.c's own "does this
               * finisher's own +4 byte read 1" scan). ONE outlier site
               * (game/ScorecardStateInit.c, `*(s16*)(rec+bestIdx*0x24+4)`)
               * reads this same address as a full s16 (its own comment
               * already flags the value as "not independently confirmed") -
               * kept `u8` to match every other confirmed site; that one read
               * simply also pulls in `unk1` below as its low byte. */
    u8 unk1;  /* +0x1 - zeroed alongside `id`/`field2` by every per-player
               * reset site found (CharacterSelectState.c, NewGameSetup.c,
               * OpStartChampionOrStrokePlayPreset); no confirmed reader. */
    u8 field2; /* +0x2 - a real looked-up byte, not just a boolean flag:
                * NewGameSetup.c writes `lbl_8016E758[startHole]` here;
                * MaybeExitVsSetupState.c/MaybeExitVsArenaState.c both read
                * it (+1) into g_currentSaveSlot's own "recently used key
                * cache" (+6). OpStartChampionOrStrokePlayPreset also writes
                * a plain 0/1 "active slot" marker here - real unified
                * semantic meaning not pinned down beyond "a small per-player
                * lookup/state byte". */
    u8 throwOutcomeCode[5]; /* +0x3..+0x7 - CONFIRMED via game/LevelStateExit.c
               * (copied from the live PlayerRecord's own +0x85..+0x89
               * `throwOutcomeCode` array at level-exit time - see
               * game/ResetThrowResultLayoutPhase1.c/game/DrawAttractModeThrowMarkerBoard.c/
               * game/MaybeUpdateSuddenDeathThrowResult.c for the real
               * per-throw outcome/item code producer). Genuinely reused for
               * an unrelated purpose at OTHER points in the lifecycle: VS
               * Setup's own per-player "Shop item-collection counter" copy
               * (game/MaybeExitVsSetupState.c/MaybeExitVsArenaState.c, into
               * g_currentSaveSlot's own +0x19..+0x1D), and VS Wizard's own
               * "GET READY" item-slot assignment
               * (game/MaybeUpdateVsSetupWizard.c, from a `cf90`-relative
               * source) - same 5 bytes, different mode-specific meaning,
               * never live across a mode change. */
    u8 field8; /* +0x8 - a small (0-5) per-player value: `-1`(active)/`0`
                * (cleared) in OpStartChampionOrStrokePlayPreset's own 2-slot
                * setup; a clamped 0-4 "outcome count" in
                * MaybeExitVsArenaState.c. Real unified meaning unconfirmed. */
    u8 unk9;   /* +0x9 - zeroed alongside `field8` at the same reset sites;
                * no confirmed reader. */
    u8 fieldA; /* +0xA - CONFIRMED written (`holeInfo[0x74]`) by
                * game/MaybeExitVsArenaState.c; no confirmed reader found. */
    u8 pad0B;  /* +0xB - unconfirmed; no consuming file anywhere in the
                * project accesses this offset. */
    s32 score; /* +0xC (record-relative), absolute +0x10 for player 0 - THE
               * real multi-purpose "score/time" field: game/LevelStateExit.c
               * copies the live PlayerRecord's own `field0x7C` here at
               * level-exit; game/ScorecardStateInit.c's own `init` BOTH
               * reads it (Stroke Play: a descending selection-sort ranking
               * by this value; Match Play: compared against player 1's own
               * copy for an ahead/tied/behind determination) AND
               * RECOMPUTES it (Match Play only) into a running cumulative
               * "holes won so far" count (0-4) from `holeResults` below -
               * i.e. this one field holds a raw score/time value most of
               * the time, but a small win-count specifically during a
               * 2-player Match Play round. Also the qsort comparator field
               * in game/fn_80085054.c and the "weight" field
               * OpSelectLevelTransitionCandidates ranks candidates by. */
    u8 holeResults[4]; /* +0x10..+0x13 (record-relative), absolute
               * +0x14..+0x17 for player 0 / +0x38..+0x3B for player 1 -
               * CONFIRMED (game/ScorecardStateInit.c's own doc comment) as a
               * persistent per-hole win/lose/tie history for a 2-player
               * Match Play round: each hole's slot (indexed by
               * `g_currentSaveSlot+0x41`, the current 0-based hole) is
               * stamped +1/0/-1 (ahead/tied/behind) every time the scorecard
               * is shown, mirrored between player 0's and player 1's own
               * arrays. Only players 0/1's arrays are used this way
               * (Match Play is 2-player-only); players 2/3's own copies of
               * this field have no confirmed reader. */
    f32 floatA; /* +0x14 (record-relative) - CONFIRMED copied from the live
               * PlayerRecord's own +0xA4 field at level-exit
               * (game/LevelStateExit.c); no confirmed reader. Real semantic
               * meaning (likely a final position component, per that
               * field's own PlayerRecord-side comment) unconfirmed. */
    f32 floatB; /* +0x18 (record-relative) - CONFIRMED copied from the live
               * PlayerRecord's own +0xA8 field at level-exit; also written
               * by OpSelectLevelTransitionCandidates from an unrelated
               * "candidate" source float. No confirmed reader. */
    s16 shortA; /* +0x1C (record-relative) - CONFIRMED copied from the live
               * PlayerRecord's own +0xAC field at level-exit; also written
               * by OpSelectLevelTransitionCandidates from an unrelated
               * "candidate" source. No confirmed reader. */
    s16 shortB; /* +0x1E (record-relative) - CONFIRMED copied from the live
               * PlayerRecord's own +0xAE field at level-exit; also written
               * by OpSelectLevelTransitionCandidates. No confirmed reader. */
    u16 shortC; /* +0x20 (record-relative) - CONFIRMED copied from the live
               * PlayerRecord's own +0xB0 field at level-exit; also written
               * (truncated from a source s32) by
               * OpSelectLevelTransitionCandidates. No confirmed reader. */
    u8 pad22[2]; /* +0x22..+0x23 - unconfirmed; no consuming file anywhere in
               * the project accesses this offset. */
} LevelTransitionPlayerRecord; /* 0x24 bytes */

/**
 * Shared level-transition parameter/results block (real backing storage:
 * game/DolphinRuntimeState.c, .bss, 0xAC = 172 bytes; was an opaque
 * `u8 g_levelTransitionParams[0xAC]` byte array). Carries stage-select
 * input INTO InitLevelState (Champion/Attract Mode/Stroke Play's own
 * `init`), receives each player's final placement/score OUT of
 * ExitLevelState when a level ends, and is read back by
 * GAME_STATE_SCORECARD/GAME_STATE_RESULTS to compute and display the real
 * win condition - see include/game/GameState.h's own GAME_STATE_SCORECARD
 * (9) enum comment for the full traced win-condition mechanism. Cleared
 * wholesale (`memset(&g_levelTransitionParams, 0, 0xAC)`) by
 * game/MainLoop.c (boot), game/MaybeInitLoadingScreenState.c,
 * game/MaybeInitVsSetupState.c, and both branches of
 * game/AdvanceHolePreviewPendingAction.c.
 *
 * Every field below is confirmed via a full project-wide audit
 * (2026-09-12) of every file that reads/writes a `g_levelTransitionParams`
 * byte offset directly:
 *  - exitReason: the level-exit "reason" code read back by
 *    game/LevelStateExit.c (`== 7` selects a simplified copy-out path),
 *    game/ScorecardStateInit.c (switch on 4/5 for Match Play), and
 *    game/ResultsStateExit.c (switch on 0/1/7 for reward bookkeeping) -
 *    also doubles as a plain "mode" byte copied into g_levelData+0x85F1 by
 *    every InitLevelState* variant (game/LevelState.c/LevelStateAttractMode.c/
 *    LevelStateStrokePlay.c). Confirmed literal values: 1 (Champion, via
 *    fn_80008A8C.c), 6 (Attract Mode auto-start, NewGameSetup.c), 7
 *    (tutorial preset / "use the simplified exit path",
 *    ActorEventHandlerCluster_8002A358.c), plus 0/4/5 handled by
 *    ResultsStateExit.c/ScorecardStateInit.c whose own writers are not
 *    independently located.
 *  - courseIndex: the selected course/state index, copied into
 *    g_levelData+0x85F0 by every InitLevelState* variant and fed to
 *    `g_stateAssetTable`/course-group lookups by
 *    game/ScorecardStateInit.c/game/ResultsStateExit.c (`(courseIndex-8)/4`
 *    special-cased for 28/29). 0xFF is used as a sentinel by
 *    game/RequestCourseSelectTransitionOut.c.
 *  - playerCount: active player count (1-4), read by
 *    game/ScorecardStateInit.c/game/MaybeInitResultsState (character slot layout)
 *    and OpSelectLevelTransitionCandidates as a copy-out bound; doubles as
 *    a small ring-buffer cursor (0-4) for
 *    OpRecordLevelTransitionValueSlot/OpSelectLevelTransitionCandidates
 *    (game/ActorEventHandlerCluster_80026F00.c/_80026630.c) during
 *    pre-level candidate selection - same byte, disjoint lifecycle phases.
 *  - field3: written from a candidate source's own +0x10 field by
 *    OpSelectLevelTransitionCandidates; read back into a results-context
 *    byte by game/ResultsState.c (`ctx[3] = g_levelTransitionParams[3]`).
 *    Real semantic meaning unconfirmed.
 *  - players: the 4-entry per-player candidate/result record array - see
 *    LevelTransitionPlayerRecord above. Real absolute base +0x4, CONFIRMED
 *    via game/MaybeExitVsSetupState.c's own extern comment.
 *  - mode0/mode1: a small {icon?,name?} or similar pair, written directly
 *    by OpStartChampionOrStrokePlayPreset/NewGameSetup.c/
 *    ForwardLevelTransitionFields0x94.c (from an actor-event `list[-1]`/
 *    `list[-2]` pair) and by game/fn_80085054.c (from a `lbl_80169560`
 *    lookup table indexed by a save-slot-derived value); reset to 0xFF/0xFF
 *    by game/CourseSelectStateInit.c. No confirmed reader.
 *  - flags: a big-endian u16 flags field; bit 0 is a "started"/cursor-state
 *    flag toggled by game/CharacterSelectState.c's own D-pad up/down
 *    handling; bit 0x4 is OR'd in by
 *    game/ActorEventHandlerCluster_80026F00.c's own
 *    OpSetLevelTransitionByte; game/ForwardLevelTransitionFlagBits.c ORs an
 *    arbitrary actor-event-supplied mask in. Set to a plain `1` (not OR'd)
 *    by OpStartChampionOrStrokePlayPreset/NewGameSetup.c; cleared by
 *    game/CourseSelectStateInit.c.
 *  - time: per-player s32 time/score copy-out array, written by
 *    game/LevelStateExit.c/LevelStateExitAttractMode.c (both branches) and
 *    game/MaybeExitVsArenaState.c (indirectly, via the shared
 *    `dest = &players[...]` records - NOT this array; see note below),
 *    read back by game/ResultsState.c (exit reasons 4/5 only, matched by
 *    rank against `players[j].id`).
 *  - rank: per-player placement/rank byte array (`s8`, sentinel -1 = "no
 *    rank"), written by game/LevelStateExit.c/LevelStateExitAttractMode.c/
 *    LevelStateExitStrokePlay.c (from the live PlayerRecord's own +0x17
 *    field) and by game/ActorEventHandlerCluster_80026F00.c's own
 *    OpRecordLevelTransitionValueSlot/game/ActorEventHandlerCluster_80026630.c's
 *    own OpSelectLevelTransitionCandidates (pre-level candidate selection -
 *    same bytes, disjoint lifecycle phase from the post-level "rank" use);
 *    read by game/MaybeInitResultsState (which spawns it as a character id) and
 *    game/ResultsStateExit.c (`== 0` "placed 1st" check for reward payout).
 *
 * NOTE: `time`/`rank` are logically indexed together with `players` (i.e.
 * "player i's time/rank" lives at `time[i]`/`rank[i]`, NOT inside
 * `players[i]` itself) - confirmed via game/LevelStateExit.c's own parallel
 * `rankOut`/`timeOut` walk alongside the `dst` (players array) walk.
 */
typedef struct LevelTransitionParams {
    u8 exitReason;                        /* +0x00 */
    u8 courseIndex;                       /* +0x01 */
    u8 playerCount;                       /* +0x02 */
    u8 field3;                            /* +0x03 */
    LevelTransitionPlayerRecord players[4]; /* +0x04 */
    u8 mode0;                             /* +0x94 */
    u8 mode1;                             /* +0x95 */
    u16 flags;                            /* +0x96 */
    s32 time[4];                          /* +0x98 */
    u8 rank[4];                           /* +0xA8 - real storage is plain u8 (matches every
                                            * OTHER field's shared type, needed for MWCC to
                                            * CSE identical -1-literal stores across fields -
                                            * see game/NewGameSetup.c's own top comment); a
                                            * sentinel -1 (0xFF) means "no rank". SIGNED
                                            * interpretation (`extsb.`, not `cmplwi`) is real
                                            * and applies only at specific READ sites - see
                                            * game/ResultsStateExit.c/game/ResultsState.c's own
                                            * explicit `(s8)` casts at those sites. */
} LevelTransitionParams; /* 0xAC bytes */

extern LevelTransitionParams g_levelTransitionParams;

/* Every ordered pair of distinct values 0-2, for (mode0, mode1); picked by a
 * random 0-5 roll in character select and by fn_80085054. */
extern u8 lbl_80169560[6][2];

#endif
