#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <stdlib.h>
#include <string.h>
#include <dolphin/os.h>

#include "game/ActorSnapshot.h"
#include "game/AttractMode.h"
#include "game/MathConstants.h"
#include "game/CurveKey.h"
#include "game/CurveChannel.h"
#include "game/Scene.h"
#include "game/GameSystem.h"
#include "game/PsVec.h"
#include "game/FastSqrt.h"
#include "game/GetReflectionAngle.h"
#include "game/CameraMatrices.h"
#include "game/KeroVM.h"
#include "game/SceneViewCameras.h"
#include "game/Vec3Math.h"
#include "game/SceneCamera.h"
#include "game/SetActorReactionKindAndSwitchAnim.h"
#include "game/DolphinRuntimeState.h"
#include "game/UnitAxes.h"
#include "game/TextLinePair.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/WidgetRecords.h"
#include "game/PadTriggerPopup.h"
#include "game/ChampionLevel.h"
#include "game/FrontEnd.h"
#include "game/Actor.h"
#include "game/RenderSlotExtraData.h"
#include "game/AimTurnHelpers.h"
#include "game/DrawItemList.h"
#include "game/InitDrawItemRecord.h"
#include "game/RenderPipeline.h"
#include "game/ShapeRecord.h"
#include "game/PickNextUnfinishedPlayer.h"
#include "game/LevelTransitionParams.h"
#include "game/LocalizedText.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/RotatePoint.h"
#include "game/ProjectileSweep.h"
#include "game/MotionSweep.h"
#include "game/AlignedMtx44.h"
#include "game/fabsf.h"
#include "doom/z_zone.h"
#include "game/TrigPoly.h"
#include "game/SfxEmitters.h"
#include "game/PlayUISound.h"
#include "game/ActorMovement.h"
#include "game/TextBanner.h"
#include "game/ActorWalker.h"
#include "game/ResolvedCourseHandle.h"
#include "game/SparkParticles.h"
#include "game/InitRumbleChannelPattern.h"
#include "game/IndexedElementArray.h"
#include "game/LevelPicwickMenu.h"
#include "game/OctreeCollision.h"
#include "game/RenderPipelineState.h"
#include "game/SaveSlotState.h"
#include "game/ScreenFadeOverlay.h"
#include "game/ScreenFade.h"
#include "game/DrawQuad.h"
#include "game/ActorSlots.h"
#include "game/Font.h"
#include "game/ChampionDraw.h"
#include "game/BillboardNumberActor.h"
#include "game/DrawStickWigglePrompt.h"
#include "game/AccumulateStickWiggle.h"
#include "game/DrawTimingCountdown.h"
#include "game/LatchTimingPress.h"
#include "game/LevelEffectActors.h"
#include "game/DecalDraws.h"
#include "game/DriveRumbleMotor.h"
#include "game/AdvanceRumbleWaveforms.h"
#include "game/ReleaseObjectPoolNodes.h"
#include "game/LevelExitDebugFlagAndSoundThunks.h"
#include "game/StepPadRumbleChannels.h"
#include "game/StopAmbientTrack.h"
#include "game/AssetTables.h"
#include "game/DvdReadMode.h"
#include "game/ActorTreeOps.h"
#include "game/SetTaskManagerSlot.h"
#include "game/ResourceSlotTable.h"
#include "game/SpawnGlowRingNode.h"
#include "game/StickWiggle.h"
#include "game/ClearTimingCountdown.h"
#include "game/LoadAndPlayAmbientTrackFromDvd.h"
#include "game/Color4f.h"
#include "game/ResetLevelExitGlobals.h"
#include "musyx/musyx.h"
#include "game/MTRandom.h"
#include "game/ActorEvent.h"
#include "game/SfxIds.h"

static const Color4f kFadeInStart = {0.0f, 0.0f, 0.0f, 1.0f};
static const Color4f kFadeInEnd = {0.0f, 0.0f, 0.0f, 0.0f};

u16 g_attractCourseOrder[6];
f32 g_attractModeTime;

u8 g_attractCharacterPicks[20] = {
    0x08, 0x09, 0x13, 0x0A, 0x0A, 0x0B, 0x0B, 0x0E, 0x0E, 0x0C,
    0x0D, 0x10, 0x10, 0x11, 0x11, 0x0F, 0x0F, 0x12, 0x16, 0x17,
};

/* The first course of a demo: index MTRandomSmall() % 27, so course 0
 * comes up 11 times in 27. */
u8 g_attractStartHoles[28] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x02, 0x03,
    0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x00,
};

/* The demo's rival (players[0].frogKind) for each start hole. */
u8 g_attractRivalByHole[20] = {
    0x00, 0x01, 0x02, 0x03, 0x03, 0x04, 0x04, 0x05, 0x05, 0x06,
    0x06, 0x07, 0x07, 0x08, 0x08, 0x09, 0x09, 0x0A, 0x00, 0x00,
};

TexturedRect g_attractShakeRect = { 0, 0, 128, 64, 0, 0, 16384, 16384 };

LevelPhaseHandler g_attractModePhaseHandlers[10] = {
    SetupBallisticPowerTurnState,
    SetupAimTurnState,
    UpdateAttractModePowerPhase,
    DispatchAttractModeAimReaction,
    UpdateAttractModeRetryPhase,
    UpdateAttractModeDialogPhase,
    UpdateAttractModeCameraPhase,
    UpdateLevelPicwickMenu,
    SkipAttractModeCourseIntro,
    UpdateAttractModeTransitionPhase,
};

__declspec(section ".data") u8 g_attractZoneEntries[4][3] = {
    { 0x00, 0x00, 0x01 },
    { 0x02, 0x00, 0x03 },
    { 0x04, 0x05, 0x00 },
    { 0x00, 0x00, 0x00 },
};

/* Each player's ring colour, RGBA. */
GXColor g_attractSlotColors[8] = {
    { 0xFF, 0xFF, 0xFF, 0xFF }, { 0x00, 0x00, 0xFF, 0xFF }, { 0xFF, 0x00, 0x00, 0xFF }, { 0x00, 0xFF, 0x00, 0xFF },
    { 0xFA, 0x66, 0x40, 0xFF }, { 0x80, 0xE6, 0xF5, 0xFF }, { 0xF0, 0xF0, 0x80, 0xFF }, { 0xE8, 0x80, 0xF0, 0xFF },
};

/* The attract-mode course sequence: the step StartNewGameSetup is on
 * (-1 before the first) and the g_levelTable indices it plays. */
s8 g_attractCourseStep = 4;
extern u16 g_attractCourseOrder[6];


/* The shake scale of the attract screen's overlay, vertical and horizontal. */
f32 g_attractShakeY = 1.0f;
f32 g_attractShakeX = 1.0f;


/* Attract Mode's own 10-entry per-state substate dispatch table
 * (g_attractModePhaseHandlers), keyed by g_levelData[0] exactly
 * like Champion mode's own `g_championStateHandlers` table - but a SEPARATE,
 * smaller table, and a SIMPLER call shape: every entry is called with just
 * `(ctx, activePad, dt)` (activePad NULL when no pad slot is assigned) -
 * NOT champion's 4-arg `(ctx, activePad, table, dt)` shape.
 *
 * This is the generic per-"kind" claim/aim/resolve mini state machine shared
 * with the `g_strokePlayPhaseHandlers`/`g_resultsCostumes` table family and
 * Champion mode's per-item dispatch; no hole-by-hole scoring happens here.
 * Slot 8 (`SkipAttractModeCourseIntro`) is the generic "claim this target" step.
 * Slot 7 (`UpdateLevelPicwickMenu`, the largest entry at 0x1494 bytes)
 * computes a per-throw outcome/proximity code (4-17, read from the active
 * player's throw-record array) and picks one of 4 shared SFX ids via 2
 * identical jump tables; its `UseStockedItem` callee re-points the live
 * caption Actor at one of 14 pre-composed per-outcome caption Actors
 * (`g_actorTable[code+0x12A]`). Slot 9 (UpdateAttractModeTransitionPhase)
 * waits for the throw to land, then picks the next per-kind table via the
 * shared `g_attractZoneEntries` row/col remap. Slot 4
 * (UpdateAttractModeRetryPhase) re-invokes
 * `StartNewGameSetup` and on failure sets the global transition bits
 * (`g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING`,
 * `g_nextGameStateIndex = GAME_STATE_FRONT_END`), which is how the scene
 * auto-cycles to another random course with no player input. None of the 10
 * entries keeps a per-player win counter or calls into the results/scorecard
 * states.
 *
 * `AttractSubstate` below names `g_levelData[0]`'s 0-9 slot index: the
 * slots are named after the phase handler that runs them. Storage
 * stays a plain `u8` in `g_levelData`; the enum names the slot values
 * compared. */
typedef enum AttractSubstate {
    ATTRACT_SUBSTATE_SETUP_POWER_TURN = 0,      /* SetupBallisticPowerTurnState - per-turn aim/throw setup, sibling shape to slot 1/StrokePlay's own g_strokePlayPhaseHandlers[1] (SetupStrokePlayAimTurnState) */
    ATTRACT_SUBSTATE_SETUP_AIM_TURN = 1,      /* SetupAimTurnState - per-turn aim/throw setup, delegates power-charge logic to ApplyAttractAimInput */
    ATTRACT_SUBSTATE_POWER = 2,      /* UpdateAttractModePowerPhase - the power phase */
    ATTRACT_SUBSTATE_AIM_REACTION = 3,      /* DispatchAttractModeAimReaction */
    ATTRACT_SUBSTATE_RETRY_COURSE = 4,   /* UpdateAttractModeRetryPhase - re-invokes StartNewGameSetup, and on failure sets g_gameStateFlags|=0x1000 / g_nextGameStateIndex=GAME_STATE_FRONT_END to bail back to the loading screen (the auto-cycle-to-another-course mechanism) */
    ATTRACT_SUBSTATE_DIALOG = 5,      /* UpdateAttractModeDialogPhase - allocates/positions 2 UI widgets from a per-language table */
    ATTRACT_SUBSTATE_CAMERA = 6,      /* UpdateAttractModeCameraPhase - a render-slot/child-actor sub-state machine */
    ATTRACT_SUBSTATE_PICWICK_MENU = 7,   /* UpdateLevelPicwickMenu - computes a per-throw outcome/proximity code and picks a caption/SFX */
    ATTRACT_SUBSTATE_CLAIM = 8,          /* SkipAttractModeCourseIntro - the generic "claim this target" step shared with the g_strokePlayPhaseHandlers/g_resultsCostumes table family */
    ATTRACT_SUBSTATE_ADVANCE_KIND = 9    /* UpdateAttractModeTransitionPhase: waits for the throw to land, then picks the next per-"kind" table via the shared g_attractZoneEntries row/col remap */
} AttractSubstate;

static f32 BaseShotSpeed(LevelData *level, PlayerState *rec);
static void FitShotToTarget(LevelData *level, f32 dist, u8 *teePos);

/* The course for attract-mode step `step`, or NULL outside steps 0-3. */
static inline AttractCourse *GetAttractCourseEntry(s8 step) {
    if (step < 0) {
        return NULL;
    }
    if (step >= 4) {
        return NULL;
    }
    return &g_levelTable[g_attractCourseOrder[step]];
}

/**
 * @note Address: 0x800987B8
 * @note Size: 0xD4
 * @note Match: 100%
 *
 * Prepares the attract-mode demo that StartNewGameSetup then plays: picks
 * one of the five worlds at random (`(seed % 5) * 8`, g_levelTable holding
 * 5 worlds of 8 courses), stirs the generator by discarding a
 * time-derived number of draws (the 64-bit OSGetTime value rotated right
 * by 5, masked to 6 bits), resets the step to -1, and fills
 * g_attractCourseOrder with four distinct courses of that world.
 */
void SeedNewGameRandomOrder(void) {
    u16 seed;
    s64 time;
    u8 used[0x28];
    s32 i;
    s32 discard;
    s32 slot;
    s32 worldOffset;

    seed = MTRandom();
    worldOffset = ((u32) seed % 5) * 8;

    time = OSGetTime();
    discard = (((time >> 5) | (time << (64 - 5))) & 0x3F);
    for (; discard != 0; discard--) {
        MTRandom();
    }

    g_attractCourseStep = -1;
    memset(used, 0, 0x28);

    for (i = 0; i < 4; i++) {
        slot = MTRandom() & 7;
        if (used[slot] != 0) {
            i--;
        } else {
            used[slot] = 1;
            g_attractCourseOrder[i] = (worldOffset + slot);
        }
    }
}

/* No player has a rank yet. */
static inline void ClearRanks(void) {
    g_levelTransitionParams.rank[3] = -1;
    g_levelTransitionParams.rank[2] = -1;
    g_levelTransitionParams.rank[1] = -1;
    g_levelTransitionParams.rank[0] = -1;
}

/**
 * @note Address: 0x800985CC
 * @note Size: 0x1EC
 * @note Match: 100%
 *
 * Starts attract mode, one step per call; returns 0 once all four steps
 * are done. Step 0 sets up g_levelTransitionParams for a one-player game
 * on the first shuffled course, with a random character (the "starting
 * hole" byte, g_attractStartHoles[MTRandomSmall() % 27]), and requests the
 * logo/router state. Steps 1-3 aim the current round at the next course's
 * target and snap its height to the ground.
 */
s32 StartNewGameSetup(void) {
    s8 step;
    AttractCourse *entry;

    if (g_attractCourseStep + 1 >= 4) {
        return 0;
    }
    g_attractCourseStep++;
    step = g_attractCourseStep;

    if (step != 0) {
        LevelData *levelData = g_levelData;
        Actor *frog;

        entry = GetAttractCourseEntry(step);
        if (entry != NULL) {
            frog = levelData->playerStates[0].frog;
            if (frog != NULL) {
                f32 teeZ;

                frog->pos.x = entry->teeX;
                teeZ = entry->teeZ;
                frog->pos.z = teeZ;
                frog->pos.y = 0.0f;
                {
                    f32 adjusted;
                    FindNearestNodeAndStoreResult(g_scene->octree, &frog->pos, &adjusted);
                    frog->pos.y = adjusted;
                }
            }
        }
    } else {
        u8 startHole;
        u32 randomValue;

        entry = &g_levelTable[g_attractCourseOrder[step]];

        g_levelTransitionParams.flags = LEVEL_TRANSITION_FLAG_NO_WIND;
        g_levelTransitionParams.mode1 = entry->mode1;
        g_levelTransitionParams.mode0 = entry->mode0;
        g_levelTransitionParams.playerCount = 1;
        memset(g_levelTransitionParams.players, 0, sizeof(g_levelTransitionParams.players));

        randomValue = MTRandomSmall();
        startHole = g_attractStartHoles[randomValue % 0x1B];

        g_levelTransitionParams.players[0].id = startHole;
        g_levelTransitionParams.players[0].frogKind = g_attractRivalByHole[startHole];
        g_levelTransitionParams.players[0].padSlot = -1;
        g_levelTransitionParams.players[0].unused1 = 0;
        g_levelTransitionParams.players[0].catapultKind = 0;
        g_levelTransitionParams.players[0].score = 0;
        ClearRanks();
        g_levelTransitionParams.exitReason = LEVEL_MODE_ATTRACT;
        g_pendingStageIndex = entry->courseIndex;
        g_levelTransitionParams.courseIndex = entry->courseIndex;
        g_pendingLevelKind = LEVEL_KIND_ATTRACT;
        g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
        g_nextGameStateIndex = GAME_STATE_NOW_LOADING;
    }
    return 1;
}

/**
 * @note Address: 0x80098018
 * @note Size: 0x5B4
 * @note Match: 100%
 *
 * Game state 0x10 (GAME_STATE_ATTRACT_MODE)'s `init` - a sibling of
 * LevelState's InitLevelState: allocates and zeroes the SAME
 * 0x86B0-byte `g_levelData` blob, copies the same course index and mode
 * byte out of `g_levelTransitionParams`, and sets up the same shared screen-fade overlay
 * (`g_screenFadeOverlay`) via `SetScreenFadeOverlayThresholds`.
 *
 * 3 structural differences from Champion's own init:
 *
 * 1) NO DVD-asset-streaming state machine at all: unlike Champion's init
 *    (which sets `level->subState` to 8 or 9 and calls `LoadDvdAssetEntry`/
 *    `SetAsyncDvdRead` to stream a new course archive off the disc), this
 *    function leaves `level->subState` at its zeroed value (state 0) and instead
 *    calls the SAME shared "populate the 3D scene from a template list"
 *    helper (`LoadStateScene`) that the Picwick and Shop screens' inits
 *    also use - passed the SAME per-course
 *    `g_stateAssetTable` entry (`g_stateAssetTable[courseIndex]`) Champion
 *    mode's own DVD-loading table references, but used directly and
 *    synchronously rather than through an async DVD stream + worker
 *    thread. No `LoadDvdAssetEntry`/`SetAsyncDvdRead`/worker-thread-
 *    creation call anywhere in this function.
 *
 * 2) The selected course's index feeds a small fixed background-color
 *    palette instead of an asset-table lookup: `GetCoursePlanetIndex` (which
 *    reads `g_levelData->courseIndex` itself, the
 *    SAME "0x1D->0, 0x1C->4, else (courseIndex-8)/4" special-case mapping
 *    Champion's own init already uses for `g_courseIntroCatPaths` indexing) picks
 *    a `g_textClearColor` value from 4 fixed RGBA constants (0x1D8832FF/
 *    0x9F9799FF/0x2F4CB9FF/0x00000000) - i.e. this state is keyed to the
 *    SAME 40-course pool Champion mode uses (not a separate "arena" course
 *    list), just picking a themed background tint instead of streaming a
 *    whole new asset archive.
 *
 * 3) Per-player voice banks: for each participating player (bounded by
 *    `g_levelTransitionParams[2]`, the same "player count" field Champion's
 *    own init copies), maps the player's character through
 *    `g_attractCharacterPicks[g_levelTransitionParams[finisherIndex+4]]` to a
 *    `g_sfxBanks` entry and loads it via `LoadAndPlayAmbientTrackFromDvd`
 *    unless `FindAmbientTrackChannel` finds it loaded - not present in Champion's own
 *    init at all. In this state's only caller chain
 *    (`StartNewGameSetup`, see its comment),
 *    `g_levelTransitionParams[4]` is never set by a
 *    character-select screen - it holds a randomly-seeded "starting hole"
 *    value reused as a character index instead, which is why the
 *    attract-mode character looks random.
 *
 * Also allocates a "main actor" via `AllocActor(ACTOR_TYPE_SHAPE, 0, -1)` and a handful
 * of Attract-Mode-only per-level fields (the finish bonus
 * `level->finishBonus` of 1500, the overhead landing view height `level->landingViewHeight` of `25.0f`,
 * 2 environment "zone" descriptor copies from `g_resolvedCourseHandle.zones`
 * into `level->startPos`/`level->aimTarget`) and populates a per-scene entity list from
 * `g_resolvedCourseHandle`'s own `templates` array (bounded by its own
 * `courseCount` field)
 * via the shared `SpawnSceneModel`/`AllocActorFromKey` render-slot
 * allocator.
 */
void InitLevelStateAttractMode(void) {
    AttractCourse *entry;
    Scene *scene;
    LevelData *level;
    s32 i;
    s32 j;
    CourseTemplateEntry *tmpl;

    scene = g_scene;

    ResetScene(scene);
    g_attractModeTime = 0.0f;
    SetTaskManagerSlot(0, GetResourceSlot(1));
    ResetFontAtlases();
    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();

    level = Z_Malloc(0x86B0);
    g_levelData = level;
    memset(level, 0, 0x86B0);

    level->subState = 0;
    level->courseIndex = g_levelTransitionParams.courseIndex;
    level->levelMode = g_levelTransitionParams.exitReason;

    SetDvdReadMode(1);
    LoadStateScene(scene, &g_stateAssetTable[g_levelTransitionParams.courseIndex], TRUE, PickAttractModeKinds);
    InitCatalogDisplay(scene, &level->catalog, 0);

    level->startPos = g_resolvedCourseHandle.zones[level->startZone];
    level->aimTarget = g_resolvedCourseHandle.zones[level->aimZone];

    level->playerCount = 0;
    for (i = 0; i < g_levelTransitionParams.playerCount; i++) {
        SpawnLevelPlayer(level, i, &g_levelTransitionParams.players[i]);
        level->playerCount++;
    }

    /* Optional "already-shuffled" round-data feed from NewGameSetup.c's
     * own multi-tick "start a new game" sequence - only live when this
     * level was entered via that exact flow. */
    entry = GetAttractCourseEntry(g_attractCourseStep);
    if (entry != NULL) {
        Actor *frog = level->playerStates[0].frog;

        if (frog != NULL) {
            f32 adjusted;

            frog->pos.x = entry->teeX;
            frog->pos.z = entry->teeZ;
            frog->pos.y = 0.0f;
            FindNearestNodeAndStoreResult(g_scene->octree, &frog->pos, &adjusted);
            frog->pos.y = adjusted;
        }
    }

    /* One model per course entity, placed on the ground with its template's
     * rotation, flags, event and render slot, and kept in sceneActors. */
    tmpl = g_resolvedCourseHandle.templates;
    for (j = 0; j < g_resolvedCourseHandle.courseCount; j++, tmpl++) {
        Actor *model = SpawnSceneModel(scene, &g_courseEntityModels[tmpl->kind - 1].msfPath, g_courseEntityModels[tmpl->kind - 1].name);

        if (model != NULL) {
            RenderSlotExtraData *extra;
            Mtx44 rotMtx;

            model->subtype = tmpl->actorSubtype;
            model->flags |= tmpl->actorFlags;
            model->eventIndex = tmpl->actorEventIndex;
            if (model->eventIndex >= 0) {
                model->flags |= ACTOR_FLAG_HAS_EVENT;
            }
            if (tmpl->packedSlot != 0) {
                model->renderSlot = tmpl->packedSlot;
                if (tmpl->packedSlot <= 0x280) {
                    SetActorInSlot(tmpl->packedSlot, model);
                }
            }
            extra = model->extraData;
            extra->scale = 1.0f;
            ((RenderSlotExtraData *) model->extraData)->modelKind = tmpl->kind;
            RotYToMtx44(rotMtx, tmpl->yRotation);
            model->rot[0].x = rotMtx[0][0];
            model->rot[0].y = rotMtx[0][1];
            model->rot[0].z = rotMtx[0][2];
            model->rot[1].x = rotMtx[1][0];
            model->rot[1].y = rotMtx[1][1];
            model->rot[1].z = rotMtx[1][2];
            model->rot[2].x = rotMtx[2][0];
            model->rot[2].y = rotMtx[2][1];
            model->rot[2].z = rotMtx[2][2];
            model->pos.x = tmpl->x;
            model->pos.y = tmpl->y;
            model->pos.z = tmpl->z;
            SnapActorToGroundHeight(model);
            level->sceneActors[level->sceneActorCount++] = model;
        }
    }

    LoadLevelTextureSets(level);
    SetSyncDvdRead();

    /* Load each player's character voice bank unless it is already loaded. */
    for (i = 0; i < g_levelTransitionParams.playerCount; i++) {
        s32 pick = g_attractCharacterPicks[g_levelTransitionParams.players[i].id];
        if (FindAmbientTrackChannel(g_sfxBanks[pick].id) == -1) {
            LoadAndPlayAmbientTrackFromDvd(i + 4, pick);
        }
    }

    level->sparkNode = SpawnSparkleNode();
    level->glowRingNode = SpawnGlowRingNode();

    level->itemIcon = AllocActor(ACTOR_TYPE_SHAPE, 0, -1);
    level->itemIcon->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
    level->activeItem = -1;
    level->finishedCount = 0;
    level->activePlayer = 0;
    RandomizeWind(level);

    level->finishBonus = 0x5DC;
    InitLevelPicwickMenu(&level->picwickMenu);
    scene->activeView->status = SCENE_VIEW_ORBIT_FOLLOW;
    SetSceneViewFollowTarget(scene->activeView, level->playerStates[0].parts[0], 0.0f,
        1.0f, 0.0f);
    level->landingViewHeight = 25.0f;
    ClearStickWiggle();
    ClearTimingCountdown();
    level->banner = AllocTextBanner();

    /* Inline copy of StartCourseEvent: calling it changes this function's code. */
    if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
        StartKeroEvent(g_scene->vm, g_resolvedCourseHandle.hazardSoundSlot, 0, level->turnsTaken);
    }

    {
        AlignedColor4f colorStart;
        AlignedColor4f colorEnd;

        colorStart.c = kFadeInStart;
        colorEnd.c = kFadeInEnd;
        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart.c, &colorEnd.c, 1.0f, 0.5f);
    }

    g_screenFadeOverlay.flags |= SCREEN_FADE_FLAG_STARTED;
    level->playerStates[0].score = 0;

    switch (GetCoursePlanetIndex()) {
    case 0:
        g_textClearColor = 0x1D8832FF;
        break;
    case 2:
        g_textClearColor = 0x9F9799FF;
        break;
    case 3:
        g_textClearColor = 0x2F4CB9FF;
        break;
    default:
        g_textClearColor = 0;
        break;
    }

    g_frameTimeNeedsReset = 1;
}

/**
 * @note Address: 0x80097E0C
 * @note Size: 0x20C
 * @note Match: 100%
 *
 * Game state 0x10 (GAME_STATE_ATTRACT_MODE)'s `exit`: ExitLevelState's
 * teardown without the stocked-item copy, the exit-reason-7 case or the
 * banner data free, stopping only ambient channels 7 down to 4.
 */
void ExitLevelStateAttractMode(void) {
    LevelData *level = g_levelData;
    s32 count;
    s32 j;

    ResetLevelExitState();
    ReleaseLevelEffectActors(g_levelData, g_scene);

    ClearRanks();
    g_levelTransitionParams.time[3] = 0;
    g_levelTransitionParams.time[2] = 0;
    g_levelTransitionParams.time[1] = 0;
    g_levelTransitionParams.time[0] = 0;

    for (j = 0; j < level->playerCount; j++) {
        PlayerState *player = &level->playerStates[j];

        g_levelTransitionParams.players[j].score = player->score;
        g_levelTransitionParams.players[j].floatA = player->distances[0];
        g_levelTransitionParams.players[j].floatB = player->distances[1];
        g_levelTransitionParams.players[j].shortA = player->counts[0];
        g_levelTransitionParams.players[j].shortB = player->counts[1];
        g_levelTransitionParams.players[j].shortC = player->counts[2];
    }

    for (count = 0; count < level->finishedCount; count++) {
        PlayerState *player = &level->playerStates[level->finishOrder[count]];

        g_levelTransitionParams.rank[count] = player->character;
        g_levelTransitionParams.time[count] = player->score;
    }

    for (; count < level->playerCount; count++) {
        /* Checks player 0 on every pass instead of advancing through the
         * players. */
        PlayerState *firstPlayer = &level->playerStates[0];
        s32 k;

        for (k = 0; k < level->playerCount; k++) {
            if (firstPlayer->finished == 0) {
                g_levelTransitionParams.rank[count] = firstPlayer->character;
                g_levelTransitionParams.time[count] = firstPlayer->score;
                break;
            }
        }
    }

    StopMusicStream();
    FreeTextBanner(level->banner);
    CopyPlayerCustomization(&level->picwickMenu);

    if (level->snapshots != NULL) {
        Z_Free(level->snapshots);
    }
    if (level->aimTrail != NULL) {
        FreeIndexedElementArray(level->aimTrail);
    }
    if (level->sweep.path != NULL) {
        FreeIndexedElementArray(level->sweep.path);
    }

    FreeLevelTextureSets(level);

    StepPadRumbleChannels(g_padRumbleChannels);
    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();
    ReleaseCatalogDisplay(g_scene, &level->catalog);
    ResetScene(g_scene);

    for (j = 7; j >= 4; j--) {
        StopAmbientTrack(j);
    }

    Z_Free(level);
    g_levelData = NULL;
    g_textClearColor = 0;
}

/**
 * @note Address: 0x800977A8
 * @note Size: 0x664
 * @note Match: 100%
 *
 * Game state 0x10 (GAME_STATE_ATTRACT_MODE)'s `update` - sibling of
 * UpdateLevelState (same `g_levelData`
 * blob, same per-elapsed-frame pad-polling/scene-tick/draw
 * structure), but substantially SIMPLER and structurally different in 3
 * ways:
 *
 * 1) No "message pending" branch at all - `AccumulateStickWiggle`/`LatchTimingPress` run
 *    unconditionally every elapsed frame, and the per-state dispatch
 *    always uses the "full" path Champion mode only takes when no
 *    message is pending.
 *
 * 2) The per-state dispatch goes through Attract Mode's OWN, separate,
 *    smaller table (`g_attractModePhaseHandlers`, 10 entries, see the typedef comment
 *    above) with a simpler 3-arg call shape - not champion's
 *    `g_championStateHandlers` table.
 *
 * 3) A universal "any button exits" check, run for ALL 4 pad slots (not
 *    just the active player) every single elapsed frame, independent of
 *    the per-state dispatch's own return value: if a pad slot is
 *    assigned and that
 *    pad's `trg` (newly-pressed-this-frame buttons) has ANY of bits
 *    0x1F70 set (A|B|X|Y|START|Z|R|L - every real button except the
 *    D-pad and C-stick), this IMMEDIATELY sets
 *    `g_nextGameStateIndex = GAME_STATE_FRONT_END` (0) and
 *    `g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING`, queuing an unconditional transition
 *    back to the loading/hub screen. Champion mode has nothing resembling
 *    this: its own "reset" check requires the SPECIFIC combo
 *    START+B+X (mask 0x1600) held by the ACTIVE player only, and even
 *    then just sets a flag (`g_resetButtonPressed`) rather than forcing
 *    an immediate state transition. This is what makes this state a
 *    skippable Attract Mode demo loop rather than competitive gameplay -
 *    see include/game/GameState.h's enum comment.
 *
 * The live-gameplay tick (scene ticks, per-level timer, "state 6" countdown,
 * shadow-quantization) is otherwise structurally identical to Champion's own
 * (see UpdateLevelState's comment for the shared mechanics) -
 * `UpdateActiveWidgetRecords`/`UpdateActivePadTriggerPopupRecords` are called
 * with pad slot 0's own `trg` directly.
 *
 * The draw path runs unconditionally every call (no state 8/9 loading/
 * movie sub-dispatch like Champion has): the same trail-quantization
 * block and the SAME `DrawChampionTrailMarkerDecal`/
 * `DrawChampionAimRibbon` calls, but Champion's entire "draw other players"
 * visibility loop and billboard-camera-invert-matrix block are both
 * ABSENT here - replaced by 2 different, Attract-Mode-only calls
 * (`DrawCameraTargetBillboard`/`DrawLevelSlotHighlights`, both taking
 * `(ctx, scene)`) and a conditional quad draw (binds a texture via
 * `EnableBlendingB`/`BindTexture` off a render-slot handle read from
 * `g_actorTable[0x256]` - the SAME 640-entry render-slot-handle array
 * Champion mode and the shop grid also use, just a
 * different fixed index than Champion's own `[7]` "camera target" slot -
 * then draws a screen-space quad at corners derived from
 * its 32/128/150/370 constants and the "shake"-style `g_attractShakeY`/
 * `g_attractShakeX` pair), bound to the texture of the render slot's
 * shape (its first primitive's).
 *
 * This quad is the pulsing "DEMO" watermark: it has no Champion-mode
 * equivalent, its pulsing half-size (`shake`) is
 * `1.0f - shakeScale * fabsf(oscillator)` every frame (a
 * `base + constant*abs(sin(timer))` pulse), and its fixed screen position,
 * from its float constants (150/370 center, 32/128 max pulse
 * half-extents), works out to screen X~22-278 and Y~338-402 at 640x480 -
 * the left side of the screen near the bottom.
 */
void UpdateLevelStateAttractMode(s32 elapsedFrames) {
    s32 i;
    LevelData *level = g_levelData;
    LevelData *ctx = level;
    f32 accumStep = 0.1f;
    f32 shakeScale = 0.3f;
    f32 kOne = 1.0f;

    for (i = 0; i < elapsedFrames; i++) {
        int activeSlot;

        if (i > 0) {
            level->pads[0] = GetPadState(0);
        } else {
            level->pads[0] = g_padStatus;
        }
        level->pads[1] = GetPadState(1);
        AccumulateStickWiggle(0, 1, ctx);
        LatchTimingPress(0, 1, ctx);
        level->pads[2] = GetPadState(2);
        level->pads[3] = GetPadState(3);

        activeSlot = level->playerStates[level->activePlayer].padSlotIndex;

        {
            s32 newState;

            if (activeSlot == -1) {
                newState = g_attractModePhaseHandlers[level->subState](ctx, NULL, (1.0f / 30.0f));
            } else {
                newState = g_attractModePhaseHandlers[level->subState](ctx, level->pads[activeSlot], (1.0f / 30.0f));
            }

            if (newState >= 0 && newState != level->subState) {
                level->prevSubState = level->subState;
                level->subState = newState;
                level->phaseStep = 0;
                level->phaseTime = 0.0f;
            }
        }

        UpdateShotMeter(&level->shot, (1.0f / 30.0f));

        if (level->flags & LEVEL_FLAG_AIMING) {
            f32 t = level->aimPulse - 0.02f;
            level->aimPulse = t;
            if (t < 0.0f) {
                level->aimPulse += kOne;
            }
        }

        if (level->overlayMode == 6) {
            level->turnIntroTime += 0.033333335f;
            if (level->turnIntroTime >= 5.0f) {
                level->overlayMode = 0;
            }
        }

        TickChampionSceneFrame(g_scene, (1.0f / 30.0f));
        TickLevelPicwickMenuApproachValues(&level->picwickMenu, (1.0f / 30.0f));

        {
            /* BOTH calls read pad slot 0's own `trg` field
             * directly - NOT an OR across every active player's pad like
             * LevelStateUpdate's own equivalent block. */
            UpdateActiveWidgetRecords((level->pads[0])->trg, (1.0f / 30.0f));
            UpdateActivePadTriggerPopupRecords(1.0f / 30.0f, (level->pads[0])->trg);
        }

        AdvanceScreenFadeOverlay(&g_screenFadeOverlay, (1.0f / 30.0f));
        AdvanceTextBanner(level->banner, (1.0f / 30.0f));
        TickLevelEffectActorTrails(ctx, g_scene);
        AdvanceRumbleWaveforms(g_padRumbleChannels, (1.0f / 30.0f));

        g_attractModeTime += accumStep;

        /* The SinPoly result feeds a scalar "shake" computation
         * (`kOne - shakeScale * fabsf(result)`) stored into both
         * `g_attractShakeX`/`g_attractShakeY`. This SAME pair directly
         * drives the pulsing quad drawn near the end of this function (the
         * "DEMO" watermark - see this function's own top comment) via
         * `dx = 32.0f * g_attractShakeX;
         * dy = 128.0f * g_attractShakeY;` - i.e. `shake` here is the
         * per-frame pulse scale, `base - constant*abs(sin(timer))`. */
        {
            f32 result = fabsf(SinPoly(g_attractModeTime));
            f32 shake = kOne - shakeScale * result;
            g_attractShakeX = shake;
            g_attractShakeY = shake;
        }

        {
            s32 intPart;
            f32 shadow = g_scene->elapsedTime * level->windSpeed;
            g_levelData->windPhase = -SplitFloatToInt(&intPart, shadow);
        }

        {
            /* Universal "any button exits to the loading screen" check -
             * see this function's own top comment. Runs for all 4 pad
             * slots every elapsed frame, independent of the dispatch
             * table's own return value above. */
            s32 k;
            for (k = 0; k < 4; k++) {
                PadSlot *pad = ctx->pads[k];
                if (pad != NULL && (pad->trg & (PAD_TRIGGER_Z | PAD_TRIGGER_R | PAD_TRIGGER_L | PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_X | PAD_BUTTON_Y | PAD_BUTTON_START))) {
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                    g_nextGameStateIndex = GAME_STATE_FRONT_END;
                }
            }
        }
    }

    DriveRumbleMotor(g_padRumbleChannels, ((g_currentSaveSlot->flags & OPTION_FLAG_RUMBLE) != 0));

    switch (level->subState) {
    case 1:
    case 2:
    case 3:
    case 4:
        g_scene->focusNode = level->playerStates[level->activePlayer].frog;
        break;
    default:
        g_scene->focusNode = NULL;
        break;
    }

    UpdateRotatingTexMatrix();
    ResetRenderState();
    DrawChampionSceneFrame(g_scene);
    DrawLevelEffectActors(ctx, g_scene);
    DrawLevelSlotHighlights(ctx, g_scene);

    if (level->flags & LEVEL_FLAG_AIMING) {
        void *trail = level->aimTrail;

        if (trail == NULL) {
            trail = (level->aimTrail = CreateIndexedElementArray(4, 0x200, 0x100));
        } else {
            ((IndexedElementArray *) trail)->count = 0;
        }

        if (level->flags & (LEVEL_FLAG_WHIFF | LEVEL_FLAG_SPEED_BOOSTED)) {
            if (level->fadeTime < kOne) {
                level->fadeTime += (1.0f / 30.0f);
                if (level->fadeTime > kOne) {
                    level->fadeTime = kOne;
                }
            }

            if (level->flags & LEVEL_FLAG_SPEED_BOOSTED) {
                level->fadeColor[0] = kOne;
                level->fadeColor[1] = 0.0f;
                level->fadeColor[2] = 0.0f;
                level->fadeColor[3] = kOne;
            } else {
                level->fadeColor[0] = 0.0f;
                level->fadeColor[1] = kOne;
                level->fadeColor[2] = 0.0f;
                level->fadeColor[3] = kOne;
            }
        } else {
            if (level->fadeTime > 0.0f) {
                level->fadeTime -= (1.0f / 30.0f);
                if (level->fadeTime < 0.0f) {
                    level->fadeTime = 0.0f;
                }
            }
        }

        {
            s32 packed;

            if (level->fadeTime > 0.0f) {
                f32 white[4];
                f32 fadeColor[4];
                s32 quantized;

                white[0] = kOne;
                white[1] = kOne;
                white[2] = kOne;
                white[3] = kOne;
                LerpScreenFadeOverlay(fadeColor, white, level->fadeColor, level->fadeTime);

                QuantizeColor4f((u8 *) &quantized, fadeColor);
                packed = quantized;
            } else {
                packed = -1;
            }

            DrawChampionTrailMarkerDecal(level->aimTrail, &level->aimFrom, &level->sweep.landing, &level->sweep.landingNormal, packed, kOne);
        }
        DrawChampionAimRibbon(&level->sweep, (level->flags >> 1) & 1);
    }

    DrawCameraTargetBillboard(ctx, g_scene);
    SetScreenRenderState();
    DrawChampionOverlay(ctx);
    DrawStickWigglePrompt();
    DrawTimingCountdown();

    if (level->subState == ATTRACT_SUBSTATE_PICWICK_MENU) {
        DrawLevelPicwickMenu(&level->picwickMenu);
    }

    {
        /* The pulsing "DEMO" watermark - see this function's top
         * comment for its position and pulse formula. */
        Actor *slotRec = g_actorTable[0x958 / 4];

        if (slotRec != NULL) {
            /* Inline copy of GetActorShape: calling it changes this function's code. */
            ShapeRecord *shape = g_scene->shapeTable->entries[((Actor *) slotRec)->shapeIndex].shape;
            ShapePrimitive *prim = &shape->firstPrimitive;
            f32 dx, dy;

            EnableBlendingB();
            BindTexture(prim->textureId);
            SetTexturedQuadState(1);

            dx = 32.0f * g_attractShakeX;
            dy = 128.0f * g_attractShakeY;
            DrawQuadAtCorners(&g_attractShakeRect, 1,
                (150.0f - dy), (370.0f - dx),
                (150.0f + dy), (370.0f + dx));
        }
    }

    DrawActiveWidgetRecords();
    DrawActivePadTriggerPopupRecords();

    if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
        DrawScreenFadeOverlay(&g_screenFadeOverlay);
    }

    RestoreRenderState();
    FinishFrameCopy();
}

/* The selected attract course's record: the shuffled course list's entry for
 * the new-game step, or NULL outside steps 0 to 3. */
static inline AttractCourse *GetAttractCourse(void) {
    AttractCourse *course;

    if (g_attractCourseStep < 0) {
        course = NULL;
    } else if ((s8) g_attractCourseStep >= 4) {
        course = NULL;
    } else {
        course = &g_levelTable[g_attractCourseOrder[(s8) g_attractCourseStep]];
    }
    return course;
}

/* Tints the slot marker with slot `slot`'s colour (clamped to the last one). */
static inline void TintSlotMarker(Actor *marker, s32 slot) {
    if (marker != NULL) {
        u8 *blue;
        u8 *green;
        /* Inline copy of GetActorShape: calling it changes this function's code. */
        ShapeRecord *shape = g_scene->shapeTable->entries[marker->shapeIndex].shape;
        ShapePrimitive *prim = &shape->firstPrimitive;
        u8 *red;
        s32 i;

        if (slot > 7) {
            slot = 7;
        }
        red = &g_attractSlotColors[slot].r;
        green = red + 1;
        blue = red + 2;
        for (i = 0; i < shape->primitiveCount; i++) {
            DrawItemList *texSlot = GetTextureCacheSlot(g_renderState.texBindingCache, prim->textureId);

            texSlot->defaultChanColor.rgba.r = *red;
            texSlot->defaultChanColor.rgba.g = *green;
            texSlot->defaultChanColor.rgba.b = *blue;
            prim = NextShapePrimitive(prim);
        }
    }
}

/**
 * @note Address: 0x80096EE4
 * @note Size: 0x8C4
 * @note Match: 100%
 * @note The locals' declaration order, the course and slot-marker inline
 *       helpers and the shot setup written out here set the virtual register
 *       numbers, so every value colours as in retail.
 *
 * `g_attractModePhaseHandlers[0]`, attract mode's turn setup and the twin of stroke play's
 * SetupStrokePlayTurnState (SetupStrokePlayTurnState). It has no
 * scripted throw kinds: the launch comes from the selected course's record
 * in `g_levelTable` (found through the shuffled course list at
 * `g_attractCourseOrder`, when the new-game step `g_attractCourseStep` is in 0 to 3), which
 * can override the tee spot, facing, launch angle and speed. It also ends by
 * seeding the camera dispatch loop (StepSceneViewFrames) and has no
 * game-state change when everyone has finished.
 */
s32 SetupBallisticPowerTurnState(LevelData *level, PadSlot *pad, f32 dt) {
    PlayerState *slotRec;
    s32 item;
    s32 active;
    PlayerState *cur;
    s32 i;
    PlayerState *rec;
    Scene *scene = g_scene;
    SceneView *view;
    Actor *child1;
    Actor *anim;
    LevelData *lv = (LevelData *) level;
    AttractCourse *cfg;

    if (lv->phaseStep == 0) {
        cfg = GetAttractCourse();

        FREE_IF_USED(level->snapshots);

        if (lv->flags & (LEVEL_FLAG_FIRST_TURN | LEVEL_FLAG_TURN_ENDED)) {
            SetTextBannerAnim(level->banner, 0, 0);
            level->overlayMode = 6;
            level->turnIntroTime = 0.0f;

            if (!(lv->flags & LEVEL_FLAG_FIRST_TURN)) {
                level->turnsTaken += 1;
                lv->activePlayer = PickNextUnfinishedPlayer(level);
            }

            lv->flags &= ~LEVEL_FLAGS_TURN_RESET;
            if (level->newRound != 0) {
                if (lv->finishedCount == 0) {
                    level->finishBonus = 0x3E8;
                } else {
                    if (level->finishBonus > 0x3E8) {
                        level->finishBonus = 0x384;
                    } else {
                        level->finishBonus -= 0x64;
                    }
                    level->roundsSinceFinish += 1;
                }
            }

            {
                slotRec = &lv->playerStates[lv->activePlayer];
                level->combo = 0;
                item = slotRec->pendingItem;
                if (item > 0) {
                    slotRec->pendingItem = 0;
                    slotRec->usedPendingItem = item;
                    slotRec->usedItemSlot = 6;
                    UseStockedItem(item);
                }
            }
            /* Inline copy of StartCourseEvent: calling it changes this function's code. */
            if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
                StartKeroEvent(g_scene->vm, g_resolvedCourseHandle.hazardSoundSlot, 0, level->turnsTaken);
            }
        }

        {
            cur = lv->playerStates;
            lv->playerStates[lv->activePlayer].nextColor = 3;
            active = lv->activePlayer;
            for (i = 0; i < lv->playerCount; i++, cur++) {
                if (i == active) {
                    cur->parts[0]->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
                    if (cur->parts[1] != NULL) {
                        cur->parts[1]->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
                    }
                    if (cur->parts[2] != NULL) {
                        cur->parts[2]->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
                    }
                    cur->frog->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
                } else {
                    cur->parts[0]->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
                    if (cur->parts[1] != NULL) {
                        cur->parts[1]->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
                    }
                    if (cur->parts[2] != NULL) {
                        cur->parts[2]->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
                    }
                    cur->frog->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
                }
                cur->catapult->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
            }
        }

        {
            rec = &lv->playerStates[lv->activePlayer];
            rec->strokeIndex = rec->strokeCount;
            anim = rec->frog;
            child1 = rec->parts[0];
            ((RenderSlotExtraData *) anim->extraData)->preset = &rec->preset;

            TintSlotMarker(g_actorTable[6], level->roundsSinceFinish);

            SetCharacterReaction(rec, 0);
            SetMovementPose(anim, MOVEMENT_POSE_IDLE);
            lv->flags &= ~(LEVEL_FLAG_WHIFF | LEVEL_FLAG_SPEED_BOOSTED | LEVEL_FLAG_AIMING);
            view = ActivateSceneView(scene, 0);
            view->status = SCENE_VIEW_ORBIT_FOLLOW;
            ResetSceneViewOrbit(view);
            SetSceneViewFollowTarget(view, child1, 0.0f, 1.0f, 0.0f);
            OrbitSceneViewCamera(view, &child1->rot[2], 1);
            level->aimFrom = anim->pos;

            if (cfg != NULL) {
                f32 height;

                level->sweep.landing.x = cfg->landingX;
                level->sweep.landing.z = cfg->landingZ;
                level->sweep.landing.y = 0.0f;
                FindNearestNodeAndStoreResult(g_scene->octree, &level->sweep.landing, &height);
                level->sweep.landing.y = height;
                level->sweep.angle = cfg->angle;
                level->sweep.sideAccel = cfg->sideAccel;
                level->aimDir.x = cfg->aimDirX;
                level->aimDir.z = cfg->aimDirZ;
                anim->rot[0].x = cfg->aimDirZ;
                anim->rot[0].z = -cfg->aimDirX;
                anim->rot[2].x = cfg->aimDirX;
                anim->rot[2].z = cfg->aimDirZ;
                anim->rot[1].y = 1.0f;
                anim->rot[2].y = 0.0f;
                anim->rot[0].y = 0.0f;
                anim->rot[1].z = 0.0f;
                anim->rot[1].x = 0.0f;
            }

            NormalizeVec3(&level->aimDir);
            ScaleVec(&level->sweep.extraAccel, &level->windDir, 0.5f * level->windSpeed);

            level->sweep.gravityScale = ((RenderSlotExtraData *) anim->extraData)->scale;
            level->sweep.speed = BaseShotSpeed(level, rec);
            level->sweep.maxSpeed = level->sweep.speed;
            if (cfg != NULL) {
                level->sweep.speed = cfg->speed;
            }
            level->aimCharge = 0.0f;
            level->sweep.windScale = rec->preset.params[3];
            {
                f32 dist;
                Vec delta;
                u8 *teePos;

                SubVecXZ(&delta, &level->aimFrom, &level->aimTarget);
                dist = ComputeXZDistance(&delta.x);
                if (dist < 2.0f) {
                    lv->flags |= LEVEL_FLAG_WHIFF;
                } else {
                    lv->flags &= ~LEVEL_FLAG_WHIFF;
                }

                teePos = (u8 *) &level->sweep.landing;
                FitShotToTarget(level, dist, teePos);
            }

            if (level->sweep.path != NULL) {
                FreeIndexedElementArray(level->sweep.path);
                level->sweep.path = NULL;
            }
            {
                f32 targetY;

                level->aimPoint.x = level->aimTarget.x;
                targetY = level->aimTarget.y;
                level->aimPoint.y = targetY - 1.0f;
                level->aimPoint.z = level->aimTarget.z;
                level->player = NULL;
                level->stickyErrorCount = 0;
                StepSceneViewFrames(view, 0x3C);
            }
            lv->phaseStep += 1;
        }
    }

    if (pad == NULL || level->prevSubState != 1 || (pad->trg & PAD_BUTTON_A)) {
        return 1;
    }

    {
        s32 magX = abs(pad->prevStickX) - 4;
        s32 magY = abs(pad->prevStickY) - 4;

        if (magX > 0 || magY > 0) {
            if (pad->prevStickX < 0) {
                magX = -magX;
            }
            if (pad->prevStickY < 0) {
                magY = -magY;
            }
        } else {
            magX = magY = 0;
        }
        SteerActorWithStick(lv->playerStates[lv->activePlayer].parts[0], magX, magY, g_scene->activeView);
    }
    return -1;
}

/**
 * @note Address: 0x800966BC
 * @note Size: 0x828
 * @note Match: 100%
 *
 * `g_attractModePhaseHandlers[1]`, attract mode's aim phase and the twin of stroke play's
 * SetupStrokePlayAimTurnState (game/StrokePlay.c), without
 * the tutorial throw kinds. The first call poses the frog's parts for
 * aiming, sets up the aim and the scene view and previews the throw. With no
 * pad it counts to 3 seconds and ends the phase (2) unless the level asks
 * (LEVEL_FLAG_CPU_AIMING and _RESIMULATE) for a new preview. With a pad: 0x200 cancels (0),
 * 0x800 swaps views (the overview, or back to the throw chase), 0x100 returns
 * to the aim view or confirms (2), 0x400 starts the in-level Picwick menu
 * (or beeps when the player's throw record is past 5) and ends with 7. The
 * substick pans the view or the chase, then ApplyAttractAimInput applies the
 * pad to the aim, and the target lock and the frog's parts are refreshed.
 */
s32 SetupAimTurnState(LevelData *level, PadSlot *pad, f32 dt) {
    Scene *scene = g_scene;
    LevelData *lv = (LevelData *) level;
    SceneView *view;
    PlayerState *rec = &level->playerStates[level->activePlayer];

    if (level->phaseStep == 0) {
        SetCharacterReaction(rec, 1);
        RefreshAimReticle(level);
        lv->flags |= LEVEL_FLAG_AIMING | LEVEL_FLAG_SHOT_HUD;
        level->shot.power = 0.0f;
        SlideShotHud(&level->shot, 1);
        view = ActivateSceneView(scene, 0);
        SetSceneViewFollowTarget(view, lv->playerStates[lv->activePlayer].frog, 0.0f, 1.0f, 0.0f);
        OrbitSceneViewCamera(view, &level->aimDir, 0);
        CopySceneSlotView(scene, 2, 0);
        if (level->sweep.path == NULL) {
            level->sweep.path = CreateIndexedElementArray(0xC, 0x100, 0x40);
        }
        if (SimulateProjectileLanding(&level->sweep, &level->sweep.landing, 1) != 0) {
            CollectSweepHits(&level->sweep);
        }
        CopySceneSlotView(scene, 1, 0);
        level->aimCharge = 0.0f;
        level->phaseTime = 0.0f;
        level->phaseStep += 1;
    }

    if (pad == NULL) {
        level->phaseTime += dt;
        if (!(lv->flags & LEVEL_FLAG_CPU_AIMING) && level->phaseTime > 3.0f) {
            return 2;
        }
        if ((lv->flags & LEVEL_FLAG_CPU_AIMING) && (lv->flags & LEVEL_FLAG_CPU_RESIMULATE)) {
            if (SimulateProjectileLanding(&level->sweep, &level->sweep.landing, 1) != 0) {
                CollectSweepHits(&level->sweep);
            }
            lv->flags &= ~LEVEL_FLAG_CPU_RESIMULATE;
        }
        return -1;
    }

    {
        u32 mask = pad->trg;

        view = scene->activeView;
        if (mask & PAD_BUTTON_B) {
            SlideShotHud(&level->shot, 0);
            return 0;
        }
        if (mask & PAD_BUTTON_Y) {
            if (view != &scene->views[1]) {
                if (view == &scene->views[0]) {
                    CopySceneSlotView(scene, 2, 0);
                    StartArcChaseCamera(ActivateSceneView(scene, 2), &level->sweep, 0);
                }
                view = ActivateSceneView(scene, 1);
                StartSceneViewOverhead(view, &level->sweep.landing, &level->aimDir, level->landingViewHeight);
                lv->flags &= ~LEVEL_FLAG_SHOT_HUD;
            } else {
                view = ActivateSceneView(scene, 2);
                StartArcChaseCamera(view, &level->sweep, 1);
                SetArcChaseGoals(view, &level->sweep);
            }
        } else if (mask & PAD_BUTTON_A) {
            if (view != &scene->views[0]) {
                view = ActivateSceneView(scene, 0);
                OrbitSceneViewCamera(view, &level->aimDir, 0);
                memcpy(&scene->views[2], view, sizeof(SceneView));
                SlideShotHud(&level->shot, 1);
                lv->flags |= LEVEL_FLAG_SHOT_HUD;
            } else {
                return 2;
            }
        } else if (mask & PAD_BUTTON_X) {
            if (level->playerStates[level->activePlayer].usedItemSlot > 5) {
                PlayUISound(SFX_MENU_NOT_ALLOWED);
            } else {
                StartLevelPicwickMenu(&level->picwickMenu);
            }
            return 7;
        }
    }

    if (view == &scene->views[0] && (pad->prevSubstickX != 0 || pad->prevSubstickY != 0)) {
        memcpy(&scene->views[2], view, sizeof(SceneView));
        view = ActivateSceneView(scene, 2);
        StartArcChaseCamera(view, &level->sweep, 0);
        SetArcChaseGoals(view, &level->sweep);
        SlideShotHud(&level->shot, 0);
    }

    if (view->status == SCENE_VIEW_SPRING_FOLLOW) {
        if (pad->prevSubstickX != 0 || pad->prevSubstickY != 0) {
            if (pad->prevSubstickY != 0) {
                view->arcProgress += 2.0f * (pad->prevSubstickY * dt) / 74.0f;
                if (view->arcProgress > 1.0f) {
                    view->arcProgress = 1.0f;
                }
                if (view->arcProgress < 0.0f) {
                    view->arcProgress = 0.0f;
                }
                SetArcChaseGoals(view, &level->sweep);
            }
        }
    } else {
        /* Pan the camera along its up and right axes by the substick tilt. */
        if (pad->prevSubstickY != 0) {
            ScaleAddVec(&view->camera.eye, &view->camera.up, (2.0f * (10.0f * (pad->prevSubstickY * dt))) / 74.0f,
                        &view->camera.eye);
        }
        if (pad->prevSubstickX != 0) {
            ScaleAddVec(&view->camera.eye, &view->camera.right, (2.0f * (10.0f * (pad->prevSubstickX * dt))) / 74.0f,
                        &view->camera.eye);
        }
    }

    ApplyAttractAimInput(level, view, pad, dt);
    {
        Vec delta;

        SubVec(&delta, &level->sweep.landing, &lv->playerStates[lv->activePlayer].frog->pos);
        level->aimDistance = ComputeDistance3D(&delta.x);
    }
    UpdateAimTargetLock(level, 4.0f, 2.0f);
    SettleAimParts(rec);
    return -1;
}

/**
 * @note Address: 0x80096540
 * @note Size: 0x17C
 * @note Match: 100%
 *
 * `g_attractModePhaseHandlers[2]`, attract mode's power phase and the twin of stroke
 * play's UpdateStrokePlayPowerPhase: the
 * first call arms the oscillating power meter (LevelData.shot). With no pad
 * the meter stops by itself once it passes the selected course's target
 * (`g_levelTable[g_attractCourseOrder[g_attractCourseStep]].power`, read through a NULL
 * record when the new-game step is outside 0 to 3) minus
 * 0.02, and the phase ends with 3. With a pad it ends with 1 on the cancel
 * bit and with 3 on the confirm bit, snapping the meter to 1.0 first when
 * the 0x40 button is held.
 */
s32 UpdateAttractModePowerPhase(LevelData *level, PadSlot *pad, f32 dt) {

    if (level->phaseStep == 0) {
        OrbitSceneViewCamera(ActivateSceneView(g_scene, 0), &level->aimDir, 0);
        level->flags = (level->flags & ~LEVEL_FLAG_AIMING) | LEVEL_FLAG_SHOT_HUD;

        if (level->sweep.path != NULL) {
            FreeIndexedElementArray(level->sweep.path);
            level->sweep.path = NULL;
        }

        level->shot.unused10 = level->playerStates[level->activePlayer].preset.params[1];
        StartShotMeterCharge(&level->shot, &level->sweep);
        level->cpuPowerTarget = (0.05f * MTRandomFloat()) + 0.93f;
        level->phaseStep = (level->phaseStep + 1);
    }

    if (pad == NULL) {
        AttractCourse *entry;
        f32 target;

        entry = GetAttractCourseEntry(g_attractCourseStep);
        target = entry->power;
        if (level->shot.power > (target - 0.02f)) {
            level->shot.power = target;
            LockShotMeterPower(&level->shot);
            return 3;
        }
    } else {
        if (pad->trg & PAD_BUTTON_B) {
            return 1;
        }
        if (pad->trg & PAD_BUTTON_A) {
            LockShotMeterPower(&level->shot);
            if (pad->held & PAD_TRIGGER_L) {
                level->shot.power = 1.0f;
            }
            return 3;
        }
    }

    return -1;
}

/**
 * @note Address: 0x80095BFC
 * @note Size: 0x944
 * @note Match: 100%
 *
 * `g_attractModePhaseHandlers[3]`, attract mode's twin of stroke play's
 * DispatchStrokePlayAimReaction (game/StrokePlay.c): the
 * per-frame reaction to where the thrown frog (`anim`) is. Differences from
 * that one: no reset of the frog's 0x114 field, the camera swing in state 6
 * always takes the dot product, and the rebound states 14 to 17 do not mark
 * the frog's parts, and the swing pulls goalDistance in toward 1.0 (stroke
 * play's stops at 1.75).
 */
s32 DispatchAttractModeAimReaction(LevelData *level, PadSlot *pad, f32 dt) {
    LevelData *lv = (LevelData *) level;
    PlayerState *rec = &lv->playerStates[lv->activePlayer];
    Actor *anim = rec->frog;
    Actor *child1 = rec->parts[0];
    SceneView *actor = g_scene->activeView;
    Actor *childB = rec->catapult;
    AlignedMtx44 rotMtx;
    Vec dir;
    Vec delta;
    Vec pos;
    Vec distDelta;

    if (lv->phaseStep == 0) {
        s32 soundEvent;
        s32 kind;

        level->swingStartPos = anim->pos;
        level->swingStartRot[0] = anim->rot[0];
        level->swingStartRot[1] = anim->rot[1];
        level->swingStartRot[2] = anim->rot[2];
        SetSceneViewFollowTarget(actor, anim, 0.0f, 1.0f, 0.0f);
        actor->status = 4;

        if (lv->flags & LEVEL_FLAG_WHIFF) {
            SetCharacterReaction(rec, 5);
            kind = 6;
            StartWalkerSweep(anim, &level->sweep, &level->shot);
            soundEvent = SFX_LAUNCH;
        } else if (level->shot.power < 0.25f) {
            lv->flags |= LEVEL_FLAG_WEAK_LAUNCH;
            SetCharacterReaction(rec, 4);
            kind = 4;
            StartRandomLob(anim, &level->sweep);
            soundEvent = SFX_LAUNCH_WEAK;
        } else {
            f32 threshold = 0.98f;

            if (level->activeItem == ITEM_SLO_MO_MAKER) {
                threshold = 0.95f;
            }
            if (level->sweep.speed >= level->sweep.maxSpeed && level->shot.power >= threshold) {
                level->shot.power = 1.0f;
                lv->flags |= LEVEL_FLAG_PERFECT_LAUNCH;
                SetCharacterReaction(rec, 3);
                kind = 0;
                soundEvent = SFX_LAUNCH_PERFECT;
            } else {
                SetCharacterReaction(rec, 2);
                kind = 2;
                soundEvent = SFX_LAUNCH;
            }
            StartWalkerSweepUnscaled(anim, &level->sweep, &level->shot);
        }

        {
            s16 *row = g_characterAimReactions[rec->character];

            SetRenderSlotMarker(rec->parts[0], row[kind], row[kind + 1]);
        }
        PlaySfxAtPositionB(soundEvent, &child1->pos, 20.0f);
        lv->flags &= ~(LEVEL_FLAG_FOLLOW_CAMERA | LEVEL_FLAG_REBOUND_CAMERA | LEVEL_FLAG_REWOUND);
        level->unused779 = 0;
        lv->phaseStep += 1;
    }

    SubVec(&distDelta, &level->aimTarget, &anim->pos);
    lv->playerStates[lv->activePlayer].targetDistance = ComputeDistance3D(&distDelta.x);

    if (lv->flags & LEVEL_FLAG_SHOT_LOST) {
        if (level->overlayMode != 3) {
            level->overlayMode = 3;
            level->bannerHoldTime = 0.0f;
            PlayUISound(SFX_FROG_LANDED);
            StartCourseEvent(9, 0);
        }
        if (((RenderSlotExtraData *) anim->extraData)->pose != MOVEMENT_POSE_RESTING) {
            level->bannerHoldTime += dt;
            if (level->bannerHoldTime > 3.0f || IsTextBannerFinished(level->banner) != 0) {
                StopSmokePuffs();
                return 4;
            }
        }
    }

    if (lv->flags & LEVEL_FLAG_REST_HUD) {
        switch (((RenderSlotExtraData *) anim->extraData)->pose) {
        case MOVEMENT_POSE_RESTED:
        case MOVEMENT_POSE_RESTING:
            break;
        case MOVEMENT_POSE_PATH_REPLAY:
        default:
            lv->flags &= ~LEVEL_FLAG_REST_HUD;
            break;
        }
    }

    if ((lv->flags & LEVEL_FLAG_SHOT_HUD) && (s32) level->shot.mode == 0) {
        lv->flags &= ~LEVEL_FLAG_SHOT_HUD;
    }

    if (!(lv->flags & LEVEL_FLAG_SCRIPT_CAMERA)) {
        if ((lv->flags & LEVEL_FLAG_CAMERA_DISTANCE_SAVED) && ((RenderSlotExtraData *) anim->extraData)->pose != MOVEMENT_POSE_TUBE) {
            f32 diff = level->savedGoalDistance - actor->goalDistance;

            if (fabsf(diff) > 0.05f) {
                actor->goalDistance = 0.125f * diff + actor->goalDistance;
            } else {
                lv->flags &= ~LEVEL_FLAG_CAMERA_DISTANCE_SAVED;
            }
        }

        switch (((RenderSlotExtraData *) anim->extraData)->pose) {
        case MOVEMENT_POSE_CATAPULT_READY:
            if (IsModelAnimPastMarker(child1) == 1) {
                level->snapshots = Z_Malloc(ACTOR_SNAPSHOT_RING_COUNT * sizeof(ActorSnapshot));
                level->snapshotCount = 0;
                level->snapshotHead = 0;
                level->player = anim;
                SetTargetIdAndFlag(childB, 1);
                if (lv->flags & LEVEL_FLAG_WHIFF) {
                    SetMovementPose(anim, MOVEMENT_POSE_CATAPULT_WHIFF);
                    PlaySfxAtPositionB(SFX_FROG_WHIFF, &childB->pos, 20.0f);
                    if (rec->padSlotIndex >= 0) {
                        InitRumbleChannelPattern(g_padRumbleChannels, rec->padSlotIndex, 7650.0f, 1939.0f, 255.0f, 0.0f);
                    }
                } else {
                    SetMovementPose(anim, MOVEMENT_POSE_CATAPULT_STRIKE);
                    PlaySfxAtPositionB(g_frogKindSfxIds[((RenderSlotExtraData *) anim->extraData)->modelKind], &childB->pos, 20.0f);
                    if (rec->padSlotIndex >= 0) {
                        if (lv->flags & LEVEL_FLAG_WEAK_LAUNCH) {
                            InitRumbleChannelPattern(g_padRumbleChannels, rec->padSlotIndex, 7650.0f, 1939.0f, 255.0f, 0.0f);
                        } else if (lv->flags & LEVEL_FLAG_PERFECT_LAUNCH) {
                            InitRumbleChannelPattern(g_padRumbleChannels, rec->padSlotIndex, 7650.0f, 768.0f, 255.0f, 0.0f);
                        } else {
                            InitRumbleChannelPattern(g_padRumbleChannels, rec->padSlotIndex, 7650.0f, 1108.0f, 255.0f, 0.0f);
                        }
                    }
                }
                SlideShotHud(&level->shot, 0);
            }
            break;

        case MOVEMENT_POSE_RESTING:
            if (actor->status != 1) {
                StartSceneViewFollow(actor, anim, 1);
            } else if (lv->flags & LEVEL_FLAG_SHOT_LOST) {
                if (level->overlayMode != 3) {
                    level->overlayMode = 3;
                    AddPlayerSlotCounterDelta(1, 1);
                    PlayUISound(SFX_FROG_LANDED);
                }
            } else {
                if (!(lv->flags & LEVEL_FLAG_REST_HUD)) {
                    lv->flags |= LEVEL_FLAG_REST_HUD;
                    level->overlaySlide = 0.0f;
                } else if (level->overlaySlide < 1.0f) {
                    level->overlaySlide = 2.0f * dt + level->overlaySlide;
                    if (level->overlaySlide > 1.0f) {
                        level->overlaySlide = 1.0f;
                    }
                }
                if (actor->goalDistance > 1.0f) {
                    actor->goalDistance -= 0.1f;
                }
                if (actor->goalPitch > -(PI_F / 4.0f)) {
                    actor->goalPitch -= DEG_TO_RAD(1.0f);
                }

                {
                    f32 dot;

                    ComputeNormalizedXZDelta(&delta, &anim->pos, &actor->camera.eye);
                    dir.x = anim->rot[2].x;
                    dir.y = 0.0f;
                    dir.z = anim->rot[2].z;
                    NormalizeVec3(&dir);
                    dot = DotVec(&delta, &dir);
                    if (dot < 0.9848077f) {
                        CrossVec(&delta, &dir, &delta);
                        NormalizeVec3(&delta);
                        AxisAngleToMtx44(rotMtx.m, &delta, GetReflectionAngle(dot) / 16.0f);
                        SubVec(&delta, &actor->camera.eye, &anim->pos);
                        RotatePoint(&delta, &delta, rotMtx.m);
                        AddVec(&actor->camera.eye, &anim->pos, &delta);
                    }
                }
            }
            break;

        case MOVEMENT_POSE_SWING_ROTATE:
        case MOVEMENT_POSE_CONVEYOR:
            if (actor->status != 0x11) {
                StartSceneViewCloseOrbit(actor, anim);
            }
            break;

        case MOVEMENT_POSE_CARRIED:
        case MOVEMENT_POSE_LAUNCH:
        case MOVEMENT_POSE_SWING_HOP:
        case MOVEMENT_POSE_SWING_HOP_RISE:
        case MOVEMENT_POSE_SKID:
            if (!(lv->flags & LEVEL_FLAG_FOLLOW_CAMERA)) {
                lv->flags |= LEVEL_FLAG_FOLLOW_CAMERA;
                StartSceneViewFollow(actor, anim, 1);
            }
            break;

        case MOVEMENT_POSE_FLY_FALLING:
            if (!(lv->flags & LEVEL_FLAG_REWOUND)) {
                s32 rank;

                pos = anim->pos;
                lv->flags |= LEVEL_FLAG_REWOUND;
                rank = PickRewindRank(anim, 0x14);
                if (rank > 0) {
                    RewindActorSnapshot(anim, rank);
                    StartSceneViewReactionShot(actor, anim, &pos, -1);
                }
            }
            break;

        case MOVEMENT_POSE_LAND_PROBED:
        case MOVEMENT_POSE_LAND_PATH_END:
        case MOVEMENT_POSE_DESCEND_PROBING:
        case MOVEMENT_POSE_DESCEND_BLEND:
            if (!(lv->flags & LEVEL_FLAG_REBOUND_CAMERA)) {
                lv->flags = (lv->flags & ~LEVEL_FLAG_FOLLOW_CAMERA) | LEVEL_FLAG_REBOUND_CAMERA;
                StartSceneViewRebound(actor, anim);
            }
            break;

        case MOVEMENT_POSE_TUBE:
            if (actor->status != 1) {
                StartSceneViewFollow(actor, anim, 1);
            }
            if (!(lv->flags & LEVEL_FLAG_CAMERA_DISTANCE_SAVED)) {
                lv->flags |= LEVEL_FLAG_CAMERA_DISTANCE_SAVED;
                level->savedGoalDistance = actor->goalDistance;
            }
            if (actor->goalDistance < 5.0f) {
                actor->goalDistance += 0.1f;
            }
            break;

        case MOVEMENT_POSE_IDLE:
        case MOVEMENT_POSE_RESTED:
            return 4;
        }
    }

    return -1;
}

/**
 * @note Address: 0x80095B94
 * @note Size: 0x68
 * @note Match: 100%
 *
 * `g_attractModePhaseHandlers[4]` - Attract Mode's dispatch-table slot 4, called as
 * `(ctx, pad, dt)` like every sibling entry (see the AttractSubstate
 * comment above) though only `ctx` is read here.
 *
 * Re-invokes `StartNewGameSetup` (the same "auto-start a random
 * attract-mode session" entry point the title screen's 30-second idle
 * timeout uses) from inside this already-running state. If it fails (returns
 * 0 - all 4 of its per-tick stages already ran, nothing left to do),
 * bails all the way back to `GAME_STATE_FRONT_END` by directly setting the
 * global transition bits (`g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING`,
 * `g_nextGameStateIndex = GAME_STATE_FRONT_END`, `g_pendingStageIndex = 0`) - this
 * is how the attract-mode demo auto-cycles to another random course
 * preview (or gives up and returns to the front end) on its own, with no
 * player input. On success, just sets a flag bit (`level->flags |= LEVEL_FLAG_TURN_ENDED`);
 * the meaning of that bit is unknown.
 *
 * Always returns 0.
 */
s32 UpdateAttractModeRetryPhase(LevelData *level, PadSlot *pad, f32 dt) {

    if (StartNewGameSetup() == 0) {
        g_pendingStageIndex = 0;
        g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
        g_nextGameStateIndex = GAME_STATE_FRONT_END;
    } else {
        level->flags |= LEVEL_FLAG_TURN_ENDED;
        return 0;
    }

    return 0;
}

/**
 * @note Address: 0x80095534
 * @note Size: 0x660
 * @note Match: 100%
 *
 * Attract Mode's per-frame aim input, the same code as ApplyChampionAimInput
 * and ApplyStrokePlayAimInput (without the click sounds); called from
 * SetupAimTurnState after its own D-pad tilt blend. The pad's stick bytes
 * (prevStickX/Y) turn the aim and change the power (ramping up through
 * ctx+0x388 the longer the stick is held), held bits 8/4 lower/raise the
 * pitch within -85 to -10 degrees, and bits 1/2 change the curve
 * (ctx+0x38C, capped by the player's limit, or 1.5 when the pending level
 * event id is 5). If anything changed, the shot is traced on a copy of the
 * shot setup and committed only if the trace succeeds; a turn also re-aims
 * the player's actor, its aim markers and the camera view.
 *
 * Not the shot-power meter: real power comes from a bar that moves on its
 * own and is stopped with a button (see GAME_STATE_ATTRACT_MODE in
 * GameState.h).
 */
void ApplyAttractAimInput(LevelData *levelData, SceneView *view, PadSlot *pad, f32 dt) {
    s32 padBits;
    BOOL anyDelta = FALSE;
    f32 powerDelta;
    f32 stickDelta;
    f32 angleDelta;

    powerDelta = stickDelta = angleDelta = 0.0f;

    view->orbitFlags &= ~SCENE_VIEW_ORBIT_CLOSING_IN;

    padBits = pad->held;

    {
        f32 stick[3];
        f32 mag;

        stick[0] = pad->prevStickX / 74.0f;
        stick[1] = 0.0f;
        stick[2] = pad->prevStickY / 74.0f;
        mag = ComputeDistance3D(stick);

        if (mag > 0.0f) {
            f32 scaledCharge;

            if (levelData->aimCharge < 1.0f) {
                levelData->aimCharge += (2.0f * (0.25f * mag * dt));
                if (levelData->aimCharge > 1.0f) {
                    levelData->aimCharge = 1.0f;
                }
            }

            scaledCharge = levelData->aimCharge * dt;
            powerDelta = (2.0f * (0.5f * (scaledCharge * stick[2]))) + levelData->sweep.speed;

            if (powerDelta >= levelData->sweep.maxSpeed) {
                if (levelData->sweep.speed <= levelData->sweep.maxSpeed) {
                    levelData->sweep.speed = levelData->sweep.maxSpeed;
                    powerDelta = 0.0f;
                } else if (powerDelta >= levelData->sweep.speed) {
                    powerDelta = 0.0f;
                } else {
                    powerDelta -= levelData->sweep.speed;
                }
            } else if (powerDelta < 1.0f) {
                powerDelta = 1.0f - levelData->sweep.speed;
            } else {
                powerDelta -= levelData->sweep.speed;
            }

            stickDelta = 2.0f * (PI_F * (scaledCharge * stick[0]) / 8.0f);

            if (fabsf(powerDelta) > kFloatEpsilon || fabsf(stickDelta) > kFloatEpsilon) {
                anyDelta = TRUE;
            }
        } else {
            levelData->aimCharge = 0.0f;
        }
    }

    if (padBits & (PAD_BUTTON_DOWN | PAD_BUTTON_UP)) {
        f32 delta = 0.0f;

        if (padBits & PAD_BUTTON_UP) {
            delta = -((2.0f * (DEG_TO_RAD(4.0f) * dt)) - delta);
        }
        if (padBits & PAD_BUTTON_DOWN) {
            delta += 2.0f * (DEG_TO_RAD(4.0f) * dt);
        }
        if (0.0f != delta) {
            angleDelta = delta;
            delta += levelData->sweep.angle;
            if (delta < -DEG_TO_RAD(85.0f) || delta > -0.17453294f) {
                angleDelta = 0.0f;
            }
            if (fabsf(angleDelta) > kFloatEpsilon) {
                anyDelta = TRUE;
            }
        }
    }

    if (padBits & (PAD_BUTTON_LEFT | PAD_BUTTON_RIGHT)) {
        f32 cap;
        s32 activeItemId;
        f32 cur;
        f32 delta;
        f32 next;

        delta = 0.0f;

        if (padBits & PAD_BUTTON_LEFT) {
            delta = -((0.2f * dt) - delta);
        }
        if (padBits & PAD_BUTTON_RIGHT) {
            delta += 0.2f * dt;
        }
        if (0.0f != delta) {
            cap = levelData->playerStates[levelData->activePlayer].stats.aimCap;

            if (g_levelData->flags & LEVEL_FLAG_ITEM_HIDDEN) {
                activeItemId = -1;
            } else {
                activeItemId = g_levelData->activeItem;
            }
            if (activeItemId == ITEM_WING) {
                cap = 1.5f;
            }

            cur = levelData->sweep.sideAccel;
            next = cur + delta;
            if (next > cap) {
                next = cap;
            } else if (next < -cap) {
                next = -cap;
            }
            if (next != cur) {
                levelData->sweep.sideAccel = next;
                anyDelta = TRUE;
            }
        }
    }

    if (!anyDelta) {
        return;
    }

    {
        /* Trial copy of the shot setup (ctx_->sweep), modified below and
         * committed only if the trace over it succeeds. */
        MotionSweep trial = levelData->sweep;
        AlignedMtx44 turn;

        trial.angle += angleDelta;
        trial.speed += powerDelta;
        if (stickDelta != 0.0f) {
            AxisAngleToMtx44(turn.m, &g_unitAxes[1], stickDelta);
            RotatePoint(&trial.anchor, &trial.anchor, turn.m);
            NormalizeVec3(&trial.anchor);
        }

        if (SimulateProjectileLanding(&trial, &trial.landing, 1) != 0) {
            levelData->sweep = trial;
            CollectSweepHits(&levelData->sweep);

            if (fabsf(stickDelta) > kFloatEpsilon) {
                PlayerState *rec = &levelData->playerStates[levelData->activePlayer];
                Actor *actor = rec->frog;

                actor->rot[2] = trial.anchor;
                CrossVec(&actor->rot[1], &actor->rot[2], &actor->rot[0]);
                NormalizeVec3(&actor->rot[0]);
                CrossVec(&actor->rot[2], &actor->rot[0], &actor->rot[1]);
                NormalizeVec3(&actor->rot[1]);

                if (!(levelData->flags & LEVEL_FLAG_WHIFF)) {
                    PlaceAimTurnChildActors(rec, actor, rec->catapult);
                } else {
                    PlaceAimTurnChildActors(rec, actor, NULL);
                }

                /* Keep the camera's point on the aim line: same distance
                 * from the actor, same height. */
                switch (view->status) {
                case 2:
                    break;
                case 3: {
                    f32 height = view->anchorEye.y;
                    Vec away;

                    view->anchorEye.y = actor->pos.y;
                    SubVec(&away, &view->anchorEye, &actor->pos);
                    ScaleAddVec(&view->anchorEye, &actor->rot[2], -ComputeDistance3D(&away.x), &actor->pos);
                    view->anchorEye.y = height;
                    break;
                }
                case 1: {
                    Vec away;

                    SubVec(&away, &view->camera.eye, &actor->pos);
                    ScaleAddVec(&view->eyeGoal, &actor->rot[2], -ComputeDistance3D(&away.x), &actor->pos);
                    view->eyeGoal.y = view->camera.eye.y;
                    view->orbitFlags |= SCENE_VIEW_ORBIT_CLOSING_IN;
                    break;
                }
                }
            }
            if (view->status == SCENE_VIEW_SPRING_FOLLOW) {
                StartArcChaseCamera(view, &levelData->sweep, 1);
                SetArcChaseGoals(view, &levelData->sweep);
            }
        }
    }
}

/* Lowers the shot until its arc reaches `dist`: the speed that lands it
 * there, capped at the maximum; a steep shot that would hit the ground
 * before its apex is flattened by ten degrees and solved again. */
static void FitShotToTarget(LevelData *level, f32 dist, u8 *teePos) {
    for (;;) {
        s32 done = 1;

        if (CalcProjectileRange(level->sweep.speed, level->sweep.angle, level->sweep.gravityScale) > dist) {
            f32 sinV;
            f32 cosV;
            f32 dz;
            f32 gate;

            dz = level->aimTarget.y - level->aimFrom.y;
            SinCosPoly(&sinV, &cosV, -level->sweep.angle);
            gate = 2.0f * (cosV * (dist * sinV) - cosV * (dz * cosV));
            if (gate > 0.0f) {
                f32 quotient = (9.81f * level->sweep.gravityScale) / gate;

                level->sweep.speed = dist * FastSqrt(quotient);
                if (level->flags & LEVEL_FLAG_WHIFF) {
                    break;
                }
                if (level->sweep.speed > level->sweep.maxSpeed) {
                    level->sweep.speed = level->sweep.maxSpeed;
                    break;
                }
                if (level->sweep.angle < -1.4835298f) {
                    u16 hitSteps[16];

                    if (level->sweep.path == NULL) {
                        level->sweep.path = CreateIndexedElementArray(0xC, 0x100, 0x40);
                    }
                    if (FindProjectileGroundHits(&level->sweep, teePos, hitSteps) > 0 && hitSteps[0] < level->sweep.apexStep) {
                        done = 0;
                        level->sweep.angle -= 0.17453294f;
                    }
                }
            }
        }
        if (done) {
            break;
        }
    }
}

/**
 * @note Address: 0x80095334
 * @note Size: 0x200
 * @note Match: 100%
 *
 * Attract mode's scene-load callback (passed to LoadStateScene by
 * InitLevelStateAttractMode). Picks the kind/sub-kind pair at
 * `g_levelData+0x2CE`/`+0x2CF`, the two indices UpdateAttractModeTransitionPhase
 * uses to choose its camera curve: from the transition params' mode0/mode1
 * when either is set (filling in the other so the two differ), otherwise
 * two distinct random values 0-2. Then sets flags 0x20000040 on render slot
 * 3 + sub-kind and on every slot 0-2 other than the sub-kind's.
 */
void PickAttractModeKinds(void) {
    LevelData *level = g_levelData;
    s32 i;

    if (g_levelTransitionParams.mode1 >= 0 || g_levelTransitionParams.mode0 >= 0) {
        if (g_levelTransitionParams.mode1 >= 0) {
            level->aimZone = g_levelTransitionParams.mode1;
        } else {
            level->aimZone = (g_levelTransitionParams.mode0 + 1) % 3;
        }
        if (g_levelTransitionParams.mode0 >= 0) {
            level->startZone = g_levelTransitionParams.mode0;
        } else {
            level->startZone = (g_levelTransitionParams.mode1 + 1) % 3;
        }
        if (level->aimZone == level->startZone) {
            level->startZone = (level->aimZone + 1) % 3;
        }
    } else {
        level->startZone = MTRandomSmall() % 3;
        do {
            level->aimZone = MTRandomSmall() % 3;
        } while (level->startZone == level->aimZone);
    }

    (g_actorTable[3 + level->aimZone])->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
    for (i = 0; i < 3; i++) {
        if (level->aimZone != i) {
            (g_actorTable[i])->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
        }
    }
}

/**
 * @note Address: 0x80095194
 * @note Size: 0x1A0
 * @note Match: 100%
 *
 * `g_attractModePhaseHandlers[5]` - Attract Mode's own dispatch-table slot 5, called as
 * `(ctx, pad, dt)` like every sibling entry (only `ctx` actually read,
 * like UpdateAttractModeRetryPhase).
 *
 * On the first call for this sub-state (`ctx->2 == 0`): allocates a UI
 * widget via `AllocWidgetRecord(0, 0, 0x1E, 4)` (stored at `ctx->704`),
 * positions/sizes it (`SetWidgetRecordPivot`/`SetWidgetRecordPosition`), gives it the Japanese
 * "Quit?" text `kStrJpYamemasuka2` via `SetWidgetRecordText`, then allocates a 2nd widget (`AllocPadTriggerPopupRecord`, stored at
 * `ctx->708`) and - if that succeeded - feeds it 2 fields (offsets +0/+4)
 * out of a per-language table (`g_confirmPrompts`, indexed by
 * `GetLanguage() * 8`) via 2 `AddPadTriggerPopupItem` calls. Finishes the
 * first-frame setup with 2 more widget-position calls
 * (`SetPadTriggerPopupPos`/`SetPadTriggerPopupSlidePos`), a pad-repeat config
 * (`ConfigurePadRepeatState(1, 0xF0000F, 0x14, 0xA)`), and starts the popup
 * sliding open (flags |= 5).
 *
 * Every call thereafter: polls `GetPadTriggerPopupResult(ctx->708, &result)` (the same
 * "has this UI widget been dismissed, and how" pattern its header
 * documents). While still pending, returns -1
 * (stay). Once it resolves, tears down both widgets
 * (`CloseWidgetRecord`/`ReleasePadTriggerPopupRecord`, clearing `ctx->704`/`ctx->708`), clears
 * pad-slot repeat state (`ClearPadSlotFlags(1)`), and - only if the
 * dismiss result was exactly 1 - bails straight to `GAME_STATE_FRONT_END`
 * by setting the global transition bits directly (the same bail-out as
 * UpdateAttractModeRetryPhase); either way returns 0 (done).
 */
s32 UpdateAttractModeDialogPhase(LevelData *level, PadSlot *pad, f32 dt) {
    s32 language = GetLanguage();

    if (level->phaseStep == 0) {
        level->messageWidget = AllocWidgetRecord(0, 0, 0x1E, 4);
        SetWidgetRecordPivot(level->messageWidget, 0.5f, 0.1f);
        SetWidgetRecordPosition(level->messageWidget, 0x140, 0x140);
        SetWidgetRecordText(level->messageWidget, "\x82\xE2\x82\xDF\x82\xDC\x82\xB7\x82\xA9\x81\x48"); /* やめますか？ */

        level->popup = AllocPadTriggerPopupRecord();

        if (level->popup != NULL) {
            AddPadTriggerPopupItem(level->popup, 0, g_confirmPrompts[language].line1, 8);
            AddPadTriggerPopupItem(level->popup, 1, g_confirmPrompts[language].line0, 0);
        }

        SetPadTriggerPopupPos(level->popup, 0xC4, 0xCC, 1);
        SetPadTriggerPopupSlidePos(level->popup, -0xC8, 0x14, 1);
        ConfigurePadRepeatState(1, 0xF0000F, 0x14, 0xA);

        (level->popup)->flags |= 5;
        level->phaseStep = (level->phaseStep + 1);
    }

    {
        s32 result;

        if (GetPadTriggerPopupResult(level->popup, &result) != 0) {
            CloseWidgetRecord(level->messageWidget);
            level->messageWidget = NULL;
            ReleasePadTriggerPopupRecord(level->popup);
            level->popup = NULL;
            ClearPadSlotFlags(1);

            if (result == 1) {
                g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                g_nextGameStateIndex = GAME_STATE_FRONT_END;
            }
            return 0;
        }
    }

    return -1;
}

/**
 * @note Address: 0x80094F40
 * @note Size: 0x254
 * @note Match: 100%
 *
 * `g_attractModePhaseHandlers[6]`, attract mode's scene view camera phase: the same code
 * as stroke play's UpdateStrokePlayCameraPhase (game/StrokePlay.c)
 * without the g_strokePlayCameraStarted flag. State 0 claims scene view 1, marks the
 * active player's actors and takes them off their parents, points the view
 * at the player from the side of `g_actorTable[6]` and moves on to state 2,
 * picking the phase code at `ctx+0x778` by whether round data byte 0xF has
 * reached the player count. State 1 waits for the player's actor to reach
 * its state 8. States 2 and 3 only run the clock at `ctx+0x77C`. Always
 * returns -1.
 */
s32 UpdateAttractModeCameraPhase(LevelData *level, PadSlot *pad, f32 dt) {
    LevelData *lv = (LevelData *) level;
    void *scene = g_scene;
    s32 state = lv->phaseStep;

    switch (state) {
    case 0: {
        SceneView *obj;
        Actor *target;

        lv->flags |= LEVEL_FLAG_FORCE_ADVANCE | LEVEL_FLAG_TURN_ENDED;
        CopySceneSlotView(scene, 1, 0);
        obj = ActivateSceneView(scene, 1);
        target = g_actorTable[6];

        if (target != NULL) {
            PlayerState *rec = &lv->playerStates[lv->activePlayer];
            Actor *owner = rec->frog;
            Actor *partner = rec->catapult;
            Vec delta;

            rec->parts[0]->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
            partner->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
            if (rec->parts[1] != NULL) {
                rec->parts[1]->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
            }
            if (rec->parts[2] != NULL) {
                rec->parts[2]->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
            }
            SetCharacterReaction(rec, 0);

            ComputeNormalizedXZDelta(&delta, &owner->pos, &target->pos);
            ScaleAddVec((Vec *) obj, &delta, 4.0f, &target->pos);
            obj->camera.eye.y += 1.0f;
            SetSceneViewFollowTarget(obj, target, 0.0f, 0.5f, 0.0f);
            obj->status = 4;
            SetSceneCameraLookAt(&obj->camera, &obj->camera.eye, &obj->lookTarget, &g_unitAxes[1]);
        }

        lv->phaseStep = 2;
        if (level->turnsTaken >= lv->playerCount) {
            level->overlayMode = 1;
        } else {
            level->overlayMode = 2;
        }
        level->overlayTime = 0.5f;
        break;
    }

    case 1: {
        Actor *frog = lv->playerStates[lv->activePlayer].frog;

        if (((RenderSlotExtraData *) frog->extraData)->pose == MOVEMENT_POSE_CARRIED) {
            lv->phaseStep = state + 1;
            level->overlayMode = 1;
            level->overlayTime = 0.0f;
        }
        break;
    }

    case 2:
    case 3:
        level->overlayTime += dt;
        break;
    case 4:
        break;
    }

    return -1;
}

/**
 * @note Address: 0x80094F14
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * The same code as stroke play's SkipStrokePlayCourseIntro: on its first
 * call makes player 0 active and moves on to phase 0xA; otherwise stays
 * (-1).
 */
s32 SkipAttractModeCourseIntro(LevelData *ctx, PadSlot *pad, f32 dt) {

    if (ctx->phaseStep == 0) {
        ctx->phaseStep = 1;
        ctx->activePlayer = 0;
        return 0xA;
    }
    return -1;
}

static s32 FlyAttractIntroCurve(LevelData *level, SceneView *view);

/**
 * @note Address: 0x80094BFC
 * @note Size: 0x318
 * @note Match: 100%
 *
 * Attract mode's twin of stroke play's UpdateStrokePlayTransitionPhase
 * (UpdateStrokePlayTransitionPhase) without the planet tint, and of
 * UpdateChampionResultsTransitionPhase: aims the camera at the landed throw,
 * waits, then plays the camera curve picked by the course's kind/sub-kind
 * (g_attractZoneEntries) before handing control back. Any player holding a button
 * in 0xF00 skips straight to the end.
 */
s32 UpdateAttractModeTransitionPhase(LevelData *level, PadSlot *pad, f32 dt) {
    SceneView *view = g_scene->activeView;
    u32 mask = 0;
    s32 count = level->playerCount;
    s32 i;

    for (i = 0; i < count; i++) {
        s8 slot = level->playerStates[i].padSlotIndex;
        if (slot != -1) {
            mask |= level->pads[slot]->held;
        }
    }

    switch (level->phaseStep) {
    case 0: {
        Vec dir;

        view->status = SCENE_VIEW_IDLE;
        SubVec(&dir, &level->aimTarget, &level->startPos);
        StartSceneViewOverhead(view, &level->startPos, &dir, 25.0f);
        level->overlayMode = 0xA;
        level->phaseStep = 1;
        break;
    }

    case 1:
        level->phaseTime += dt;
        if (level->phaseTime > 2.0f) {
            void **table = level->introCurveTable;

            if (table != NULL) {
                void *entry = table[g_attractZoneEntries[level->startZone][level->aimZone]];

                level->introCurve = GetKeroResource(g_scene->vm, (s32) entry);
                level->phaseStep = 2;
            } else {
                level->phaseStep = 3;
            }
            level->phaseTime = 0.0f;
        }
        if (mask & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_X | PAD_BUTTON_Y)) {
            level->phaseStep = 4;
        }
        break;

    case 2:
        level->phaseTime += dt;
        if (FlyAttractIntroCurve(level, view)) {
            level->phaseTime = 0.0f;
            level->phaseStep = 3;
        }
        if (mask & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_X | PAD_BUTTON_Y)) {
            level->phaseStep = 4;
        }
        break;

    case 3:
        level->phaseTime += dt;
        if (level->phaseTime >= 10.0f || (mask & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_X | PAD_BUTTON_Y))) {
            level->phaseStep = 4;
        }
        break;

    case 4:
        level->overlayMode = 6;
        level->turnIntroTime = 0.0f;
        return 0;
    }

    return -1;
}

/* Puts the camera at frame 30 * phaseTime of the level's intro curve
 * (introCurve); nonzero once that frame is past the curve's last key. */
static s32 FlyAttractIntroCurve(LevelData *level, SceneView *view) {
    s32 *table;
    CurveChannel channel;
    f32 out[6];
    Mtx44 mtx;
    f32 frame;

    table = level->introCurve;
    frame = level->phaseTime;
    frame = 30.0f * frame;

    /* table: a word count (11 words per key), then the keys:
     * position, then Z/X/Y rotation */
    channel.keyCount = (u32) (s16) *table / 11;
    channel.keys = (CurveKey *) (table + 1);
    channel.lastFrame = channel.keys[channel.keyCount - 1].frame;

    EvaluateCurveChannel(&channel, 6, out, frame);

    view->camera.eye.x = out[0];
    view->camera.eye.y = out[1];
    view->camera.eye.z = out[2];

    RotZXYToMtx44(mtx, out[3], out[4], out[5]);

    view->camera.right = *(Vec *) mtx[0];
    view->camera.up = *(Vec *) mtx[1];
    view->camera.forward = *(Vec *) mtx[2];
    return (s32) frame > channel.lastFrame;
}

/* The speed of a throw at the sweep's angle with the player's power. */
static f32 BaseShotSpeed(LevelData *level, PlayerState *rec) {
    return CalcProjectileSpeed(20.0f * rec->stats.launchSpeedScale, level->sweep.angle, level->sweep.gravityScale);
}
