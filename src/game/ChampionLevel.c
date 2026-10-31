#include <dolphin/types.h>
#include <dolphin/pad.h>
#include <dolphin/mtx.h>

#include "game/Planet.h"
#include "game/CharacterStats.h"
#include "game/LocalizedText.h"
#include "game/main.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/GameSystem.h"
#include "game/ScreenFadeOverlay.h"
#include "game/ScreenFade.h"
#include "game/ChampionLevel.h"
#include "game/FrontEnd.h"
#include "game/GetSoundMode.h"
#include "game/Color4f.h"
#include "game/ShapeSkinning.h"
#include "game/Actor.h"
#include "game/Vec3Math.h"
#include "game/AimTurnHelpers.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/ProjectileSweep.h"
#include "game/ActorMovement.h"
#include "game/PoolNodeList.h"
#include "game/DolphinRuntimeState.h"
#include "game/AlignedMtx44.h"
#include "game/RotatePoint.h"
#include "game/ActorSnapshot.h"
#include "game/AnimSkeleton.h"
#include "game/QuatMath.h"
#include "game/QuatToMtx44.h"
#include "game/CameraMatrices.h"
#include "game/ModelNodeDraw.h"
#include "game/RenderEngine.h"
#include "game/RenderPipeline.h"
#include "game/RenderPipelineState.h"
#include "game/TransformPoints.h"
#include "game/Mtx44Identity.h"
#include "game/MtxRowConcat.h"
#include "game/Font.h"
#include "game/TevSlotOption.h"
#include "game/ChampionIntro.h"
#include "game/PadTriggerPopup.h"
#include "game/LevelPicwickMenu.h"
#include "game/TransposeMtx44InPlace.h"
#include "game/DrawPlayerMarkerBillboard.h"
#include "game/ActorTreeOps.h"
#include "game/LevelTransitionParams.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/AssetTables.h"
#include "game/SaveSlotState.h"
#include "game/SetAnimChannelNodeFlag.h"
#include "dolphin/gx/GXEnum.h"
#include "dolphin/gx/GXGeometry.h"
#include "dolphin/gx/GXStruct.h"
#include "dolphin/gx/GXVert.h"
#include "game/DrawItemList.h"
#include "game/RenderSlotExtraData.h"
#include "game/ShapeRecord.h"
#include "musyx/musyx.h"


/* Flags every spawned model gets (the catapult lacks 0x20000000). */
#define SPAWNED_MODEL_FLAGS (0x28020000 | 0x40)

#include <string.h>

#include "game/PlayUISound.h"
#include "game/TextBanner.h"
#include "game/CurveKey.h"
#include "game/CurveChannel.h"
#include "game/KeroVM.h"
#include "game/SceneViewCameras.h"
#include "game/SetUnlockFlag.h"
#include "game/TextLinePair.h"
#include "game/DrawQuad.h"
#include "game/ResourceSlotTable.h"
#include "game/TexObjCache.h"
#include "game/SetActorRotFromMtxColumns.h"
#include "game/UnitAxes.h"
#include "game/MathConstants.h"
#include "game/MotionSweep.h"
#include "game/fabsf.h"
#include "game/SfxEmitters.h"
#include "doom/z_zone.h"
#include "game/ActorWalker.h"
#include "game/ResolvedCourseHandle.h"
#include "game/SparkParticles.h"
#include "game/TrigPoly.h"
#include "game/InitRumbleChannelPattern.h"
#include "game/GetReflectionAngle.h"
#include "game/IndexedElementArray.h"
#include "game/GetSkyDomePosition.h"

#include "game/PickNextUnfinishedPlayer.h"
#include "game/InitDrawItemRecord.h"
#include "game/ChampionDraw.h"
#include "game/DecalDraws.h"
#include "game/BillboardNumberActor.h"
#include "game/DrawStickWigglePrompt.h"
#include "game/AccumulateStickWiggle.h"
#include "game/DrawTimingCountdown.h"
#include "game/LatchTimingPress.h"
#include "game/LevelEffectActors.h"
#include "game/WidgetRecords.h"
#include "game/DriveRumbleMotor.h"
#include "game/AdvanceRumbleWaveforms.h"
#include "game/ReleaseObjectPoolNodes.h"
#include "game/LevelExitDebugFlagAndSoundThunks.h"
#include "game/ResetLevelExitGlobals.h"
#include "game/StepPadRumbleChannels.h"
#include "game/StopAmbientTrack.h"
#include "game/FastSqrt.h"
#include "game/SpawnGlowRingNode.h"
#include "game/SetRumbleEnabled.h"
#include "game/StickWiggle.h"
#include "game/ClearTimingCountdown.h"
#include "game/DvdReadMode.h"
#include "game/WorkerThread.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/SetTaskManagerSlot.h"
#include "game/ActorEvent.h"
#include "game/VertexFormats.h"
#include "game/SfxIds.h"

static const Color4f kFadeInStart = {0.0f, 0.0f, 0.0f, 1.0f};
static const Color4f kFadeInEnd = {0.0f, 0.0f, 0.0f, 0.0f};

/* Two and three words copied as one block. */
typedef struct { u32 a, b; } WordPair;


typedef struct { u32 a, b, c; } WordTriple;

u8 g_characterVoiceBanks[20] ATTRIBUTE_ALIGN(32) = {
    0x08, 0x09, 0x13, 0x0A, 0x0A, 0x0B, 0x0B, 0x0E, 0x0E, 0x0C,
    0x0D, 0x10, 0x10, 0x11, 0x11, 0x0F, 0x0F, 0x12, 0x16, 0x17,
};

LevelPhaseHandler g_championStateHandlers[12] = {
    SetupLevelStateTurn,
    UpdateChampionAimPhase,
    UpdateChampionPowerPhase,
    UpdateChampionSwingPhase,
    AdvanceChampionTurn,
    UpdateChampionDialogPhase,
    UpdateChampionCameraPhase,
    UpdateLevelPicwickMenu,
    UpdateChampionCourseIntro,
    UpdateChampionLoadingScreen,
    UpdateChampionResultsTransitionPhase,
    UpdateChampionCompletionPhase,
};

u16 g_frogKindSfxIds[16] = {
    SFX_FROG_STRIKE,           /* Skitter */
    SFX_FROG_STRIKE,           /* Sebastian */
    SFX_FROG_STRIKE,           /* Slugger */
    SFX_FROG_STRIKE_POUNCER_FLIPPY,                /* Pouncer */
    SFX_FROG_STRIKE,           /* Dipsy */
    SFX_FROG_STRIKE_LIL_LUNK,  /* Li'l Lunk */
    SFX_FROG_STRIKE,           /* Binky */
    SFX_FROG_STRIKE_WADSWORTH, /* Wadsworth */
    SFX_FROG_STRIKE,           /* Shakey */
    SFX_FROG_STRIKE,           /* Atom */
    SFX_FROG_STRIKE_POUNCER_FLIPPY,                /* Flippy */
    SFX_FROG_STRIKE,           /* Fly Guy */
    SFX_FROG_STRIKE,           /* Scrappy */
    SFX_FROG_STRIKE,           /* King Croaky */
    SFX_FROG_STRIKE,           /* Pig Sty */
    0,
};

TexturedRect g_itemListPopupRects[6] = {
    { 0x00CC, 0x00C4, 0x010C, 0x00F4, 0x0000, 0x0000, 0x1000, 0x1800 },
    { 0x010C, 0x00C4, 0x0197, 0x00F4, 0x1000, 0x0000, 0x1200, 0x1800 },
    { 0x0197, 0x00C4, 0x01AF, 0x00F4, 0x1200, 0x0000, 0x1800, 0x1800 },
    { 0x00CC, 0x00C4, 0x010C, 0x00F4, 0x1800, 0x0000, 0x2800, 0x1800 },
    { 0x010C, 0x00C4, 0x0197, 0x00F4, 0x2800, 0x0000, 0x2A00, 0x1800 },
    { 0x0197, 0x00C4, 0x01AF, 0x00F4, 0x2A00, 0x0000, 0x3000, 0x1800 },
};

u8 g_championZoneEntries[4][3] = {
    { 0x00, 0x00, 0x01 },
    { 0x02, 0x00, 0x03 },
    { 0x04, 0x05, 0x00 },
    { 0x00, 0x00, 0x00 },
};

GXColor g_championSlotColors[8] = {
    { 0xFF, 0xFF, 0xFF, 0xFF },
    { 0x00, 0x00, 0xFF, 0xFF },
    { 0xFF, 0x00, 0x00, 0xFF },
    { 0x00, 0xFF, 0x00, 0xFF },
    { 0xFA, 0x66, 0x40, 0xFF },
    { 0x80, 0xE6, 0xF5, 0xFF },
    { 0xF0, 0xF0, 0x80, 0xFF },
    { 0xE8, 0x80, 0xF0, 0xFF },
};

Color4f g_messageDimColor = {0.0f, 0.0f, 0.0f, 0.3f};

Color4f g_messageDimClearColor = {0.0f, 0.0f, 0.0f, 0.0f};

static inline ActorSnapshot *LoadRingBufferArray(void) {
    return g_levelData->snapshots;
}

/* Spawns the save slot's companion frog `preset` (one more than its preset
 * index; 0 = none) into `slot`. */
static inline void SpawnCompanionFrog(Actor **slot, s32 preset) {
    Actor *actor;

    if (preset > 0) {
        actor = SpawnSceneModel(g_scene, &g_playerModelPresets[preset - 1].msfPath, g_playerModelPresets[preset - 1].name);
        if (actor != NULL) {
            *slot = actor;
            actor->flags |= SPAWNED_MODEL_FLAGS;
            actor->subtype = 2;
            ((RenderSlotExtraData *) actor->extraData)->modelKind = preset - 1;
            ((RenderSlotExtraData *) actor->extraData)->modelScale = 0.1f;
            g_playerKindPresets[preset - 1].color = 3;
        }
    }
}

/**
 * @note Address: 0x8000D284
 * @note Size: 0x240
 * @note Match: 100%
 *
 * Game state 2 (Champion mode)'s `init`: resets per-level state, allocates
 * and zeroes the 0x86B0-byte `g_levelData` blob, copies the course index
 * and exit reason out of `g_levelTransitionParams`, and allocates the
 * course's scale record. `level->subState` (the Champion state) becomes 8, the
 * course intro, when the course starts on its first hole, else 9, the
 * loading screen; each loads its texture catalogue into
 * `level->introCatalog`. Case 8 maps the course index to the planet's
 * `g_courseIntroCatPaths` entry (0x1C -> 4, 0x1D -> 0, else (course-8)/4)
 * and falls back to case 9 if that load fails; case 9 loads n_intro.cat
 * (`g_courseIntroCatPaths[6]`). Course
 * 0x1D is the tutorial ("tutorial%s.db", only entered via
 * OpStartChampionOrStrokePlayPreset); 0x1C's `g_stateAssetTable` slot is
 * NULL. Finishes by starting the worker thread and a fade-in from opaque
 * black on g_screenFadeOverlay.
 */
void InitLevelState(void) {
    LevelData *level;
    s32 courseIndex;
    s32 tableIndex;
    s32 assetSize;
    AlignedColor4f colorStart;
    AlignedColor4f colorEnd;

    ResetScene(g_scene);
    SetTaskManagerSlot(0, GetResourceSlot(1));
    ResetFontAtlases();
    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();

    level = Z_Malloc(0x86B0);
    g_levelData = level;
    memset(level, 0, 0x86B0);

    level->subState = LEVEL_PHASE_TURN_SETUP;
    level->courseIndex = g_levelTransitionParams.courseIndex;
    level->levelMode = g_levelTransitionParams.exitReason;
    level->banner = AllocTextBanner();

    if (level->levelMode == LEVEL_MODE_CHAMPION && g_currentSaveSlot->courseHole == 0) {
        level->subState = LEVEL_PHASE_COURSE_INTRO;
    } else {
        level->subState = LEVEL_PHASE_LOADING_SCREEN;
    }

    SetDvdReadMode(1);

    switch (level->subState) {
    case 8:
        courseIndex = g_levelData->courseIndex;
        switch (courseIndex) {
        case COURSE_SPECIAL:
            tableIndex = PLANET_HYPNOTRON;
            break;
        case COURSE_TUTORIAL:
            tableIndex = PLANET_RIBBETOPIA;
            break;
        default:
            tableIndex = (courseIndex - COURSE_FIRST) / COURSES_PER_PLANET;
            break;
        }

        level->introCatalog = LoadDvdAssetEntry(&g_courseIntroCatPaths[tableIndex], &assetSize);
        if (level->introCatalog != NULL) {
            break;
        }
        level->subState = LEVEL_PHASE_LOADING_SCREEN;
        /* fallthrough */
    case 9:
        level->introCatalog = LoadDvdAssetEntry(&g_courseIntroCatPaths[6], &assetSize);
        break;
    }

    SetSyncDvdRead();
    level->workerThread = CreateWorkerThread(level);
    ResumeWorkerThread(level);

    colorStart.c = kFadeInStart;
    colorEnd.c = kFadeInEnd;
    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart.c, &colorEnd.c, 1.0f, 0.5f);

    g_screenFadeOverlay.flags |= SCREEN_FADE_FLAG_STARTED;
    g_textClearColor = 0;
    g_frameTimeNeedsReset = 1;
}

/**
 * @note Address: 0x8000D050
 * @note Size: 0x234
 * @note Match: 100%
 *
 * The champion level state's setup once its scene has loaded (called by the
 * results banner sequencer when the load thread finishes): builds the
 * sparkle node and the fade task, takes an actor for the level's own use
 * (flags 0x20000060), and turns a random heading into the rotation it
 * stores as the wind direction (ctx+0x2E8) and, when the course has a render
 * slot 7, as that slot's orientation (the slot then runs InstallChannel6ScrollMtx). Wind
 * strength is zero for a fixed course (transition flag 1, or course kind 1)
 * and up to 2.5 otherwise. Then the thrown-result screen is set up,
 * the camera view is made to follow the level's anchor, the hazard sound is
 * bound when the course has one and the rumble channels take the save slot's
 * rumble bit.
 */
void FinishChampionLevelLoad(LevelData *level) {
    Scene *scene = g_scene;
    Mtx44 rotation;
    Actor *slot;

    level->sparkNode = SpawnSparkleNode();
    level->glowRingNode = SpawnGlowRingNode();
    level->itemIcon = AllocActor(ACTOR_TYPE_SHAPE, 0, -1);
    (level->itemIcon)->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_ARRAY_TABLE;
    level->activeItem = -1;
    level->finishedCount = 0;
    level->activePlayer = 0;
    RotYToMtx44(rotation, 3.1415927f * (2.0f * MTRandomFloat() - 1.0f));
    level->windDir.x = rotation[2][0];
    level->windDir.y = rotation[2][1];
    level->windDir.z = rotation[2][2];
    if ((g_levelTransitionParams.flags & LEVEL_TRANSITION_FLAG_NO_WIND) || level->levelMode == LEVEL_MODE_CHAMPION) {
        level->windSpeed = 0.0f;
    } else {
        level->windSpeed = 2.5f * MTRandomFloat();
    }

    slot = g_actorTable[7];
    if (slot != NULL) {
        slot->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
        slot->rot[0].x = rotation[0][0];
        slot->rot[0].y = rotation[0][1];
        slot->rot[0].z = rotation[0][2];
        slot->rot[1].x = rotation[1][0];
        slot->rot[1].y = rotation[1][1];
        slot->rot[1].z = rotation[1][2];
        slot->rot[2].x = rotation[2][0];
        slot->rot[2].y = rotation[2][1];
        slot->rot[2].z = rotation[2][2];
        FlagParentGroup(slot);
        slot->callback = (ActorDrawHook) InstallChannel6ScrollMtx;
    }

    level->finishBonus = 0x5DC;
    InitLevelPicwickMenu(&level->picwickMenu);
    ClearStickWiggle();
    ClearTimingCountdown();
    scene->activeView->status = SCENE_VIEW_ORBIT_FOLLOW;
    SetSceneViewFollowTarget(scene->activeView, level->playerStates[0].parts[0], 0.0f, 1.0f, 0.0f);
    level->landingViewHeight = 25.0f;
    /* Inline copy of StartCourseEvent: calling it changes this function's code. */
    if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
        StartKeroEvent(g_scene->vm, g_resolvedCourseHandle.hazardSoundSlot, 0, level->turnsTaken);
    }
    if (level->levelMode == LEVEL_MODE_VS_MATCH_PLAY || level->levelMode == LEVEL_MODE_VS_SUDDEN_DEATH) {
        level->playerStates[1].score = 0;
        level->playerStates[0].score = 0;
    }
    level->flags |= LEVEL_FLAG_FIRST_TURN;
    SetRumbleEnabled(&g_padRumbleChannels->enabled, (g_currentSaveSlot->flags & OPTION_FLAG_RUMBLE) != 0);
}

/**
 * @note Address: 0x8000CDA8
 * @note Size: 0x2A8
 * @note Match: 100%
 *
 * Game state 2 (Champion mode)'s `exit`. Copies each player's score,
 * distances, counts and stocked items into g_levelTransitionParams.players,
 * then their characters and scores into rank[]/time[]: in slot order when
 * the exit reason is 7, otherwise in finishing order followed by a fallback
 * for the players who did not finish. Then frees the level's allocations,
 * resets the scene, stops ambient channels 7 down to 2 and frees
 * g_levelData.
 */
void ExitLevelState(void) {
    LevelData *level = g_levelData;
    s32 count;
    s32 j;

    ResetLevelExitState();
    ReleaseLevelEffectActors(g_levelData, g_scene);

    g_levelTransitionParams.rank[3] = -1;
    g_levelTransitionParams.rank[2] = -1;
    g_levelTransitionParams.rank[1] = -1;
    g_levelTransitionParams.rank[0] = -1;
    g_levelTransitionParams.time[3] = 0;
    g_levelTransitionParams.time[2] = 0;
    g_levelTransitionParams.time[1] = 0;
    g_levelTransitionParams.time[0] = 0;

    for (j = 0; j < level->playerCount; j++) {
        PlayerState *player = &level->playerStates[j];
        LevelTransitionPlayerRecord *out = &g_levelTransitionParams.players[j];

        out->score = player->score;
        out->floatA = player->distances[0];
        out->floatB = player->distances[1];
        out->shortA = player->counts[0];
        out->shortB = player->counts[1];
        out->shortC = player->counts[2];
        out->stockedItems[0] = player->stockedItems[0];
        out->stockedItems[1] = player->stockedItems[1];
        out->stockedItems[2] = player->stockedItems[2];
        out->stockedItems[3] = player->stockedItems[3];
        out->stockedItems[4] = player->stockedItems[4];
    }

    if (g_levelTransitionParams.exitReason == LEVEL_MODE_TUTORIAL) {
        for (j = 0; j < level->playerCount; j++) {
            PlayerState *player = &level->playerStates[j];

            g_levelTransitionParams.rank[j] = player->character;
            g_levelTransitionParams.time[j] = player->score;
        }
    } else {
        for (count = 0; count < level->finishedCount; count++) {
            PlayerState *player = &level->playerStates[level->finishOrder[count]];

            g_levelTransitionParams.rank[count] = player->character;
            g_levelTransitionParams.time[count] = player->score;
        }

        for (; count < level->playerCount; count++) {
            /* This checks player 0 on every pass instead of advancing
             * through the players. */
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

    if (level->introCatalog != NULL) {
        Z_Free(level->introCatalog);
    }

    StepPadRumbleChannels(g_padRumbleChannels);
    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();
    ReleaseCatalogDisplay(g_scene, &level->catalog);
    ResetScene(g_scene);

    for (j = 7; j >= 4; j--) {
        StopAmbientTrack(j);
    }
    StopAmbientTrack(3);
    StopAmbientTrack(2);

    Z_Free(level);
    g_levelData = NULL;
    g_textClearColor = 0;
}

/* Steps the pad trigger popups with every player's newly pressed buttons
 * (pad 0's when no player has a pad), keeping only the A and B bits of
 * 0x100/0x200 as pressed. */
static inline void UpdateLevelPadTriggerPopups(LevelData *level) {
    s32 flags = 0;
    int j;

    for (j = 0; j < level->playerCount; j++) {
        int slot = level->playerStates[j].padSlotIndex;
        if (slot >= 0) {
            flags |= level->pads[slot]->trg;
        }
    }
    if (flags == 0) {
        flags = level->pads[0]->trg;
    }

    {
        s32 masked = flags & 0xFFFFF9FF;
        if (flags & 0x100) {
            masked |= 0x100;
        }
        if (flags & 0x200) {
            masked |= 0x200;
        }
        UpdateActivePadTriggerPopupRecords(1.0f / 30.0f, masked);
    }
}

/* Marks every other player's frog that is in play. */
static inline void DrawPlayerMarkers(LevelData *level) {
    s32 j;

    for (j = 0; j < level->playerCount; j++) {
        if (level->activePlayer != j && level->playerStates[j].strokeCount != 0
                && level->playerStates[j].finished == 0 && (level->playerStates[j].frog->flags & ACTOR_FLAG_HIDDEN)) {
            DrawPlayerMarkerBillboard(level, level->playerStates[j].frog, j);
        }
    }
}

/**
 * @note Address: 0x8000C508
 * @note Size: 0x8A0
 * @note Match: 100%
 *
 * Champion mode's game-state update. For each elapsed frame it refreshes
 * the four pads (pad 0 reuses the frame's g_padStatus on the first
 * iteration), feeds the timing input while no level message is shown, and
 * then either runs the current state's handler from
 * g_championStateHandlers (unless IsLevelMessageHoldingDispatch holds it),
 * applying any state change and, outside states 8 and 9, ticking the shot
 * meter, the aim pulse (aimPulse), the turn banner timer, the scene, the
 * Picwick menu, the effect trails, the wind phase and the trigger popups;
 * or, with a message shown, steps the popups and closes the message on
 * START. The fade overlay, text banner and rumble advance every frame.
 *
 * Afterwards it drives the rumble motor, points the scene's focus at the
 * active frog during states 1-4, and draws the frame: the course intro
 * (state 8), the loading screen (state 9), or the scene with the other
 * players' markers, the aim trail and its landing decal (fading in red or
 * green by flags bits 0-1), the camera target billboard and the HUD; then
 * the fade overlay and any level message.
 */
void UpdateLevelState(s32 elapsedFrames) {
    s32 activeSlot;
    s32 i;
    LevelData *level = g_levelData;

    for (i = 0; i < elapsedFrames; i++) {
        if (i > 0) {
            level->pads[0] = GetPadState(0);
        } else {
            level->pads[0] = g_padStatus;
        }
        level->pads[1] = GetPadState(1);

        if (level->messageShown == 0) {
            AccumulateStickWiggle(0, 1, level);
            LatchTimingPress(0, 1, level);
        }

        level->pads[2] = GetPadState(2);
        level->pads[3] = GetPadState(3);

        activeSlot = level->playerStates[level->activePlayer].padSlotIndex;

        if (level->messageShown == 0) {
            if (!IsLevelMessageHoldingDispatch(level, level->pads[activeSlot], (1.0f / 30.0f))) {
                s32 newState;

                if (activeSlot == -1) {
                    newState = g_championStateHandlers[level->subState](level, NULL, (1.0f / 30.0f));
                } else {
                    newState = g_championStateHandlers[level->subState](level, level->pads[activeSlot], (1.0f / 30.0f));
                }

                if (newState >= 0 && newState != level->subState) {
                    level->prevSubState = level->subState;
                    level->subState = newState;
                    level->phaseStep = 0;
                    level->phaseTime = 0.0f;
                }

                if (level->subState != LEVEL_PHASE_COURSE_INTRO && level->subState != LEVEL_PHASE_LOADING_SCREEN) {
                    UpdateShotMeter(&level->shot, (1.0f / 30.0f));

                    if (level->flags & LEVEL_FLAG_AIMING) {
                        f32 t = level->aimPulse - 0.02f;
                        level->aimPulse = t;
                        if (t < 0.0f) {
                            level->aimPulse += 1.0f;
                        }
                    }

                    if (level->overlayMode == 6) {
                        level->turnIntroTime += (1.0f / 30.0f);
                        if (level->turnIntroTime >= 2.5f) {
                            level->overlayMode = 0;
                        }
                    }

                    TickChampionSceneFrame(g_scene, (1.0f / 30.0f));
                    TickLevelPicwickMenuApproachValues(&level->picwickMenu, (1.0f / 30.0f));
                    TickLevelEffectActorTrails(level, g_scene);

                    {
                        s32 intPart;
                        f32 shadow = g_scene->elapsedTime * level->windSpeed;
                        g_levelData->windPhase = -SplitFloatToInt(&intPart, shadow);
                    }

                    UpdateLevelPadTriggerPopups(level);
                }
            }
        } else {
            UpdateLevelPadTriggerPopups(level);
            DismissLevelMessageOnStart(level, level->pads[activeSlot], (1.0f / 30.0f));
        }

        AdvanceScreenFadeOverlay(&g_screenFadeOverlay, (1.0f / 30.0f));
        AdvanceTextBanner(level->banner, (1.0f / 30.0f));
        AdvanceRumbleWaveforms(g_padRumbleChannels, (1.0f / 30.0f));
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

    if (g_frameUpdateSuspended == 0) {
        ResetRenderState();

        if (level->subState == LEVEL_PHASE_COURSE_INTRO) {
            SetScreenRenderState();
            DrawChampionCourseIntro(level);
        } else if (level->subState == LEVEL_PHASE_LOADING_SCREEN) {
            SetScreenRenderState();
            DrawChampionLoadingScreen(level);
        } else {
            DrawChampionSceneFrame(g_scene);
            DrawLevelEffectActors(level, g_scene);

            DrawPlayerMarkers(level);

            if (level->flags & LEVEL_FLAG_AIMING) {
                if (level->aimTrail == NULL) {
                    level->aimTrail = CreateIndexedElementArray(4, 0x200, 0x100);
                } else {
                    level->aimTrail->count = 0;
                }

                if (level->flags & (LEVEL_FLAG_WHIFF | LEVEL_FLAG_SPEED_BOOSTED)) {
                    if (level->fadeTime < 1.0f) {
                        level->fadeTime += (1.0f / 30.0f);
                        if (level->fadeTime > 1.0f) {
                            level->fadeTime = 1.0f;
                        }
                    }

                    if (level->flags & LEVEL_FLAG_SPEED_BOOSTED) {
                        level->fadeColor[0] = 1.0f;
                        level->fadeColor[1] = 0.0f;
                        level->fadeColor[2] = 0.0f;
                        level->fadeColor[3] = 1.0f;
                    } else {
                        level->fadeColor[0] = 0.0f;
                        level->fadeColor[1] = 1.0f;
                        level->fadeColor[2] = 0.0f;
                        level->fadeColor[3] = 1.0f;
                    }
                } else if (level->fadeTime > 0.0f) {
                    level->fadeTime -= (1.0f / 30.0f);
                    if (level->fadeTime < 0.0f) {
                        level->fadeTime = 0.0f;
                    }
                }

                {
                    s32 packed;

                    if (level->fadeTime > 0.0f) {
                        f32 in4[4];
                        f32 out4[4];
                        s32 color;

                        in4[0] = 1.0f;
                        in4[1] = 1.0f;
                        in4[2] = 1.0f;
                        in4[3] = 1.0f;
                        LerpScreenFadeOverlay(out4, in4, level->fadeColor, level->fadeTime);
                        QuantizeColor4f((u8 *) &color, out4);
                        packed = color;
                    } else {
                        packed = -1;
                    }

                    DrawChampionTrailMarkerDecal(level->aimTrail, &level->aimFrom, &level->sweep.landing, &level->sweep.landingNormal, packed, 1.0f);
                }
                DrawChampionAimRibbon(&level->sweep, (level->flags >> 1) & 1);
            }

            DrawCameraTargetBillboard(level, g_scene);

            SetScreenRenderState();
            DrawChampionOverlay(level);
            DrawStickWigglePrompt();
            DrawTimingCountdown();

            if (level->subState == LEVEL_PHASE_PICWICK_MENU) {
                DrawLevelPicwickMenu(&level->picwickMenu);
            }

            SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, FALSE);
            DrawActiveWidgetRecords();

            if (level->subState == LEVEL_PHASE_DIALOG) {
                DrawActivePadTriggerPopupRecords();
            }
        }

        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            DrawScreenFadeOverlay(&g_screenFadeOverlay);
        }

        if (level->messageShown != 0) {
            DrawFormattedLevelMessage(level->messageParam, level->messageArg);

            DrawIndexedLevelBox(level->messageKind >= 3, level->messageArg);

            if (level->subState != LEVEL_PHASE_LOADING_SCREEN && level->subState != LEVEL_PHASE_COURSE_INTRO) {
                DrawActivePadTriggerPopupRecords();
            }
        }

        RestoreRenderState();
        FinishFrameCopy();
    }
}

/* Places the active player's aim reticle and catapult for the current
 * lock state (flags bit 0): unlocked, the catapult is shown and aimed;
 * locked, it is hidden. Character 0xA also swaps which of its two models'
 * channel 5 is shown. */
static inline void RefreshChampionAimReticle(LevelData *level) {
    Actor *frog;
    Actor *catapult;
    PlayerState *rec = &level->playerStates[level->activePlayer];

    frog = rec->frog;
    catapult = rec->catapult;
    if (!(level->flags & LEVEL_FLAG_WHIFF)) {
        PlaceAimTurnChildActors(rec, frog, catapult);
        catapult->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
        SetTargetIdAndFlag(catapult, 0);
        SetMovementPose(frog, MOVEMENT_POSE_CATAPULT_READY);
        if (rec->character == 0xA) {
            SetAnimChannelNodeFlag(rec->parts[0], 5, TRUE);
            SetAnimChannelNodeFlag(rec->parts[1], 5, FALSE);
        }
    } else {
        PlaceAimTurnChildActors(rec, frog, NULL);
        catapult->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
        SetMovementPose(frog, MOVEMENT_POSE_CATAPULT_READY);
        SwitchAnimChannel(frog, 0);
        if (rec->character == 0xA) {
            SetAnimChannelNodeFlag(rec->parts[0], 5, FALSE);
            SetAnimChannelNodeFlag(rec->parts[1], 5, TRUE);
        }
    }
}

static void FitShotToTarget(LevelData *level, f32 dist, u8 *teePos, s32 *done);

static inline Actor *GetCatapult(PlayerState *rec) {
    return rec->catapult;
}

/**
 * @note Address: 0x8000BAFC
 * @note Size: 0xA0C
 * @note Match: 100%
 * @note The locals' declaration order sets their virtual register numbers,
 *       and so which saved register each gets; the slot colour is read
 *       through three byte pointers set up before the loop, and the retry
 *       flag of the inlined FitShotToTarget lives here (`done`), so all three
 *       colour with retail.
 *
 * Champion state 0, the start of a turn. On its first frame (phaseStep 0)
 * it frees the snapshot ring and, once every player has finished, moves on
 * to the scorecard. After a finished throw (flags 0x10400000) it restores
 * the frog's swing start pose when asked to (flags bit 5), passes the turn
 * to the next unfinished player unless this is the first turn (bit 22),
 * steps the finish bonus down each round and uses the new player's stocked
 * item. It then shows only the active player's models, recolours the slot
 * marker (g_actorTable[6]) by roundsSinceFinish, places the aim reticle,
 * starts the aim camera behind the frog, and finds the launch speed: the
 * character's power at 45 degrees, scaled by the frog colour's throw scale, then,
 * while that overshoots the target, the speed that lands on it, capped at
 * the maximum unless the aim is locked (flags bit 0), lowering the angle
 * by 10 degrees while the arc is blocked. Always returns 1 afterwards.
 */
s32 SetupLevelStateTurn(LevelData *level, PadSlot *pad, f32 dt) {
    Vec aimDelta;
    int activePlayer;
    s32 colorIndex;
    PlayerState *playerCursor;
    s32 playerIndex;
    s32 primitiveIndex;
    ShapePrimitive *prim;
    ShapeRecord *shape;
    Actor *anim;
    Scene *scene = g_scene;
    PlayerState *rec;
    PlayerState *slotRec;
    s32 done;
    PlayerState *rec2;
    Actor *childA;
    u8 *red;
    u8 *green;
    u8 *blue;

    if (level->phaseStep == 0) {
        void *tmp = level->snapshots;
        if (tmp != NULL) {
            Z_Free(tmp);
            level->snapshots = NULL;
        }
        if (level->finishedCount == level->playerCount) {
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = GAME_STATE_SCORECARD;
            return LEVEL_PHASE_STAY;
        }
        level->aimKeysHeld = 0;
        if (level->flags & (LEVEL_FLAG_FIRST_TURN | LEVEL_FLAG_TURN_ENDED)) {
            SetTextBannerAnim(level->banner, 0, 0);
            level->overlayMode = 6;
            level->turnIntroTime = 0.0f;
            if (level->flags & LEVEL_FLAG_SHOT_LOST) {
                Actor *dst = level->playerStates[level->activePlayer].frog;

                dst->pos = level->swingStartPos;
                dst->rot[0] = level->swingStartRot[0];
                dst->rot[1] = level->swingStartRot[1];
                dst->rot[2] = level->swingStartRot[2];
            }
            AimPlayerAtTarget(level, level->activePlayer);
            if (!(level->flags & LEVEL_FLAG_FIRST_TURN)) {
                level->turnsTaken = (level->turnsTaken + 1);
                level->activePlayer = PickNextUnfinishedPlayer(level);
            }
            level->flags &= ~LEVEL_FLAGS_TURN_RESET;
            if (level->newRound != 0) {
                if (level->finishedCount == 0) {
                    level->finishBonus = 0x3E8U;
                } else {
                    u16 t = level->finishBonus;
                    if (t > 0x3E8U) {
                        level->finishBonus = 0x384U;
                    } else {
                        level->finishBonus = (t - 0x64);
                    }
                    level->roundsSinceFinish = (level->roundsSinceFinish + 1);
                }
            }
            slotRec = &level->playerStates[level->activePlayer];
            level->combo = 0;
            {
                s32 item = slotRec->pendingItem;
                if (item > 0) {
                    slotRec->pendingItem = 0;
                    slotRec->usedPendingItem = item;
                    slotRec->usedItemSlot = 6;
                    UseStockedItem(item);
                }
            }
            if (slotRec->launchBoostPending != 0) {
                level->flags |= LEVEL_FLAG_LAUNCH_BOOST;
                slotRec->launchBoostPending = 0U;
            }
            /* Inline copy of StartCourseEvent: calling it changes this function's code. */
            if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
                StartKeroEvent(g_scene->vm, g_resolvedCourseHandle.hazardSoundSlot, 0, level->turnsTaken);
            }
            if (((s8) slotRec->padSlotIndex == -1) && ((s32) slotRec->cpuAiScript != -1)) {
                StartKeroFiberAt(g_scene->vm, slotRec->cpuAiScript, level->activePlayer, slotRec->character);
            }
            if (((RenderSlotExtraData *) slotRec->frog->extraData)->modelKind == 0xC) {
                slotRec->preset.color = 3;
            }
        } else {
            AimPlayerAtTarget(level, level->activePlayer);
        }

        level->cpuPowerTarget = ((0.05f * MTRandomFloat()) + 0.93f);
        activePlayer = level->activePlayer;
        for (playerIndex = 0, playerCursor = level->playerStates; playerIndex < level->playerCount; playerIndex++, playerCursor++) {
            if (playerIndex == activePlayer) {
                playerCursor->parts[0]->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
                if (playerCursor->parts[1] != NULL) {
                    playerCursor->parts[1]->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
                }
                if (playerCursor->parts[2] != NULL) {
                    playerCursor->parts[2]->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
                }
                playerCursor->frog->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
            } else {
                playerCursor->parts[0]->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
                if (playerCursor->parts[1] != NULL) {
                    playerCursor->parts[1]->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
                }
                if (playerCursor->parts[2] != NULL) {
                    playerCursor->parts[2]->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
                }
                playerCursor->frog->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
            }
            /* The fifth child is flagged for every slot, the current one too. */
            GetCatapult(playerCursor)->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
        }

        {
            rec = &level->playerStates[level->activePlayer];
            rec->strokeIndex = rec->strokeCount;
            anim = rec->frog;
            if (((RenderSlotExtraData *) anim->extraData)->modelKind == 0xB) {
                rec->preset.color = rec->strokeIndex;
                rec->nextColor = rec->preset.color;
            } else {
                rec->nextColor = 3U;
            }
            ((RenderSlotExtraData *) anim->extraData)->preset = &rec->preset;

            colorIndex = level->roundsSinceFinish;
            if (g_actorTable[6] != NULL) {
                Actor *entry = g_actorTable[6];
                /* Inline copy of GetActorShape: calling it changes this function's code. */
                shape = g_scene->shapeTable->entries[entry->shapeIndex].shape;

                prim = &shape->firstPrimitive;
                if (colorIndex > 7) {
                    colorIndex = 7;
                }
                red = &g_championSlotColors[colorIndex].r;
                green = &g_championSlotColors[colorIndex].g;
                blue = &g_championSlotColors[colorIndex].b;
                primitiveIndex = 0;
                while (primitiveIndex < shape->primitiveCount) {
                    DrawItemList *slotTex = GetTextureCacheSlot(g_renderState.texBindingCache, prim->textureId);
                    primitiveIndex += 1;
                    slotTex->defaultChanColor.rgba.r = *red;
                    slotTex->defaultChanColor.rgba.g = *green;
                    slotTex->defaultChanColor.rgba.b = *blue;
                    prim = NextShapePrimitive(prim);
                }
            }

            {
                s32 flags = level->flags;
                level->flags = (flags & ~(LEVEL_FLAG_WHIFF | LEVEL_FLAG_SPEED_BOOSTED | LEVEL_FLAG_AIMING));
                SetCharacterReaction(rec, 1);
            }

            {
                Actor *childB;

                rec2 = &level->playerStates[level->activePlayer];
                childA = rec2->frog;
                childB = GetCatapult(rec2);

                if (!(level->flags & LEVEL_FLAG_WHIFF)) {
                    PlaceAimTurnChildActors(rec2, childA, childB);
                    childB->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
                    SetTargetIdAndFlag(childB, 0);
                    SetMovementPose(childA, MOVEMENT_POSE_CATAPULT_READY);
                    if (rec2->character == 0xA) {
                        SetAnimChannelNodeFlag(rec2->parts[0], 5, TRUE);
                        SetAnimChannelNodeFlag(rec2->parts[1], 5, FALSE);
                    }
                } else {
                    PlaceAimTurnChildActors(rec2, childA, NULL);
                    childB->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
                    SetMovementPose(childA, MOVEMENT_POSE_CATAPULT_READY);
                    SwitchAnimChannel(childA, 0);
                    if (rec2->character == 0xA) {
                        SetAnimChannelNodeFlag(rec2->parts[0], 5, FALSE);
                        SetAnimChannelNodeFlag(rec2->parts[1], 5, TRUE);
                    }
                }

                level->aimFrom = anim->pos;
                level->aimDir.x = anim->rot[2].x;
                level->aimDir.y = 0.0f;
                level->aimDir.z = anim->rot[2].z;
                NormalizeVec3(&level->aimDir);

                /* The throw drifts with half the wind. */
                ScaleVec(&level->sweep.extraAccel, &level->windDir, 0.5f * level->windSpeed);
                {
                    SceneView *newActor = ActivateSceneView(scene, 0);
                    newActor->status = 1;
                    ResetSceneViewOrbit(newActor);
                    SetSceneViewFollowTarget(newActor, rec->frog, 0.0f, 1.0f, 0.0f);
                    OrbitSceneViewCamera(newActor, &level->aimDir, TRUE);

                    {
                        RenderSlotExtraData *animLink = anim->extraData;
                        f32 dist;

                        level->sweep.gravityScale = animLink->scale;
                        level->sweep.angle = -0.7853982f;
                        level->sweep.speed = CalcProjectileSpeed(20.0f * rec->stats.launchSpeedScale, level->sweep.angle, level->sweep.gravityScale);
                        level->sweep.speed = (level->sweep.speed * g_launchSpeedScales[rec->preset.color]);
                        {
                            s32 mode = level->activeItem;
                            if ((mode == ITEM_FROCKET) || (mode == ITEM_JUMP_PUMP) || (level->flags & LEVEL_FLAG_LAUNCH_BOOST)) {
                                level->sweep.speed *= 1.3f;
                            }
                        }
                        level->sweep.maxSpeed = level->sweep.speed;
                        level->aimCharge = 0.0f;
                        level->sweep.sideAccel = 0.0f;
                        level->sweep.windScale = rec->preset.params[3];

                        SubVecXZ(&aimDelta, &level->aimFrom, &level->aimTarget);
                        dist = ComputeXZDistance(&aimDelta.x);

                        if (dist < 2.0f) {
                            level->flags |= LEVEL_FLAG_WHIFF;
                        } else {
                            level->flags &= ~LEVEL_FLAG_WHIFF;
                        }

                        {
                            u8 *teePos = (u8 *) &level->sweep.landing;

                            FitShotToTarget(level, dist, teePos, &done);
                        }

                        if (level->sweep.path != NULL) {
                            FreeIndexedElementArray(level->sweep.path);
                            level->sweep.path = NULL;
                        }
                        level->aimPoint.x = level->aimTarget.x;
                        level->aimPoint.y = (level->aimTarget.y - 1.0f);
                        level->aimPoint.z = level->aimTarget.z;
                        level->player = NULL;
                        level->stickyErrorCount = 0;
                        StepSceneViewFrames(newActor, 0x3C);
                        level->phaseStep = (level->phaseStep + 1);
                    }
                }
            }
        }
    }

    if ((pad == NULL) || (level->prevSubState != LEVEL_PHASE_AIM) || (pad->trg & PAD_BUTTON_A)) {
        return LEVEL_PHASE_AIM;
    }
    return LEVEL_PHASE_AIM;
}

/**
 * @note Address: 0x8000B680
 * @note Size: 0x47C
 * @note Match: 100%
 *
 * Places the player's frog parts (parts[0..2]) at the launcher `child`.
 * The frog takes `child`'s basis, and so does `childB` if given, which is
 * put 0.334 along `child`'s row 2 while the frog's candidate spot is 0.636
 * along it (with no `childB`, `child`'s own position). The frog first tries
 * a near spot 0.6 back along `child`'s row 0 from the candidate (characters
 * 7 and 8 also 0.2 further along row 2), settled on the ground
 * (SettleYOnGround). If that lands within 0.25 of `child`'s height it is
 * used; otherwise a far spot 0.6 forward is tried too and whichever lands
 * closer in height wins, the far one drawing the frog mirrored. The frog is
 * then settled on the ground once more, and parts[1] and parts[2] take its
 * position and basis. Called from about 29 places.
 *
 * In the far spot's character 7/8 adjustment, the 0.2 nudge is applied to
 * the near spot instead.
 */
void PlaceAimTurnChildActors(PlayerState *player, Actor *child, Actor *childB) {
    Actor *primary = player->parts[0];
    Vec cand;
    Vec nearPos;
    Vec farPos;

    primary->rot[0] = child->rot[0];
    primary->rot[1] = child->rot[1];
    primary->rot[2] = child->rot[2];

    if (childB != NULL) {
        childB->rot[0] = child->rot[0];
        childB->rot[1] = child->rot[1];
        childB->rot[2] = child->rot[2];

        ScaleAddVec(&childB->pos, &child->rot[2], 0.334f, &child->pos);
        ScaleAddVec(&cand, &child->rot[2], 0.636f, &child->pos);
    } else {
        cand = child->pos;
    }

    /* The frog is drawn mirrored only when it stands on the far side;
     * clear the flag on all three parts before deciding. */
    ((RenderSlotExtraData *) primary->extraData)->flags &= ~RENDER_SLOT_MIRRORED;
    {
        Actor *part1 = player->parts[1];
        Actor *part2;

        if (part1 != NULL) {
            ((RenderSlotExtraData *) part1->extraData)->flags &= ~RENDER_SLOT_MIRRORED;
        }
        part2 = player->parts[2];
        if (part2 != NULL) {
            ((RenderSlotExtraData *) part2->extraData)->flags &= ~RENDER_SLOT_MIRRORED;
        }
    }

    ScaleAddVec(&nearPos, &child->rot[0], -0.6f, &cand);
    if (player->character == 7 || player->character == 8) {
        ScaleAddVec(&nearPos, &child->rot[2], 0.2f, &nearPos);
    }
    SettleYOnGround(primary, &nearPos);

    if (fabsf(nearPos.y - child->pos.y) > 0.25) {
        ScaleAddVec(&farPos, &child->rot[0], 0.6f, &cand);
        if (player->character == 7 || player->character == 8) {
            /* Applied to the near position, not the far one: a copy-paste
             * slip. */
            ScaleAddVec(&nearPos, &child->rot[2], 0.2f, &nearPos);
        }
        SettleYOnGround(primary, &farPos);

        if (fabsf(nearPos.y - child->pos.y) > fabsf(farPos.y - child->pos.y)) {
            Actor *part1;
            Actor *part2;

            primary->pos = farPos;

            ((RenderSlotExtraData *) primary->extraData)->flags |= RENDER_SLOT_MIRRORED;
            part1 = player->parts[1];
            if (part1 != NULL) {
                ((RenderSlotExtraData *) part1->extraData)->flags |= RENDER_SLOT_MIRRORED;
            }
            part2 = player->parts[2];
            if (part2 != NULL) {
                ((RenderSlotExtraData *) part2->extraData)->flags |= RENDER_SLOT_MIRRORED;
            }
        } else {
            primary->pos = nearPos;
        }
    } else {
        primary->pos = nearPos;
    }

    primary = player->parts[0];
    SettleYOnGround(primary, &primary->pos);

    if (player->parts[1] != NULL) {
        player->parts[1]->pos = primary->pos;
        player->parts[1]->rot[0] = primary->rot[0];
        player->parts[1]->rot[1] = primary->rot[1];
        player->parts[1]->rot[2] = primary->rot[2];
    }

    if (player->parts[2] != NULL) {
        player->parts[2]->pos = primary->pos;
        player->parts[2]->rot[0] = primary->rot[0];
        player->parts[2]->rot[1] = primary->rot[1];
        player->parts[2]->rot[2] = primary->rot[2];
    }
}

/**
 * @note Address: 0x8000B67C
 * @note Size: 0x4
 * @note Match: 100%
 *
 * Empty hook UpdateLevelStateStrokePlay calls for each pad right after
 * reading it.
 */
void OnLevelPadRead(PadSlot *pad) {
}

/**
 * @note Address: 0x8000B678
 * @note Size: 0x4
 * @note Match: 100%
 *
 * Empty hook UpdateLevelStateStrokePlay calls for each player's pad every
 * level tick.
 */
void OnLevelPadTick(PadSlot *pad) {
}

/* Control scheme 2: the L and R triggers stand in for A and B. */
static inline u32 RemapAimButtons(LevelData *level, u32 mask) {
    if (level->playerStates[level->activePlayer].controlScheme == CONTROLLER_LAYOUT_C) {
        if (mask & PAD_TRIGGER_L) {
            mask |= PAD_BUTTON_A;
        }
        if (mask & PAD_TRIGGER_R) {
            mask |= PAD_BUTTON_B;
        }
    }
    return mask;
}

/**
 * @note Address: 0x8000AC44
 * @note Size: 0xA34
 * @note Match: 100%
 *
 * Champion state 1, aiming: the active player steers the shot before
 * arming the throw-power meter (state 2, UpdateChampionPowerPhase) and
 * stopping it (state 3, UpdateChampionSwingPhase).
 *
 * On its first frame it sets the character's reaction, refreshes the aim
 * reticle, zeroes the meter and slides the shot HUD in, points the aim
 * view (view 0) at the frog along the aim and simulates the shot's
 * landing. Without a pad (a CPU player) it only waits: a CPU that is not
 * aiming confirms after 3 seconds, one that is re-simulates the landing
 * when asked to.
 *
 * With a pad, START (outside exit reason 7) plays SFX_PAUSE and opens
 * the pause dialog (state 5). Otherwise, with control scheme 2 remapping
 * the triggers: B slides the HUD out and returns to state 0 from the aim
 * view, or goes back to the aim view from the others; Y switches to the
 * overhead view of the landing (view 1, SFX_OVERHEAD_VIEW), or from it back to
 * the aim view; A confirms the aim (state 2) from the aim view, or goes
 * back to it; X opens the in-level Picwick menu (returning 7), or plays
 * SFX_MENU_NOT_ALLOWED once the player has thrown more than five times.
 *
 * Tilting the stick (the main stick for control scheme 1, the C-stick
 * otherwise) in the aim view switches to the arc-chase view (view 2): there
 * the tilt moves the camera along the arc; in the other views it pans the
 * eye, kept only within 100.0f of the sky dome when there is one.
 * ApplyChampionAimInput takes the rest of the input. Then the distance from
 * the frog to the landing is recomputed, flags bit 1 marks a shot faster
 * than the maximum, and the target lock (flags bit 0) is dropped past 4.0f
 * and taken again under 2.0f.
 */
s32 UpdateChampionAimPhase(LevelData *level, PadSlot *pad, f32 dt) {
    Scene *scene = g_scene;
    SceneView *marker;
    PlayerState *rec = &level->playerStates[level->activePlayer];
    f32 tiltX, tiltY;

    if (level->phaseStep == 0) {
        Actor *channel = rec->frog;

        SetCharacterReaction(rec, 1);

        RefreshChampionAimReticle(level);

        level->flags |= LEVEL_FLAG_AIMING | LEVEL_FLAG_SHOT_HUD;
        level->shot.power = 0.0f;
        SlideShotHud(&level->shot, 1);

        marker = ActivateSceneView(scene, 0);
        SetSceneViewFollowTarget(marker, level->playerStates[level->activePlayer].frog, 0.0f, 1.0f, 0.0f);
        OrbitSceneViewCamera(marker, &level->aimDir, FALSE);
        CopySceneSlotView(scene, 2, 0);

        if (level->sweep.path == NULL) {
            level->sweep.path = CreateIndexedElementArray(0xC, 0x100, 0x40);
        }
        if (SimulateProjectileLanding(&level->sweep, &level->sweep.landing, 1) != 0) {
            CollectSweepHits(&level->sweep);
        }

        SetThrowKindTexture(channel, channel->extraData);
        CopySceneSlotView(scene, 1, 0);

        level->aimCharge = 0.0f;
        level->phaseTime = 0.0f;
        level->phaseStep = (level->phaseStep + 1);
    }

    if (pad == NULL) {
        u32 flags;
        level->phaseTime = (level->phaseTime + dt);
        flags = level->flags;
        if (!(flags & LEVEL_FLAG_CPU_AIMING) && (level->phaseTime > 3.0f)) {
            return LEVEL_PHASE_POWER;
        }
        if ((flags & LEVEL_FLAG_CPU_AIMING) && (flags & LEVEL_FLAG_CPU_RESIMULATE)) {
            if (SimulateProjectileLanding(&level->sweep, &level->sweep.landing, 1) != 0) {
                CollectSweepHits(&level->sweep);
            }
            level->flags &= ~LEVEL_FLAG_CPU_RESIMULATE;
        }
        return LEVEL_PHASE_STAY;
    }

    marker = scene->activeView;

    if ((g_levelTransitionParams.exitReason != LEVEL_MODE_TUTORIAL) && (pad->trg & PAD_BUTTON_START)) {
        PlayUISound(SFX_PAUSE);
        return LEVEL_PHASE_DIALOG;
    }

    {
        u32 mask = RemapAimButtons(level, pad->trg);

        if (mask & PAD_BUTTON_B) {
            if (marker != &scene->views[1]) {
                SlideShotHud(&level->shot, 0);
                return LEVEL_PHASE_TURN_SETUP;
            }
            goto reset_marker;
        } else if (mask & PAD_BUTTON_Y) {
            if (marker != &scene->views[1]) {
                if (marker == &scene->views[0]) {
                    CopySceneSlotView(scene, 2, 0);
                    StartArcChaseCamera(ActivateSceneView(scene, 2), &level->sweep, 0);
                }
                marker = ActivateSceneView(scene, 1);
                StartSceneViewOverhead(marker, &level->sweep.landing, &level->aimDir, level->landingViewHeight);
                PlayUISound(SFX_OVERHEAD_VIEW);
                level->flags &= ~LEVEL_FLAG_SHOT_HUD;
            } else {
                goto reset_marker;
            }
        } else if (mask & PAD_BUTTON_A) {
            if (marker != &scene->views[0]) {
            reset_marker : {
                marker = ActivateSceneView(scene, 0);
                OrbitSceneViewCamera(marker, &level->aimDir, FALSE);
                memcpy(&scene->views[2], marker, sizeof(SceneView));
                SlideShotHud(&level->shot, 1);
                level->flags |= LEVEL_FLAG_SHOT_HUD;
            }
            } else {
                return LEVEL_PHASE_POWER;
            }
        } else if (mask & PAD_BUTTON_X) {
            if (level->playerStates[level->activePlayer].usedItemSlot > 5) {
                PlayUISound(SFX_MENU_NOT_ALLOWED);
            } else {
                StartLevelPicwickMenu(&level->picwickMenu);
                return LEVEL_PHASE_PICWICK_MENU;
            }
        }
    }

    if (level->playerStates[level->activePlayer].controlScheme == CONTROLLER_LAYOUT_B) {
        tiltX = pad->prevStickX;
        tiltY = pad->prevStickY;
    } else {
        tiltX = pad->prevSubstickX;
        tiltY = pad->prevSubstickY;
    }

    if ((marker == &scene->views[0]) && ((tiltX) || (tiltY))) {
        memcpy(&scene->views[2], marker, sizeof(SceneView));
        marker = ActivateSceneView(scene, 2);
        StartArcChaseCamera(marker, &level->sweep, 0);
        SetArcChaseGoals(marker, &level->sweep);
        SlideShotHud(&level->shot, 0);
    }

    if (marker->status == 3) {
        if (tiltY) {
            marker->arcProgress = (marker->arcProgress + ((2.0f * (tiltY * dt)) / 74.0f));
            if (marker->arcProgress > 1.0f) {
                marker->arcProgress = 1.0f;
            }
            if (marker->arcProgress < 0.0f) {
                marker->arcProgress = 0.0f;
            }
            SetArcChaseGoals(marker, &level->sweep);
        }
    } else {
        Vec candidate;
        BOOL anyTilt = FALSE;

        candidate.x = 0.0f;
        candidate.y = 0.0f;
        candidate.z = 0.0f;

        /* Pan the camera along its up and right axes by the tilt. */
        if (tiltY) {
            ScaleAddVec(&candidate, &marker->camera.up, (2.0f * (10.0f * (tiltY * dt))) / 74.0f, &candidate);
            anyTilt = TRUE;
        }
        if (tiltX) {
            ScaleAddVec(&candidate, &marker->camera.right, (2.0f * (10.0f * (tiltX * dt))) / 74.0f, &candidate);
            anyTilt = TRUE;
        }

        if (anyTilt) {
            Vec refPoint;

            AddVecInPlace(&candidate, &marker->camera.eye);

            if (GetSkyDomePosition(&refPoint) != 0) {
                Vec delta;

                SubVec(&delta, &candidate, &refPoint);
                if (ComputeDistance3D(&delta.x) < 100.0f) {
                    marker->camera.eye = candidate;
                }
            } else {
                marker->camera.eye = candidate;
            }
        }
    }

    ApplyChampionAimInput(level, marker, pad, dt);

    {
        Vec delta;
        Actor *field = level->playerStates[level->activePlayer].frog;

        SubVec(&delta, &level->sweep.landing, &field->pos);
        level->aimDistance = ComputeDistance3D(&delta.x);
    }

    if (level->sweep.speed > level->sweep.maxSpeed) {
        level->flags |= LEVEL_FLAG_SPEED_BOOSTED;
    } else {
        level->flags &= ~LEVEL_FLAG_SPEED_BOOSTED;
    }

    {
        s32 flags = level->flags;
        if (flags & 1) {
            if (level->aimDistance > 4.0f) {
                level->flags = (flags & ~LEVEL_FLAG_WHIFF);
                RefreshChampionAimReticle(level);
            }
        } else if (level->aimDistance < 2.0f) {
            level->flags = (flags | LEVEL_FLAG_WHIFF);
            RefreshChampionAimReticle(level);
        }
    }

    return LEVEL_PHASE_STAY;
}

/**
 * @note Address: 0x8000AB0C
 * @note Size: 0x138
 * @note Match: 100%
 *
 * Champion state 2, the power meter: a bar that moves by itself until a
 * button stops it.
 *
 * On its first frame it points the aim view along the aim, frees the
 * shot's path, takes the active player's preset power parameter and starts
 * the meter charging (StartShotMeterCharge; UpdateShotMeter moves it every
 * frame).
 *
 * Without a pad (a CPU player) the meter is stopped (LockShotMeterPower)
 * once its power reaches cpuPowerTarget, going to state 3. With a pad, and
 * control scheme 2 remapping the triggers, B goes back to aiming (state 1)
 * and A stops the meter, its current power becoming the shot's, and goes
 * to state 3. Otherwise it stays (-1).
 */
s32 UpdateChampionPowerPhase(LevelData *level, PadSlot *pad, f32 dt) {

    if (level->phaseStep == 0) {
        OrbitSceneViewCamera(ActivateSceneView((void *) g_scene, 0), &level->aimDir, 0);
        level->flags = (level->flags & ~LEVEL_FLAG_AIMING) | LEVEL_FLAG_SHOT_HUD;

        if (level->sweep.path != NULL) {
            FreeIndexedElementArray(level->sweep.path);
            level->sweep.path = NULL;
        }

        level->shot.unused10 = level->playerStates[level->activePlayer].preset.params[1];

        StartShotMeterCharge(&level->shot, &level->sweep);
        level->phaseStep = (level->phaseStep + 1);
    }

    if (pad == NULL) {
        if (level->shot.power >= level->cpuPowerTarget) {
            LockShotMeterPower(&level->shot);
            return LEVEL_PHASE_STRIKE;
        }
    } else {
        u32 mask = RemapAimButtons(level, pad->trg);

        if (mask & PAD_BUTTON_B) {
            return LEVEL_PHASE_AIM;
        }
        if (mask & PAD_BUTTON_A) {
            LockShotMeterPower(&level->shot);
            return LEVEL_PHASE_STRIKE;
        }
    }

    return LEVEL_PHASE_STAY;
}

/* Stores how far `pos` is from the aim target as the active player's
 * target distance. */
static inline void UpdateTargetDistance(LevelData *level, Vec *pos) {
    Vec delta;

    SubVec(&delta, &level->aimTarget, pos);
    level->playerStates[level->activePlayer].targetDistance = ComputeDistance3D(&delta.x);
}

/**
 * @note Address: 0x8000A10C
 * @note Size: 0xA00
 * @note Match: 100%
 *
 * Champion state 3, the throw. On its first frame it saves the frog's
 * pose (swingStartPos/Rot), follows the frog with the camera and resolves
 * the shot power into an outcome: a locked aim (flags bit 0) sweeps the
 * frog at the target (kind 6); power below 0.25 lobs it at random (kind 4,
 * flags 0x80); a full sweep with power at least 0.98 (0.95 with item 8)
 * is a perfect throw (kind 0, power 1, flags 0x100); anything else is a
 * normal throw (kind 2). The kind picks the character's reaction pair
 * from g_characterAimReactions and the throw sound.
 *
 * Every frame it updates the active player's target distance, plays the
 * landing banner when the frog lands (flags bit 5) and returns 4 once that
 * finishes, eases the camera distance back, and reacts to the frog's pose:
 * the launch (1) starts the snapshot ring, the catapult and the rumble;
 * flight (6) follows the frog, counting a landing on the target with
 * AddPlayerSlotCounterDelta, or fades in the HUD and turns the camera
 * toward the frog's heading; the other poses start the matching camera
 * shots, and poses 0 and 4 end the throw (4). Otherwise returns -1.
 */
s32 UpdateChampionSwingPhase(LevelData *level, PadSlot *pad, f32 dt) {
    PlayerState *rec = &level->playerStates[level->activePlayer];
    Actor *frog = rec->frog;
    Actor *child1 = rec->parts[0];
    SceneView *view = g_scene->activeView;
    Actor *childB = rec->catapult;

    if (level->phaseStep == 0) {
        int soundEvent;
        s32 kind;

        level->swingStartPos = frog->pos;
        level->swingStartRot[0] = frog->rot[0];
        level->swingStartRot[1] = frog->rot[1];
        level->swingStartRot[2] = frog->rot[2];

        ((RenderSlotExtraData *) frog->extraData)->markerSfx = 0;

        SetSceneViewFollowTarget(view, frog, 0.0f, 1.0f, 0.0f);
        view->status = SCENE_VIEW_CHASE_TARGET;

        if (level->flags & LEVEL_FLAG_WHIFF) {
            SetCharacterReaction(rec, 5);
            kind = 6;
            StartWalkerSweep(frog, &level->sweep, &level->shot);
            soundEvent = SFX_LAUNCH;
        } else if (level->shot.power < 0.25f) {
            /* THE REAL "TRIPPING/WEAK" POWER THRESHOLD: power < 0.25. */
            level->flags |= LEVEL_FLAG_WEAK_LAUNCH;
            SetCharacterReaction(rec, 4);
            kind = 4;
            StartRandomLob(frog, &level->sweep);
            soundEvent = SFX_LAUNCH_WEAK;
        } else {
            f32 threshold = 0.98f;
            if (level->activeItem == ITEM_SLO_MO_MAKER) {
                threshold = 0.95f;
            }

            /* Both `>=` comparisons compile as `fcmpo` + `cror eq,gt,eq`
             * (0x8000A2E8/0x8000A2F4). */
            if ((level->sweep.speed >= level->sweep.maxSpeed) &&
                (level->shot.power >= threshold)) {
                /* THE REAL "POWERED-UP" POWER THRESHOLD: power >= 0.98
                 * (or >= 0.95 for the ctx->29C == 8 costume variant). */
                level->shot.power = 1.0f;
                level->flags |= LEVEL_FLAG_PERFECT_LAUNCH;
                SetCharacterReaction(rec, 3);
                kind = 0;
                soundEvent = SFX_LAUNCH_PERFECT;
            } else {
                SetCharacterReaction(rec, 2);
                kind = 2;
                soundEvent = SFX_LAUNCH;
            }
            StartWalkerSweepUnscaled(frog, &level->sweep, &level->shot);
        }

        {
            s16 *row = g_characterAimReactions[rec->character];
            SetRenderSlotMarker(rec->parts[0], row[kind], row[kind + 1]);
        }
        PlaySfxAtPositionB(soundEvent, &child1->pos, 100.0f);
        level->flags &= ~(LEVEL_FLAG_FOLLOW_CAMERA | LEVEL_FLAG_REBOUND_CAMERA | LEVEL_FLAG_REWOUND);
        level->unused779 = 0;
        level->phaseStep = (level->phaseStep + 1);
    }

    UpdateTargetDistance(level, &frog->pos);

    if (level->flags & LEVEL_FLAG_SHOT_LOST) {
        if (level->overlayMode != 3) {
            level->overlayMode = 3U;
            level->bannerHoldTime = 0.0f;
            PlayUISound(SFX_FROG_LANDED);
            StartCourseEvent(9, 0);
        }
        if ((((RenderSlotExtraData *) frog->extraData)->pose != MOVEMENT_POSE_RESTING) &&
            (((level->bannerHoldTime = (level->bannerHoldTime + dt)), (level->bannerHoldTime > 3.0f)) ||
             (IsTextBannerFinished(level->banner) != 0))) {
            StopSmokePuffs();
            return LEVEL_PHASE_NEXT_TURN;
        }
    }

    if (level->flags & LEVEL_FLAG_REST_HUD) {
        switch (((RenderSlotExtraData *) frog->extraData)->pose) {
        case MOVEMENT_POSE_RESTED:
        case MOVEMENT_POSE_RESTING:
            break;
        default:
            level->flags &= ~LEVEL_FLAG_REST_HUD;
            break;
        }
    }

    {
        s32 flags = level->flags;
        if ((flags & LEVEL_FLAG_SHOT_HUD) && ((s32) level->shot.mode == 0)) {
            level->flags = (flags & ~LEVEL_FLAG_SHOT_HUD);
        }
    }

    {
        s32 flags = level->flags;
        if (!(flags & LEVEL_FLAG_SCRIPT_CAMERA)) {
            if ((flags & LEVEL_FLAG_CAMERA_DISTANCE_SAVED) && (((RenderSlotExtraData *) frog->extraData)->pose != MOVEMENT_POSE_TUBE)) {
                f32 diff = level->savedGoalDistance - view->goalDistance;

                if (fabsf(diff) > 0.05f) {
                    view->goalDistance += 0.125f * diff;
                } else {
                    level->flags &= ~LEVEL_FLAG_CAMERA_DISTANCE_SAVED;
                }
            }

            {
                u8 animState = ((RenderSlotExtraData *) frog->extraData)->pose;
                switch (animState) {
                case 1:
                    if (IsModelAnimPastMarker(child1) == 1) {
                        level->snapshots = Z_Malloc(ACTOR_SNAPSHOT_RING_COUNT * sizeof(ActorSnapshot));
                        level->snapshotCount = 0;
                        level->snapshotHead = 0;
                        level->player = frog;
                        SetTargetIdAndFlag(childB, 1);
                        if (level->flags & LEVEL_FLAG_WHIFF) {
                            SetMovementPose(frog, MOVEMENT_POSE_CATAPULT_WHIFF);
                            PlaySfxAtPositionB(SFX_FROG_WHIFF, &childB->pos, 100.0f);
                            if (rec->padSlotIndex >= 0) {
                                InitRumbleChannelPattern(g_padRumbleChannels, rec->padSlotIndex, 7650.0f, 1939.0f, 255.0f, 0.0f);
                            }
                        } else {
                            SetMovementPose(frog, MOVEMENT_POSE_CATAPULT_STRIKE);
                            PlaySfxAtPositionB(g_frogKindSfxIds[((RenderSlotExtraData *) frog->extraData)->modelKind], &childB->pos, 100.0f);
                            if (rec->padSlotIndex >= 0) {
                                s32 flags2 = level->flags;
                                if (flags2 & LEVEL_FLAG_WEAK_LAUNCH) {
                                    InitRumbleChannelPattern(g_padRumbleChannels, rec->padSlotIndex, 7650.0f, 1939.0f, 255.0f, 0.0f);
                                } else if (flags2 & LEVEL_FLAG_PERFECT_LAUNCH) {
                                    InitRumbleChannelPattern(g_padRumbleChannels, rec->padSlotIndex, 7650.0f, 768.0f, 255.0f, 0.0f);
                                } else {
                                    InitRumbleChannelPattern(g_padRumbleChannels, rec->padSlotIndex, 7650.0f, 1108.0f, 255.0f, 0.0f);
                                }
                            }
                        }
                        SlideShotHud(&level->shot, 0);
                    }
                    break;

                case 6:
                    if (view->status != SCENE_VIEW_ORBIT_FOLLOW) {
                        StartSceneViewFollow(view, frog, 1);
                    } else {
                        s32 flags3 = level->flags;
                        if (flags3 & LEVEL_FLAG_SHOT_LOST) {
                            if (level->overlayMode != 3) {
                                level->overlayMode = 3U;
                                AddPlayerSlotCounterDelta(1, 1);
                                PlayUISound(SFX_FROG_LANDED);
                            }
                        } else {
                            if (!(flags3 & LEVEL_FLAG_REST_HUD)) {
                                level->flags = (flags3 | LEVEL_FLAG_REST_HUD);
                                level->overlaySlide = 0.0f;
                            } else {
                                if (level->overlaySlide < 1.0f) {
                                    level->overlaySlide += 2.0f * dt;
                                    if (level->overlaySlide > 1.0f) {
                                        level->overlaySlide = 1.0f;
                                    }
                                }
                            }
                            {
                                f32 trailFade1 = view->goalDistance;
                                if (trailFade1 > 1.75f) {
                                    view->goalDistance = (trailFade1 - 0.1f);
                                }
                            }
                            {
                                f32 trailFade2 = view->goalPitch;
                                if (trailFade2 > -0.7853982f) {
                                    view->goalPitch = (trailFade2 - 0.017453292f);
                                }
                            }

                            {
                                /* Turns `view` about `frog`'s origin toward `frog`'s facing,
                                * or snaps it one facing-step ahead when it is already at the
                                * origin (a check DispatchAttractModeAimReaction lacks). */
                                Vec dir;
                                Vec delta;

                                dir.x = frog->rot[2].x;
                                dir.y = 0.0f;
                                dir.z = frog->rot[2].z;
                                NormalizeVec3(&dir);

                                if (ComputeNormalizedXZDelta(&delta, &frog->pos, &view->camera.eye) <= 1e-07f) {
                                    AddVec(&view->camera.eye, &dir, &frog->pos);
                                } else {
                                    f32 dot = DotVec(&delta, &dir);

                                    if (dot < 0.9848077f) {
                                        AlignedMtx44 rotMtx;

                                        CrossVec(&delta, &dir, &delta);
                                        NormalizeVec3(&delta);
                                        AxisAngleToMtx44(rotMtx.m, &delta, GetReflectionAngle(dot) / 16.0f);
                                        SubVec(&delta, &view->camera.eye, &frog->pos);
                                        RotatePoint(&delta, &delta, rotMtx.m);
                                        AddVec(&view->camera.eye, &frog->pos, &delta);
                                    }
                                }
                            }
                        }
                    }
                    break;

                case 19:
                case 24:
                    if (view->status != SCENE_VIEW_CLOSE_ORBIT) {
                        StartSceneViewCloseOrbit(view, frog);
                    }
                    break;

                case 8:
                case 10:
                case 20:
                case 21:
                case 25: {
                    s32 flags4 = level->flags;
                    if (!(flags4 & 4)) {
                        level->flags = (flags4 | LEVEL_FLAG_FOLLOW_CAMERA);
                        StartSceneViewFollow(view, frog, 1);
                    }
                    break;
                }

                case 13: {
                    s32 flags5 = level->flags;
                    if (!(flags5 & LEVEL_FLAG_REWOUND)) {
                        Vec pos;
                        s32 rank;
                        pos = frog->pos;
                        level->flags = (flags5 | LEVEL_FLAG_REWOUND);
                        rank = PickRewindRank(frog, 0x14);
                        if (rank > 0) {
                            RewindActorSnapshot(frog, rank);
                            StartSceneViewReactionShot(view, frog, &pos, -1);
                        }
                    }
                    break;
                }

                case 14:
                case 15:
                case 16:
                case 17: {
                    s32 flags6 = level->flags;
                    if (!(flags6 & 8)) {
                        level->flags = ((flags6 & ~LEVEL_FLAG_FOLLOW_CAMERA) | LEVEL_FLAG_REBOUND_CAMERA);
                        StartSceneViewRebound(view, frog);
                        /* Unlike DispatchAttractModeAimReaction, this also
                         * disables and hides the player's parts and
                         * catapult. */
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
                }

                case 30:
                    if (view->status != SCENE_VIEW_ORBIT_FOLLOW) {
                        StartSceneViewFollow(view, frog, 1);
                    }
                    {
                        s32 flags7 = level->flags;
                        if (!(flags7 & LEVEL_FLAG_CAMERA_DISTANCE_SAVED)) {
                            level->flags = (flags7 | LEVEL_FLAG_CAMERA_DISTANCE_SAVED);
                            level->savedGoalDistance = view->goalDistance;
                        }
                    }
                    if (view->goalDistance < 5.0f) {
                        view->goalDistance += 0.1f;
                    }
                    break;

                case 0:
                case 4:
                    return LEVEL_PHASE_NEXT_TURN;
                }
            }
        }
    }

    return LEVEL_PHASE_STAY;
}

/**
 * @note Address: 0x80009F24
 * @note Size: 0x1E8
 * @note Match: 100%
 *
 * Champion state 4, the wait after a throw. Without a pad (a CPU player)
 * a press on any player's pad counts. A press, level flag 0x800, or more
 * than 90 frames (counted in phaseStep) ends the wait. A nonzero
 * usedItemSlot is then consumed: 6 clears usedPendingItem, any other removes
 * stocked item usedItemSlot - 1, moving the later ones down. The item icon
 * is hidden and the active item cleared. After the player's eighth stroke,
 * if not finished, it returns 0xB; otherwise it sets flag 0x10000000 and
 * returns 0 (the next turn). Until then it stays (-1).
 */
s32 AdvanceChampionTurn(LevelData *level, PadSlot *pad, f32 dt) {
    s32 mask = 0;
    PlayerState *rec = &level->playerStates[level->activePlayer];

    if (pad == NULL) {
        s32 i;

        for (i = 0; i < level->playerCount; i++) {
            s8 slot = level->playerStates[i].padSlotIndex;
            if (slot >= 0) {
                mask |= level->pads[slot]->trg;
            }
        }
    } else {
        mask = pad->trg;
    }

    if (mask != 0 || (level->flags & LEVEL_FLAG_FORCE_ADVANCE) || (level->phaseStep = (level->phaseStep + 1)) > 0x5A) {
        s32 kind = rec->usedItemSlot;

        if (kind != 0) {
            if (kind == 6) {
                rec->usedPendingItem = 0;
            } else {
                s32 i;
                for (i = kind - 1; i < 4; i++) {
                    rec->stockedItems[i] = rec->stockedItems[i + 1];
                }
                rec->stockedItems[4] = 0;
            }
            rec->usedItemSlot = 0;
        }

        {
            Actor *obj = level->itemIcon;
            obj->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
        }
        level->activeItem = -1;

        if ((rec->strokeCount = rec->strokeCount + 1) >= 8 && rec->finished == 0) {
            return LEVEL_PHASE_COMPLETION;
        }

        level->flags |= LEVEL_FLAG_TURN_ENDED;
        return LEVEL_PHASE_TURN_SETUP;
    }

    return LEVEL_PHASE_STAY;
}

/* Puts `dst` on the line behind `actor` along its facing, as far back as
 * `from` is now. */
static inline void PutOnAimLine(Vec *dst, Vec *from, Actor *actor) {
    Vec delta;
    f32 distance;

    SubVec(&delta, from, &actor->pos);
    distance = -ComputeDistance3D(&delta.x);
    ScaleAddVec(dst, &actor->rot[2], distance, &actor->pos);
}

/**
 * @note Address: 0x80009664
 * @note Size: 0x8C0
 * @note Match: 100%
 *
 * Champion mode's per-frame aim input, called by UpdateChampionAimPhase
 * with the player's pad and the scene view. The active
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
 * The same code as stroke play's ApplyStrokePlayAimInput, with Champion
 * mode's own constants.
 */
void ApplyChampionAimInput(LevelData *levelData, SceneView *view, PadSlot *pad, f32 dt) {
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
                    PlaceAimTurnChildActors(rec, actor, GetCatapult(rec));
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

                    view->anchorEye.y = actor->pos.y;
                    PutOnAimLine(&view->anchorEye, &view->anchorEye, actor);
                    view->anchorEye.y = height;
                    break;
                }
                case 1:
                    PutOnAimLine(&view->eyeGoal, &view->camera.eye, actor);
                    view->eyeGoal.y = view->camera.eye.y;
                    view->orbitFlags |= SCENE_VIEW_ORBIT_CLOSING_IN;
                    break;
                }
            }
            if (view->status == SCENE_VIEW_SPRING_FOLLOW) {
                StartArcChaseCamera(view, &levelData->sweep, 1);
                SetArcChaseGoals(view, &levelData->sweep);
            }
        }
    }
}

/**
 * @note Address: 0x8000942C
 * @note Size: 0x238
 * @note Match: 100%
 *
 * Aims the actor of the level's current player along the sweep's heading: it
 * becomes its third basis row, the first is that crossed with the second and
 * the second the third crossed with the first (both normalized). Places the
 * aim's child actors (with the player's own value unless flag 1 of the
 * level's flags is set), then, by the scene view's camera mode: 1 puts the
 * eye goal on the aim line as far back from the actor as the eye is now, and
 * marks the view (+0x2F1 bit 2); 2 and 3 do the same to the view's second
 * goal, restoring its Y.
 */
void AimLevelPlayerAlongDirection(LevelData *level, MotionSweep *sweep) {
    SceneView *view = g_scene->activeView;
    PlayerState *player = &level->playerStates[level->activePlayer];
    Actor *actor = player->frog;
    f32 savedY;

    actor->rot[2] = sweep->anchor;
    CrossVec(&actor->rot[1], &actor->rot[2], &actor->rot[0]);
    NormalizeVec3(&actor->rot[0]);
    CrossVec(&actor->rot[2], &actor->rot[0], &actor->rot[1]);
    NormalizeVec3(&actor->rot[1]);
    if (!(level->flags & LEVEL_FLAG_WHIFF)) {
        PlaceAimTurnChildActors(player, actor, GetCatapult(player));
    } else {
        PlaceAimTurnChildActors(player, actor, NULL);
    }
    /* Keep the camera's goal on the aim line: the eye goal in status 1
     * (flagging the view), the arc-chase point in status 3 (keeping its
     * height). */
    switch (view->status) {
    case 3:
        savedY = view->anchorEye.y;
        view->anchorEye.y = actor->pos.y;
        PutOnAimLine(&view->anchorEye, &view->anchorEye, actor);
        view->anchorEye.y = savedY;
        break;
    case 2:
        break;
    case 1:
        PutOnAimLine(&view->eyeGoal, &view->camera.eye, actor);
        view->eyeGoal.y = view->camera.eye.y;
        view->orbitFlags |= SCENE_VIEW_ORBIT_CLOSING_IN;
        break;
    }
}

/**
 * @note Address: 0x8000922C
 * @note Size: 0x200
 * @note Match: 100%
 *
 * The scene-load callback of the course level state: the same pick as
 * PickAttractModeKinds (game/AttractMode.c) - the kind and sub-kind at
 * `g_levelData+0x2CE`/`+0x2CF`, from the transition params' mode0/mode1 when
 * either is set (filling in the other so the two differ), otherwise two
 * distinct random values 0-2 - and the same flags (0x20000040) on render slot
 * 3 + sub-kind and on every slot 0-2 other than the sub-kind's.
 */
void PickCourseKinds(void) {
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
 * @note Address: 0x80008FAC
 * @note Size: 0x280
 * @note Match: 100%
 *
 * Turns player `playerIndex` to face the level's target (ctx+0x2DC, at the
 * frog's own height): the frog gets the look-at rotation and
 * the player's targetDistance is updated; the character (parts[0])
 * and its two attached parts, when present, get the same rotation and step
 * half a unit along their own x axis.
 */
void AimPlayerAtTarget(LevelData *level, s32 playerIndex) {
    Actor *frog = level->playerStates[playerIndex].frog;
    Vec target;
    AlignedMtx44 look;
    Vec toTarget;
    Actor *model;

    target.x = level->aimTarget.x;
    target.y = frog->pos.y;
    target.z = level->aimTarget.z;
    BuildLookAtMtx44(look.m, &frog->pos, &target, &g_unitAxes[1]);
    SetActorRotFromMtxColumns(frog, look.m);
    SubVec(&toTarget, &level->aimTarget, &frog->pos);
    level->playerStates[playerIndex].targetDistance = ComputeDistance3D(&toTarget.x);

    model = level->playerStates[playerIndex].parts[0];
    SetActorRotFromMtxColumns(model, look.m);
    ScaleAddVec(&model->pos, &model->rot[0], -0.5f, &model->pos);
    if ((model = level->playerStates[playerIndex].parts[1]) != NULL) {
        SetActorRotFromMtxColumns(model, look.m);
        ScaleAddVec(&model->pos, &model->rot[0], -0.5f, &model->pos);
    }
    if ((model = level->playerStates[playerIndex].parts[2]) != NULL) {
        SetActorRotFromMtxColumns(model, look.m);
        ScaleAddVec(&model->pos, &model->rot[0], -0.5f, &model->pos);
    }
}

/**
 * @note Address: 0x80008E08
 * @note Size: 0x1A4
 * @note Match: 100%
 *
 * The callback of the popup kind used by the Champion dialog and the world
 * hub pause menu (InitPadTriggerPopupRecord with kind 0x10). Op 2 (update)
 * does nothing and returns 0. Op 3 (draw) loads resource slot 8's texture if
 * it is not there yet and draws each item as a row: three backdrop pieces
 * (the highlighted set for the cursor's item, the plain one for the rest),
 * 40 units apart, and the item's text in a different color for the
 * highlighted one. Returns 1 for any op but 2.
 *
 * `row.x` is where the text starts and `row.y` how far the backdrop is
 * moved down.
 */
s32 PopupItemListCallback(PadTriggerPopupRecord *record, s32 op, s32 arg) {
    s32 i;
    struct {
        s32 x;
        s32 y;
    } row;

    if (op == 2) {
        return 0;
    }
    if (op == 3) {
        if (!IsResourceSlotLoaded(8)) {
            LoadTextureCacheEntry(GetResourceSlot(8), 1, DRAW_ITEM_LIST_FLAG_ALPHA_SOURCE | DRAW_ITEM_LIST_FLAG_ALPHA_TEST | DRAW_ITEM_LIST_FLAG_BLEND);
        }
        SetFontAtlas(0);
        row.x = 0xFE;
        for (i = 0, row.y = 0; i < record->itemCount; i++) {
            BeginS16TexQuads(GetResourceSlotBinding(8));
            if (record->items[i].flags & PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED) {
                DrawQuadOffsetY(&g_itemListPopupRects[0], 1, row.y);
                DrawQuadOffsetY(&g_itemListPopupRects[1], 1, row.y);
                DrawQuadOffsetY(&g_itemListPopupRects[2], 1, row.y);
            } else {
                DrawQuadOffsetY(&g_itemListPopupRects[3], 1, row.y);
                DrawQuadOffsetY(&g_itemListPopupRects[4], 1, row.y);
                DrawQuadOffsetY(&g_itemListPopupRects[5], 1, row.y);
            }
            DrawTextLineById(row.x, 0xD0 + i * 0x28, record->items[i].text, (record->items[i].flags & PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED) ? 0x78FF : 0x49FF);
            row.y += 0x28;
        }
    }
    return 1;
}

/**
 * @note Address: 0x80008C5C
 * @note Size: 0x1AC
 * @note Match: 100%
 *
 * Champion state 5, the pause dialog. On its first frame it opens a pad
 * trigger popup with the two lines of g_pauseMenuPrompts for the language
 * (the second flagged 8, the reverse of UpdateAttractModeDialogPhase's
 * pair), placed and sliding in and drawn by PopupItemListCallback, and
 * turns pad repeat on. Then it waits (-1) for the popup's result,
 * closes it and turns pad repeat off. A result of 0 leaves the course:
 * modes 0, 1 and 3 (levelMode, from g_levelTransitionParams) go to
 * GAME_STATE_WORLD_HUB, any other to GAME_STATE_FRONT_END. Either way it
 * returns 0.
 */
s32 UpdateChampionDialogPhase(LevelData *level, PadSlot *pad, f32 dt) {

    if (level->phaseStep == 0) {
        s32 language = GetLanguage();

        level->popup = AllocPadTriggerPopupRecord();

        if (level->popup != NULL) {
            AddPadTriggerPopupItem(level->popup, 0, g_pauseMenuPrompts[language].line1, 0);
            AddPadTriggerPopupItem(level->popup, 1, g_pauseMenuPrompts[language].line0, 8);
        }

        SetPadTriggerPopupPos(level->popup, 0xE0, 0xC4, 1);
        SetPadTriggerPopupSlidePos(level->popup, 0xDE, 0xC4, 1);

        {
            u16 *flags = &(level->popup)->flags;
            *flags = (*flags & ~0x4005);
        }
        InitPadTriggerPopupRecord(level->popup, PopupItemListCallback, PAD_TRIGGER_POPUP_CALL_DRAW, 0);
        ConfigurePadRepeatState(1, 0xF0000F, 0x14, 0xA);

        (level->popup)->flags |= 5;
        level->phaseStep = (level->phaseStep + 1);
    }

    {
        s32 result;

        if (GetPadTriggerPopupResult(level->popup, &result) != 0) {
            ReleasePadTriggerPopupRecord(level->popup);
            level->popup = NULL;
            ClearPadSlotFlags(1);

            if (result == 0) {
                u8 mode = level->levelMode;
                if (mode != LEVEL_MODE_CHAMPION && mode != LEVEL_MODE_SOLO && mode != LEVEL_MODE_UNUSED_3) {
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                    g_nextGameStateIndex = GAME_STATE_FRONT_END;
                } else {
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                    g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
                }
            }
            return LEVEL_PHASE_TURN_SETUP;
        }
    }

    return LEVEL_PHASE_STAY;
}

/**
 * @note Address: 0x80008A8C
 * @note Size: 0x1D0
 * @note Match: 100%
 *
 * `g_championStateHandlers`'s own state 6 - Champion mode's OWN version of
 * UpdateAttractModeCameraPhase's own Attract Mode sibling (same overall shape: state 0
 * releases the active player's own held-child render flags then seeds
 * `ctx->778`/`77C`; state 1 waits for the active actor's own link- chain to
 * reach a specific value; states 2/3 accumulate elapsed time; state 4+
 * no-op). Called `(ctx, dt)` - no `pad`.
 *
 * Only in Champion mode: when the hole-count comparison picks the "not yet
 * at the last hole" path (`ctx->778 = 2`) and the transition mode is 1, it
 * bumps a per-save-slot counter (SaveSlotData.unlock3Progress, capped at 10)
 * and, once that reaches 10, sets unlock flag 3 (SetUnlockFlag(CLIP_CHAMPION_TURNS)).
 */
s32 UpdateChampionCameraPhase(LevelData *level, PadSlot *pad, f32 dt) {
    void *scene = g_scene;

    switch (level->phaseStep) {
    case 0:
        level->flags |= LEVEL_FLAG_FORCE_ADVANCE | LEVEL_FLAG_TURN_ENDED;
        CopySceneSlotView(scene, 1, 0);
        ActivateSceneView(scene, 1);

        if (*(void **) &g_actorTable[6] != NULL) {
            PlayerState *rec = &level->playerStates[level->activePlayer];
            Actor *childA = rec->parts[0];
            Actor *childB = rec->catapult;

            childA->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
            childB->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
            if (rec->parts[1] != NULL) {
                rec->parts[1]->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
            }
            if (rec->parts[2] != NULL) {
                rec->parts[2]->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
            }
        }

        level->phaseStep = 2;
        if (level->turnsTaken >= level->playerCount) {
            level->overlayMode = 1;
        } else {
            level->overlayMode = 2;

            if (g_levelTransitionParams.exitReason == LEVEL_MODE_CHAMPION) {
                SaveSlotData *save = g_currentSaveSlot;
                if (save->unlock3Progress < 10) {
                    save->unlock3Progress++;
                    if (g_currentSaveSlot->unlock3Progress >= 10) {
                        SetUnlockFlag(CLIP_CHAMPION_TURNS);
                    }
                }
            }
        }
        level->overlayTime = 0.5f;
        break;

    case 1:
        {
            RenderSlotExtraData *frogExtra = level->playerStates[level->activePlayer].frog->extraData;

            if (frogExtra->pose == MOVEMENT_POSE_CARRIED) {
                f32 tmp;
                level->phaseStep = (level->phaseStep + 1);
                tmp = 0.0f;
                level->overlayMode = 1;
                level->overlayTime = tmp;
            }
        }
        break;

    case 2:
    case 3:
        level->overlayTime += dt;
        break;

    case 4:
        break;
    }

    return LEVEL_PHASE_STAY;
}

/* Lowers the shot until its arc reaches `dist`: the speed that lands it
 * there, capped at the maximum; a steep shot that would hit the ground
 * before its apex is flattened by ten degrees and solved again. `*done` is
 * the retry flag: set at the start of each attempt, cleared when the arc is
 * blocked. Used by SetupLevelStateTurn. */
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

static s32 FlyChampionIntroCurve(LevelData *level, SceneView *view);

/**
 * @note Address: 0x800086E4
 * @note Size: 0x3A8
 * @note Match: 100%
 *
 * `g_championStateHandlers` state 10, the course intro fly-over. Every
 * phase ends early when any player's pad holds a 0xF00 button.
 *  - 0: sets the clear colour for the course's planet, points the view
 *    straight down from 25 units above the tee (screen up toward the aim
 *    target) and sets overlayMode to 0xA.
 *  - 1: after 2 seconds, resolves the course zone's camera curve from
 *    introCurveTable into introCurve (phase 2), or skips to phase 3 without one.
 *  - 2: plays that curve (a word count, 11 words per key, then the keys)
 *    into the camera's eye and basis at 30 frames a second, then phase 3.
 *  - 3: holds for 10 seconds.
 *  - 4: sets overlayMode to 6, clears turnIntroTime and returns 0.
 * Every other pass returns -1.
 */
s32 UpdateChampionResultsTransitionPhase(LevelData *level, PadSlot *pad, f32 dt) {
    SceneView *view = g_scene->activeView;
    u32 mask = 0;
    s32 count = level->playerCount;
    s32 i;

    for (i = 0; i < count; i++) {
        s8 slot = level->playerStates[i].padSlotIndex;
        if (slot != -1) {
            /* Held buttons here, where AdvanceChampionTurn's loop takes
             * the triggered ones. */
            mask |= level->pads[slot]->held;
        }
    }

    switch (level->phaseStep) {
    case 0: {
        u8 kind = g_levelData->courseIndex;
        s32 idx;

        switch (kind) {
        case COURSE_SPECIAL:
            idx = PLANET_HYPNOTRON;
            break;
        case COURSE_TUTORIAL:
            idx = PLANET_RIBBETOPIA;
            break;
        default:
            idx = (kind - COURSE_FIRST) / COURSES_PER_PLANET;
            break;
        }

        switch (idx) {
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

        /* look along the line from the tee to the aim target */
        {
            Vec dir;

            SubVec(&dir, &level->aimTarget, &level->startPos);
            StartSceneViewOverhead(view, &level->startPos, &dir, 25.0f);
        }

        level->overlayMode = 0xA;
        level->phaseStep = 1;
        break;
    }

    case 1: {
        level->phaseTime += dt;

        if (level->phaseTime > 2.0f) {
            void **table = level->introCurveTable;

            if (table != NULL) {
                u8 idx = g_championZoneEntries[level->startZone][level->aimZone];

                level->introCurve = GetKeroResource(g_scene->vm, (s32) table[idx]);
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
    }

    case 2:
        level->phaseTime += dt;
        if (FlyChampionIntroCurve(level, view)) {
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
static s32 FlyChampionIntroCurve(LevelData *level, SceneView *view) {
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

/**
 * @note Address: 0x800085E0
 * @note Size: 0x104
 * @note Match: 100%
 *
 g_championStateHandlers[6], reached only through UpdateLevelState's
 * dispatch, so it has the LevelPhaseHandler signature; it reads only the
 * level and `dt`.
 *
 * Two-phase per-frame body, gated by `ctx+2` (the "phase" scratch byte
 * `SetLevelSubState` zeroes on every sub-state transition):
 *
 * Phase 0 (first frame in this sub-state): appends the active player to
 * the finish order and marks them finished, so the per-frame draw loop
 * stops drawing them. Also writes the literal 4 to `ctx+0x778` (a scratch field
 * LevelStateUpdate separately reads back against the literal 6
 * while sub-state 6 is active). Rebuilds record-type 4's ~0x88-byte
 * curve/range descriptor into this level's already-allocated "resolved
 * course handle" (`*(TextBanner**)(ctx+0x85F4)`, see game/TextBanner.h)
 * via `SetTextBannerAnim`, resets the sub-state's own `+0x70C` float timer to
 * 0.0f, then advances the phase to 1.
 *
 * Phase 1 (every subsequent frame): accumulates the per-frame delta time
 * (`dt`) into `+0x70C` until it reaches >= 0.5s, then plays UI sound
 * 0x174 and advances the phase again (past 1, so this branch never
 * re-fires).
 *
 * Every frame regardless of phase: calls `IsTextBannerFinished` on that
 * same resolved-course handle, and once it reports true, ORs
 * `0x10000000` into `ctx+4` and returns 0; otherwise returns -1. The
 * completion signal lives in the `ctx+4` flag bit rather than the return
 * value, which never itself drives a sub-state transition (per
 * `UpdateLevelState`'s own dispatch rules).
 */
s32 UpdateChampionCompletionPhase(LevelData *levelData, PadSlot *pad, f32 dt) {

    if (levelData->phaseStep == 0) {
        RecordPlayerTurn();
        levelData->overlayMode = 4;
        SetTextBannerAnim(levelData->banner, 4, 0);
        levelData->phaseTime = 0.0f;
        levelData->phaseStep += 1;
    } else if (levelData->phaseStep == 1) {
        levelData->phaseTime += dt;
        if (levelData->phaseTime >= 0.5f) {
            PlayUISound(SFX_COURSE_COMPLETE);
            levelData->phaseStep += 1;
        }
    }

    if (IsTextBannerFinished(levelData->banner) != 0) {
        levelData->flags |= LEVEL_FLAG_TURN_ENDED;
        return LEVEL_PHASE_TURN_SETUP;
    }
    return LEVEL_PHASE_STAY;
}

/**
 * @note Address: 0x800085AC
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Transitions g_levelData's own leading state byte (+0x0) to `newState`:
 * no-op if `newState` is negative, and no-op if it already equals the
 * current value. On a change, saves the old value to +0x1 (a
 * "previous sub-state" byte), zeroes +0x2, and resets a per-sub-state
 * float timer at +0x70C to 0.0f, before storing `newState` itself at
 * +0x0. This is a DIFFERENT field than the main game state machine's own
 * g_gameStateIndex/g_nextGameStateIndex/g_prevGameStateIndex (see
 * game/GameState.h) - it lives inside the level-session blob
 * (g_levelData) that LevelState's InitLevelState allocates and
 * directly seeds with the literal values 8/9 (bypassing this setter for
 * that initial entry, consistent with there being no "previous
 * sub-state"/timer to reset yet). Called (at least) with the literal
 * states 4 and 6 - see EnterLevelSubStateThunks's
 * OpSetLevelSubState4/OpSetLevelSubState6.
 */
void SetLevelSubState(s32 newState) {
    LevelData *level = g_levelData;

    if (newState < 0) {
        return;
    }
    if (newState == level->subState) {
        return;
    }

    level->prevSubState = level->subState;
    level->subState = newState;
    level->phaseStep = 0;
    level->phaseTime = 0.0f;
}

/**
 * @note Address: 0x80008058
 * @note Size: 0x554
 * @note Match: 100%
 *
 * Sets up player `playerIndex` of a golf level from its transition-params
 * entry: copies the character's stats and the frog preset into the
 * player's record along with the entry's throw codes, pad slot, control
 * scheme and score, and resets the per-hole state. Then spawns the
 * character model (with its attached gimmick parts; kinds 9 and 10 hide
 * some animation channels), the frog, and for character 0 in modes 0, 1
 * and 3 the save slot's two companion frogs, and finally the catapult, all
 * at the level's start position and snapped to the ground.
 */
void SpawnLevelPlayer(LevelData *level, s32 playerIndex, LevelTransitionPlayerRecord *entry) {
    PlayerState *rec = &level->playerStates[playerIndex];
    Actor *actor;

    rec->character = entry->id;
    rec->stats = g_characterStats[entry->id];
    rec->preset = g_playerKindPresets[entry->frogKind];
    rec->preset.color = 3;
    rec->padSlotIndex = entry->padSlot;
    rec->score = entry->score;
    rec->controlScheme = entry->controlScheme;
    if (rec->padSlotIndex == -1) {
        g_levelTransitionParams.flags |= LEVEL_TRANSITION_FLAG_NO_WIND;
    }
    rec->stockedItems[0] = entry->stockedItems[0];
    rec->stockedItems[1] = entry->stockedItems[1];
    rec->stockedItems[2] = entry->stockedItems[2];
    rec->stockedItems[3] = entry->stockedItems[3];
    rec->stockedItems[4] = entry->stockedItems[4];
    rec->usedPendingItem = 0;
    rec->usedItemSlot = 0;
    rec->distances[1] = 0.0f;
    rec->distances[0] = 0.0f;
    rec->counts[2] = 0;
    rec->counts[1] = 0;
    rec->counts[0] = 0;
    rec->cpuAiScript = -1;
    rec->cpuAimPoint = -1;
    rec->cpuAccuracy = 100;

    if ((rec->parts[0] = SpawnSceneModel(g_scene, &g_gimmickModels[entry->id].msfPath, g_gimmickModels[entry->id].name)) != NULL) {
        actor = rec->parts[0];
        actor->pos = level->startPos;
        actor->flags |= SPAWNED_MODEL_FLAGS;
        actor->subtype = 1;
        ((RenderSlotExtraData *) actor->extraData)->scale = 20.0f;
        ((RenderSlotExtraData *) actor->extraData)->modelKind = entry->id;
        ((RenderSlotExtraData *) actor->extraData)->modelScale = 0.35f;
        ((RenderSlotExtraData *) actor->extraData)->playerIndex = playerIndex;
        SnapActorToGroundHeight(actor);
        rec->parts[2] = NULL;
        rec->parts[1] = NULL;
        SpawnAttachedGimmickModels(rec, entry->id);
        switch (entry->id) {
        case 9:
            SetAnimChannelNodeFlag(rec->parts[0], 6, FALSE);
            break;
        case 10:
            SetAnimChannelNodeFlag(rec->parts[0], 6, FALSE);
            SetAnimChannelNodeFlag(rec->parts[1], 6, FALSE);
            SetAnimChannelNodeFlag(rec->parts[2], 6, FALSE);
            SetAnimChannelNodeFlag(rec->parts[1], 5, FALSE);
            SetAnimChannelNodeFlag(rec->parts[2], 5, FALSE);
            break;
        }
    }

    if ((rec->frog = SpawnSceneModel(g_scene, &g_playerModelPresets[entry->frogKind].msfPath, g_playerModelPresets[entry->frogKind].name)) != NULL) {
        actor = rec->frog;
        actor->pos = level->startPos;
        actor->flags |= SPAWNED_MODEL_FLAGS;
        actor->subtype = 2;
        ((RenderSlotExtraData *) actor->extraData)->scale = rec->preset.params[0];
        if (level->courseIndex >= COURSE_HYPNOTRON_1 && level->courseIndex < COURSE_TUTORIAL) {
            ((RenderSlotExtraData *) actor->extraData)->scale *= 0.5f;
        }
        ((RenderSlotExtraData *) actor->extraData)->modelKind = entry->frogKind;
        ((RenderSlotExtraData *) actor->extraData)->modelScale = 0.1f;
        SnapActorToGroundHeight(actor);
    }

    rec->frogs[0] = NULL;
    rec->frogs[1] = NULL;
    rec->frogs[2] = NULL;
    if ((level->levelMode == LEVEL_MODE_SOLO || level->levelMode == LEVEL_MODE_CHAMPION || level->levelMode == LEVEL_MODE_UNUSED_3) && entry->id == 0) {
        rec->frogs[0] = rec->frog;
        SpawnCompanionFrog(&rec->frogs[1], g_currentSaveSlot->partyFrogs[1]);
        SpawnCompanionFrog(&rec->frogs[2], g_currentSaveSlot->partyFrogs[2]);
    }

    if ((rec->catapult = SpawnSceneModel(g_scene, &g_catapultMsfPath, "capapult")) != NULL) {
        actor = GetCatapult(rec);
        actor->pos = level->startPos;
        actor->flags |= (ACTOR_FLAG_ROTATED | ACTOR_FLAG_MARKER) | ACTOR_FLAG_HIDDEN;
        actor->subtype = 0xC;
        ((RenderSlotExtraData *) actor->extraData)->scale = 0.2f;
        ((RenderSlotExtraData *) actor->extraData)->modelKind = entry->catapultKind;
        ((RenderSlotExtraData *) actor->extraData)->modelScale = 0.2f;
        SnapActorToGroundHeight(actor);
    }

    AimPlayerAtTarget(level, playerIndex);
}

/**
 * @note Address: 0x80007D50
 * @note Size: 0x308
 * @note Match: 100%
 *
 * Spawns the gimmick model attached to `player`'s model of `kind` (10: g_tanb,
 * 13/14: g_poch, both into parts[1]; 20: g_tanr into parts[2]) at the
 * character model's position, then spawns whatever attaches to that one in
 * turn. Returns the first model spawned, or NULL.
 */
Actor *SpawnAttachedGimmickModels(PlayerState *player, s32 kind) {
    s32 part;
    s32 slot;
    Actor *actor;
    u8 *extra;

    switch (kind) {
    case 13:
    case 14:
        part = 0x16;
        slot = 0;
        break;
    case 10:
        part = 0x14;
        slot = 0;
        break;
    case 20:
        part = 0x15;
        slot = 1;
        break;
    default:
        return NULL;
    }
    actor = player->parts[slot + 1] = (Actor *) SpawnSceneModel(g_scene, &g_gimmickModels[part].msfPath, g_gimmickModels[part].name);
    if (actor != NULL) {
        actor->pos = player->parts[0]->pos;
        actor->flags |= player->parts[0]->flags;
        actor->flags &= ~ACTOR_FLAG_MARKER;
        actor->subtype = 0xE;
        extra = actor->extraData;
        ((RenderSlotExtraData *) extra)->scale = ((RenderSlotExtraData *) player->parts[0]->extraData)->scale;
        ((RenderSlotExtraData *) extra)->modelKind = part;
        ((RenderSlotExtraData *) extra)->modelScale = ((RenderSlotExtraData *) player->parts[0]->extraData)->modelScale;
        SpawnAttachedGimmickModels(player, part);
        return actor;
    }
    return NULL;
}

/**
 * @note Address: 0x80007C20
 * @note Size: 0x130
 * @note Match: 100%
 *
 * Turns the level's slot-7 render slot to a random heading: a turn about Y
 * of up to half a circle either way (pi * (2 * random - 1)). The third row
 * of that turn is kept in `level->windDir` and the slot gets all three rows as
 * its basis, is flagged (0x20000040), re-checked and given InstallChannel6ScrollMtx as its
 * callback. `level->windSpeed` becomes 0 when the level flags say so (bit 0 of
 * the transition flags, or `levelMode` being 1), otherwise a random 0 to 2.5.
 */
void RandomizeWind(LevelData *level) {
    AlignedMtx44 turn;
    Actor *slot;

    RotYToMtx44(turn.m, 3.1415927f * (2.0f * MTRandomFloat() - 1.0f));
    level->windDir.x = turn.m[2][0];
    level->windDir.y = turn.m[2][1];
    level->windDir.z = turn.m[2][2];
    if ((g_levelTransitionParams.flags & LEVEL_TRANSITION_FLAG_NO_WIND) || level->levelMode == LEVEL_MODE_CHAMPION) {
        level->windSpeed = 0.0f;
    } else {
        level->windSpeed = 2.5f * MTRandomFloat();
    }
    slot = g_actorTable[7];
    if (slot != NULL) {
        slot->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
        slot->rot[0].x = turn.m[0][0];
        slot->rot[0].y = turn.m[0][1];
        slot->rot[0].z = turn.m[0][2];
        slot->rot[1].x = turn.m[1][0];
        slot->rot[1].y = turn.m[1][1];
        slot->rot[1].z = turn.m[1][2];
        slot->rot[2].x = turn.m[2][0];
        slot->rot[2].y = turn.m[2][1];
        slot->rot[2].z = turn.m[2][2];
        FlagParentGroup(slot);
        slot->callback = InstallChannel6ScrollMtx;
    }
}

/**
 * @note Address: 0x80007B88
 * @note Size: 0x98
 * @note Match: 100%
 *
 * Draws a marker billboard over every other player still in play (active,
 * not finished, frog flag 0x40 set). `scene` is not read.
 */
void DrawLevelSlotHighlights(LevelData *level, Scene *scene) {
    s32 i;

    for (i = 0; i < level->playerCount; i++) {
        PlayerState *player = &level->playerStates[i];

        if (level->activePlayer == i) {
            continue;
        }
        if (player->strokeCount == 0) {
            continue;
        }
        if (player->finished != 0) {
            continue;
        }
        if ((player->frog->flags & ACTOR_FLAG_HIDDEN) == 0) {
            continue;
        }

        DrawPlayerMarkerBillboard(level, player->frog, i);
    }
}

/**
 * @note Address: 0x80007774
 * @note Size: 0x414
 * @note Match: 100%
 *
 * Called from `UpdateLevelState`'s draw path as part of the camera-
 * relative UI billboard rect group (`GetViewportRect`/
 * `GetChannelMtx`/`InverseAffineMtx44`/`TransformPoint`/`DrawDebugHighlightRect`/
 * `DrawShapeNodeUnculled`/`SetViewportRect`). `actorObj` is unused.
 *
 * Builds a camera-relative transform: `GetChannelMtx(2, camMtx)` /
 * `GetChannelMtx(1, viewMtx)` write 2 camera matrices, a fresh identity
 * channel matrix is bound via `SetChannelMtx`, `TransposeMtx44InPlace` post-
 * processes `camMtx`, then both `camMtx` and `viewMtx` are affine-
 * inverted (`InverseAffineMtx44`) - `invCam`'s own 3rd column (row-wise +0x8/
 * +0x18/+0x28/+0x38) is negated first (a Z-axis flip). `ConcatMtx44`
 * concatenates `invCam`/`invView` into the channel matrix.
 *
 * Computes a scale from `rect` (an `{x, y, w, h}` rect, `scale` scaled
 * by `2.0f`) and the rounded texture-space center pixel
 * (`(w|h)*0.5f + x|y`), converts the 4 screen-space rect corners
 * (`x0`=left, `y0`=top, `x1`=right, `y1`=bottom) into 4 3D points (constant
 * `z` = `-1e-05f`), transforms them by the channel matrix
 * (`TransformPoints(mtx, dst, src, count)`), sets a fixed alpha-blended/Z-tested/untextured render
 * state, then draws the 4 transformed points as a triangle strip (a
 * quad) with a fixed per-corner color gradient (red/yellow/green/cyan) -
 * a debug or selection-highlight rect, not a normal textured UI element.
 */
void DrawDebugHighlightRect(ViewportRect *rect, void *actorObj, f32 x0, f32 y0, f32 x1, f32 y1, f32 scale) {
    f32 scaleX, bottom, left, right, scaleY, top;
    s32 centerX, centerY;
    AlignedMtx44 channelMtx;
    AlignedMtx44 viewMtx;
    AlignedMtx44 camMtx;
    AlignedMtx44 invView;
    AlignedMtx44 invCam;
    f32 points[4][3];

    GetChannelMtx(2, camMtx.m);
    GetChannelMtx(1, viewMtx.m);
    Mtx44Identity(channelMtx.m);
    SetChannelMtx(RS_MTX_MODEL, channelMtx.m);
    TransposeMtx44InPlace(camMtx.m);
    InverseAffineMtx44(invCam.m, camMtx.m);

    invCam.m[0][2] = -invCam.m[0][2];
    invCam.m[1][2] = -invCam.m[1][2];
    invCam.m[2][2] = -invCam.m[2][2];
    invCam.m[3][2] = -invCam.m[3][2];

    InverseAffineMtx44(invView.m, viewMtx.m);
    ConcatMtx44(channelMtx.m, invCam.m, invView.m);

    scaleX = (2.0f * scale) / rect->width;
    centerX = ((rect->width / 2.0f) + rect->x);
    centerY = ((rect->height / 2.0f) + rect->y);
    scaleY = (2.0f * scale) / rect->height;

    left = scaleX * (x0 - centerX);
    top = scaleY * (centerY - y0);
    points[0][0] = left;
    points[0][1] = top;
    points[0][2] = -1e-05f;
    right = scaleX * (x1 - centerX);
    points[1][0] = right;
    points[1][1] = top;
    bottom = scaleY * (centerY - y1);
    points[1][2] = -1e-05f;
    points[2][0] = left;
    points[2][1] = bottom;
    points[2][2] = -1e-05f;
    points[3][0] = right;
    points[3][1] = bottom;
    points[3][2] = -1e-05f;

    TransformPoints(channelMtx.m, points, points, 4);

    SetRenderOption(RENDER_OPTION_COLOR_ALPHA_UPDATE, COLOR_ALPHA_UPDATE_ALPHA);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, FALSE);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, FALSE);
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, FALSE);
    SetRenderOption(RENDER_OPTION_CULL_MODE, GX_CULL_NONE);
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, TRUE);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, TRUE);
    SetRenderOption(RENDER_OPTION_Z_COMPARE_FUNC, GX_ALWAYS);
    SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, FALSE);
    BindTexture(NO_TEXTURE);
    SetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 0);
    SetChannelParams(0, CHANNEL_FIELD_MAT_SRC, GX_SRC_VTX);
    SetChannelParams(2, CHANNEL_FIELD_MAT_SRC, GX_SRC_VTX);
    SetTevOrder(0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    SetTexCoordGenCount(0);
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
    FlushChannelState();

    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 4);
    GXPosition3f32(points[0][0], points[0][1], points[0][2]);
    GXColor4u8(0xFF, 0, 0, 0xFF);
    GXPosition3f32(points[1][0], points[1][1], points[1][2]);
    GXColor4u8(0xFF, 0xFF, 0, 0xFF);
    GXPosition3f32(points[2][0], points[2][1], points[2][2]);
    GXColor4u8(0, 0xFF, 0, 0xFF);
    GXPosition3f32(points[3][0], points[3][1], points[3][2]);
    GXColor4u8(0, 0xFF, 0xFF, 0xFF);
    GXEnd();

    SetRenderOption(RENDER_OPTION_Z_COMPARE_FUNC, GX_LEQUAL);
    SetRenderOption(RENDER_OPTION_COLOR_ALPHA_UPDATE, COLOR_ALPHA_UPDATE_ALL);
}

/* shared message/UI GX-render-state-cache blob - see MessageChannelParams.c
 * (SetChannelParams). */

/**
 * @note Address: 0x80007700
 * @note Size: 0x74
 * @note Match: 100%
 *
 * Builds an identity matrix, overwrites its [2][0] element with a float read
 * from g_levelData+0x860C, and installs it as channel 6's matrix via
 * SetChannelMtx. Sets bit 0x1 of g_renderState's own +0x6EB byte (part of the
 * shared message/UI GX-state blob, field not otherwise documented). Sets
 * texcoord-gen slot 0 to value 0x1E via SetTexCoordGenMtx. Always returns
 * 1.
 */
BOOL InstallChannel6ScrollMtx(Actor *node, void *item) {
    AlignedMtx44 mtx;

    Mtx44Identity(mtx.m);
    mtx.m[2][0] = g_levelData->windPhase;
    SetChannelMtx(RS_MTX_TEX_FIRST, mtx.m);

    g_renderState.texMtxSlotMask |= 1;
    SetTexCoordGenMtx(0, GX_TEXMTX0);

    return 1;
}

/**
 * @note Address: 0x8000759C
 * @note Size: 0x164
 * @note Match: 100%
 *
 * Draws the camera-target actor (render slot 8) as a small billboard in the
 * corner of the screen once `ctx->0x2F4` has reached 0.1. It places the actor
 * in camera space, highlights its rect in the full viewport, then draws the
 * actor through a 96x96 corner viewport and restores the full one. The
 * champion mode's level draw (UpdateLevelState) calls it.
 */
void DrawCameraTargetBillboard(LevelData *level, Scene *scene) {
    Actor *target = g_actorTable[7];

    if (target != NULL && level->windSpeed >= 0.1f) {
        ViewportRect savedViewport;
        AlignedMtx44 cameraMtx;
        AlignedMtx44 invCameraMtx;
        Vec offset;
        ViewportRect billboardViewport;

        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, FALSE);
        GetViewportRect(&savedViewport);
        GetChannelMtx(1, cameraMtx.m);
        InverseAffineMtx44(invCameraMtx.m, cameraMtx.m);

        offset.x = 0.0f;
        offset.y = -0.5f;
        offset.z = 8.0f;
        TransformPoint(&offset, &offset, invCameraMtx.m);
        target->pos = offset;

        billboardViewport = savedViewport;
        billboardViewport.x = 524.0f;
        billboardViewport.y = 0.0f;
        billboardViewport.width = 96.0f;
        billboardViewport.height = 96.0f;

        DrawDebugHighlightRect(&savedViewport, scene->activeView, billboardViewport.x, billboardViewport.y,
                               billboardViewport.x + billboardViewport.width, billboardViewport.y + billboardViewport.height,
                               scene->activeView->farZ);
        SetViewportRect(&billboardViewport, 0);
        DrawShapeNodeUnculled(scene->activeView, target, scene->shapeTable, NULL);
        SetViewportRect(&savedViewport, 0);
    }
}

/**
 * @note Address: 0x80007564
 * @note Size: 0x38
 * @note Match: 100%
 *
 * Marks the active player finished and appends them to the finish order.
 */
void RecordPlayerTurn(void) {
    LevelData *level = g_levelData;

    level->finishOrder[level->finishedCount] = level->activePlayer;
    level->playerStates[level->activePlayer].finished = TRUE;
    level->finishedCount += 1;
}

/**
 * @note Address: 0x80007420
 * @note Size: 0x144
 * @note Match: 100%
 *
 * Adds the pose of `actor` to the level's snapshot ring (64 entries) when it
 * is the level's player: SaveActorSnapshot's body written into the entry at
 * snapshotHead.
 */
void PushActorSnapshot(Actor *actor, RenderSlotExtraData *extra) {
    LevelData *level = g_levelData;

    if (level->snapshots != NULL && level->player == actor) {
        u8 writeIndex = level->snapshotHead;
        ActorSnapshot *ring;
        Mtx44 m;

        ring = &level->snapshots[writeIndex];
        level->snapshotHead = (writeIndex + 1) & ACTOR_SNAPSHOT_RING_MASK;
        if (level->snapshotCount < ACTOR_SNAPSHOT_RING_COUNT) {
            level->snapshotCount++;
        }
        ring->pose = extra->pose;
        ring->animIndex = extra->animIndex;
        ring->animTime = extra->animTime;
        ring->flags = extra->flags;
        ring->rootPos = extra->rootPos;
        ring->rootDelta = extra->rootDelta;
        ring->pos = actor->pos;
        m[0][0] = actor->rot[0].x;
        m[0][1] = actor->rot[1].x;
        m[0][2] = actor->rot[2].x;
        m[0][3] = 0.0f;
        m[1][0] = actor->rot[0].y;
        m[1][1] = actor->rot[1].y;
        m[1][2] = actor->rot[2].y;
        m[1][3] = 0.0f;
        m[2][0] = actor->rot[0].z;
        m[2][1] = actor->rot[1].z;
        m[2][2] = actor->rot[2].z;
        m[2][3] = 0.0f;
        m[3][0] = 0.0f;
        m[3][1] = 0.0f;
        m[3][2] = 0.0f;
        m[3][3] = 1.0f;
        Mtx44ToQuat(&ring->rot, m);
    }
}

/**
 * @note Address: 0x80007310
 * @note Size: 0x110
 * @note Match: 100%
 *
 * Records the actor's pose in `snapshot`; RestoreActorSnapshot's inverse. The
 * basis goes through a matrix whose columns are the actor's basis rows.
 */
void SaveActorSnapshot(ActorSnapshot *snapshot, Actor *actor, RenderSlotExtraData *extra) {
    AlignedMtx44 m;

    snapshot->pose = extra->pose;
    snapshot->animIndex = extra->animIndex;
    snapshot->animTime = extra->animTime;
    snapshot->flags = extra->flags;
    snapshot->rootPos = extra->rootPos;
    snapshot->rootDelta = extra->rootDelta;
    snapshot->pos = actor->pos;
    m.m[0][0] = actor->rot[0].x;
    m.m[0][1] = actor->rot[1].x;
    m.m[0][2] = actor->rot[2].x;
    m.m[0][3] = 0.0f;
    m.m[1][0] = actor->rot[0].y;
    m.m[1][1] = actor->rot[1].y;
    m.m[1][2] = actor->rot[2].y;
    m.m[1][3] = 0.0f;
    m.m[2][0] = actor->rot[0].z;
    m.m[2][1] = actor->rot[1].z;
    m.m[2][2] = actor->rot[2].z;
    m.m[2][3] = 0.0f;
    m.m[3][0] = 0.0f;
    m.m[3][1] = 0.0f;
    m.m[3][2] = 0.0f;
    m.m[3][3] = 1.0f;
    Mtx44ToQuat(&snapshot->rot, m.m);
}

/**
 * @note Address: 0x800071FC
 * @note Size: 0x114
 * @note Match: 100%
 *
 * Puts the actor back as `snapshot` recorded it: the render slot's pose,
 * animation, flags and root motion (posing the skeleton at the restored
 * animation time), the actor's position and its basis rows, which are the
 * columns of the matrix of the recorded quaternion.
 */
void RestoreActorSnapshot(ActorSnapshot *snapshot, Actor *actor, RenderSlotExtraData *extra) {
    AlignedMtx44 m;

    extra->pose = snapshot->pose;
    extra->animIndex = snapshot->animIndex;
    extra->animTime = snapshot->animTime;
    extra->flags = snapshot->flags;
    extra->rootPos = snapshot->rootPos;
    extra->rootDelta = snapshot->rootDelta;
    PoseAnimSkeleton(extra->skeleton, extra->animIndex & ANIM_INDEX_MASK, extra->animTime);
    actor->pos = snapshot->pos;
    QuatToMtx44(m.m, &snapshot->rot);
    SetActorRotFromMtxColumns(actor, m.m);
}

/**
 * @note Address: 0x800071AC
 * @note Size: 0x50
 * @note Match: 100%
 *
 * Moves the snapshot ring's tail to `steps` entries (at most snapshotCount)
 * behind its head, so AllocSnapshotRingSlot gives back the pose from `steps`
 * pushes ago. Returns 0 if there is no ring, else 1. Called by
 * RewindActorSnapshot.
 */
s32 RewindSnapshotRing(s32 steps) {
    if (LoadRingBufferArray() != NULL) {
        u8 held = g_levelData->snapshotCount;
        s32 dist = steps;

        if (dist > held) {
            dist = held;
        }

        dist = g_levelData->snapshotHead - dist;
        if (dist < 0) {
            dist += ACTOR_SNAPSHOT_RING_COUNT;
        }
        if (dist >= ACTOR_SNAPSHOT_RING_COUNT) {
            dist -= ACTOR_SNAPSHOT_RING_COUNT;
        }

        g_levelData->snapshotTail = dist;

        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x8000716C
 * @note Size: 0x40
 * @note Match: 100%
 *
 * Takes back the snapshot at snapshotTail and advances it, or returns NULL
 * if there is no ring or the tail has caught up with snapshotHead.
 *
 * The ring pointer comes from its own `static inline` helper, and
 * `g_levelData` is read into `level` right before the `ring != NULL` check;
 * the match needs both.
 */
ActorSnapshot *AllocSnapshotRingSlot(void) {
    LevelData *level;
    ActorSnapshot *ring = LoadRingBufferArray();
    level = g_levelData;

    if (ring != NULL) {
        u8 head = level->snapshotHead;
        u8 tail = g_levelData->snapshotTail;

        if (tail != head) {
            ring += tail;
            g_levelData->snapshotTail = (tail + 1) & ACTOR_SNAPSHOT_RING_MASK;
            return ring;
        }
    }
    return NULL;
}

/**
 * @note Address: 0x80006F3C
 * @note Size: 0x204
 * @note Match: 100%
 *
 * The direction the active player's stick points in the world, flat on the
 * ground: takes the player's pad slot (the one that player record's
 * padSlotIndex names, or returns 0 when it has none) and looks at the main
 * stick, then the sub stick. For the first that is tilted it turns the
 * stick vector (x, y, 0), each axis over 74, by the active view's camera
 * axes, zeroes the result's y and normalises it into `out`, returning 1
 * when that has a length. Returns 0 when neither stick is tilted.
 */
s32 GetStickWorldDirection(Vec *out) {
    SceneView *view = g_scene->activeView;
    LevelData *level = g_levelData;
    s8 padSlot = level->playerStates[level->activePlayer].padSlotIndex;
    s32 i;
    PadSlot *pad;
    Vec stick;
    AlignedMtx44 basis;
    f32 zero;

    if (padSlot == -1) {
        return 0;
    }
    zero = 0.0f;
    i = 0;
    pad = g_levelData->pads[padSlot];
    do {
        if (i == 0) {
            stick.x = pad->prevStickX / 74.0f;
            stick.y = 0.0f;
            stick.z = pad->prevStickY / 74.0f;
        } else {
            stick.x = pad->prevSubstickX / 74.0f;
            stick.y = 0.0f;
            stick.z = pad->prevSubstickY / 74.0f;
        }
        if (ComputeDistance3D(&stick.x) > zero) {
            f32 flat;

            basis.m[0][0] = view->camera.right.x;
            basis.m[0][1] = view->camera.right.y;
            basis.m[0][2] = view->camera.right.z;
            basis.m[0][3] = zero;
            basis.m[1][0] = view->camera.up.x;
            basis.m[1][1] = view->camera.up.y;
            basis.m[1][2] = view->camera.up.z;
            basis.m[1][3] = zero;
            basis.m[2][0] = view->camera.forward.x;
            basis.m[2][1] = view->camera.forward.y;
            basis.m[2][2] = view->camera.forward.z;
            basis.m[2][3] = zero;
            basis.m[3][0] = zero;
            basis.m[3][1] = zero;
            basis.m[3][2] = zero;
            basis.m[3][3] = 1.0f;
            flat = stick.z;
            stick.y = flat;
            stick.z = zero;
            RotatePoint(out, &stick, basis.m);
            out->y = 0.0f;
            if (NormalizeVec3(out) > 1e-07f) {
                return 1;
            }
        }
        i++;
    } while (i < 2);
    return 0;
}

/**
 * @note Address: 0x80006AA4
 * @note Size: 0x498
 * @note Match: 100%
 *
 * Uses stocked item `kind` (1-18, the g_stockedItemTable* order: 1 Frog-Fuel
 * ... 6 FlyDar, 11 Fly-Bye ...) on the active player's frog; returns 1 when it
 * takes effect. Called from the in-level Picwick item menu (LevelPicwickMenu.c) with
 * PlayerState.stockedItems[slot], which already holds item + 1.
 *
 * An item already in effect (level->activeItem >= 0) is finished first:
 * 5 restores a saved value, 4/12 recompute the sweep speed, and the item
 * icon actor (level->itemIcon) is unlinked. Items 1-3 (the Fuel items) lower
 * the frog's preset.color by 2, 4 or down to 3 and recompute the sweep speed;
 * they do nothing on a model-kind-0xB frog. Every other item attaches the item
 * icon actor to the frog, showing the shape of g_actorTable[kind + 0x12A],
 * and stays in effect as level->activeItem = kind, which the gameplay code
 * tests (e.g. FrogInFlyReach in Fly.c: FlyDar widens a fly's reach, Fly-Bye
 * turns it off). 4/12 (Jump-Pump, Frocket) also speed the sweep up 1.3 times.
 */
s32 UseStockedItem(s32 kind) {
    LevelData *level = g_levelData;
    PlayerState *rec = &level->playerStates[level->activePlayer];

    if ((kind != ITEM_FROG_FUEL) && (kind != ITEM_POWER_FUEL) && (kind != ITEM_BETA_RIBBOTIN)) {
        s32 pending = level->activeItem;
        if (pending >= 0) {
            switch (pending) {
            case ITEM_WING:
                level->sweep.sideAccel = level->savedSideAccel;
                break;
            case ITEM_FROCKET:
            case ITEM_JUMP_PUMP:
                level->sweep.speed = CalcProjectileSpeed(20.0f * rec->stats.launchSpeedScale, level->sweep.angle, level->sweep.gravityScale);
                level->sweep.speed *= g_launchSpeedScales[rec->preset.color];
                if ((level->activeItem == ITEM_FROCKET) || (level->activeItem == ITEM_JUMP_PUMP) || (level->flags & LEVEL_FLAG_LAUNCH_BOOST)) {
                    level->sweep.speed *= 1.3f;
                }
                level->sweep.maxSpeed = level->sweep.speed;
                break;
            }
            level->activeItem = -1;
            *(u32 *) ((u8 *) (level->itemIcon) + 0x10) |= 0x20000040;
            UnpoolActor(level->itemIcon);
            PoolActor(NULL, level->itemIcon);
        }
    }

    {
        Actor *channel = rec->frog;
        RenderSlotExtraData *target = channel->extraData;
        if ((target->modelKind == 0xB) && (((kind - ITEM_FROG_FUEL) <= 1U) || (kind == ITEM_BETA_RIBBOTIN))) {
            return 1;
        }
    }

    switch (kind) {
    case ITEM_FROG_FUEL:
        if (rec->preset.color != 0) {
            rec->preset.color -= 1;
            if (rec->preset.color != 0) {
                rec->preset.color -= 1;
            }
            level->sweep.speed = CalcProjectileSpeed(20.0f * rec->stats.launchSpeedScale, level->sweep.angle, level->sweep.gravityScale);
            level->sweep.speed *= g_launchSpeedScales[rec->preset.color];
            if ((level->activeItem == ITEM_FROCKET) || (level->activeItem == ITEM_JUMP_PUMP) || (level->flags & LEVEL_FLAG_LAUNCH_BOOST)) {
                level->sweep.speed *= 1.3f;
            }
            level->sweep.maxSpeed = level->sweep.speed;
            {
                Actor *channel = rec->frog;
                SetThrowKindTexture(channel, channel->extraData);
            }
            return 1;
        }
        break;
    case ITEM_POWER_FUEL:
        if (rec->preset.color != 0) {
            rec->preset.color -= 1;
            if (rec->preset.color != 0) {
                rec->preset.color -= 1;
                if (rec->preset.color != 0) {
                    rec->preset.color -= 1;
                    if (rec->preset.color != 0) {
                        rec->preset.color -= 1;
                    }
                }
            }
            level->sweep.speed = CalcProjectileSpeed(20.0f * rec->stats.launchSpeedScale, level->sweep.angle, level->sweep.gravityScale);
            level->sweep.speed *= g_launchSpeedScales[rec->preset.color];
            if ((level->activeItem == ITEM_FROCKET) || (level->activeItem == ITEM_JUMP_PUMP) || (level->flags & LEVEL_FLAG_LAUNCH_BOOST)) {
                level->sweep.speed *= 1.3f;
            }
            level->sweep.maxSpeed = level->sweep.speed;
            {
                Actor *channel = rec->frog;
                SetThrowKindTexture(channel, channel->extraData);
            }
            return 1;
        }
        break;
    case ITEM_BETA_RIBBOTIN:
        if (rec->preset.color >= 4U) {
            rec->preset.color = 3;
            level->sweep.speed = CalcProjectileSpeed(20.0f * rec->stats.launchSpeedScale, level->sweep.angle, level->sweep.gravityScale);
            level->sweep.speed *= g_launchSpeedScales[rec->preset.color];
            if ((level->activeItem == ITEM_FROCKET) || (level->activeItem == ITEM_JUMP_PUMP) || (level->flags & LEVEL_FLAG_LAUNCH_BOOST)) {
                level->sweep.speed *= 1.3f;
            }
            level->sweep.maxSpeed = level->sweep.speed;
            {
                Actor *channel = rec->frog;
                SetThrowKindTexture(channel, channel->extraData);
            }
            return 1;
        }
        break;
    case ITEM_WING:
        /* Saved for restoring when the item is finished. */
        *(u32 *) &level->savedSideAccel = *(u32 *) &level->sweep.sideAccel;
        goto case4_12;
    case ITEM_JUMP_PUMP:
    case ITEM_FROCKET:
        level->sweep.speed *= 1.3f;
        level->sweep.maxSpeed = level->sweep.speed;
        /* fallthrough */
    case ITEM_FLYDAR:
    case ITEM_FROG_GUARD:
    case ITEM_SLO_MO_MAKER:
    case ITEM_SUPER_SPRING:
    case ITEM_INSTA_ICE:
    case ITEM_FLY_BYE:
    case ITEM_SCUBA_FROG:
    case ITEM_DE_BOUNCER:
    case ITEM_POWER_STAR:
    case ITEM_ROCK:
    case ITEM_LUCKY_PLAQUE:
    case4_12:
        if (SnapActorToAttachPoints(rec->frog, level->itemIcon) != 0) {
            UnpoolActor(level->itemIcon);
            PoolActor(rec->frog, level->itemIcon);
            level->activeItem = kind;
            {
                Actor *slot = g_actorTable[kind + 0x12A];
                *(u16 *) ((u8 *) (level->itemIcon) + 0x14) = slot->shapeIndex;
            }
            level->itemIcon->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
            {
                Actor *node = level->itemIcon;
                u16 idx = node->shapeIndex;
                ShapeRecord *shape = g_scene->shapeTable->entries[idx].shape;

                node->extentMin.x = shape->min.x;
                node->extentMin.y = shape->min.y;
                node->extentMin.z = shape->min.z;
                node->extentMax.x = shape->max.x;
                node->extentMax.y = shape->max.y;
                node->extentMax.z = shape->max.z;
            }
            return 1;
        }
        break;
    }
    return 0;
}

/**
 * @note Address: 0x80006A7C
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Ends stocked item `id` if it is the active one (g_levelData->activeItem,
 * set by UseStockedItem): sets it to -1 and returns 1; otherwise returns 0.
 * ResetWalkerForLaunch ends Super-Spring (9) this way.
 */
s32 CancelActiveItem(s32 id) {
    if (g_levelData->activeItem == id) {
        g_levelData->activeItem = -1;
        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x80006A30
 * @note Size: 0x4C
 * @note Match: 100%
 *
 * Adds `delta` to the active player's counts[index], unless the sum
 * would pass 0xFFFF; an index outside [0, 3) does nothing.
 */
void AddPlayerSlotCounterDelta(s32 index, s32 delta) {
    PlayerState *player = &g_levelData->playerStates[g_levelData->activePlayer];
    s32 sum;

    if (index >= 3) {
        return;
    }
    if (index < 0) {
        return;
    }

    sum = player->counts[index] + delta;
    if (sum > 0xFFFF) {
        return;
    }
    player->counts[index] = sum;
}

/**
 * @note Address: 0x800069F4
 * @note Size: 0x3C
 * @note Match: 100%
 *
 * Adds `delta` to the active player's distances[index]; an index outside
 * [0, 2) does nothing.
 */
void AddPlayerSlotFloatDelta(s32 index, f32 delta) {
    PlayerState *player = &g_levelData->playerStates[g_levelData->activePlayer];

    if (index >= 2) {
        return;
    }
    if (index < 0) {
        return;
    }

    player->distances[index] += delta;
}

/**
 * @note Address: 0x80006888
 * @note Size: 0x16C
 * @note Match: 100%
 *
 * A getter over the level data for the event scripts: `kind` picks the
 * value (0-19) and `player` is the player index some of them read.
 * Returns 0 for a kind out of range.
 */
s32 GetLevelDataValue(s32 kind, s32 player) {
    LevelData *level = g_levelData;
    s32 result = 0;

    switch (kind) {
    case 0:
        result = level->finishBonus;
        break;
    case 1:
        result = level->subState;
        break;
    case 2:
        result = level->phaseStep;
        break;
    case 3:
        result = level->turnsTaken + 1;
        break;
    case 4:
        result = (s32) level->playerStates[level->activePlayer].parts[0];
        break;
    case 17:
        result = (s32) level->playerStates[level->activePlayer].parts[1];
        break;
    case 18:
        result = (s32) level->playerStates[level->activePlayer].parts[2];
        break;
    case 5:
        result = (s32) level->playerStates[level->activePlayer].frog;
        break;
    case 6:
        result = ((RenderSlotExtraData *) level->playerStates[player].parts[0]->extraData)->modelKind;
        break;
    case 7:
        result = ((RenderSlotExtraData *) level->playerStates[level->activePlayer].frog->extraData)->modelKind;
        break;
    case 8:
        result = level->levelMode;
        break;
    case 9:
        result = level->startZone + 1;
        break;
    case 10:
        result = level->aimZone + 1;
        break;
    case 11:
        result = level->playerStates[level->activePlayer].strokeIndex;
        break;
    case 12:
        result = level->playerStates[player].finished;
        break;
    case 13:
        result = level->playerStates[player].score;
        break;
    case 14:
        result = level->playerCount;
        break;
    case 15:
        result = level->activePlayer;
        break;
    case 16:
        result = level->playerStates[player].padSlotIndex == -1;
        break;
    case 19:
        result = level->playerStates[player].controlScheme;
        break;
    }
    return result;
}

/**
 * @note Address: 0x8000684C
 * @note Size: 0x3C
 * @note Match: 100%
 *
 * If g_levelData's flags already have bit 0x800 or bit 0x20 set, returns
 * immediately (already flagged, nothing to do). Otherwise increments the
 * sticky byte counter stickyErrorCount, and once it reaches 3, sets flags bit 0x20. Reads as an error/retry
 * counter that becomes "sticky" after 3 occurrences.
 */
void IncrementStickyErrorCounter(void) {
    LevelData *level = g_levelData;
    u32 flags = level->flags;
    s32 count;

    if ((flags & LEVEL_FLAGS_ROUND_ENDING) != 0) {
        return;
    }

    count = level->stickyErrorCount + 1;
    level->stickyErrorCount = count;

    if ((u8) count < 3) {
        return;
    }

    level->flags = level->flags | LEVEL_FLAG_SHOT_LOST;
}

/**
 * @note Address: 0x800065CC
 * @note Size: 0x284
 * @note Match: 100%
 *
 * Points the active player's aim at `target`: the point is kept as
 * `aimPoint` and the flat unit direction to it from `aimFrom` as `aimDir`,
 * which becomes the facing of the active player's frog; the rest of its basis
 * is rebuilt from that (side = up x facing, up = facing x side). Its aim marker
 * parts are put back in place (the marker too unless the aim target is locked,
 * flag 1). The view then follows: in view status 1 the eye goal is put on the
 * line behind the frog at the eye's current distance and the view is flagged
 * 2; in status 3 the arc-chase eye point is kept on that line likewise, with
 * its height left alone. Other statuses are left as they are.
 */
void PointAimAt(Vec *target) {
    LevelData *lv = g_levelData;

    lv->aimPoint = *target;
    ComputeNormalizedXZDelta(&lv->aimDir, &lv->aimFrom, &lv->aimPoint);
    AimLevelPlayerAlongDirection(lv, &lv->sweep);
}

/**
 * @note Address: 0x80006414
 * @note Size: 0x1B8
 * @note Match: 100%
 *
 * Swaps `newFrog` in as the active player's frog and returns the old one.
 * The new frog takes the old one's position and orientation, and the
 * player's preset is reloaded from `g_playerKindPresets[kind]` (keeping strokeIndex as
 * the throw kind for kind 0xB, otherwise resetting it to 3). The old frog is
 * hidden and the new one shown; the new frog's extra data takes the preset's
 * scale (halved on courses 0x18-0x1C) and the old frog's flags, pose and
 * animation.
 */
Actor *SwapActivePlayerActor(s32 kind, Actor *newFrog) {
    s32 isKindB = (kind == 0xB);
    LevelData *level = g_levelData;
    PlayerKindPreset *preset = &g_playerKindPresets[kind];
    PlayerState *rec = &level->playerStates[level->activePlayer];
    Actor *oldFrog = rec->frog;

    newFrog->pos = oldFrog->pos;
    newFrog->rot[0] = oldFrog->rot[0];
    newFrog->rot[1] = oldFrog->rot[1];
    newFrog->rot[2] = oldFrog->rot[2];

    rec->frog = newFrog;
    rec->preset = *preset;

    if (isKindB) {
        rec->preset.color = rec->strokeIndex;
    } else {
        rec->preset.color = 3;
    }

    newFrog->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    oldFrog->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;

    {
        RenderSlotExtraData *newExtra = newFrog->extraData;
        RenderSlotExtraData *oldExtra = oldFrog->extraData;

        newExtra->scale = rec->preset.params[0];
        if ((level->courseIndex >= COURSE_HYPNOTRON_1) && (level->courseIndex < COURSE_TUTORIAL)) {
            newExtra->scale *= 0.5f;
        }

        newExtra->flags = oldExtra->flags;
        newExtra->pose = oldExtra->pose;
        newExtra->prevPose = oldExtra->prevPose;
        SwitchAnimChannel(newFrog, oldExtra->animIndex);
        newExtra->animSpeed = oldExtra->animSpeed;
    }

    return oldFrog;
}

/**
 * @note Address: 0x800063F8
 * @note Size: 0x1C
 * @note Match: 100%
 *
 * Sets the active player's launchBoostPending (LevelData +0x92) to 1.
 */
void GrantActivePlayerLaunchBoost(void) {
    PlayerState *rec = &g_levelData->playerStates[g_levelData->activePlayer];
    rec->launchBoostPending = 1;
}

/**
 * @note Address: 0x800063B4
 * @note Size: 0x44
 * @note Match: 100%
 *
 * Reads `g_levelData`'s own byte at +0x85f0. Returns 0 if it's exactly 0x1d,
 * 4 if it's exactly 0x1c, otherwise `(byte - 8) / 4` (signed division).
 */
s32 GetCoursePlanetIndex(void) {
    s32 byte = g_levelData->courseIndex;

    switch (byte) {
    case 0x1c:
        return 4;
    case 0x1d:
        return 0;
    }
    return (byte - 8) / 4;
}

/**
 * @note Address: 0x80006360
 * @note Size: 0x54
 * @note Match: 100%
 *
 * Fades `g_screenFadeOverlay` from `g_messageDimColor` to `g_messageDimClearColor`
 * (Champion mode's fade colors, same pair StrokePlayLevelState's
 * own DismissLevelMessageOnStart uses), kind 2, over 0.2/0.1, then sets
 * its easing type to 2. No caller is known.
 */
void StartChampionFade(void) {
    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 2, &g_messageDimColor, &g_messageDimClearColor, 0.2f, 0.1f);
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 2);
}

/**
 * @note Address: 0x800062DC
 * @note Size: 0x84
 * @note Match: 100%
 *
 * Whether this frame's per-substate dispatch should wait on the level
 * message: returns 0 (run the dispatch) if the active player (`ctx[0xE]`)
 * has no pad slot, if that pad holds the reset combo START+X+B (which also
 * sets g_resetButtonPressed), or if the substate `ctx[0]` is one of the
 * terminal states 5, 7, 8, 9 or 0xA; otherwise returns the message-pending
 * byte `ctx[0x8618]`.
 */
s32 IsLevelMessageHoldingDispatch(LevelData *level, PadSlot *pad, f32 dt) {
    s32 slot = level->playerStates[level->activePlayer].padSlotIndex;

    if (slot == -1) {
        return 0;
    }
    if ((pad->held & (PAD_BUTTON_START | PAD_BUTTON_X | PAD_BUTTON_B))
            == (PAD_BUTTON_START | PAD_BUTTON_X | PAD_BUTTON_B)) {
        g_resetButtonPressed = TRUE;
        return 0;
    }
    if (level->subState == LEVEL_PHASE_LOADING_SCREEN || level->subState == LEVEL_PHASE_RESULTS_TRANSITION || level->subState == LEVEL_PHASE_DIALOG || level->subState == LEVEL_PHASE_PICWICK_MENU || level->subState == LEVEL_PHASE_COURSE_INTRO) {
        return 0;
    }
    return level->messageShown;
}

/**
 * @note Address: 0x8000623C
 * @note Size: 0xA0
 * @note Match: 100%
 *
 * If the level message hasn't been shown yet (`ctx[0x8619]` clear) and
 * START was just pressed, clears the message-pending flag `ctx[0x8618]` and
 * fades g_screenFadeOverlay out from the message dim (30% black)
 * to clear (g_messageDimColor -> g_messageDimClearColor, kind 2, easing type 2).
 * `dt` is unused.
 */
void DismissLevelMessageOnStart(LevelData *level, PadSlot *activePad, f32 dt) {
    GetLanguage();

    switch (level->messageKind) {
    case 0:
        if (activePad->trg & PAD_BUTTON_START) {
            level->messageShown = 0;
            OnLevelMessageClosed(0);
            SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 2, &g_messageDimColor, &g_messageDimClearColor, 0.2f, 0.1f);
            SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 2);
        }
        break;
    }
}

/**
 * @note Address: 0x80006238
 * @note Size: 0x4
 * @note Match: 100%
 *
 * The init/update/exit target of g_gameStates' sentinel entry
 * (GAME_STATE_COUNT, see include/game/GameState.h) - all three slots.
 */
void NoStateHandler(void) {
}
