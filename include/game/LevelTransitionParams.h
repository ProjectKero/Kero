#ifndef GAME_LEVELTRANSITIONPARAMS_H
#define GAME_LEVELTRANSITIONPARAMS_H

#include <dolphin/types.h>

/* LevelTransitionParams.exitReason, copied into LevelData.levelMode when a level starts: the
 * mode of the round. The results and scorecard read it back afterwards. */
typedef enum LevelMode {
    LEVEL_MODE_SOLO = 0,            /* a course played alone (no rival): counted as a solo clear */
    LEVEL_MODE_CHAMPION = 1,        /* a Champion hole against a rival */
    LEVEL_MODE_VS_STROKE_PLAY = 2,  /* Vs Stroke Play, 1 to 4 players, by total score */
    LEVEL_MODE_UNUSED_3 = 3,        /* never written by the code or any event script, but handled like SOLO and CHAMPION for items and exit */
    LEVEL_MODE_VS_MATCH_PLAY = 4,   /* Vs Match Play, two players over four holes, by holes won */
    LEVEL_MODE_VS_SUDDEN_DEATH = 5, /* a Match Play game tied after four holes: one hole at a time until the scores differ */
    LEVEL_MODE_ATTRACT = 6,         /* the attract-mode demo */
    LEVEL_MODE_TUTORIAL = 7         /* the tutorial course (the simplified exit path) */
} LevelMode;

/**
 * One per-player "candidate/result" record (0x24 bytes) in
 * LevelTransitionParams.players. Filled as candidates by
 * OpSelectLevelTransitionCandidates and OpStartTutorialPreset
 * before a level starts, overwritten with each player's results by
 * ExitLevelState (and its Attract Mode/Stroke Play variants) and
 * ExitVsArenaState when the level ends, then read by the scorecard and
 * results screens and DrawChampionCourseIntro. Fields are named for their
 * main use; other uses are noted on each field.
 */
typedef struct {
    u8 id;    /* +0x0 - the player/rank identifier: the costume index
               * AdvanceAttractModeCourse writes and PlanetSelectState reads, and the
               * 1st/2nd place player index DrawChampionCourseIntro reads.
               */
    u8 unused1; /* +0x1 - zeroed alongside `id`/`frogKind` by every per-player
                 * reset (PlanetSelectState, AdvanceAttractModeCourse,
                 * OpStartTutorialPreset) and randomized (0-3) by
                 * SeedPreviewTransitionParams; never read. */
    u8 frogKind; /* +0x2 - a looked-up byte, not just a boolean flag:
                * AdvanceAttractModeCourse writes `g_attractRivalByHole[startHole]` here;
                * ExitVsSetupState and ExitVsArenaState both read
                * it (+1) into g_currentSaveSlot's "recently used key
                * cache" (+6). OpStartTutorialPreset also writes
                * a plain 0/1 "active slot" marker here. Beyond "a small
                * per-player lookup/state byte" its meaning is unknown. */
    u8 stockedItems[5]; /* +0x3..+0x7 - the items the player carries into the level,
                         * item + 1 (0 for none): from SaveSlotData.stockedItems,
                         * the VS wizard's picks, or FillVsPickList for a COM
                         * player; copied back from the PlayerState on exit */
    s8 padSlot; /* +0x8 - the pad the player uses, -1 for a computer player;
                 * copied to PlayerState.padSlotIndex when the level starts */
    u8 catapultKind; /* +0x9 - the model kind SpawnLevelPlayer gives the
                      * player's catapult; zeroed alongside `padSlot` by the
                      * same resets. */
    u8 controlScheme; /* +0xA - written by ExitVsArenaState (from
                * `holeInfo[0x74]`); no known reader. */
    u32 score; /* +0xC - the multi-purpose score/time field: ExitLevelState
               * copies PlayerState.score here when the level ends;
               * InitScorecardState both reads it (Stroke Play: ranks the
               * players by it, descending; Match Play: compares it with
               * player 1's for ahead/tied/behind) and, in Match Play only,
               * recomputes it as the running "holes won so far" count
               * (0-4) from `holeResults` below. So it holds a raw
               * score/time most of the time, but a small win count during
               * a 2-player Match Play round. Also the sort key of
               * SortLevelTransitionPlayers and the "weight"
               * OpSelectLevelTransitionCandidates ranks candidates by. */
    s8 holeResults[4]; /* +0x10..+0x13 - the per-hole win/lose/tie history
               * of a 2-player Match Play round: each hole's slot (indexed by
               * `g_currentSaveSlot+0x41`, the current 0-based hole) is
               * stamped +1/0/-1 (ahead/tied/behind) by InitScorecardState
               * every time the scorecard is shown, mirrored between players
               * 0 and 1. Players 2/3's copies are unused (Match Play is
               * 2-player only). */
    f32 floatA; /* +0x14 - copied from PlayerState distances[0] by the three
               * level-exit functions (ExitLevelState and its Attract
               * Mode/Stroke Play twins); no known reader, meaning unknown. */
    f32 floatB; /* +0x18 - copied from PlayerState distances[1] when the
               * level ends; also written by OpSelectLevelTransitionCandidates
               * from an unrelated "candidate" source float. No known
               * reader. */
    u16 shortA; /* +0x1C - copied from PlayerState counts[0] when the level
               * ends; also written by OpSelectLevelTransitionCandidates from
               * an unrelated "candidate" source. No known reader. */
    u16 shortB; /* +0x1E - copied from PlayerState counts[1] when the level
               * ends; also written by OpSelectLevelTransitionCandidates. No
               * known reader. */
    u16 shortC; /* +0x20 - copied from PlayerState counts[2] when the level
               * ends; also written (truncated from an s32) by
               * OpSelectLevelTransitionCandidates. No known reader. */
} LevelTransitionPlayerRecord; /* 0x24 bytes */

/* LevelTransitionParams.flags */
#define LEVEL_TRANSITION_FLAG_NO_WIND 1      /* toggled by the planet select's up and down; the level's wind is zero */
#define LEVEL_TRANSITION_FLAG_OPPONENT_SET 4 /* OpSetLevelTransitionOpponent chose player 1's id */

/**
 * Shared level-transition parameter/results block (0xAC bytes, defined in
 * game/DolphinRuntimeState.c). Carries stage-select input into
 * InitLevelState (Champion/Attract Mode/Stroke Play's `init`), receives
 * each player's final placement/score from ExitLevelState when a level
 * ends, and is read back by GAME_STATE_SCORECARD/GAME_STATE_RESULTS to
 * compute and display the win condition - see GAME_STATE_SCORECARD (9) in
 * include/game/GameState.h for how the winner is decided. Cleared
 * wholesale (`memset(&g_levelTransitionParams, 0, 0xAC)`) by
 * MainLoop (boot), InitFrontEndState,
 * InitVsSetupState, and both branches of
 * AdvanceHolePreviewPendingAction.
 *
 * Fields:
 *  - exitReason: a LevelMode, the mode of the round: read back by ExitLevelState
 *    (LEVEL_MODE_TUTORIAL selects a simplified copy-out path), InitScorecardState (the
 *    Vs hole-match and sudden-death modes) and ExitResultsState (reward
 *    bookkeeping), and copied into g_levelData+0x85F1 (levelMode) by every
 *    InitLevelState* variant.
 *  - courseIndex: the selected course/state index, copied into
 *    g_levelData+0x85F0 by every InitLevelState* variant and fed to
 *    `g_stateAssetTable`/course-group lookups by
 *    InitScorecardState/ExitResultsState (game/Results.c) (`(courseIndex-8)/4`
 *    special-cased for 28/29). 0xFF is used as a sentinel by
 *    RequestWorldHubTransitionOut.
 *  - playerCount: active player count (1-4), read by
 *    InitScorecardState/game/InitResultsState (character slot layout)
 *    and OpSelectLevelTransitionCandidates as a copy-out bound; doubles as
 *    a small ring-buffer cursor (0-4) for
 *    OpAppendLevelTransitionRank/OpSelectLevelTransitionCandidates during
 *    pre-level candidate selection - same byte, disjoint lifecycle phases.
 *  - demoIndex: the demo the results screen picks its g_demoCatPaths
 *    archive by (ResultsScreenContext.demoIndex copies it). The scorecard
 *    sets it to the course number when it moves to the results with
 *    exitReason 1, else 0; event scripts set it through
 *    OpSelectLevelTransitionCandidates.
 *  - players: the 4-entry per-player candidate/result record array - see
 *    LevelTransitionPlayerRecord above.
 *  - mode0/mode1: a small {icon?,name?} or similar pair, written directly
 *    by OpStartTutorialPreset/AdvanceAttractModeCourse (game/AttractMode.c)/
 *    ForwardLevelTransitionFields0x94.c (from an actor-event `list[-1]`/
 *    `list[-2]` pair) and by SortLevelTransitionPlayers (game/LevelTransition.c) (from a `g_holeModePairs`
 *    lookup table indexed by a save-slot-derived value); reset to -1/-1
 *    (none) by InitWorldHubState and PlanetSelectState.
 *    Read by PickAttractModeKinds (game/AttractMode.c), which treats a
 *    negative value as unset.
 *  - flags: a big-endian u16 flags field; bit 0 is a "started"/cursor-state
 *    flag toggled by PlanetSelectState's D-pad up/down
 *    handling; bit 0x4 is OR'd in by
 *    OpSetLevelTransitionOpponent; ForwardLevelTransitionFlagBits ORs an
 *    arbitrary actor-event-supplied mask in. Set to a plain `1` (not OR'd)
 *    by OpStartTutorialPreset/AdvanceAttractModeCourse (game/AttractMode.c); cleared by
 *    InitWorldHubState.
 *  - time: per-player s32 time/score copy-out array, written by
 *    ExitLevelState/ExitLevelStateAttractMode (both branches) and
 *    ExitVsArenaState (indirectly, via the shared
 *    `dest = &players[...]` records - NOT this array; see note below),
 *    read back by ResultsState (exit reasons 4/5 only, matched by
 *    rank against `players[j].id`).
 *  - rank: per-player placement/rank byte array (`s8`, sentinel -1 = "no
 *    rank"), written by ExitLevelState/ExitLevelStateAttractMode/
 *    ExitLevelStateStrokePlay (game/StrokePlay.c) (from the live PlayerState.character
 *    field) and by OpAppendLevelTransitionRank and
 *    OpSelectLevelTransitionCandidates (pre-level candidate selection -
 *    same bytes, disjoint lifecycle phase from the post-level "rank" use);
 *    read by game/InitResultsState (which spawns it as a character id) and
 *    ExitResultsState (`== 0` "placed 1st" check for reward payout).
 *
 * NOTE: `time`/`rank` are indexed together with `players`: player i's
 * time/rank live at `time[i]`/`rank[i]`, not inside `players[i]`
 * (ExitLevelState fills all three in one walk).
 */
typedef struct LevelTransitionParams {
    u8 exitReason;                        /* +0x00 */
    u8 courseIndex;                       /* +0x01 */
    u8 playerCount;                       /* +0x02 */
    u8 demoIndex;                         /* +0x03 */
    LevelTransitionPlayerRecord players[4]; /* +0x04 */
    s8 mode0;                             /* +0x94 */
    s8 mode1;                             /* +0x95 */
    u16 flags;                            /* +0x96 */
    s32 time[4];                          /* +0x98 */
    s8 rank[4];                           /* +0xA8 - -1 means no rank */
} LevelTransitionParams; /* 0xAC bytes */

/* One player of a LevelTransitionScript (0x1C bytes): what
 * OpSelectLevelTransitionCandidates copies into a LevelTransitionPlayerRecord. */
typedef struct LevelTransitionScriptPlayer {
    s32 id;          /* 0x00 */
    s32 score;       /* 0x04 */
    f32 floatB;      /* 0x08 */
    f32 floatA;      /* 0x0C */
    s32 shortA;      /* 0x10 */
    s32 shortB;      /* 0x14 */
    s32 shortC;      /* 0x18 */
} LevelTransitionScriptPlayer;

/* An event script's resource (GetKeroResource) that
 * OpSelectLevelTransitionCandidates loads into g_levelTransitionParams. */
typedef struct LevelTransitionScript {
    u8 pad00[4];
    s32 exitReason;  /* 0x04 */
    s32 courseIndex; /* 0x08 */
    s32 playerCount; /* 0x0C */
    s32 demoIndex;   /* 0x10 */
    LevelTransitionScriptPlayer players[4]; /* 0x14: really `playerCount` */
} LevelTransitionScript;

extern LevelTransitionParams g_levelTransitionParams;

#endif
