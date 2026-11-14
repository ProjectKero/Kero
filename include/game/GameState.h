#ifndef _GAME_GAMESTATE
#define _GAME_GAMESTATE

#include <dolphin/types.h>
#include "game/FrogKind.h"
#include "game/CharacterStats.h"
#include "game/MotionSweep.h"
#include "game/CatalogDisplay.h"
#include "game/LevelPicwickMenuState.h"
#include "game/TextureCacheEntry.h"
#include "game/ActorSnapshot.h"
#include "game/ShotMeter.h"
#include "game/GameSystem.h"
#include <dolphin/mtx.h>
#include "game/IndexedElementArray.h"
#include "game/PadTriggerPopup.h"
#include "game/WidgetRecord.h"

/* Per-slot function-pointer types for g_gameStates' entries, one per
 * dispatch slot: init = void, update = (s32 elapsedTicks), exit = void.
 * The one table entry whose stored function doesn't fit its slot's type is
 * the sentinel: all 3 of its slots alias the same `void(void)` no-op stub,
 * so its own update slot keeps a single cast (see src/game/GameStates.c's
 * table). */
typedef void (*GameStateInitFunc)(void);

typedef void (*GameStateUpdateFunc)(s32 elapsedTicks);

typedef void (*GameStateExitFunc)(void);

/* The top-level game-state dispatch table (23 entries of 0xC bytes),
 * driven by MainLoop and RunBootSequence: each entry is 3 function pointers
 * (init/update/exit) for one top-level game state (title, menus, gameplay,
 * etc). Entry 22 (the last) is a sentinel whose init/update/exit all point
 * at the same no-op stub, NoStateHandler - not a real state. The per-slot
 * calling convention is uniform (init: void, update: (s32 elapsedTicks),
 * exit: void) - see the three slot typedefs above. */
typedef struct GameStateEntry {
    GameStateInitFunc init;
    GameStateUpdateFunc update;
    GameStateExitFunc exit;
} GameStateEntry;

extern GameStateEntry g_gameStates[23];

/* Top-level game-state indices for g_gameStates (0-21 are the 22 states,
 * 22 is the sentinel entry documented above). GAME_STATE_JP_TITLE is the Japanese
 * release's title/mode-select screen and is unreachable in this build. */
typedef enum GameStateIndex {
    GAME_STATE_FRONT_END = 0,         /* loading screen / boot screen-fade overlay, shared with GameBoot */
    GAME_STATE_NOW_LOADING = 1,       /* the "NOW LOADING" screen: routes to whatever g_pendingStageIndex/g_pendingLevelKind queued */
    GAME_STATE_CHAMPION = 2,          /* Champion mode / single-player: InitLevelState, UpdateLevelState, ExitLevelState */
    GAME_STATE_WORLD_HUB = 3,         /* The hub between courses (its planet carousel also appears in VS mode): a 12-phase
                                       * state (WorldHubPhase, include/game/WorldHubState.h) with the FUV room, hint menus
                                       * (WORLD_HUB_PHASE_MENU and the two below it) and the 5-planet carousel
                                       * (UpdateWorldHubCourseSelect, WORLD_HUB_PHASE_COURSE_SELECT). */
    GAME_STATE_PICWICK = 4,           /* 3-tab FROGS/ITEMS/OPTIONS management screen, shown by the hub-world companion
                                       * "Basket-kun" (English: Picwick) */
    GAME_STATE_SHOP = 5,              /* item shop (loads shop%s.db). In game it is a vending machine ("Buy an item" /
                                       * "Stock it" / "Open Picwick"); the name comes from the DVD filename. */
    GAME_STATE_SOUND_TEST = 6,        /* Sound Test debug menu ("SFX %3d:%s" / "VOX %3d:%s" strings) */
    GAME_STATE_RESULTS = 7,           /* results/ranking screen. `init` allocates the results-screen context and builds
                                       * the 3D character scene from the course's scenery data, placing per-player UI
                                       * records from rank and score bytes already computed in g_levelTransitionParams
                                       * (it never ranks players itself). `update` is a per-frame UI tick: pad input
                                       * through g_resultsPhaseHandlers, widget animation, the shared screen-fade overlay
                                       * and fade state. `exit` is post-round reward bookkeeping (course-completion
                                       * counters, sound-test/gallery unlock flags, the persistent points total at
                                       * g_currentSaveSlot+0x70), gated on the rank byte. The win-condition logic is
                                       * in GAME_STATE_SCORECARD. */
    GAME_STATE_GASHAPON = 8,          /* Gashapon capsule-toy minigame (loads gashpong%s.db) */
    GAME_STATE_SCORECARD = 9,         /* golf scorecard / round summary (9-row x 6-column tile grid). This is where the
                                       * win conditions of both rulesets are computed. `init` branches on the exit
                                       * reason byte (g_levelTransitionParams[0]):
                                       *  - Stroke Play ("highest total wins", kVsRuleStrokePlayDescEn): a descending
                                       *    selection sort of every player by their +0x10 score field, giving tied
                                       *    scores the same rank (the rank counter only advances when the running best
                                       *    value changes).
                                       *  - Match Play ("most holes won", 2 players, kVsRuleMatchPlayDescEn; reasons 4
                                       *    and 5): compares the two players' cumulative hole-win counts
                                       *    (g_levelTransitionParams[0x10] vs [0x34]) and stamps the current hole
                                       *    (g_currentSaveSlot+0x41) with a win/lose/tie marker in two 4-byte per-hole
                                       *    history arrays (+0x14..0x17, +0x38..0x3B), then recomputes the two totals
                                       *    from that history.
                                       * `update` checks the two totals for an exact tie and, once the hole reaches 4,
                                       * draws a highlight quad and the "tied" text banner
                                       * (DrawMultilineText(0x56, ...)). */
    GAME_STATE_SAVE_SCREEN = 10,      /* the "save your progress?" screen: a looping background movie with a Yes/No
                                       * prompt, then a second Yes/No "quit to title?" prompt.
                                       * SaveScreenPhaseDialogue (dispatch slot 0) increments a u16 save counter at
                                       * g_currentSaveSlot+0x84, capped at 50, and fires UnlockBottleCap when it hits the
                                       * cap (the unlock of the secret character after 50 saves).
                                       * InitSaveScreenState passes the "save.db" asset slot to LoadStateScene, which
                                       * never reads it; the DVD load it does perform is "savetex.cat" (the screen's
                                       * texture pack). Where save.db itself is loaded is not known. */
    GAME_STATE_SAVE_SLOT_SELECT = 11, /* the "PLAY WHICH GAME?" 4-save-slot picker: reads the four save-slot records from
                                       * g_saveDataBuffer and draws each one's localized "Play Time" / "Money" / "NEW"
                                       * labels (DrawSaveSlotSelectScreen). Reached from UpdateMainMenuState's "Start a game"
                                       * (via FRONT_END_PHASE_AWAIT_SAVE_SLOT_SELECT_LOAD), UpdateHolePreviewLogic's B-button quit
                                       * path, and UpdateWorldHubTransitionOut's pendingTransitionKind == 1. See
                                       * GAME_STATE_SAVE_SLOT_DELETE, which shares this implementation. */
    GAME_STATE_JP_TITLE = 12,         /* the Japanese release's title/mode-select screen. No code sets the next state to
                                       * GAME_STATE_JP_TITLE. It loads "modesel.cat" (no language suffix; the US disc only has
                                       * modesel_en.cat), draws the JP menu atlas, plays movies in two phases, and can
                                       * still leave for GAME_STATE_VS_SETUP, which checks for a previous state of
                                       * GAME_STATE_JP_TITLE. */
    GAME_STATE_VS_SETUP = 13,         /* the "VS SETTINGS" ruleset picker (Stroke vs Match Play), shown between SELECT
                                       * MODE's "VS Mode" choice and the ENTRY/ASSIGN PLAYERS screens (loads vsset.db).
                                       * Reached by RequestVsSetupTransition, which is ActorEvent opcode 369 (fired from
                                       * the SELECT MODE menu script). Per-frame update is UpdateVsSetupState, which runs
                                       * UpdateVsSetupWizard for each active player: its VsWizardPhase drives the
                                       * ruleset picker (VS_WIZARD_PHASE_RULESET, VS_WIZARD_PHASE_OPTIONS) and the
                                       * rest of the VS setup flow (VS_WIZARD_PHASE_ASSIGN_PLAYERS through
                                       * VS_WIZARD_PHASE_GET_READY). It is the one-time
                                       * initial setup of a VS session; GAME_STATE_VS_ARENA is the recurring per-hole
                                       * re-setup. */
    GAME_STATE_PLANET_SELECT = 14,    /* VS mode's planet picker: the 3D carousel of the five planets, reached from
                                       * GAME_STATE_VS_SETUP when the wizard finishes (Champion mode shows the same
                                       * carousel inside the world hub). It only picks a planet, which becomes the
                                       * round's course group. Phases run through g_planetSelectPhaseHandlers (pick,
                                       * then confirm, which hands off to GAME_STATE_NOW_LOADING). See
                                       * include/game/PlanetSelectState.h and UpdateVsSetupWizard for the 13 -> 14 ->
                                       * 19 -> 20 chain. UpdateVsArenaSetupState's case 10 also stores 14 into
                                       * g_nextGameStateIndex; whether the player sees this screen again after a
                                       * per-hole re-setup is not known. */
    GAME_STATE_BOTTLE_CAP = 15,       /* the Bottle Cap collectible gallery (DVD asset name "bocap", loads bocap%s.db) */
    GAME_STATE_ATTRACT_MODE = 16,     /* the Attract Mode demo loop: single player, unmotivated shots, a pulsing "DEMO"
                                       * watermark, always Hole 1 / Turn 1, and a quicker shot-to-shot pace than real
                                       * play. Any newly pressed button on any pad (mask 0x1F70: A/B/X/Y/START/Z/R/L)
                                       * queues a transition straight back to GAME_STATE_FRONT_END.
                                       *
                                       * Entry: g_pendingLevelKind (which NowLoadingState switches on to choose this
                                       * state, GAME_STATE_CHAMPION or GAME_STATE_STROKE_PLAY) is set to 1 only by
                                       * AdvanceAttractModeCourse, which UpdateTitleScreenState calls after
                                       * 30 seconds (promptScale > 30.0f) pass with no START press, and which
                                       * UpdateMainMenuState's B-button quick start also reaches. Starting a real game
                                       * never lands here.
                                       *
                                       * Why it looks like a demo: AdvanceAttractModeCourse fixes the player count at 1
                                       * (g_levelTransitionParams[2]) and seeds g_levelTransitionParams[4] with a
                                       * weighted-random 0-16 "starting hole" value, which InitLevelStateAttractMode
                                       * reuses as the costume index into g_attractCharacterPicks (so the character is
                                       * random). Nothing in the update loop or the 10-entry g_attractModePhaseHandlers
                                       * table advances a hole or turn counter; slot 4 (UpdateAttractModeNextCoursePhase)
                                       * calls AdvanceAttractModeCourse again and re-enters the state (or bails to
                                       * GAME_STATE_FRONT_END on failure), so the loop cycles to a fresh random preview.
                                       * The "DEMO" watermark is one corner quad drawn by UpdateLevelStateAttractMode
                                       * (g_actorTable[0x256]), centred at (150, 370) with half-extents pulsing between
                                       * 32 and 128 as 1.0f - shakeScale * fabsf(SinPoly(timeAccum, dt)). Its update has
                                       * no "message pending" gate. Shot power uses the same targeting math as Champion
                                       * (SetupBallisticPowerTurnState). The demo assets are demo0-22.cat (six-entry
                                       * zlib archives, two sub-assets identical across courses).
                                       *
                                       * g_attractModePhaseHandlers: none of its 10 entries compares players' scores.
                                       * They are the same generic claim/aim/resolve per-target-kind state machine as
                                       * g_strokePlayPhaseHandlers (claim a lily-pad target, aim, resolve the throw's
                                       * score/combo, show a caption and SFX): slot 7 picks one of 14 caption+SFX
                                       * pairs by outcome kind, slot 8 is SkipAttractModeCourseIntro, slot 9 waits for the
                                       * throw to land and remaps the next per-kind table (g_attractZoneEntries), slot 3
                                       * (DispatchAttractModeAimReaction) hosts a 31-entry jump table on the target's
                                       * animation-state byte.
                                       *
                                       * AdvanceAttractModeCourse stores its auto-started marker as a byte at
                                       * g_levelTransitionParams[0x96]; every other site treats that offset as a
                                       * big-endian u16 flags field and touches only bit 0, so the byte store sets bit 8
                                       * (0x100). No reader of that bit is known. */
    GAME_STATE_STROKE_PLAY = 17,      /* Stroke Play: a selectable alternate to Champion. NowLoadingState switches on
                                       * g_pendingLevelKind (a LevelKind: Champion, Attract Mode or Stroke Play), and a script
                                       * native sets it to (g_strokePlaySelected != 0) ? 2 : 0. `init`
                                       * (InitLevelStateStrokePlay) is a near copy of Attract Mode's, with five
                                       * differences: SetEventWidgetRect (its only call site), an ambient-sound-channel
                                       * 7..4 reset at init time, g_currentSaveSlot->0xC8 propagated into two
                                       * g_levelTransitionParams fields, no "already-shuffled round-data" special case,
                                       * and a SpawnGlowRingNode registration. `update` is the closest match to Champion's
                                       * UpdateLevelState: it has the same "message pending" branch and factors the
                                       * "does this frame's dispatch run" decision into IsLevelPauseHoldingDispatch
                                       * (reset-combo mask 0x1600, five terminal states). It does not exit on input, and
                                       * dispatches through g_strokePlayPhaseHandlers (the generic per-throw state
                                       * machine shared with Attract Mode). `exit` has no finisher-list rank copy: only
                                       * the fallback loop bounded by the player count. The win conditions are computed
                                       * in GAME_STATE_SCORECARD. */
    GAME_STATE_ENDING = 18,           /* ending sequence (loads ending.db/ending2.db) */
    GAME_STATE_HOLE_PREVIEW = 19,     /* hole preview / course-layout screen: an aerial map labelled "<World> / Hole N"
                                       * shown after picking a planet or course, before "Now Loading"
                                       * (UpdateHolePreviewState, with UpdateHolePreviewLogic as its per-catch-up-tick
                                       * driver; include/game/HolePreviewState.h). The map overlay (15 quads of
                                       * g_holePreviewMapRects, the active player's portrait and a "Hole N" label) is
                                       * drawn only while X is held on pad 0; otherwise the mode-choice UI shows (two
                                       * crossfading panels). The "mode" byte is a 2-choice cursor toggled by D-pad
                                       * up/down: mode 0 "Course Select" (confirm checks the save slot's world-cleared
                                       * bitmask and tutorial gate before requesting GAME_STATE_WORLD_HUB, or sets a
                                       * one-shot "not ready" flag), mode 1 "VS Arena" (confirm goes to
                                       * GAME_STATE_VS_ARENA; this is the only place in the game that stores it into
                                       * g_nextGameStateIndex). B requests GAME_STATE_SAVE_SLOT_SELECT. */
    GAME_STATE_VS_ARENA = 20,         /* the recurring per-hole VS re-setup: Entry / Assign Players / Character+Frog
                                       * select / Get Ready item loadout (UpdateVsArenaSetupState), reached only through
                                       * GAME_STATE_HOLE_PREVIEW. Its entry screen returns to GAME_STATE_HOLE_PREVIEW on cancel. */
    GAME_STATE_SAVE_SLOT_DELETE = 21, /* the "Delete a saved game" main-menu destination: its init/update/exit pointers
                                       * are identical to GAME_STATE_SAVE_SLOT_SELECT's. InitSaveSlotSelectState sets
                                       * SaveSlotSelectState.deleteMode (include/game/SaveSlotSelectState.h) when entered
                                       * through this index. */
    GAME_STATE_COUNT = 22             /* g_gameStates' sentinel entry: init/update/exit all alias the same no-op function, never a transition target */
} GameStateIndex;

/* MainLoop's own state-transition bookkeeping: g_gameStateFlags'
 * GAME_STATE_FLAG_TRANSITION_PENDING (0x1000) bit means "a transition to
 * g_nextGameStateIndex is pending" (set by every RequestXxxTransition
 * function); MainLoop then calls the old state's
 * `exit`, advances g_gameStateIndex to g_nextGameStateIndex (saving the old
 * value into g_prevGameStateIndex first), and calls the new state's
 * `init`. The three indices are 2-byte `s16`s holding GameStateIndex
 * values. */
extern s16 g_gameStateIndex;

extern s32 g_gameStateFlags;

extern s16 g_nextGameStateIndex;

extern s16 g_prevGameStateIndex;

#define GAME_STATE_FLAG_TRANSITION_PENDING 0x1000

/* PlayerKindPreset.abilityFlags */
#define ABILITY_FLAG_DIVE 1  /* the frog can dive (the wiki's "Dive?"): it sets off the event bubbles (subtype 0x42) that need ITEM_SCUBA_FROG */
#define ABILITY_FLAG_LAVA_PROOF 2  /* the frog can cross lava (the wiki's "Lava?"): what ITEM_INSTA_ICE does, no lava bounce */

/* How energetic a frog is, PlayerKindPreset.energy: it scales the launch speed (g_launchSpeedScales),
 * picks the frog's portrait in the HUD and the colour of the ring around it. The scripts move it
 * (OpSetFrogEnergy: flies, portals, the target web's shock) and so do the fuel items; the Power-Star
 * keeps it from getting worse. */
typedef enum FrogEnergy {
    FROG_ENERGY_MAX = 0,         /* rainbow ring, spiral eyes; the strongest launch (1.2) */
    FROG_ENERGY_HIGH = 1,        /* blue ring, narrowed eyes (1.1) */
    FROG_ENERGY_GOOD = 2,        /* cyan ring (1.05) */
    FROG_ENERGY_NORMAL = 3,      /* green ring, wide eyes: the normal energy (1.0) */
    FROG_ENERGY_TIRED = 4,       /* yellow ring, heavy-lidded (0.9) */
    FROG_ENERGY_VERY_TIRED = 5,  /* orange ring (0.8) */
    FROG_ENERGY_EXHAUSTED = 6,   /* red ring, half-shut eyes (0.75) */
    FROG_ENERGY_DIZZY = 7        /* purple ring, a spiral and an X for eyes; the weakest launch (0.7);
                                  * the Frocket and the Poison fly set it */
} FrogEnergy;

/* One of 15 per-kind player presets (g_playerKindPresets). */
typedef struct PlayerKindPreset {
    f32 params[9]; /* 0x00: params[0] also seeds the actor target's +0x18 */
    u8 pad24;
    u8 bounces;      /* 0x25: landing bounces a shot gets (ModelExtraData.bounceLimit is this plus a random bit) */
    u8 abilityFlags; /* 0x26: 1 does what ITEM_SCUBA_FROG does for the events of subtype-0x42 actors
                      * touched in MOVEMENT_POSE_SWIM; 2 does what ITEM_INSTA_ICE does on lava (flag 0x1000)
                      * ground: no lava bounce */
    /* 0x27: the frog's energy, a FrogEnergy: indexes the 8-entry
     * g_launchSpeedScales table, the portraits and the ring colours. 0 in the table;
     * SwapActivePlayerActor sets the player's copy to 3 (kind 0xB keeps its
     * strokeIndex instead) and UseStockedItem counts it down. */
    u8 energy;
} PlayerKindPreset;

extern PlayerKindPreset g_playerKindPresets[FROG_KIND_COUNT];

/* A player's state in LevelData: the records start after the 0x14-byte
 * session header, 0xA0 apart (0x14 + 4 * 0xA0 is LevelData.player at 0x294). */
/* PlayerState.distances: the distance stats the results screen's random
 * bonus can go to (LevelTransitionPlayerRecord). */
typedef enum PlayerDistance {
    PLAYER_DISTANCE_MOVED = 0, /* how far the frog has moved over the ground (the Drive King bonus) */
    PLAYER_DISTANCE_SWUM = 1   /* the part of that swimming, MOVEMENT_POSE_SWIM (Swim King) */
} PlayerDistance;

/* PlayerState.counts: the count stats the results screen's random bonus can
 * go to. */
typedef enum PlayerCount {
    PLAYER_COUNT_JUMPS = 0,      /* Jump King's count; nothing counts it, so that bonus never goes to anyone */
    PLAYER_COUNT_SHOTS_LOST = 1, /* shots that ended lost, LEVEL_FLAG_SHOT_LOST (OB King); its only increments are unreachable, so it stays 0 */
    PLAYER_COUNT_CRASHES = 2     /* wall splats, AnnounceWallSplat (Crash King) */
} PlayerCount;

typedef struct PlayerState {
    u8 strokeIndex;          /* 0x00: strokes taken before this one (strokeCount at turn setup) */
    u8 strokeCount;          /* 0x01: strokes taken; 8 without finishing ends the round */
    u8 finished;             /* 0x02: set once the player has holed out */
    u8 character;            /* 0x03: the character id (LevelTransitionPlayerRecord.id); the
                              * exit functions copy it into g_levelTransitionParams.rank */
    struct Actor *parts[3];  /* 0x04: [0] the character model; [1]/[2] the extra parts of a multi-model
                              * character (SpawnCharacterExtraParts), otherwise NULL */
    struct Actor *frog;      /* 0x10 */
    struct Actor *catapult;  /* 0x14 */
    struct Actor *frogs[3];  /* 0x18: [0] the frog, [1]/[2] the companion frogs */
    CharacterStats stats;    /* 0x24: the character's g_characterStats row */
    PlayerKindPreset preset; /* 0x40 */
    s32 score;               /* 0x68: score or time, copied to g_levelTransitionParams on exit */
    f32 targetDistance;      /* 0x6C */
    u8 nextEnergy;            /* 0x70: the energy the frog takes on landing (preset.energy); set by scripts */
    u8 stockedItems[5];  /* 0x71 */
    u8 usedPendingItem;      /* 0x76: the pending item in use this turn (usedItemSlot 6), cleared
                              * once the throw is over */
    u8 usedItemSlot;          /* 0x77 */
    u8 frogIds[3];           /* 0x78: each of frogs[]'s roster id + 1 (g_activeFrogRosterTable, its g_playerKindPresets preset), 0 for none */
    u8 pad7B;
    u8 frogInPlay;           /* 0x7C: which of frogs[] is in play (SwapActivePlayerActor) */
    s8 padSlotIndex;         /* 0x7D: index into LevelData's pad slots, -1 for none */
    u8 launchBoostPending;    /* 0x7E: set by GrantActivePlayerLaunchBoost; the next turn start sets a level flag from it and clears it */
    u8 cpuAccuracy;          /* 0x7F: a CPU player's timing accuracy in percent (StartStickWiggle,
                              * LatchTimingPress); 100 at spawn, set by the AI scripts */
    s8 pendingItem;          /* 0x80: an item a script grants (> 0); used at the start of the next turn */
    u8 pad81[3];
    u8 controlScheme;        /* 0x84: 0 default (sub stick tilts); 1 the main stick tilts; 2 the triggers confirm/cancel */
    s32 cpuAiScript;         /* 0x88: a CPU player's AI script entry, started each turn; -1 for none */
    s32 cpuAimPoint;         /* 0x8C: the course aim point (StartTableSearch entry) a CPU player's
                              * script picked, -1 for the aim target; -1 at spawn */
    f32 distances[2];        /* 0x90: the level's PlayerDistance stats (AddPlayerSlotFloatDelta) */
    s16 counts[3];           /* 0x98: the level's PlayerCount stats (AddPlayerSlotCounterDelta) */
} PlayerState; /* 0xA0 */

/* The level session (GAME_STATE_CHAMPION and the other level modes, 0x86B0 bytes, Z_Malloc'd by InitLevelState):
 * the per-player records at the start (whose first bytes also hold the
 * session header) followed by the camera, aim and scoring scratch. */
typedef struct LevelData {
    union {
        struct {
            u8 header[0x14];
            PlayerState playerStates[4]; /* 0x14 */
        };
        struct {
            u8 subState;        /* 0x00: the phase table slot (g_strokePlayPhaseHandlers etc.) the level is in */
            u8 prevSubState;    /* 0x01: subState before the last change */
            u8 phaseStep;       /* 0x02: the step within the phase: SetLevelSubState zeroes it, so 0 is
                                 * a phase's first call; the phase advances or jumps it from there */
            u32 flags;          /* 0x04: 0x800 force the advance, 0x820 no input, LEVEL_FLAG_*,
                                 * 0x08000000 activeItem reads as -1 */
            u32 aimKeysHeld;    /* 0x08: AIM_KEY_*_HELD: aim keys held since their tick sound played */
            u8 playerCount;     /* 0x0C */
            u8 finishedCount;   /* 0x0D */
            u8 activePlayer;    /* 0x0E */
            u8 turnsTaken;      /* 0x0F: turns taken this round, up to playerCount */
            u8 finishOrder[4];  /* 0x10: the players in the order they finished */
        };
    };
    struct Actor *player;       /* 0x294: the level player (the frog everything chases); NULL between turns */
    struct Actor *itemIcon;     /* 0x298: the active item's icon, attached to the frog (UseStockedItem) */
    s32 activeItem;             /* 0x29C: the stocked item in effect (1-based, as UseStockedItem's kind;
                                 * 6 FlyDar, 11 Fly-Bye ...), -1 for none */
    struct Actor *effectsNode;    /* 0x2A0: SpawnFrogEffectsNode's particle node; its first item is the RipplePool */
    struct Actor *glowRingNode; /* 0x2A4: SpawnGlowRingNode's particle node (DrawGlowRings) */
    struct Actor *effectActors[4]; /* 0x2A8: GetLevelEffectActor's lazily allocated actors */
    struct WorkerThreadBlock *workerThread; /* 0x2B8: the loader thread (CreateWorkerThread) */
    struct PadSlot *pads[4];    /* 0x2BC: by PlayerState.padSlotIndex */
    u16 finishBonus;            /* 0x2CC: points for finishing: 1500 at setup, 1000 until someone
                                 * finishes, then 100 less each turn (SetupLevelStateTurn) */
    u8 startZone;               /* 0x2CE: which CourseZone the level starts at */
    u8 aimZone;                 /* 0x2CF: which one aimTarget starts at */
    Vec startPos;               /* 0x2D0: that start zone's position */
    Vec aimTarget;              /* 0x2DC: where the aim looks; the player is turned to face it */
    Vec windDir;                /* 0x2E8: a random flat direction (FinishChampionLevelLoad) */
    f32 windSpeed;              /* 0x2F4: 0 to 2.5, none in Champion mode; pushes the shot (sweep.extraAccel) and shows on the HUD */
    u8 pad2F8[0x300 - 0x2F8];
    union {
        MotionSweep sweep;      /* 0x300: the throw's arc */
        struct {
            u8 pad300[0x318 - 0x300];
            Vec aimFrom;        /* 0x318: sweep.origin, the point the aim line starts from */
            Vec aimDir;         /* 0x324: sweep.anchor, the flat unit direction from aimFrom to aimPoint */
            u8 pad330[0x36C - 0x330];
            Vec aimPoint;       /* 0x36C: where the aim was last pointed */
            u8 pad378[0x384 - 0x378];
            f32 aimPulse;       /* 0x384: counted down by 0.02 a frame, wrapping back up by 1 */
            f32 aimCharge;      /* 0x388: ramps to 1 while aiming */
            u8 pad38C[0x440 - 0x38C];
            f32 fadeColor[4];   /* 0x440: the level-end fade (LerpVec4), over the sweep's last contacts */
            f32 fadeTime;       /* 0x450 */
        };
    };
    ShotMeter shot;             /* 0x460 */
    struct IndexedElementArray *aimTrail; /* 0x480: the aim trail's points */
    f32 aimDistance;            /* 0x484: from the aim to the target, which locks below a threshold */
    TextureCacheEntry textures[29]; /* 0x488: the level's HUD textures */
    void *textureCatalog;       /* 0x5E4: the file they were loaded from */
    void *variantCatalog;       /* 0x5E8: the planet's variant textures */
    struct ChampionIntroBanner *introBanner; /* 0x5EC: the course intro's (or loading screen's) textures and timers */
    struct TextureCatalog *introCatalog; /* 0x5F0: the planet's *_intro.cat for the course intro, or n_intro.cat for the loading screen */
    u8 pad5F4[0x704 - 0x5F4];
    struct WidgetRecord *messageWidget; /* 0x704 */
    struct PadTriggerPopupRecord *popup; /* 0x708: the phase's prompt popup */
    f32 phaseTime;              /* 0x70C: seconds in the current phase, zeroed on every change */
    f32 cpuPowerTarget;         /* 0x710: the shot power a CPU player locks the meter at; a random
                                 * 0.93-0.98, or the AI script's own pick */
    s32 sceneActorCount;        /* 0x714: course entities spawned into sceneActors */
    struct Actor *sceneActors[24]; /* 0x718: 24 at most, as the phase fields from 0x778 on show */
    u8 overlayMode;             /* 0x778: LevelOverlay */
    s8 unused779;               /* 0x779: cleared when a shot resets, never read */
    u8 newRound;                /* 0x77A: set by PickNextUnfinishedPlayer when the turn order wraps
                                 * back round to the first player */
    u8 combo;                   /* 0x77B: the combo, 0-3: each scored event and bonus bubble multiplies its points by combo + 1 */
    f32 overlayTime;            /* 0x77C: seconds the banner overlay has been up */
    Vec swingStartPos;          /* 0x780: the thrown frog's position when the swing began */
    Vec swingStartRot[3];       /* 0x78C: and its rotation rows */
    struct ActorSnapshot *snapshots; /* 0x7B0: a ring of 64 (Z_Malloc), filled by PushActorSnapshot */
    u8 pad7B4[0x7C0 - 0x7B4];
    ActorSnapshot fallbackSnapshot; /* 0x7C0: restored when the ring has nothing to give back */
    u8 snapshotHead;            /* 0x800: where PushActorSnapshot writes next */
    u8 snapshotTail;            /* 0x801: where AllocSnapshotRingSlot takes the next one back */
    u8 snapshotCount;           /* 0x802: how many are held, at most 64 */
    u8 roundsSinceFinish;       /* 0x803: rounds played since the first player finished; picks the
                                 * slot marker's colour (at most 7) */
    f32 savedSideAccel;         /* 0x804: sweep.sideAccel saved by UseStockedItem for item 5, restored when it ends */
    LevelPicwickMenuState picwickMenu; /* 0x808 */
    CatalogDisplay catalog;     /* 0x1164: frog and item texts for the level's panels */
    u8 courseIndex;             /* 0x85F0: the selected course/state index (see LevelTransitionParams.h); gadgets pick their sound set by it */
    u8 levelMode;                /* 0x85F1: LevelMode (g_levelTransitionParams.exitReason when the level starts) */
    u8 outOfBoundsFrames;        /* 0x85F2: frames the frog has been out of bounds; CountFrogOutOfBoundsFrame loses the shot at 3 */
    struct TextBanner *banner; /* 0x85F4 */
    s32 *introCurveTable;       /* 0x85F8: the course intro fly-over curves (script resources), by start and aim zone */
    s32 *introCurve;            /* 0x85FC: a curve key table: a word count, then 11 words per key */
    f32 landingViewHeight;      /* 0x8600: the overhead landing view's height; 25 by default */
    f32 turnIntroTime;          /* 0x8604: seconds into the turn intro overlay; it ends at 5 (2.5 in Champion mode) */
    f32 bannerHoldTime;         /* 0x8608: seconds the lost-shot banner has been up; the level moves on after 3 */
    f32 windPhase;              /* 0x860C: the fractional part of elapsedTime * windSpeed, animating the wind display */
    f32 overlaySlide;           /* 0x8610: 0 to 1 at 2 a second, the HUD overlay sliding in */
    f32 savedGoalDistance;      /* 0x8614: the camera distance the follow camera eases back to */
    u8 paused;                  /* 0x8618: the pause menu is up; UpdateLevelPauseMenu runs instead of the phase handlers.
                                 * Nothing on the GameCube sets it. */
    u8 pauseMenuStep;           /* 0x8619: PauseMenuStep; only PAUSE_MENU_PAUSED is handled */
    s8 disconnectedPad;         /* 0x861A: the controller port DrawPadDisconnectedMessage names, -1 for none */
    u8 messageParam;            /* 0x861B: passed to DrawPadDisconnectedMessage, which ignores it */
    u32 *searchTable;           /* 0x861C: StartTableSearch's table (its first word is its size in words) */
    u16 searchCount;            /* 0x8620: records in it */
    u16 searchHitCount;         /* 0x8622 */
    u16 searchStride;           /* 0x8624: words per record */
    u16 searchCursor;           /* 0x8626: the next hit NextTableSearchHit returns */
    u16 searchHits[64];         /* 0x8628: the records ahead of the actor, 1-based */
    u8 pad86A8[0x86B0 - 0x86A8];
} LevelData;

/* LevelData.flags: the aim point is within 2 units of the tee (back out
 * past 4), so the shot is a putt: no catapult, a tap at a tenth of the
 * speed (MOVEMENT_POSE_PUTT) */
#define LEVEL_FLAG_PUTT 0x1

/* LevelData.flags: the sweep's speed is above its maxSpeed, which recolours
 * the aim ribbon */
#define LEVEL_FLAG_SPEED_BOOSTED 0x2

/* LevelData.flags: the follow camera has been started for the flight */
#define LEVEL_FLAG_FOLLOW_CAMERA 0x4

/* LevelData.flags: the rebound camera has been started after a bounce
 * (replaces LEVEL_FLAG_FOLLOW_CAMERA) */
#define LEVEL_FLAG_REBOUND_CAMERA 0x8

/* LevelData.flags: the frog was rewound to an earlier snapshot this turn */
#define LEVEL_FLAG_REWOUND 0x10

/* LevelData.flags: never set; cleared with the other per-turn bits */
#define LEVEL_FLAG_UNUSED_40 0x40

/* LevelData.flags: the shot was weak (power under 0.25), in effect a whiff:
 * the frog only flops a short random way (StartRandomLob) */
#define LEVEL_FLAG_WEAK_LAUNCH 0x80

/* LevelData.flags: the shot was a perfect one (full power at the top speed) */
#define LEVEL_FLAG_PERFECT_LAUNCH 0x100

/* LevelData.flags: the frog has come to rest (MOVEMENT_POSE_RESTED or
 * MOVEMENT_POSE_RESTING) and the result HUD slides in by overlaySlide */
#define LEVEL_FLAG_REST_HUD 0x200

/* LevelData.flags: a launch boost item is in effect: the shot is 1.3 times as fast */
#define LEVEL_FLAG_LAUNCH_BOOST 0x200000

/* LevelData.flags: the level has just begun, so the first turn does not
 * advance turnsTaken or the active player */
#define LEVEL_FLAG_FIRST_TURN 0x400000

/* LevelData.flags: the follow camera's distance was saved in savedGoalDistance
 * and is eased back to */
#define LEVEL_FLAG_CAMERA_DISTANCE_SAVED 0x02000000

/* LevelData.flags: the turn is over: the next phase starts a new turn */
#define LEVEL_FLAG_TURN_ENDED 0x10000000

/* LevelData.flags: the player is aiming: the aim trail is drawn and aimPulse runs */
#define LEVEL_FLAG_AIMING 0x40000000

/* LevelData.flags: the shot HUD has slid in (shot.hudSlide) */
#define LEVEL_FLAG_SHOT_HUD 0x80000000

/* LevelData.aimKeysHeld: the aim keys held since their tick sound played */
#define AIM_KEY_UP_HELD 0x1     /* pitch */
#define AIM_KEY_DOWN_HELD 0x2
#define AIM_KEY_LEFT_HELD 0x4   /* curve */
#define AIM_KEY_RIGHT_HELD 0x8

/* LevelData.flags: a script runs the camera, so the level's own follow-camera
 * zoom stands down; cleared when the frog's ground movement ends */
#define LEVEL_FLAG_SCRIPT_CAMERA 0x400

/* LevelData.flags: a CPU player's AI script is still choosing its shot,
 * which holds the no-pad aim phase open (it would end after 3 seconds) */
#define LEVEL_FLAG_CPU_AIMING 0x1000

/* ... and asks that phase to re-simulate the landing, once */
#define LEVEL_FLAG_CPU_RESIMULATE 0x2000

/* LevelData.flags: the frog's shot is lost (a hazard hit it); the swing resets
 * to its start and the movement states bail out into the lost-shot pose */
#define LEVEL_FLAG_SHOT_LOST 0x20

/* LevelData.flags: a phase that waits for a pad press advances on its own */
#define LEVEL_FLAG_FORCE_ADVANCE 0x800

/* LevelData.flags: a round is ending or the shot is lost, so gadgets and
 * hazards stop reacting to the player */
#define LEVEL_FLAGS_ROUND_ENDING (LEVEL_FLAG_SHOT_LOST | LEVEL_FLAG_FORCE_ADVANCE)

/* LevelData.flags: everything a new turn clears */
#define LEVEL_FLAGS_TURN_RESET                                                                                        \
    (LEVEL_FLAG_SHOT_LOST | LEVEL_FLAG_UNUSED_40 | LEVEL_FLAG_WEAK_LAUNCH | LEVEL_FLAG_REST_HUD | LEVEL_FLAG_SCRIPT_CAMERA | \
     LEVEL_FLAG_FORCE_ADVANCE | LEVEL_FLAG_CPU_AIMING | LEVEL_FLAG_CPU_RESIMULATE | LEVEL_FLAG_LAUNCH_BOOST |       \
     LEVEL_FLAG_FIRST_TURN | LEVEL_FLAG_CAMERA_DISTANCE_SAVED | LEVEL_FLAG_TURN_ENDED)

/* LevelData.flags: set while the frog bounces off lava: a trail of smoke puffs
 * (the smoke puff task) follows it; cleared when the ground movement ends */
#define LEVEL_FLAG_LAVA_BOUNCE 0x04000000

/* LevelData.flags: the active item reads as -1 */
#define LEVEL_FLAG_ITEM_HIDDEN 0x08000000

struct PadSlot;

/* LevelData.subState: the index of a phase in the Champion mode's phase table
 * (g_championStateHandlers). Stroke Play's table has the same first nine
 * entries (its ninth runs the transition); Attract Mode's own AttractSubstate
 * differs in slots 0, 1, 4 and 9. */
typedef enum LevelPhase {
    LEVEL_PHASE_STAY = -1,              /* what a handler returns to keep running itself */
    LEVEL_PHASE_TURN_SETUP = 0,         /* a turn begins: places the frog and the catapult */
    LEVEL_PHASE_AIM = 1,                /* the player aims */
    LEVEL_PHASE_POWER = 2,              /* the swing meter runs */
    LEVEL_PHASE_STRIKE = 3,             /* the frog strikes the catapult (or is putted) and flies */
    LEVEL_PHASE_NEXT_TURN = 4,          /* the shot is over: scoring and the next player */
    LEVEL_PHASE_DIALOG = 5,             /* a dialog box is up */
    LEVEL_PHASE_CAMERA = 6,             /* a scripted camera shot plays */
    LEVEL_PHASE_PICWICK_MENU = 7,       /* the in-level Picwick menu */
    LEVEL_PHASE_COURSE_INTRO = 8,       /* Champion mode's first hole: the course's title card while the level loads */
    LEVEL_PHASE_LOADING_SCREEN = 9,     /* the loading screen, for every other hole */
    LEVEL_PHASE_FLYOVER = 10,           /* the camera flies over the hole, then the first turn */
    LEVEL_PHASE_GIVE_UP = 11            /* Champion mode: eight strokes without holing out, the GIVE UP banner */
} LevelPhase;

/* LevelData.overlayMode: the banner the HUD shows (DrawFrolfHud). */
typedef enum LevelOverlay {
    LEVEL_OVERLAY_NONE = 0,
    LEVEL_OVERLAY_FROG_IN = 1,     /* "FROG-IN!": the frog is in the hole */
    LEVEL_OVERLAY_FROG_IN_ONE = 2, /* "FROG-IN-ONE!": in the hole on the first stroke */
    LEVEL_OVERLAY_OB = 3,          /* "OB": the shot is lost out of bounds */
    LEVEL_OVERLAY_GIVE_UP = 4,     /* "GIVE UP": Champion mode's stroke limit */
    LEVEL_OVERLAY_TURN_INTRO = 6,  /* DrawTurnIntro */
    LEVEL_OVERLAY_COURSE_NUMBER = 10 /* the course-number banner */
} LevelOverlay;

/* One phase of a level mode, an entry of the Champion, Stroke Play and
 * Attract Mode phase tables: called every frame with the level, the active
 * player's pad (NULL for none) and the frame time; returns the phase to run
 * next. */
typedef s32 (*LevelPhaseHandler)(LevelData *level, struct PadSlot *pad, f32 dt);

extern LevelData *g_levelData;

#endif
