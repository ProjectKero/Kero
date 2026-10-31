#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <string.h>
#include <stdlib.h>

#include "game/ActorSnapshot.h"
#include "game/LocalizedText.h"
#include "game/StrokePlay.h"
#include "game/KeroVM.h"
#include "game/Actor.h"
#include "game/RenderSlotExtraData.h"
#include "game/CurveKey.h"
#include "game/CurveChannel.h"
#include "game/DolphinRuntimeState.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/GameSystem.h"
#include "game/ChampionLevel.h"
#include "game/PsVec.h"
#include "game/CameraMatrices.h"
#include "game/RenderPipelineState.h"
#include "game/RenderPipeline.h"
#include "game/Scene.h"
#include "game/SceneViewCameras.h"
#include "game/SceneCamera.h"
#include "game/Vec3Math.h"
#include "game/SetActorReactionKindAndSwitchAnim.h"
#include "game/UnitAxes.h"
#include "game/TextLinePair.h"
#include "game/WidgetRecords.h"
#include "game/PadTriggerPopup.h"
#include "game/FrontEnd.h"
#include "game/LevelTransitionParams.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/AlignedMtx44.h"
#include "game/MathConstants.h"
#include "game/PlayUISound.h"
#include "game/RotatePoint.h"
#include "game/MotionSweep.h"
#include "game/fabsf.h"
#include "game/ProjectileSweep.h"
#include "game/SetActorRotFromMtxColumns.h"
#include "doom/z_zone.h"
#include "game/ActorMovement.h"
#include "game/GetReflectionAngle.h"
#include "game/InitRumbleChannelPattern.h"
#include "game/SfxEmitters.h"
#include "game/ActorWalker.h"
#include "game/TextBanner.h"
#include "game/ResolvedCourseHandle.h"
#include "game/SparkParticles.h"
#include "game/IndexedElementArray.h"
#include "game/LevelPicwickMenu.h"
#include "game/AimTurnHelpers.h"
#include "game/GetSkyDomePosition.h"
#include "game/FastSqrt.h"
#include "game/InitDrawItemRecord.h"
#include "game/OctreeCollision.h"
#include "game/PickNextUnfinishedPlayer.h"
#include "game/ShapeRecord.h"
#include "game/DrawItemList.h"
#include "game/TrigPoly.h"
#include "game/AssetTables.h"
#include "game/DvdReadMode.h"
#include "game/ActorSlots.h"
#include "game/SaveSlotState.h"
#include "game/ScreenFadeOverlay.h"
#include "game/ScreenFade.h"
#include "game/LevelEffectActors.h"
#include "game/AdvanceRumbleWaveforms.h"
#include "game/DriveRumbleMotor.h"
#include "game/BillboardNumberActor.h"
#include "game/DecalDraws.h"
#include "game/ChampionDraw.h"
#include "game/DrawStickWigglePrompt.h"
#include "game/DrawTimingCountdown.h"
#include "game/AccumulateStickWiggle.h"
#include "game/LatchTimingPress.h"
#include "game/StrokePlayHudDraw.h"
#include "game/ReleaseObjectPoolNodes.h"
#include "game/LevelExitDebugFlagAndSoundThunks.h"
#include "game/ResetLevelExitGlobals.h"
#include "game/StepPadRumbleChannels.h"
#include "game/StopAmbientTrack.h"
#include "game/ActorTreeOps.h"
#include "game/SetTaskManagerSlot.h"
#include "game/ResourceSlotTable.h"
#include "game/SpawnGlowRingNode.h"
#include "game/StickWiggle.h"
#include "game/ClearTimingCountdown.h"
#include "game/LoadAndPlayAmbientTrackFromDvd.h"
#include "game/Color4f.h"
#include "game/GetActiveWidgetRecordMask.h"
#include "game/Font.h"
#include "musyx/musyx.h"
#include "game/ActorEvent.h"
#include "game/SfxIds.h"

static const Color4f kFadeInStart = {0.0f, 0.0f, 0.0f, 1.0f};
static const Color4f kFadeInEnd = {0.0f, 0.0f, 0.0f, 0.0f};

u8 g_strokePlaySelected;
u8 g_strokePlayAngleVariant;
u8 g_strokePlayCameraStarted;
f32 g_strokePlayPhaseTime;
f32 g_strokePlayFrozenPower;
u8 g_strokePlayRampUp;
f32 g_strokePlayRamp;
u8 g_strokePlayThrowKind;
u8 g_scriptCounter;
u8 g_useEventTick;

extern u8 g_strokePlayAngleVariant;  /* rotating sub-index (0-3) selecting the case 4/10/11/12/13/18 angle/kind variant */

extern u8 g_strokePlayRampUp; /* a 2nd, unrelated gate byte selecting the g_strokePlayRamp ramp direction below */

/* Per-player character/costume selection lookup, see
 * InitLevelStateAttractMode's own comment. */
u8 g_strokePlayCharacterPicks[20] = {
    0x08, 0x09, 0x13, 0x0A, 0x0A, 0x0B, 0x0B, 0x0E,
    0x0E, 0x0C, 0x0D, 0x10, 0x10, 0x11, 0x11, 0x0F,
    0x0F, 0x12, 0x16, 0x17,
};

/* Stroke play's phases, indexed by LevelData.subState
 * (UpdateLevelStateStrokePlay). */
LevelPhaseHandler g_strokePlayPhaseHandlers[10] = {
    SetupStrokePlayTurnState,
    SetupStrokePlayAimTurnState,
    UpdateStrokePlayPowerPhase,
    DispatchStrokePlayAimReaction,
    AdvanceStrokePlayTurn,
    UpdateStrokePlayDialogPhase,
    UpdateStrokePlayCameraPhase,
    AutoAdvanceStrokePlayPicwickMenu,
    SkipStrokePlayCourseIntro,
    UpdateStrokePlayTransitionPhase,
};

/* Indexed [startZone][aimZone] by UpdateStrokePlayTransitionPhase: the
 * byte picks an entry of the level's intro curve table, which is resolved
 * with GetKeroResource (game/KeroVM.c). g_attractZoneEntries in
 * game/AttractMode.c is attract mode's copy. */
u8 g_strokePlayZoneEntries[4][3] = {
    { 0x00, 0x00, 0x01 },
    { 0x02, 0x00, 0x03 },
    { 0x04, 0x05, 0x00 },
    { 0x00, 0x00, 0x00 },
};

GXColor g_strokePlaySlotColors[8] = {
    { 0xFF, 0xFF, 0xFF, 0xFF },
    { 0x00, 0x00, 0xFF, 0xFF },
    { 0xFF, 0x00, 0x00, 0xFF },
    { 0x00, 0xFF, 0x00, 0xFF },
    { 0xFA, 0x66, 0x40, 0xFF },
    { 0x80, 0xE6, 0xF5, 0xFF },
    { 0xF0, 0xF0, 0x80, 0xFF },
    { 0xE8, 0x80, 0xF0, 0xFF },
};

extern u8 g_scriptCounter;

static f32 BaseShotSpeed(LevelData *level, PlayerState *rec);
static void TurnPlayerTowardTarget(LevelData *level, s32 playerIndex);
static void FitShotToTarget(LevelData *level, f32 dist, u8 *teePos, s32 *done);

/* The distance from `b` to `a` in the XZ plane. */
static inline f32 DistanceXZBetween(Vec *a, Vec *b) {
    Vec delta;

    SubVecXZ(&delta, a, b);
    return ComputeXZDistance(&delta.x);
}

/* The distance from `b` to `a`. */
static inline f32 DistanceBetween(Vec *a, Vec *b) {
    Vec delta;

    SubVec(&delta, a, b);
    return ComputeDistance3D(&delta.x);
}

/* Where a scripted throw starts and which way it faces: the tee position,
 * and the facing as (x, z) with the frog's basis built from it. */
static inline void SetStrokePlayScriptedShot(LevelData *level, Actor *anim, f32 *height, f32 teeX, f32 teeZ, f32 faceX, f32 faceZ, f32 negFaceX) {
    level->sweep.landing.x = teeX;
    level->sweep.landing.z = teeZ;
    level->sweep.landing.y = 1.0f;
    FindNearestNodeAndStoreResult(g_scene->octree, &level->sweep.landing, height);
    level->sweep.landing.y = *height;
    level->sweep.angle = -0.785398f;
    level->sweep.sideAccel = 0.0f;
    level->aimDir.x = faceX;
    level->aimDir.z = faceZ;
    anim->rot[0].x = faceZ;
    anim->rot[0].z = negFaceX;
    anim->rot[2].x = faceX;
    anim->rot[2].z = faceZ;
    anim->rot[1].y = 1.0f;
    anim->rot[2].y = 0.0f;
    anim->rot[0].y = 0.0f;
    anim->rot[1].z = 0.0f;
    anim->rot[1].x = 0.0f;
}

/**
 * @note Address: 0x80094BF4
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Sets the gate byte that picks the direction of the g_strokePlayRamp ramp in
 * StrokePlayLevelState (unrelated to the throw kind).
 */
void SetStrokePlayRampGate(s32 rampUp) {
    g_strokePlayRampUp = rampUp;
}

/**
 * @note Address: 0x80094BD8
 * @note Size: 0x38
 * @note Match: 100%
 *
 * Sets the pending stroke-play throw kind and resets the neighbouring
 * g_strokePlayCameraStarted/g_strokePlayAngleVariant flags and the g_strokePlayPhaseTime timer.
 */
void SetStrokePlayThrowKind(s32 kind) {

    g_strokePlayThrowKind = kind;
    g_strokePlayAngleVariant = 0;
    g_strokePlayCameraStarted = 0;
    g_strokePlayPhaseTime = 0.0f;
}

/**
 * @note Address: 0x80094BD0
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Reads the pending stroke-play throw kind (the value the Picwick menu and
 * the auto-advance switch on); reached from the actor event VM.
 */
s32 GetStrokePlayThrowKind(void) {
    return g_strokePlayThrowKind;
}

/**
 * @note Address: 0x80094AD0
 * @note Size: 0xF8
 * @note Match: 100%
 *
 * Picks a result code 0 to 3 for the case `kind` (0 to 2, else 0), each
 * falling through to "1 unless g_strokePlayFrozenPower is below 0.25": kind 0 gives 2
 * when g_strokePlayFrozenPower has reached 1.0; kind 1 gives 3 when g_strokePlayCameraStarted is
 * set and 2 when the active player's float at +0x80 is below 4.0; kind 2
 * gives 3 when g_scriptCounter is above 1 and 2 when it is 1.
 */
s32 GetStrokePlayGrade(s32 kind) {
    switch (kind) {
    case 0:
        if (g_strokePlayFrozenPower >= 1.0f) {
            return 2;
        }
        return !(g_strokePlayFrozenPower < 0.25f);
    case 1:
        if (g_strokePlayCameraStarted != 0) {
            return 3;
        }
        if (g_levelData->playerStates[g_levelData->activePlayer].targetDistance < 4.0f) {
            return 2;
        }
        return !(g_strokePlayFrozenPower < 0.25f);
    case 2:
        if (g_scriptCounter > 1) {
            return 3;
        }
        if (g_scriptCounter == 1) {
            return 2;
        }
        return !(g_strokePlayFrozenPower < 0.25f);
    default:
        return 0;
    }
}

/**
 * @note Address: 0x800945BC
 * @note Size: 0x514
 * @note Match: 100%
 *
 * Game state 0x11 (GAME_STATE_STROKE_PLAY)'s `init` - a near-verbatim
 * sibling of LevelStateAttractMode's own InitLevelStateAttractMode
 * (itself a sibling of Champion mode's InitLevelState): allocates and
 * zeroes the same 0x86B0-byte `g_levelData` blob, copies the same
 * course/mode byte pair out of `g_levelTransitionParams` (`+0x85F0`=course
 * index, `+0x85F1`=mode byte), streams the course's asset table
 * synchronously via `LoadStateScene` (no DVD-streaming state machine, exactly
 * like Attract Mode's own init - no `LoadDvdAssetEntry`/`SetAsyncDvdRead`/
 * worker-thread creation anywhere in this function either), and performs the
 * same per-player registration / zone-descriptor copy / entity-template
 * spawn / per-player costume-claim sequence.
 *
 * This state is reached as a DELIBERATE alternative to Champion
 * mode - NOT an accident of course-index arithmetic the way Attract Mode is.
 * `game/NowLoadingState.c`'s `UpdateNowLoadingState` switches on
 * `g_pendingLevelKind` (a LevelKind: Champion, Attract Mode or Stroke Play) to pick
 * `g_nextGameStateIndex`, and one of the `g_keroNatives` script natives
 * sets `g_pendingLevelKind = (g_strokePlaySelected != 0) ? 2 : 0` - i.e. a
 * scripted in-game trigger (an actor-event record) chooses between starting a Champion run or a
 * Stroke Play run via a single parameter. GAME_STATE_STROKE_PLAY is an
 * intentionally implemented alternate ruleset.
 *
 * 5 structural differences from Attract Mode's own init
 * (itself a sibling of Champion's, see that function's own top comment for
 * the shared baseline):
 *
 * 1) A UI-rect setup call with no parallel anywhere else:
 *    `SetEventWidgetRect(g_scene->vm, 0, 0xDD, 0x2B, 0x13, 4)` - the only
 *    call to `SetEventWidgetRect`, which sets widget rect 0 of the scene's
 *    KeroVM (a small fixed table in the VM's own header, before the
 *    per-fiber records). The meaning of the 4 values (0xDD, 0x2B, 0x13, 4)
 *    is unknown (a plausible small UI rect/threshold).
 *
 * 2) Resets ambient sound channels 7 down to 4 (inclusive) at INIT time
 *    (`do { StopAmbientTrack(i); } while (i-- >= 4)`, i starting at 7).
 *    Attract Mode (and Champion) only run this exact
 *    sweep at EXIT time (see LevelStateExitAttractMode's own top
 *    comment) - StrokePlay's init runs it a SECOND time, immediately after
 *    copying the course/mode byte pair, before touching DVD state at all.
 *
 * 3) Propagates `g_currentSaveSlot`'s own +0xC8 controllerLayout field
 *    (include/game/GameSettings.h/SaveSlotState.h) into TWO
 *    `g_levelTransitionParams` byte fields (`+0xE` and `+0x32`) right after
 *    the zone-descriptor copy - not present in Attract Mode's init at all.
 *
 * 4) No "already-shuffled round-data" special case: Attract Mode's own init
 *    has an extra block (gated on `g_attractCourseStep`) that feeds a pre-shuffled
 *    `NewGameSetup.c` course-table entry into the newly spawned main actor's
 *    height/pitch fields when this level was entered via the "Start a game"
 *    flow. StrokePlay's init has NO such block anywhere - it goes straight
 *    from the per-player registration loop into the entity-spawn loop.
 *
 * 5) Also zeroes `playerStates[1].score` (+0x11C), alongside the usual
 *    `playerStates[0].score` (+0x7C) clear at the very end - Attract Mode's
 *    own init has no equivalent `playerStates[1].score` store.
 *
 * The same as Attract Mode's init: the `StartKeroEvent` call
 * (`StartKeroEvent(g_scene->vm, g_resolvedCourseHandle.hazardSoundSlot, 0,
 * level->turnsTaken)`, gated on that same u16 being non-zero), the
 * `ResetScene`/`AllocActor(ACTOR_TYPE_SHAPE,0,-1)`/
 * `RandomizeWind`/`InitLevelPicwickMenu`/`SetSceneViewFollowTarget`/`AllocTextBanner`/
 * `SetScreenFadeOverlayThresholds` tail sequence, and the shared screen-fade overlay
 * (`g_screenFadeOverlay`) setup. One ORDERING difference from Attract Mode:
 * `ResetScene(g_scene)` runs AFTER the heap alloc/memset/
 * `level->subState = LEVEL_PHASE_TURN_SETUP` here, whereas Attract Mode's own init
 * runs it BEFORE the alloc.
 *
 * Unlike Attract Mode's init, this function never calls `GetCoursePlanetIndex` or
 * touches `g_textClearColor` at all - no course-based background-color
 * palette switch anywhere in this function.
 *
 * Spawn loop notes: `LoadStateScene`'s 4th argument is `PickStrokePlayKinds`.
 * The rotation matrix is a local Mtx44 built by `RotYToMtx44` from the
 * per-course carousel angle at `tmpl+0x14`; its 3x3 upper-left submatrix is
 * copied into the object's rotation, as in WorldHubStateInit's spawn loop.
 */
void InitLevelStateStrokePlay(void) {
    Scene *scene;
    LevelData *level;
    s32 i;
    s32 j;
    CourseTemplateEntry *tmpl;

    g_strokePlayThrowKind = 0;
    scene = g_scene;

    level = Z_Malloc(sizeof(*level));
    g_levelData = level;
    memset(level, 0, 0x86B0);
    level->subState = LEVEL_PHASE_TURN_SETUP;

    ResetScene(scene);
    SetTaskManagerSlot(0, GetResourceSlot(1));
    ResetFontAtlases();
    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();

    SetEventWidgetRect((void *) g_scene->vm, 0, 0xDD, 0x2B, 0x13, 4, 0);

    level->courseIndex = g_levelTransitionParams.courseIndex;
    level->levelMode = g_levelTransitionParams.exitReason;

    for (i = 7; i >= 4; i--) {
        StopAmbientTrack(i);
    }

    SetDvdReadMode(1);
    LoadStateScene(scene, &g_stateAssetTable[g_levelTransitionParams.courseIndex], TRUE, PickStrokePlayKinds);
    InitCatalogDisplay(scene, &level->catalog, 0);

    level->startPos = g_resolvedCourseHandle.zones[level->startZone];
    level->aimTarget = g_resolvedCourseHandle.zones[level->aimZone];

    {
        u8 controllerLayout = g_currentSaveSlot->controllerLayout;
        g_levelTransitionParams.players[0].controlScheme = controllerLayout;
        g_levelTransitionParams.players[1].controlScheme = controllerLayout;
    }

    level->playerCount = 0;
    for (i = 0; i < g_levelTransitionParams.playerCount; i++) {
        SpawnLevelPlayer(level, i, &g_levelTransitionParams.players[i]);
        level->playerCount++;
    }

    /* One model per course entity, placed on the ground with its template's
     * rotation, flags, event and render slot, and kept in sceneActors. */
    tmpl = g_resolvedCourseHandle.templates;
    for (j = 0; j < g_resolvedCourseHandle.courseCount; j++, tmpl++) {
        Actor *model = SpawnSceneModel(scene, &g_courseEntityModels[tmpl->kind - 1].msfPath, g_courseEntityModels[tmpl->kind - 1].name);

        if (model != NULL) {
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
            ((RenderSlotExtraData *) model->extraData)->scale = 1.0f;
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
        s32 pick = g_strokePlayCharacterPicks[g_levelTransitionParams.players[i].id];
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
    level->playerStates[1].score = 0;
    level->playerStates[0].score = 0;

    g_frameTimeNeedsReset = 1;
}

/**
 * @note Address: 0x800943F0
 * @note Size: 0x1CC
 * @note Match: 100%
 *
 * Game state 0x11 (GAME_STATE_STROKE_PLAY)'s `exit`. Copies each
 * player's score and result fields into g_levelTransitionParams.players,
 * then tears the level down with the same sequence as ExitLevelState
 * (Champion) and ExitLevelStateAttractMode.
 *
 * There is no finishing-order rank copy, only the fallback loop. Its
 * rank/time results are then reset anyway, along with every player's
 * score, so stroke play hands back no placement.
 */
void ExitLevelStateStrokePlay(void) {
    LevelData *level = g_levelData;
    s32 count;
    s32 j;

    ResetLevelExitState();
    ReleaseLevelEffectActors(g_levelData, g_scene);

    for (j = 0; j < level->playerCount; j++) {
        PlayerState *player = &level->playerStates[j];

        g_levelTransitionParams.players[j].score = player->score;
        g_levelTransitionParams.players[j].floatA = player->distances[0];
        g_levelTransitionParams.players[j].floatB = player->distances[1];
        g_levelTransitionParams.players[j].shortA = player->counts[0];
        g_levelTransitionParams.players[j].shortB = player->counts[1];
        g_levelTransitionParams.players[j].shortC = player->counts[2];
    }

    for (count = 0; count < level->playerCount; count++) {
        /* Checks player 0 on every pass instead of advancing through the
         * players. */
        PlayerState *player0 = &level->playerStates[0];
        s32 k;

        for (k = 0; k < level->playerCount; k++) {
            if (player0->finished == 0) {
                g_levelTransitionParams.rank[count] = player0->character;
                g_levelTransitionParams.time[count] = player0->score;
                break;
            }
        }
    }

    g_levelTransitionParams.rank[3] = -1;
    g_levelTransitionParams.rank[2] = -1;
    g_levelTransitionParams.rank[1] = -1;
    g_levelTransitionParams.rank[0] = -1;
    g_levelTransitionParams.time[3] = 0;
    g_levelTransitionParams.time[2] = 0;
    g_levelTransitionParams.time[1] = 0;
    g_levelTransitionParams.time[0] = 0;
    g_levelTransitionParams.players[3].score = 0;
    g_levelTransitionParams.players[2].score = 0;
    g_levelTransitionParams.players[1].score = 0;
    g_levelTransitionParams.players[0].score = 0;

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
}

/* Sets the level's fade colour to (`r`, `g`, 0), opaque. */
static inline void SetLevelFadeColor(LevelData *level, f32 r, f32 g) {
    level->fadeColor[0] = r;
    level->fadeColor[1] = g;
    level->fadeColor[2] = 0.0f;
    level->fadeColor[3] = 1.0f;
}

/**
 * @note Address: 0x80093D60
 * @note Size: 0x690
 * @note Match: 100%
 *
 * Game state 0x11 (GAME_STATE_STROKE_PLAY)'s `update` - structurally the
 * closest sibling of Champion mode's `UpdateLevelState`, not a simplified
 * "bumper screen" clone like Attract Mode's own update:
 *
 * 1) Has the SAME "message pending" branch Champion's own update has
 *    (`ctx->messageShown == 0` gates the full per-frame dispatch/gameplay tick,
 *    else a lighter `DismissLevelMessageOnStart` tail runs instead) - Attract Mode's own
 *    update has NO such branch at all (see UpdateLevelStateAttractMode).
 *
 * 2) The "should dispatch run this frame" decision (Champion's own
 *    reset-combo/terminal-state check) is factored out into a
 *    shared helper, `IsLevelMessageHoldingDispatch` -
 *    same reset-combo mask (0x1600), same 5 terminal states (5/7/8/9/0xA).
 *
 * 3) Dispatches through `g_strokePlayPhaseHandlers`, the SAME generic per-"kind"
 *    claim/aim/resolve table Attract Mode's own separate table is a sibling
 *    of - ALWAYS the same 3-arg `(ctx, activePad, dt)` call in all 3
 *    branches. `activeSlot==-1` passes `NULL` for `activePad`.
 *    `GetActiveWidgetRecordMask()!=0` temporarily zeroes the active pad's own
 *    `held`/`trg` fields for the DURATION of the call only (saved before,
 *    restored immediately after), suppressing
 *    that one substate handler's view of newly-pressed buttons for this
 *    frame. No universal "any button exits" mechanic - unlike Attract
 *    Mode, this state does NOT auto-bail to the front end on input.
 *
 * 4) `g_useEventTick`/`g_strokePlayRampUp`/`g_strokePlayRamp` are 3 more of this
 *    state's own byte/float globals (parallel to Attract Mode's own
 *    `g_attractModeTime` accumulator): when `g_useEventTick` is clear,
 *    `TickChampionSceneFrame` ticks the scene normally; when set, the SAME
 *    per-frame tick instead runs through
 *    `RunKeroVM(g_scene->vm)` (gated on
 *    `g_scene->vm != NULL`, the SAME per-scene
 *    sub-struct `StartKeroEvent`/`SetEventWidgetRect` reference elsewhere in this
 *    mode) - an alternate actor-tick path not present in
 *    Attract Mode's or Champion's own update at all. `g_strokePlayRampUp` gates
 *    which direction `g_strokePlayRamp` ramps (toward `1.0f`=1.0 via
 *    `0.1f`, or toward 0 via `0.05f`).
 *
 * The live-gameplay tick (per-level timer, "state 6" countdown,
 * `TickLevelPicwickMenuApproachValues`,
 * `UpdateActiveWidgetRecords`/`UpdateActivePadTriggerPopupRecords` fed pad slot 0's own `trg` directly - NOT an
 * OR across every active player like Champion's own equivalent block -,
 * and the shadow-quantization `SplitFloatToInt` call) is otherwise
 * structurally identical to Champion's/Attract Mode's own equivalent block.
 *
 * The draw path is Champion's OWN full draw path, not Attract Mode's
 * reduced one: `DrawChampionSceneFrame`/`DrawLevelEffectActors`/`DrawLevelSlotHighlights`, the same trail-
 * quantization block, `SetRenderOption`
 * (`Z_COMPARE_ENABLE`/`Z_UPDATE_ENABLE` toggled off then back on around the
 * draw, exactly bracketing `DrawActiveWidgetRecords`/the `g_strokePlayRamp`-gated
 * `DrawStrokePlayOverlayPanel` call - a StrokePlay-specific bracket not
 * present in Champion's own update), `DrawCameraTargetBillboard`,
 * `DrawChampionOverlay`, `DrawStickWigglePrompt`, `DrawTimingCountdown`, and the same
 * `DrawFormattedLevelMessage`/`DrawIndexedLevelBox` pending-message formatting tail gated on
 * `ctx->messageShown`.
 */
void UpdateLevelStateStrokePlay(s32 elapsedFrames) {
    s32 i;
    LevelData *level = g_levelData;
    LevelData *ctx = level;

    for (i = 0; i < elapsedFrames; i++) {
        s32 activeSlot;

        if (i > 0) {
            g_padStatus = GetPadState(0);
        }
        level->pads[0] = g_padStatus;
        level->pads[1] = GetPadState(1);
        AccumulateStickWiggle(0, 1, ctx);
        LatchTimingPress(0, 1, ctx);
        OnLevelPadRead(level->pads[0]);
        OnLevelPadRead(level->pads[1]);
        level->pads[2] = GetPadState(2);
        level->pads[3] = GetPadState(3);
        OnLevelPadRead(level->pads[2]);
        OnLevelPadRead(level->pads[3]);

        activeSlot = level->playerStates[level->activePlayer].padSlotIndex;

        if (level->messageShown == 0) {
            /* This reads pads[activeSlot] even when no pad is active
             * (slot -1); the handlers below get NULL then. */
            if (IsLevelMessageHoldingDispatch(ctx, level->pads[activeSlot], 0.033333335f) == 0) {
                s32 newState;

                if (activeSlot == -1) {
                    newState = g_strokePlayPhaseHandlers[level->subState](ctx, NULL, 0.033333335f);
                } else if (GetActiveWidgetRecordMask() != 0) {
                    /* Temporarily zero the active pad's own held/trg fields
                     * for the duration of this ONE call only (saved before,
                     * restored immediately after). */
                    u32 savedHeld = level->pads[activeSlot]->held;
                    u32 savedTrg = level->pads[activeSlot]->trg;

                    level->pads[activeSlot]->trg = 0;
                    level->pads[activeSlot]->held = 0;
                    newState = g_strokePlayPhaseHandlers[level->subState](ctx, level->pads[activeSlot], 0.033333335f);

                    /* Artificial: no-op cast, kept for register allocation. */
                    level->pads[(s8) activeSlot]->held = savedHeld;
                    level->pads[(s8) activeSlot]->trg = savedTrg;
                } else {
                    newState = g_strokePlayPhaseHandlers[level->subState](ctx, level->pads[activeSlot], 0.033333335f);
                }

                if (newState >= 0 && newState != level->subState) {
                    level->prevSubState = level->subState;
                    level->subState = newState;
                    level->phaseStep = 0;
                    level->phaseTime = 0.0f;
                }

                UpdateShotMeter(&level->shot, 0.033333335f);

                if (level->flags & LEVEL_FLAG_AIMING) {
                    f32 t = level->aimPulse - 0.02f;
                    level->aimPulse = t;
                    if (t < 0.0f) {
                        level->aimPulse += 1.0f;
                    }
                }

                if (level->overlayMode == 6) {
                    level->turnIntroTime += 0.033333335f;
                    if (level->turnIntroTime >= 5.0f) {
                        level->overlayMode = 0;
                    }
                }
            }

            OnLevelPadTick(level->pads[0]);
            OnLevelPadTick(level->pads[1]);
            OnLevelPadTick(level->pads[2]);
            OnLevelPadTick(level->pads[3]);

            if (g_useEventTick == 0) {
                TickChampionSceneFrame(g_scene, 0.033333335f);
            } else if (g_scene->vm != NULL) {
                RunKeroVM(g_scene->vm);
            }

            TickLevelPicwickMenuApproachValues(&level->picwickMenu, 0.033333335f);
            {
                UpdateActiveWidgetRecords((level->pads[0])->trg, 0.033333335f);
                UpdateActivePadTriggerPopupRecords(0.033333335f, (level->pads[0])->trg);
            }
        } else {
            DismissLevelMessageOnStart(ctx, level->pads[activeSlot], 0.033333335f);
        }

        AdvanceScreenFadeOverlay(&g_screenFadeOverlay, 0.033333335f);
        AdvanceTextBanner(level->banner, 0.033333335f);
        TickLevelEffectActorTrails(ctx, g_scene);
        AdvanceRumbleWaveforms(g_padRumbleChannels, 0.033333335f);

        if (g_strokePlayRampUp != 0) {
            if ((g_strokePlayRamp += 0.1f) > 1.0f) {
                g_strokePlayRamp = 1.0f;
            }
        } else {
            f32 t = g_strokePlayRamp - 0.05f;
            g_strokePlayRamp = t;
            if (t < 0.0f) {
                g_strokePlayRamp = 0.0f;
            }
        }

        {
            s32 intPart;
            f32 shadow = g_scene->elapsedTime * level->windSpeed;
            g_levelData->windPhase = -SplitFloatToInt(&intPart, shadow);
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
            if (level->fadeTime < 1.0f) {
                level->fadeTime += 0.033333335f;
                if (level->fadeTime > 1.0f) {
                    level->fadeTime = 1.0f;
                }
            }

            if (level->flags & LEVEL_FLAG_SPEED_BOOSTED) {
                SetLevelFadeColor(level, 1.0f, 0.0f);
            } else {
                SetLevelFadeColor(level, 0.0f, 1.0f);
            }
        } else {
            if (level->fadeTime > 0.0f) {
                level->fadeTime -= 0.033333335f;
                if (level->fadeTime < 0.0f) {
                    level->fadeTime = 0.0f;
                }
            }
        }

        {
            s32 packed;

            if (level->fadeTime > 0.0f) {
                f32 in4[4];
                f32 out4[4];
                s32 quantized;

                in4[0] = 1.0f;
                in4[1] = 1.0f;
                in4[2] = 1.0f;
                in4[3] = 1.0f;
                LerpScreenFadeOverlay(out4, in4, level->fadeColor, level->fadeTime);

                QuantizeColor4f((u8 *) &quantized, out4);
                packed = quantized;
            } else {
                packed = -1;
            }

            DrawChampionTrailMarkerDecal(level->aimTrail, &level->aimFrom, &level->sweep.landing, &level->sweep.landingNormal, packed, 1.0f);
        }
        DrawChampionAimRibbon(&level->sweep, (level->flags >> 1) & 1);
    }

    DrawCameraTargetBillboard(ctx, g_scene);
    SetScreenRenderState();
    DrawChampionOverlay(ctx);
    DrawStickWigglePrompt();
    DrawTimingCountdown();

    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, FALSE);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, FALSE);

    if (level->subState == LEVEL_PHASE_PICWICK_MENU) {
        DrawLevelPicwickMenu(&level->picwickMenu);
        SetScreenRenderState();
    }

    DrawActiveWidgetRecords();
    DrawStrokePlayPopupRecords();
    if (g_strokePlayRamp > 0.0f) {
        DrawStrokePlayOverlayPanel(g_strokePlayRamp);
    }

    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, TRUE);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, TRUE);

    if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
        DrawScreenFadeOverlay(&g_screenFadeOverlay);
    }

    if (level->messageShown != 0) {
        DrawFormattedLevelMessage(level->messageParam, level->messageArg);
        DrawIndexedLevelBox(level->messageKind >= 3, level->messageArg);
    }

    RestoreRenderState();
    FinishFrameCopy();
}

/**
 * @note Address: 0x80093C88
 * @note Size: 0xD8
 * @note Match: 100%
 *
 * `g_strokePlayPhaseHandlers[7]`, stroke play's Picwick menu phase. With a pad it just
 * runs UpdateLevelPicwickMenu. Without one it runs it on a zeroed pad
 * that the throw kind (`g_strokePlayThrowKind`) presses for it: kind 15 presses
 * 0x100 and 16 presses 0x200, both resetting the kind, kind 14 only resets
 * it, and kind 17 resets it and ends the phase with 1 without running the
 * update.
 */
s32 AutoAdvanceStrokePlayPicwickMenu(LevelData *ctx, PadSlot *pad, f32 dt) {
    PadSlot fakePad;

    if (pad != NULL) {
        UpdateLevelPicwickMenu(ctx, pad, dt);
    } else {
        memset(&fakePad, 0, sizeof(PadSlot));
        switch (g_strokePlayThrowKind) {
        case 14:
            g_strokePlayThrowKind = 0;
            break;
        case 15:
            fakePad.trg = 0x100;
            g_strokePlayThrowKind = 0;
            break;
        case 16:
            fakePad.trg = 0x200;
            g_strokePlayThrowKind = 0;
            break;
        case 17:
            g_strokePlayThrowKind = 0;
            return LEVEL_PHASE_AIM;
        }
        UpdateLevelPicwickMenu(ctx, &fakePad, dt);
    }
    return LEVEL_PHASE_STAY;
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
        red = &g_strokePlaySlotColors[slot].r;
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
 * @note Address: 0x80092EF0
 * @note Size: 0xD98
 * @note Match: 100%
 * @note The locals' declaration order (here and in TintSlotMarker), the
 *       slot colour read through byte pointers, and FitShotToTarget's
 *       retry flag living here (`done`) set the virtual register numbers,
 *       so every value colours as in retail.
 *
 * `g_strokePlayPhaseHandlers[0]`, stroke play's turn setup, twin of attract mode's
 * SetupBallisticPowerTurnState. Does nothing while no throw is pending
 * (`g_strokePlayThrowKind` 0). On its first call it ends the previous turn
 * (restoring the frog's saved pose, counting the turn and picking the next
 * unfinished player), flags the other players' actors as hidden, points the
 * scene view at the active player and works out the launch: scripted tee
 * spots and facings for the throw kinds 1, 2, 9, 19 and 20, then the
 * launch speed by CalcProjectileSpeed, scaled by the player's power level and
 * lowered until the throw reaches the target without hitting the ground.
 * Afterwards, while the active player's pad is live, the pad stick steers
 * the frog.
 */
s32 SetupStrokePlayTurnState(LevelData *level, PadSlot *pad, f32 dt) {
    Actor *anim;
    PlayerState *rec;
    Scene *scene = g_scene;
    LevelData *lv = (LevelData *) level;

    switch (g_strokePlayThrowKind) {
    case 0:
        return LEVEL_PHASE_STAY;
    }

    if (lv->phaseStep == 0) {
        FREE_IF_USED(level->snapshots);
        if (lv->finishedCount == lv->playerCount) {
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = GAME_STATE_SCORECARD;
            return LEVEL_PHASE_STAY;
        }

        if (lv->flags & (LEVEL_FLAG_FIRST_TURN | LEVEL_FLAG_TURN_ENDED)) {
            SetTextBannerAnim(level->banner, 0, 0);
            level->overlayMode = 6;
            level->turnIntroTime = 0.0f;

            if (lv->flags & LEVEL_FLAG_SHOT_LOST) {
                Actor *frog = lv->playerStates[lv->activePlayer].frog;

                frog->pos = level->swingStartPos;
                frog->rot[0] = level->swingStartRot[0];
                frog->rot[1] = level->swingStartRot[1];
                frog->rot[2] = level->swingStartRot[2];
                TurnPlayerTowardTarget(lv, lv->activePlayer);
            }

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
                PlayerState *slotRec = &lv->playerStates[lv->activePlayer];
                s32 item;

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
            PlayerState *cur = lv->playerStates;
            s32 active;
            s32 i;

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
            Actor *child1;
            SceneView *view;
            f32 height;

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

            switch (g_strokePlayThrowKind) {
            case 1:
                SetStrokePlayScriptedShot(level, anim, &height, 20.93628f, 14.90487f, 0.882194f, 0.470887f, -0.882194f);
                break;
            case 2:
                SetStrokePlayScriptedShot(level, anim, &height, 21.9937f, 16.4121f, 0.851773f, 0.523911f, -0.851773f);
                break;
            case 9:
                SetStrokePlayScriptedShot(level, anim, &height, 36.2648f, 22.680637f, 0.995752f, -0.092077f, -0.995752f);
                break;
            case 19:
                SetStrokePlayScriptedShot(level, anim, &height, 12.355512f, 19.747566f, 0.382463f, 0.923971f, -0.382463f);
                break;
            case 20:
                SetStrokePlayScriptedShot(level, anim, &height, 17.724463f, 11.477806f, 0.941591f, 0.336759f, -0.941591f);
                break;
            }

            level->aimDir.x = anim->rot[2].x;
            level->aimDir.y = 0.0f;
            level->aimDir.z = anim->rot[2].z;
            NormalizeVec3(&level->aimDir);
            ScaleVec(&level->sweep.extraAccel, &level->windDir, 0.5f * level->windSpeed);

            level->sweep.gravityScale = ((RenderSlotExtraData *) anim->extraData)->scale;
            level->sweep.angle = -0.7853982f;
            level->sweep.speed = BaseShotSpeed(level, rec);
            level->sweep.speed *= g_launchSpeedScales[rec->preset.color];
            if (level->activeItem == ITEM_FROCKET) {
                level->sweep.speed *= 1.3f;
            }
            level->sweep.maxSpeed = level->sweep.speed;

            switch (g_strokePlayThrowKind) {
            case 1:
                level->sweep.speed = 5.358029f;
                break;
            case 2:
                level->sweep.speed = 4.0f;
                break;
            case 9:
                level->sweep.speed = 5.324727f;
                break;
            case 19:
                level->sweep.speed = 4.56843f;
                break;
            case 20:
                level->sweep.speed = 4.495688f;
                break;
            }

            level->aimCharge = 0.0f;
            level->sweep.windScale = rec->preset.params[3];
            {
                f32 dist;
                s32 done;
                u8 *teePos;

                dist = DistanceXZBetween(&level->aimFrom, &level->aimTarget);
                if (dist < 2.0f) {
                    lv->flags |= LEVEL_FLAG_WHIFF;
                } else {
                    lv->flags &= ~LEVEL_FLAG_WHIFF;
                }

                teePos = (u8 *) &level->sweep.landing;
                FitShotToTarget(level, dist, teePos, &done);
            }

            if (level->sweep.path != NULL) {
                FreeIndexedElementArray(level->sweep.path);
                level->sweep.path = NULL;
            }
            level->player = NULL;
            lv->phaseStep += 1;
        }
    }

    if (pad == NULL || level->prevSubState != LEVEL_PHASE_AIM || (pad->trg & PAD_BUTTON_A)) {
        return LEVEL_PHASE_AIM;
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
    return LEVEL_PHASE_STAY;
}

/**
 * @note Address: 0x80092000
 * @note Size: 0xEF0
 * @note Match: 100%
 *
 * `g_strokePlayPhaseHandlers[1]`, stroke play's aim phase and the twin of attract mode's
 * SetupAimTurnState (game/AttractMode.c). `g_strokePlayThrowKind` is the
 * throw the phase is demonstrating (kinds 4, 10 to 13 and 18 inject fake pad
 * input for the tutorial throws); with none (0) the phase does nothing.
 * The first call poses the frog's parts for aiming, sets up the aim and
 * the scene view (view 0, then a copy in slot 2) and previews the throw.
 * Then, by the kind: 0 with no pad just times out after 3 seconds (2); 1, 6,
 * 7, 19, 20 and 21 time out after 1 second; 14 shows the Picwick menu
 * screen and ends the phase with 7; 17 resets the kind; every other kind and
 * a pad go on to the shared tail. The tail applies the (real or injected) pad
 * to the aim, refreshes the target lock and the frog's parts, and handles
 * the buttons: 0x200 cancels (returning to the aim camera), 0x800 swaps to the
 * overview, 0x100 to the throw view, 0x400 beeps; the stick pans the
 * camera.
 */
s32 SetupStrokePlayAimTurnState(LevelData *level, PadSlot *pad, f32 dt) {
    LevelData *lv = (LevelData *) level;
    Scene *scene = g_scene;
    PlayerState *rec = &level->playerStates[level->activePlayer];
    SceneView *view;
    u8 resolve = 0;

    switch (g_strokePlayThrowKind) {
    case 0:
        return LEVEL_PHASE_STAY;
    }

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
        switch (g_strokePlayThrowKind) {
        case 9:
        case 2:
            g_strokePlayThrowKind = 0;
            return LEVEL_PHASE_STAY;
        }
    }

    switch (g_strokePlayThrowKind) {
    case 0:
        if (pad == NULL) {
            level->phaseTime += dt;
            if (level->phaseTime > 3.0f) {
                return LEVEL_PHASE_POWER;
            }
            return LEVEL_PHASE_STAY;
        }
        break;
    case 1:
    case 6:
    case 7:
    case 19:
    case 20:
    case 21:
        level->phaseTime += dt;
        if (level->phaseTime > 1.0f) {
            return LEVEL_PHASE_POWER;
        }
        return LEVEL_PHASE_STAY;

    case 14:
        StartLevelPicwickMenu(&level->picwickMenu);
        return LEVEL_PHASE_PICWICK_MENU;

    case 17:
        g_strokePlayThrowKind = 0;
        return LEVEL_PHASE_STAY;
    }

    {
        PadSlot buf;

        view = scene->activeView;

        switch (g_strokePlayThrowKind) {
        case 3:
            if (view != &scene->views[1]) {
                if (view == &scene->views[0]) {
                    CopySceneSlotView(scene, 2, 0);
                    StartArcChaseCamera(ActivateSceneView(scene, 2), &level->sweep, 0);
                }
                view = ActivateSceneView(scene, 1);
                StartSceneViewOverhead(view, &level->sweep.landing, &level->aimDir, level->landingViewHeight);
                lv->flags &= ~LEVEL_FLAG_SHOT_HUD;
            }
            g_strokePlayThrowKind = 0;
            break;

        case 4:
            memset(&buf, 0, sizeof(PadSlot));
            resolve = 1;
            if (lv->playerStates[lv->activePlayer].controlScheme == 1) {
                switch (g_strokePlayAngleVariant) {
                case 0:
                    buf.prevSubstickX = PAD_STICK_THRESHOLD;
                    break;
                case 1:
                    buf.prevSubstickY = -PAD_STICK_THRESHOLD;
                    break;
                case 2:
                    buf.prevSubstickX = -0x28;
                    break;
                case 3:
                    buf.prevSubstickY = 0x28;
                    break;
                default:
                    g_strokePlayThrowKind = 0;
                    break;
                }
            } else {
                switch (g_strokePlayAngleVariant) {
                case 0:
                    buf.prevStickX = PAD_STICK_THRESHOLD;
                    break;
                case 1:
                    buf.prevStickY = -PAD_STICK_THRESHOLD;
                    break;
                case 2:
                    buf.prevStickX = -0x28;
                    break;
                case 3:
                    buf.prevStickY = 0x28;
                    break;
                default:
                    g_strokePlayThrowKind = 0;
                    break;
                }
            }
            g_strokePlayPhaseTime += dt;
            if (g_strokePlayPhaseTime >= 1.3f) {
                g_strokePlayPhaseTime -= 1.3f;
                g_strokePlayAngleVariant += 1;
            }
            break;

        case 5:
            view = ActivateSceneView(scene, 2);
            StartArcChaseCamera(view, &level->sweep, 1);
            SetArcChaseGoals(view, &level->sweep);
            g_strokePlayThrowKind = 0;
            break;

        case 10:
            memset(&buf, 0, sizeof(PadSlot));
            resolve = 1;
            buf.held = 8;
            g_strokePlayPhaseTime += dt;
            if (g_strokePlayPhaseTime >= 2.5f) {
                g_strokePlayThrowKind = 0;
                g_strokePlayPhaseTime -= 2.5f;
            }
            break;
        case 11:
            memset(&buf, 0, sizeof(PadSlot));
            resolve = 1;
            buf.held = 4;
            g_strokePlayPhaseTime += dt;
            if (g_strokePlayPhaseTime >= 2.5f) {
                g_strokePlayThrowKind = 0;
                g_strokePlayPhaseTime -= 2.5f;
            }
            break;
        case 12:
            memset(&buf, 0, sizeof(PadSlot));
            resolve = 1;
            buf.held = 2;
            g_strokePlayPhaseTime += dt;
            if (g_strokePlayPhaseTime >= 2.5f) {
                g_strokePlayThrowKind = 0;
                g_strokePlayPhaseTime -= 2.5f;
            }
            break;
        case 18:
            memset(&buf, 0, sizeof(PadSlot));
            resolve = 1;
            buf.held = 2;
            g_strokePlayPhaseTime += dt;
            if (g_strokePlayPhaseTime >= 8.0f) {
                g_strokePlayThrowKind = 0;
                g_strokePlayPhaseTime -= 8.0f;
            }
            break;
        case 13:
            memset(&buf, 0, sizeof(PadSlot));
            resolve = 1;
            buf.held = 1;
            g_strokePlayPhaseTime += dt;
            if (g_strokePlayPhaseTime >= 8.0f) {
                g_strokePlayThrowKind = 0;
                g_strokePlayPhaseTime -= 8.0f;
            }
            break;
        }

        if (resolve) {
            ApplyStrokePlayAimInput(level, view, &buf, dt);
            level->aimDistance = DistanceBetween(&level->sweep.landing, &lv->playerStates[lv->activePlayer].frog->pos);
            UpdateAimTargetLock(level, 4.0f, 2.0f);
            SettleAimParts(rec);
        }

        if (pad == NULL) {
            return LEVEL_PHASE_STAY;
        }

        {
            u32 mask = pad->trg;
            u8 scheme = lv->playerStates[lv->activePlayer].controlScheme;
            s32 dx;
            s32 dy;

            if (scheme == 2) {
                if (mask & PAD_TRIGGER_L) {
                    mask |= PAD_BUTTON_A;
                }
                if (mask & PAD_TRIGGER_R) {
                    mask |= PAD_BUTTON_B;
                }
            }
            if (scheme == 1) {
                dx = pad->prevStickX;
                dy = pad->prevStickY;
            } else {
                dx = pad->prevSubstickX;
                dy = pad->prevSubstickY;
            }

            if (mask & PAD_BUTTON_B) {
                if (view == &scene->views[1]) {
                    goto backToAim;
                }
            } else if (mask & PAD_BUTTON_Y) {
                if (view != &scene->views[1]) {
                    if (view == &scene->views[0]) {
                        CopySceneSlotView(scene, 2, 0);
                        StartArcChaseCamera(ActivateSceneView(scene, 2), &level->sweep, 0);
                    }
                    view = ActivateSceneView(scene, 1);
                    StartSceneViewOverhead(view, &level->sweep.landing, &level->aimDir, level->landingViewHeight);
                    PlayUISound(SFX_OVERHEAD_VIEW);
                    lv->flags &= ~LEVEL_FLAG_SHOT_HUD;
                } else {
                    goto backToAim;
                }
            } else if (mask & PAD_BUTTON_A) {
                if (view != &scene->views[0]) {
                backToAim:
                    view = ActivateSceneView(scene, 0);
                    OrbitSceneViewCamera(view, &level->aimDir, 0);
                    memcpy(&scene->views[2], view, sizeof(SceneView));
                    SlideShotHud(&level->shot, 1);
                    lv->flags |= LEVEL_FLAG_SHOT_HUD;
                } else {
                    return LEVEL_PHASE_POWER;
                }
            } else if (mask & PAD_BUTTON_X) {
                PlayUISound(SFX_MENU_NOT_ALLOWED);
            }

            if (view == &scene->views[0] && (dx != 0 || dy != 0)) {
                memcpy(&scene->views[2], view, sizeof(SceneView));
                view = ActivateSceneView(scene, 2);
                StartArcChaseCamera(view, &level->sweep, 0);
                SetArcChaseGoals(view, &level->sweep);
                SlideShotHud(&level->shot, 0);
            }

            if (view->status == SCENE_VIEW_SPRING_FOLLOW) {
                if (dy != 0) {
                    view->arcProgress += 2.0f * (dy * dt) / 74.0f;
                    if (view->arcProgress > 1.0f) {
                        view->arcProgress = 1.0f;
                    }
                    if (view->arcProgress < 0.0f) {
                        view->arcProgress = 0.0f;
                    }
                    SetArcChaseGoals(view, &level->sweep);
                }
            } else {
                Vec vec;
                BOOL anyTilt = FALSE;

                vec.x = 0.0f;
                vec.y = 0.0f;
                vec.z = 0.0f;

                /* Pan the camera along its up and right axes by the stick delta. */
                if (dy != 0) {
                    ScaleAddVec(&vec, &view->camera.up, (2.0f * (10.0f * (dy * dt))) / 74.0f, &vec);
                    anyTilt = TRUE;
                }
                if (dx != 0) {
                    ScaleAddVec(&vec, &view->camera.right, (2.0f * (10.0f * (dx * dt))) / 74.0f, &vec);
                    anyTilt = TRUE;
                }
                if (anyTilt) {
                    Vec out2;

                    AddVecInPlace(&vec, &view->camera.eye);
                    if (GetSkyDomePosition(&out2) != 0) {
                        if (DistanceBetween(&vec, &out2) < 100.0f) {
                            view->camera.eye = vec;
                        }
                    } else {
                        view->camera.eye = vec;
                    }
                }
            }

            ApplyStrokePlayAimInput(level, view, pad, dt);
            level->aimDistance = DistanceBetween(&level->sweep.landing, &lv->playerStates[lv->activePlayer].frog->pos);
            UpdateAimTargetLock(level, 4.0f, 2.0f);
            SettleAimParts(rec);
        }
        return LEVEL_PHASE_STAY;
    }
}

/**
 * @note Address: 0x80091E3C
 * @note Size: 0x1C4
 * @note Match: 100%
 *
 * `g_strokePlayPhaseHandlers[2]`, stroke play's POWER phase: the same state as
 * UpdateChampionPowerPhase and attract mode's UpdateAttractModePowerPhase. The first call
 * arms the oscillating power meter (LevelData.shot) (see
 * StartShotMeterCharge) and picks the random level the
 * steering-less path stops it at.
 *
 * With no pad the meter stops by itself once it passes the level for the
 * current throw kind (`g_strokePlayThrowKind`), which is a little under 1.0 for most
 * kinds, and the phase ends with 3. With a pad it ends with 1 on the cancel
 * bit and with 3 on the confirm bit, which freezes the meter and records its
 * value in `g_strokePlayFrozenPower`; holding the 0x40 button while confirming snaps the
 * meter to the full 1.0 first. Pads whose player uses control scheme 2
 * confirm and cancel with the 0x40 and 0x20 buttons. Throw kind 6 has no
 * meter and leaves the phase running (-1).
 */
s32 UpdateStrokePlayPowerPhase(LevelData *level, PadSlot *pad, f32 dt) {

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

    if (g_strokePlayThrowKind != 6) {
        if (pad == NULL) {
            f32 target;

            switch (g_strokePlayThrowKind) {
            case 1:
                target = 0.970879f;
                break;
            case 7:
                target = 1.0f;
                break;
            case 21:
                target = 0.9f;
                break;
            case 19:
                target = 1.0f;
                break;
            case 20:
                target = 1.0f;
                break;
            default:
                target = 0.99f;
                break;
            }
            if (level->shot.power > (target - 0.02f)) {
                level->shot.power = target;
                LockShotMeterPower(&level->shot);
                return LEVEL_PHASE_STRIKE;
            }
        } else {
            u32 mask = pad->trg;

            if (level->playerStates[level->activePlayer].controlScheme == 2) {
                if (mask & PAD_TRIGGER_L) {
                    mask |= PAD_BUTTON_A;
                }
                if (mask & PAD_TRIGGER_R) {
                    mask |= PAD_BUTTON_B;
                }
            }
            if (mask & PAD_BUTTON_B) {
                return LEVEL_PHASE_AIM;
            }
            if (mask & PAD_BUTTON_A) {
                LockShotMeterPower(&level->shot);
                if (pad->held & PAD_TRIGGER_L) {
                    level->shot.power = 1.0f;
                }
                g_strokePlayFrozenPower = level->shot.power;
                return LEVEL_PHASE_STRIKE;
            }
        }
    }

    return LEVEL_PHASE_STAY;
}

/**
 * @note Address: 0x80091460
 * @note Size: 0x9DC
 * @note Match: 100%
 *
 * `g_strokePlayPhaseHandlers[3]`, stroke play's twin of attract mode's
 * DispatchAttractModeAimReaction: the per-frame reaction to where the
 * thrown frog (`anim`) is. On its first call it saves the frog's position and
 * basis at `ctx+0x780`, picks a reaction kind (a sweep launch, a random lob,
 * or an unscaled sweep, by the throw's flags and power) and sets the frog's
 * parts to it. Every call then measures the distance to the aim target,
 * ends the phase (4) once the result banner has had its time, and reacts to
 * the frog's state (`anim->extraData[0x7A]`, 31 of them) by steering the scene
 * view camera: follow it, rebound after it, rank its position, or swing the
 * view around it.
 */
s32 DispatchStrokePlayAimReaction(LevelData *level, PadSlot *pad, f32 dt) {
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
        ((u16 *) anim->extraData)[0x114 / 2] = 0;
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
                return LEVEL_PHASE_NEXT_TURN;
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
                if (actor->goalDistance > 1.75f) {
                    actor->goalDistance -= 0.1f;
                }
                if (actor->goalPitch > -0.7853982f) {
                    actor->goalPitch -= 0.017453292f;
                }

                {
                    f32 dot;

                    dir.x = anim->rot[2].x;
                    dir.y = 0.0f;
                    dir.z = anim->rot[2].z;
                    NormalizeVec3(&dir);
                    if (ComputeNormalizedXZDelta(&delta, &anim->pos, &actor->camera.eye) <= 1e-07f) {
                        AddVec(&actor->camera.eye, &dir, &anim->pos);
                    } else {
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
                child1->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
                childB->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
                if (rec->parts[1] != NULL) {
                    rec->parts[1]->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
                }
                if (rec->parts[2] != NULL) {
                    rec->parts[2]->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
                }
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
            return LEVEL_PHASE_NEXT_TURN;
        }
    }

    return LEVEL_PHASE_STAY;
}

/**
 * @note Address: 0x80091080
 * @note Size: 0x3E0
 * @note Match: 100%
 *
 * `g_strokePlayPhaseHandlers[4]`, stroke play's "advance to the next turn" phase: the twin
 * of AdvanceChampionTurn. It advances on any pad press, on the 0x800 flag
 * of `ctx->4`, or once `ctx[2]` has counted past 0x5A frames.
 *
 * On advance it drops the player's pending throw from the outcome list,
 * re-flags the player's actor, clears the active item, bumps the player's
 * turn counter and, when that reaches 8 with the player idle, appends the
 * player to the finished list at `g_levelData+0x10`. It then turns the
 * player's frog and its attached parts toward the target (the same turn
 * AimPlayerAtTarget makes), resets the throw kind and returns 0.
 */
s32 AdvanceStrokePlayTurn(LevelData *levelData, PadSlot *pad, f32 dt) {
    PlayerState *rec = &levelData->playerStates[levelData->activePlayer]; /* the +0x14 sub-record, as in AdvanceChampionTurn */

    if ((pad != NULL && pad->trg != 0) || (levelData->flags & LEVEL_FLAG_FORCE_ADVANCE) || (levelData->phaseStep = (levelData->phaseStep + 1)) > 0x5A) {
        s32 count = rec->usedItemSlot;

        if (count != 0) {
            if (count == 6) {
                rec->usedPendingItem = 0;
            } else {
                s32 i;
                for (i = count - 1; i < 4; i++) {
                    rec->stockedItems[i] = rec->stockedItems[i + 1];
                }
                rec->stockedItems[4] = 0;
            }
            rec->usedItemSlot = 0;
        }

        levelData->itemIcon->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
        levelData->activeItem = -1;

        {
            if ((rec->strokeCount = rec->strokeCount + 1) >= 8 && rec->finished == 0) {
                LevelData *level = (LevelData *)g_levelData;

                level->finishOrder[level->finishedCount] = level->activePlayer;
                level->playerStates[level->activePlayer].finished = TRUE;
                level->finishedCount++;
            }
        }

        TurnPlayerTowardTarget(levelData, levelData->activePlayer);

        levelData->flags |= LEVEL_FLAG_TURN_ENDED;
        g_strokePlayThrowKind = 0;
        return LEVEL_PHASE_TURN_SETUP;
    }

    return LEVEL_PHASE_STAY;
}

/**
 * @note Address: 0x800907C0
 * @note Size: 0x8C0
 * @note Match: 100%
 *
 * Stroke play's per-frame aim input, called by SetupStrokePlayAimTurnState with the
 * player's pad (or a scripted pad record) and the scene view. The active
 * player's control scheme picks the input: the stick (scheme 0: main stick,
 * or the D-pad bits when bit 0x40 is held; scheme 1: C-stick, or its bits
 * with 0x20; scheme 2: main stick) turns the aim and changes the power,
 * ramping up the longer it's held (ctx+0x388); bits 8/4 lower/raise the
 * pitch within -85 to -10 degrees and bits 1/2 change the curve (ctx+0x38C,
 * capped by the player's limit), each with a click sound when first
 * pressed. If anything changed, the new shot is traced on a copy of the
 * shot setup and kept only if the trace succeeds; a turn also re-aims the
 * player's actor, its aim markers and the camera.
 *
 * The same code as Champion mode's ApplyChampionAimInput with stroke play's own
 * constants.
 */
void ApplyStrokePlayAimInput(LevelData *levelData, SceneView *view, PadSlot *pad, f32 dt) {
    f32 dist;
    f32 powerDelta;
    f32 turnDelta;
    f32 pitchDelta;
    f32 curve;
    f32 maxPower;
    BOOL changed = FALSE;
    LevelData *level = levelData;
    u32 held;
    s32 buttons;
    Vec stick;
    f32 tilt;

    powerDelta = turnDelta = pitchDelta = 0.0f;
    view->orbitFlags &= ~SCENE_VIEW_ORBIT_CLOSING_IN;
    held = pad->held;
    buttons = held & ~(PAD_SYNTH_STICK_UP | PAD_SYNTH_STICK_DOWN | PAD_SYNTH_STICK_LEFT | PAD_SYNTH_STICK_RIGHT);

    switch (level->playerStates[levelData->activePlayer].controlScheme) {
    case CONTROLLER_LAYOUT_A:
        if (buttons & PAD_TRIGGER_L) {
            if (held & PAD_SYNTH_STICK_UP) {
                buttons |= PAD_BUTTON_UP;
            }
            if (held & PAD_SYNTH_STICK_DOWN) {
                buttons |= PAD_BUTTON_DOWN;
            }
            if (held & PAD_SYNTH_STICK_LEFT) {
                buttons |= PAD_BUTTON_LEFT;
            }
            if (held & PAD_SYNTH_STICK_RIGHT) {
                buttons |= PAD_BUTTON_RIGHT;
            }
            stick.x = 0.0f;
            stick.y = 0.0f;
            stick.z = 0.0f;
        } else {
            stick.x = pad->prevStickX / 74.0f;
            stick.y = pitchDelta;
            stick.z = pad->prevStickY / 74.0f;
        }
        break;
    case CONTROLLER_LAYOUT_B:
        if (buttons & PAD_TRIGGER_R) {
            if (held & PAD_SYNTH_SUBSTICK_UP) {
                buttons |= PAD_BUTTON_UP;
            }
            if (held & PAD_SYNTH_SUBSTICK_DOWN) {
                buttons |= PAD_BUTTON_DOWN;
            }
            if (held & PAD_SYNTH_SUBSTICK_LEFT) {
                buttons |= PAD_BUTTON_LEFT;
            }
            if (held & PAD_SYNTH_SUBSTICK_RIGHT) {
                buttons |= PAD_BUTTON_RIGHT;
            }
            stick.x = 0.0f;
            stick.y = 0.0f;
            stick.z = 0.0f;
        } else {
            stick.x = pad->prevSubstickX / 74.0f;
            stick.y = pitchDelta;
            stick.z = pad->prevSubstickY / 74.0f;
        }
        break;
    case CONTROLLER_LAYOUT_C:
        stick.x = pad->prevStickX / 74.0f;
        stick.y = pitchDelta;
        stick.z = pad->prevStickY / 74.0f;
        break;
    }

    tilt = ComputeDistance3D(&stick.x);
    if (tilt > 0.0f) {
        MotionSweep *shot = &levelData->sweep;
        f32 rate;
        f32 power;

        if (levelData->aimCharge < 1.0f) {
            levelData->aimCharge = 2.0f * (0.25f * tilt * dt) + levelData->aimCharge;
            if (levelData->aimCharge > 1.0f) {
                levelData->aimCharge = 1.0f;
            }
        }
        rate = levelData->aimCharge * dt;
        maxPower = shot->maxSpeed;
        powerDelta = 2.0f * (0.5f * (rate * stick.z)) + (power = shot->speed);
        if (powerDelta >= maxPower) {
            if (power <= maxPower) {
                shot->speed = maxPower;
                powerDelta = 0.0f;
            } else if (powerDelta >= power) {
                powerDelta = 0.0f;
            } else {
                powerDelta -= power;
            }
        } else if (powerDelta < 1.0f) {
            powerDelta = 1.0f - power;
        } else {
            powerDelta -= power;
        }
        turnDelta = 2.0f * (3.1415927f * (rate * stick.x) / 8.0f);
        if (fabsf(powerDelta) > kFloatEpsilon || fabsf(turnDelta) > kFloatEpsilon) {
            changed = TRUE;
        }
    } else {
        levelData->aimCharge = 0.0f;
    }

    if (buttons & (PAD_BUTTON_DOWN | PAD_BUTTON_UP)) {
        f32 delta = 0.0f;

        if (buttons & PAD_BUTTON_UP) {
            delta = -((2.0f * (0.06981317f * dt)) - delta);
        }
        if (buttons & PAD_BUTTON_DOWN) {
            delta += 2.0f * (0.06981317f * dt);
        }
        if (0.0f != delta) {
            pitchDelta = delta;
            delta += levelData->sweep.angle;
            if (delta < -1.4835298f || delta > -0.17453294f) {
                pitchDelta = 0.0f;
            }
            if (fabsf(pitchDelta) > kFloatEpsilon) {
                changed = TRUE;
            }
        }
        if (buttons & PAD_BUTTON_UP) {
            if (!(levelData->aimKeysHeld & AIM_KEY_UP_HELD)) {
                levelData->aimKeysHeld |= AIM_KEY_UP_HELD;
                PlayUISound(SFX_AIM_UP_DOWN);
            }
        } else {
            levelData->aimKeysHeld &= ~AIM_KEY_UP_HELD;
        }
        if (buttons & PAD_BUTTON_DOWN) {
            if (!(levelData->aimKeysHeld & AIM_KEY_DOWN_HELD)) {
                levelData->aimKeysHeld |= AIM_KEY_DOWN_HELD;
                PlayUISound(SFX_AIM_UP_DOWN);
            }
        } else {
            levelData->aimKeysHeld &= ~AIM_KEY_DOWN_HELD;
        }
    } else {
        levelData->aimKeysHeld &= ~(AIM_KEY_DOWN_HELD | AIM_KEY_UP_HELD);
    }

    if (buttons & (PAD_BUTTON_LEFT | PAD_BUTTON_RIGHT)) {
        f32 delta = 0.0f;

        if (buttons & PAD_BUTTON_LEFT) {
            delta = -((0.2f * dt) - delta);
        }
        if (buttons & PAD_BUTTON_RIGHT) {
            delta += 0.2f * dt;
        }
        if (0.0f != delta) {
            f32 limit = level->playerStates[levelData->activePlayer].stats.aimCap;
            s32 activeItem;
            f32 newCurve;

            if (g_levelData->flags & LEVEL_FLAG_ITEM_HIDDEN) {
                activeItem = -1;
            } else {
                activeItem = g_levelData->activeItem;
            }
            if (activeItem == ITEM_WING) {
                limit = 1.5f;
            }
            curve = levelData->sweep.sideAccel;
            newCurve = curve + delta;
            if (newCurve > limit) {
                newCurve = limit;
            } else if (newCurve < -limit) {
                newCurve = -limit;
            }
            if (newCurve != curve) {
                levelData->sweep.sideAccel = newCurve;
                changed = TRUE;
            }
        }
        if (buttons & PAD_BUTTON_LEFT) {
            if (!(levelData->aimKeysHeld & AIM_KEY_LEFT_HELD)) {
                levelData->aimKeysHeld |= AIM_KEY_LEFT_HELD;
                PlayUISound(SFX_AIM_LEFT_RIGHT);
            }
        } else {
            levelData->aimKeysHeld &= ~AIM_KEY_LEFT_HELD;
        }
        if (buttons & PAD_BUTTON_RIGHT) {
            if (!(levelData->aimKeysHeld & AIM_KEY_RIGHT_HELD)) {
                levelData->aimKeysHeld |= AIM_KEY_RIGHT_HELD;
                PlayUISound(SFX_AIM_LEFT_RIGHT);
            }
        } else {
            levelData->aimKeysHeld &= ~AIM_KEY_RIGHT_HELD;
        }
    } else {
        levelData->aimKeysHeld &= ~(AIM_KEY_RIGHT_HELD | AIM_KEY_LEFT_HELD);
    }

    if (changed) {
        MotionSweep trial = levelData->sweep;
        AlignedMtx44 turn;

        trial.angle += pitchDelta;
        trial.speed += powerDelta;
        if (0.0f != turnDelta) {
            AxisAngleToMtx44(turn.m, &g_unitAxes[1], turnDelta);
            RotatePoint(&trial.anchor, &trial.anchor, turn.m);
            NormalizeVec3(&trial.anchor);
        }
        if (SimulateProjectileLanding(&trial, &trial.landing, 1) != 0) {
            levelData->sweep = trial;
            CollectSweepHits(&levelData->sweep);
            if (fabsf(turnDelta) > kFloatEpsilon) {
                PlayerState *rec = &level->playerStates[levelData->activePlayer];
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
                    dist = -ComputeDistance3D(&away.x);
                    ScaleAddVec(&view->anchorEye, &actor->rot[2], dist, &actor->pos);
                    view->anchorEye.y = height;
                    break;
                }
                case 1: {
                    Vec away;

                    SubVec(&away, &view->camera.eye, &actor->pos);
                    dist = -ComputeDistance3D(&away.x);
                    ScaleAddVec(&view->eyeGoal, &actor->rot[2], dist, &actor->pos);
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
 * before its apex is flattened by ten degrees and solved again. `*done` is
 * the retry flag: set at the start of each attempt, cleared when the arc is
 * blocked. */
static void FitShotToTarget(LevelData *level, f32 dist, u8 *teePos, s32 *done) {
    for (;;) {
        *done = 1;

        if (CalcProjectileRange(level->sweep.speed, level->sweep.angle, level->sweep.gravityScale) > dist) {
            f32 sinV;
            f32 cosV;
            f32 dz;
            f32 gate;

            dz = level->aimTarget.y - level->aimFrom.y;
            SinCosPoly(&sinV, &cosV, -level->sweep.angle);
            gate = 2.0f * (cosV * (dist * sinV) - cosV * (dz * cosV));
            if (gate > 0.0f) {
                level->sweep.speed = dist * FastSqrt((9.81f * level->sweep.gravityScale) / gate);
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
                        *done = 0;
                        level->sweep.angle -= 0.17453294f;
                    }
                }
            }
        }
        if (*done) {
            break;
        }
    }
}

/* Stroke play's turn of a player's frog and its attached parts toward the aim
 * target (AimPlayerAtTarget makes the same turn). */
static void TurnPlayerTowardTarget(LevelData *level, s32 playerIndex) {
    s32 i;
    Actor *model = level->playerStates[playerIndex].frog;
    Mtx44 look;
    Vec toTarget;
    Vec target;
    f32 dist;

    target.x = level->aimTarget.x;
    target.y = model->pos.y;
    target.z = level->aimTarget.z;
    BuildLookAtMtx44(look, &model->pos, &target, &g_unitAxes[1]);
    SetActorRotFromMtxColumns(model, look);
    SubVec(&toTarget, &level->aimTarget, &model->pos);
    dist = ComputeDistance3D(&toTarget.x);
    level->playerStates[playerIndex].targetDistance = dist;

    model = level->playerStates[playerIndex].parts[0];
    SetActorRotFromMtxColumns(model, look);
    ScaleAddVec(&model->pos, &model->rot[0], -0.5f, &model->pos);
    i = 0;
    while ((model = level->playerStates[playerIndex].parts[i + 1]) != NULL && i < 2) {
        i++;
        SetActorRotFromMtxColumns(model, look);
        ScaleAddVec(&model->pos, &model->rot[0], -0.5f, &model->pos);
    }
}

/**
 * @note Address: 0x800905C0
 * @note Size: 0x200
 * @note Match: 100%
 *
 * Stroke play's scene-load callback (passed to LoadStateScene by its level
 * state). The same code as attract mode's PickAttractModeKinds
 * (game/AttractMode.c): picks the kind/sub-kind pair at
 * `g_levelData+0x2CE`/`+0x2CF` from the transition params' mode0/mode1
 * when either is set (filling in the other so the two differ), otherwise
 * two distinct random values 0-2. Then sets flags 0x20000040 on render slot
 * 3 + sub-kind and on every slot 0-2 other than the sub-kind's.
 */
void PickStrokePlayKinds(void) {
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
 * @note Address: 0x80090420
 * @note Size: 0x1A0
 * @note Match: 100%
 *
 * Stroke play's "Quit?" dialog phase: the same code as attract mode's
 * UpdateAttractModeDialogPhase (game/AttractMode.c) with stroke play's own
 * prompt text and constants, and confirming quit goes to the world hub
 * rather than the front end. On the first call opens the prompt widget
 * and the two-item popup; then, once the popup is answered, tears both
 * down and returns 0 (done), or -1 while it is still open.
 */
s32 UpdateStrokePlayDialogPhase(LevelData *level, PadSlot *pad, f32 dt) {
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
                g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
            }
            return LEVEL_PHASE_TURN_SETUP;
        }
    }

    return LEVEL_PHASE_STAY;
}

/**
 * @note Address: 0x800901FC
 * @note Size: 0x224
 * @note Match: 100%
 *
 * `g_strokePlayPhaseHandlers[6]`, a stroke play phase that frames the active player with
 * a scene view camera: the same code as attract mode's UpdateAttractModeCameraPhase. State 0
 * claims scene view 1, takes the active player's actors off their parents
 * (SetActorReactionKindAndSwitchAnim on each non-NULL one), points the view
 * at the player from the side of `g_actorTable[6]` and moves on to state 2,
 * picking the phase code at `ctx+0x778` by whether round data byte 0xF has
 * reached byte 0xC. State 1 waits for the player's actor to reach its state
 * 8. States 2 and 3 only run the clock at `ctx+0x77C`. Always returns -1.
 */
s32 UpdateStrokePlayCameraPhase(LevelData *level, PadSlot *pad, f32 dt) {
    LevelData *lv = (LevelData *) level;
    void *scene = g_scene;
    s32 state = lv->phaseStep;

    switch (state) {
    case 0: {
        SceneView *obj;
        Actor *target;

        lv->flags |= LEVEL_FLAG_FORCE_ADVANCE | LEVEL_FLAG_TURN_ENDED;
        g_strokePlayCameraStarted = 1;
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

    return LEVEL_PHASE_STAY;
}

/**
 * @note Address: 0x800901D0
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * One-shot "claim" helper: if the byte flag at +2 is still 0, sets it to 1,
 * clears the byte at +0xE, and returns 0xA (claimed); otherwise returns -1
 * (already claimed).
 */
s32 SkipStrokePlayCourseIntro(LevelData *ctx, PadSlot *pad, f32 dt) {

    if (ctx->phaseStep == 0) {
        ctx->phaseStep = 1;
        ctx->activePlayer = 0;
        return LEVEL_PHASE_RESULTS_TRANSITION;
    }
    return LEVEL_PHASE_STAY;
}

static s32 FlyStrokePlayIntroCurve(LevelData *level, SceneView *view);

/**
 * @note Address: 0x8008FE64
 * @note Size: 0x36C
 * @note Match: 100%
 *
 * `g_strokePlayPhaseHandlers[9]`, stroke play's twin of attract mode's
 * UpdateAttractModeTransitionPhase: sets the background tint for the
 * course's planet, aims the camera at the landed throw, waits, then plays
 * the camera curve picked by the course's kind/sub-kind (g_strokePlayZoneEntries)
 * before handing control back. Any player holding a button in 0xF00
 * skips straight to the end.
 */
s32 UpdateStrokePlayTransitionPhase(LevelData *level, PadSlot *pad, f32 dt) {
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
        }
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
                void *entry = table[g_strokePlayZoneEntries[level->startZone][level->aimZone]];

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
        if (FlyStrokePlayIntroCurve(level, view)) {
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
        return LEVEL_PHASE_TURN_SETUP;
    }

    return LEVEL_PHASE_STAY;
}

/* Puts the camera at frame 30 * phaseTime of the level's intro curve
 * (introCurve); nonzero once that frame is past the curve's last key. */
static s32 FlyStrokePlayIntroCurve(LevelData *level, SceneView *view) {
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

#pragma inline_max_size(10000)
/* The speed of a throw at the sweep's angle with the player's power. */
static f32 BaseShotSpeed(LevelData *level, PlayerState *rec) {
    return CalcProjectileSpeed(20.0f * rec->stats.launchSpeedScale, level->sweep.angle, level->sweep.gravityScale);
}
#pragma inline_max_size reset
