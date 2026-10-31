#include <dolphin/types.h>
#include <dolphin/mtx.h>

#include "game/TextureCatalog.h"
#include "game/Scene.h"
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/CameraMatrices.h"
#include "game/PlanetSelectState.h"
#include "game/PlanetSelect.h"
#include "game/ClearDepthSortedDrawList.h"
#include "game/CatmullRomSpline.h"
#include "game/MathConstants.h"
#include "game/MtxRowConcat.h"
#include "game/Vec3Math.h"
#include "game/PsVec.h"
#include "game/RenderPipelineState.h"
#include "game/GameStates.h"
#include "game/RenderPipeline.h"
#include "game/SceneCamera.h"
#include "game/SceneLight.h"
#include "game/UnitAxes.h"
#include "game/DrawDepthSortedDrawList.h"
#include "dolphin/pad.h"
#include "game/Color4f.h"
#include "game/LevelTransitionParams.h"
#include "game/WorldHub.h"
#include "game/WorldHubCourse.h"
#include "musyx/musyx.h"

#define PLANET_SELECT_FIRST_ACTOR 5
#define PLANET_SELECT_PLANET_COUNT 5
#include <string.h>

#include "game/AssetTables.h"
#include "game/DvdReadMode.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/PollPads.h"
#include "game/SelectScreenState.h"
#include "game/PlayUISound.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/ScreenFadeOverlay.h"
#include "game/ScreenFade.h"
#include "game/Font.h"
#include "game/WidgetRecords.h"
#include "game/PadTriggerPopup.h"
#include "game/SetupHelpPopupWidget.h"
#include "game/LocalizedText.h"
#include "game/FadeState.h"
#include "game/TrigPoly.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/DrawQuad.h"
#include "game/TevSlotOption.h"
#include "game/WidgetRecord.h"
#include "doom/z_zone.h"
#include "game/AmbientSoundChannel.h"
#include "game/FrontEnd.h"
#include "game/SaveSlotState.h"
#include "game/TextureCacheFade.h"
#include "game/SfxIds.h"

static const Color4f kGroupBColor = {0.0f, 0.0f, 0.0f, 1.0f};
static const Color4f kGroupAColor = {0.0f, 0.0f, 0.0f, 0.0f};
/* The colors of PlanetSelectConfirmPhase's timer-only (kind 2) screen fade,
 * the same pair as game/FrontEnd.c's StartBootFinalLoadFade. */
static const Color4f kFadeOutStart = {0.0f, 0.0f, 0.0f, 0.0f};
static const Color4f kFadeOutEnd = {0.0f, 0.0f, 0.0f, 1.0f};

extern Actor *g_actorTable[];

extern f32 g_worldHubPlanetTilts[5];

typedef s32 (*PlanetSelectPhaseFn)(PlanetSelectState *state, s32 trgOr, s32 heldOr, f32 dt);

PlanetSelectPhaseFn g_planetSelectPhaseHandlers[2] = {
    PlanetSelectPickPhase,
    PlanetSelectConfirmPhase,
};

TexturedRect g_planetSelectRects[4] = {
    { 424, 43, 624, 107, 0, 0, 12800, 8192 },
    { 424, 43, 624, 107, 0, 8192, 12800, 16384 },
    { 499, 27, 547, 51, 12800, 0, 15872, 3072 },
    { 499, 107, 547, 131, 12800, 3072, 15872, 6144 },
};

TexturedRect g_planetSelectBackRect = { 81, 59, 177, 91, 0, 12288, 12288, 16384 };

/* Scales planet `index` (its actor `planet`) up by its selection highlight. */
static inline void GrowPlanet(PlanetSelectState *state, Actor *planet, s32 index) {
    f32 scale;

    planet->flags |= ACTOR_FLAG_SCALED;
    scale = 0.5f * GetHermiteWeight01(state->slots[index].highlight) + 1.0f;
    planet->scale.z = scale;
    planet->scale.y = scale;
    planet->scale.x = scale;
}

/**
 * @note Address: 0x80084E30
 * @note Size: 0x224
 * @note Match: 100%
 *
 * GAME_STATE_PLANET_SELECT (14)'s init. See game/PlanetSelectState.h for
 * the PlanetSelectState struct.
 */
void InitPlanetSelectState(void) {
    Scene *scene = g_scene;
    s32 sizeOut;
    u8 *asset;

    g_selectScreenState.planetSelect = Z_Malloc(sizeof(PlanetSelectState));
    memset(g_selectScreenState.planetSelect, 0, sizeof(PlanetSelectState));
    g_selectScreenState.planetSelect->phase = 0;

    ResetScene(scene);
    ResetFontAtlases();
    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();
    SetDvdReadMode(1);
    LoadStateScene(scene, g_stateAssetTable, FALSE, NULL);

    asset = LoadDvdAssetEntry(&g_mapSelCatPath, &sizeOut);
    if (asset != NULL) {
        TextureCatalog *catalog = (TextureCatalog *) asset;

        FlushTextureCacheEntry(&g_selectScreenState.planetSelect->texCacheEntry16C, asset + catalog->offsets[1],
                               catalog->offsets[2] - catalog->offsets[1], 0x530);
        FlushTextureCacheEntry(&g_selectScreenState.planetSelect->texCacheEntry178, asset + catalog->offsets[2],
                               catalog->offsets[3] - catalog->offsets[2], 0x530);
    }
    g_selectScreenState.planetSelect->dvdAssetEntry = asset;

    scene->activeView->status = SCENE_VIEW_IDLE;
    {
        Actor *slot0 = g_actorTable[0];
        Actor *slot2;
        slot0->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
        slot2 = g_actorTable[2];
        slot2->rot[0].x = -1.0f;
        slot2->rot[0].y = 0.0f;
        slot2->rot[0].z = 0.0f;
        slot2->rot[1].x = 0.0f;
        slot2->rot[1].y = 1.0f;
        slot2->rot[1].z = 0.0f;
        slot2->rot[2].x = 0.0f;
        slot2->rot[2].y = 0.0f;
        slot2->rot[2].z = -1.0f;
        SetupWorldHubScene(g_selectScreenState.courseSelect, scene);
    }

    SetSyncDvdRead();
    g_levelTransitionParams.mode0 = -1;
    g_levelTransitionParams.mode1 = -1;
    g_levelTransitionParams.flags = LEVEL_TRANSITION_FLAG_NO_WIND; /* real store is a halfword, matches this field's already-documented "+0x96 flag bit" role */

    {
        AlignedColor4f groupB;
        AlignedColor4f groupA;

        groupB.c = kGroupBColor;
        groupA.c = kGroupAColor;
        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &groupB.c, &groupA.c, 1.0f, 0.5f);
    }

    g_screenFadeOverlay.flags |= SCREEN_FADE_FLAG_STARTED;
    g_fadeState.phase = 0;
    g_frameTimeNeedsReset = 1;
}

/**
 * @note Address: 0x80084DB4
 * @note Size: 0x7C
 * @note Match: 100%
 *
 * See game/PlanetSelectState.h for the full writeup.
 */
void ExitPlanetSelectState(void) {
    SetAmbientSoundChannel(0, 0);

    if ((g_selectScreenState.planetSelect)->helpOverlayHandle != 0) {
        ReleasePadTriggerPopupRecord((void *) (g_selectScreenState.planetSelect)->helpOverlayHandle);
    }
    if ((g_selectScreenState.planetSelect)->dvdAssetEntry != NULL) {
        Z_Free((g_selectScreenState.planetSelect)->dvdAssetEntry);
        (g_selectScreenState.planetSelect)->dvdAssetEntry = NULL;
    }

    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();
    ResetScene(g_scene);

    FREE(g_selectScreenState.planetSelect);
}

static void DrawPlanetSelectPrompt(PlanetSelectState *state);

/**
 * @note Address: 0x80084990
 * @note Size: 0x424
 * @note Match: 100%
 *
 * See game/PlanetSelectState.h for the full writeup.
 */
void UpdatePlanetSelectState(s32 elapsedFrames) {
    s32 tick;
    PlanetSelectState *state = g_selectScreenState.planetSelect;
    Scene *scene = g_scene;
    s32 newPhase;
    f32 dt = 1.0f / 30.0f;

    state->highlightPulsePhase += elapsedFrames * dt;
    if (state->highlightPulsePhase > (12.0f * PI_F)) {
        state->highlightPulsePhase -= (12.0f * PI_F);
    }

    for (tick = 0; tick < elapsedFrames; tick++) {
        s32 input;
        s32 heldOr;
        s32 i;

        PollPads(state->pads, tick);

        /* OR together the `trg` (and, separately, `held`) bits of every
         * human player's pad. */
        heldOr = 0;
        input = 0;
        for (i = 0; i < g_levelTransitionParams.playerCount; i++) {
            int padSlot = g_levelTransitionParams.players[i].padSlot;
            if (padSlot >= 0) {
                input |= state->pads[padSlot]->trg;
                heldOr |= state->pads[padSlot]->held;
            }
        }

        /* PlanetSelectPickPhase reads `heldOr` for the help button and
         * the stick/d-pad moves; PlanetSelectConfirmPhase reads neither. */
        newPhase = g_planetSelectPhaseHandlers[state->phase](state, input, heldOr, dt);
        if (newPhase >= 0 && newPhase != state->phase) {
            state->prevPhase = state->phase;
            state->phase = newPhase;
            state->phaseStarted = 0;
            state->helpRequested = 0;
        }

        if (state->helpRequested != 0) {
            if (state->helpOverlayHandle == 0) {
                state->helpOverlayHandle = (u32) SetupHelpPopupWidget(4, -1, &state->texCacheEntry178);
            }
        } else if (state->helpOverlayHandle != 0) {
            ReleasePadTriggerPopupRecord((void *) state->helpOverlayHandle);
            state->helpOverlayHandle = 0;
        }

        TickChampionSceneFrame(scene, dt);
        UpdateActiveWidgetRecords(input, dt);
        UpdateActivePadTriggerPopupRecords(dt, input);
        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            AdvanceScreenFadeOverlay(&g_screenFadeOverlay, dt);
        }
        if (g_fadeState.phase != 0) {
            UpdateFadeState(&g_fadeState, dt);
        }
    }

    ResetRenderState();
    DrawPlanetSelectScene(state, scene, dt);
    SetScreenRenderState();

    DrawPlanetSelectPrompt(state);

    BindTexture(state->texCacheEntry178.boundIndex);
    ClearVtxDesc(0);
    SetVtxAttr(0, 9, 1, 1, 3, 0);
    SetVtxAttr(0, 0xD, 1, 1, 3, 0xE);
    FlushChannelState();
    DrawQuad(&g_planetSelectBackRect, 1);

    DrawActiveWidgetRecords();
    DrawActivePadTriggerPopupRecords();
    if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
        DrawScreenFadeOverlay(&g_screenFadeOverlay);
    }
    if (g_fadeState.phase != 0) {
        DrawFadeState(&g_fadeState);
    }
    RestoreRenderState();
    FinishFrameCopy();
}

/* Clears player `player`'s score and round fields. */
static inline void ClearPlayerRound(s32 player) {
    g_levelTransitionParams.players[player].score = 0;
    g_levelTransitionParams.players[player].catapultKind = 0;
    g_levelTransitionParams.players[player].unused1 = 0;
}

/* Moves the highlight to the target slot and shows its description (but
 * for the two planets still locked). */
static inline void SelectTargetPlanet(PlanetSelectState *state) {
    state->slots[state->selectedIndex].highlight = 0.0f;
    state->slots[state->targetIndex].highlight = 1.0f;
    state->selectedIndex = state->targetIndex;
    state->transitionBlend = 0.0f;

    if ((g_currentSaveSlot->rivalWins[11] != 0 || state->selectedIndex != 2) &&
        (g_currentSaveSlot->rivalWins[4] != 0 || state->selectedIndex != 4)) {
        SetWidgetRecordText(state->widget, g_selectionDescriptions[GetLanguage()][state->selectedIndex]);
    }
}

/**
 * @note Address: 0x80084370
 * @note Size: 0x620
 * @note Match: 100%
 *
 * g_planetSelectPhaseHandlers phase-handler table entry 0 - VS mode's
 * planet picker: a 5-entry (0-4, wraps both directions) cursor over the
 * planets, which RotateWorldCarousel turns around their orbit as the
 * cursor moves.
 *
 * On its first tick in this phase (state->phaseStarted == 0) it opens the text
 * widget (state->widget) showing the current planet's name and
 * description (g_selectionDescriptions), resets selectedIndex/targetIndex
 * to 0 and lights slot 0's highlight.
 *
 * Every tick: holding X requests the help overlay (state->helpRequested = 1)
 * and returns; otherwise state->helpRequested is cleared.
 *
 * While a move is in progress (selectedIndex != targetIndex),
 * transitionBlend runs from 0 toward +1 or -1 by dt, turning the carousel
 * (RotateWorldCarousel) and crossfading the two planets' highlights; at
 * +-1 the move ends on the target planet (SelectTargetPlanet), which also
 * refreshes the widget text.
 *
 * Otherwise, A picks the planet. Planets 2 and 4 are locked until
 * rivalWins[11] / rivalWins[4] are set; a locked pick plays SFX_MENU_NOT_ALLOWED.
 * A valid pick closes the widget and fills g_generatedCourse for that
 * planet: the player's character, no intro movie, the planet as `world`,
 * and four holes on the planet's four stages (8 + planet * 4 .. +3) in a
 * random order, each with a random mode (0-5). g_activeCourse is pointed
 * at it, every player's round is cleared, the first hole's stage and
 * g_holeModePairs entry are loaded into g_levelTransitionParams,
 * courseHole is reset, SFX_MENU_DECIDE plays and it returns 1 to advance to
 * PlanetSelectConfirmPhase.
 *
 * Holding left/right starts a move to the next/previous planet (wrapping
 * over 0-4); pressing up/down clears/sets g_levelTransitionParams.flags
 * bit 0, which picks the tab UpdatePlanetSelectState highlights. A tab
 * change or a new move plays SFX_MENU_CURSOR; a new move also clears the
 * widget text.
 */
s32 PlanetSelectPickPhase(PlanetSelectState *state, s32 trgOr, s32 heldOr, f32 dt) {
    if (state->phaseStarted == 0) {
        state->widget = AllocWidgetRecord(0x4A, 0x13C, 0xE, 5);
        if (state->widget != NULL) {
            state->widget->flags &= ~WIDGET_FLAG_OPENING;
            state->widget->flags |= WIDGET_FLAG_NO_WAIT | WIDGET_FLAG_NO_BOX | WIDGET_FLAG_REVEAL_ALL | WIDGET_FLAG_CLOSE_AT_ONCE;
            SetWidgetTextOrigin(state->widget, 8, 8);
            state->widget->color = 0xFFFFFFFF;
            SetWidgetRecordCellSize(state->widget, 0x12, 0x18);
            SetWidgetRecordText(state->widget, g_selectionDescriptions[GetLanguage()][state->selectedIndex]);
        }

        state->selectedIndex = 0;
        state->targetIndex = 0;
        state->slots[state->selectedIndex].highlight = 1.0f;
        state->phaseStarted = 1;
    }

    if (heldOr & PAD_BUTTON_X) {
        state->helpRequested = 1;
        return -1;
    }
    state->helpRequested = 0;

    if (state->selectedIndex != state->targetIndex) {
        if (state->transitionBlend > 0.0f) {
            state->transitionBlend += dt;
            RotateWorldCarousel(state->selectedIndex, state->targetIndex, state->transitionBlend);
            if (state->transitionBlend >= 1.0f) {
                SelectTargetPlanet(state);
            } else {
                state->slots[state->selectedIndex].highlight -= dt;
                state->slots[state->targetIndex].highlight += dt;
            }
        } else if (state->transitionBlend < 0.0f) {
            state->transitionBlend -= dt;
            RotateWorldCarousel(state->selectedIndex, state->targetIndex, state->transitionBlend);
            if (state->transitionBlend <= -1.0f) {
                SelectTargetPlanet(state);
            } else {
                state->slots[state->selectedIndex].highlight -= dt;
                state->slots[state->targetIndex].highlight += dt;
            }
        }
    } else {
        s32 soundId = -1;
        s8 oldTarget = state->targetIndex;

        if (trgOr & PAD_BUTTON_A) {
            WorldHubCourse *course = &g_generatedCourse;

            if ((g_currentSaveSlot->rivalWins[11] == 0 && oldTarget == 2) ||
                (g_currentSaveSlot->rivalWins[4] == 0 && oldTarget == 4)) {
                PlayUISound(SFX_MENU_NOT_ALLOWED);
                return -1;
            }

            if (state->widget != NULL) {
                CloseWidgetRecord(state->widget);
                state->widget = NULL;
            }

            {
                s32 i;
                s32 usedMask;

                course->characterId = g_levelTransitionParams.players[0].id;
                course->introMovie = -1;
                course->requiredProgress = 0;
                course->world = state->targetIndex;

                /* Each draw is retried until it picks an unused offset, so
                 * the four holes get a random permutation of {0,1,2,3}. */
                for (i = usedMask = 0; i < 4; i++) {
                    s32 bit;
                    s32 draw;
                    do {
                        draw = MTRandomSmall() & 3;
                        bit = 1 << draw;
                    } while (usedMask & bit);
                    usedMask |= bit;
                    course->holes[i].stage = draw + state->targetIndex * 4 + 8;
                    course->holes[i].mode = MTRandomSmall() % 6;
                }

                g_activeCourse = course;
                ClearPlayerRound(0);
                ClearPlayerRound(1);
                ClearPlayerRound(2);
                ClearPlayerRound(3);
                g_levelTransitionParams.courseIndex = course->holes[0].stage;
                g_pendingStageIndex = course->holes[0].stage;
                g_levelTransitionParams.mode0 = g_holeModePairs[course->holes[0].mode][0];
                g_levelTransitionParams.mode1 = g_holeModePairs[course->holes[0].mode][1];
                g_currentSaveSlot->courseHole = 0;
            }

            PlayUISound(SFX_MENU_DECIDE);
            return 1;
        }

        if (heldOr & (PAD_SYNTH_STICK_LEFT | PAD_BUTTON_LEFT)) {
            state->transitionBlend += dt;
            state->targetIndex = state->selectedIndex + 1;
            if (state->targetIndex >= 5) {
                state->targetIndex = 0;
            }
        } else if (heldOr & (PAD_SYNTH_STICK_RIGHT | PAD_BUTTON_RIGHT)) {
            state->transitionBlend -= dt;
            state->targetIndex = state->selectedIndex - 1;
            if (state->targetIndex < 0) {
                state->targetIndex = 4;
            }
        }

        if (g_levelTransitionParams.flags & LEVEL_TRANSITION_FLAG_NO_WIND) {
            if (trgOr & (PAD_SYNTH_STICK_UP | PAD_BUTTON_UP)) {
                soundId = SFX_MENU_CURSOR;
                g_levelTransitionParams.flags &= ~LEVEL_TRANSITION_FLAG_NO_WIND;
            }
        } else if (trgOr & (PAD_SYNTH_STICK_DOWN | PAD_BUTTON_DOWN)) {
            soundId = SFX_MENU_CURSOR;
            g_levelTransitionParams.flags |= LEVEL_TRANSITION_FLAG_NO_WIND;
        }

        if (state->selectedIndex != state->targetIndex) {
            soundId = SFX_MENU_CURSOR;
            ClearWidgetRecordText(state->widget);
        }

        if (soundId != -1) {
            PlayUISound(soundId);
        }
    }

    return -1;
}

/**
 * @note Address: 0x80084260
 * @note Size: 0x110
 * @note Match: 100%
 *
 * g_planetSelectPhaseHandlers phase-handler table entry 1 - runs once
 * PlanetSelectPickPhase (entry 0) confirms a pick and returns 1. On its
 * first tick (state->phaseStarted == 0) it starts a one-second timer on
 * g_screenFadeOverlay (SCREEN_FADE_OVERLAY_KIND_TIMER, as
 * FrontEndAwaitSaveSlotSelectLoad does); once the timer completes it
 * queues the move to GAME_STATE_NOW_LOADING through MainLoop's pending
 * transition. It always returns -1, so the phase never changes again. This
 * is the GAME_STATE_NOW_LOADING step of the 14->19 chain UpdateVsSetupWizard
 * describes.
 */
s32 PlanetSelectConfirmPhase(PlanetSelectState *state, s32 trgOr, s32 heldOr, f32 dt) {
    if (state->phaseStarted == 0) {

        {
            AlignedColor4f colorStart;
            AlignedColor4f colorEnd;

            colorStart.c = kFadeOutStart;
            colorEnd.c = kFadeOutEnd;
            SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 2, &colorStart.c, &colorEnd.c, 1.0f, 0.1f);
        }
        SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
        state->phaseStarted = 1;
    }

    if (g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration) {
        g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
        g_nextGameStateIndex = GAME_STATE_NOW_LOADING;
    }

    return -1;
}

/**
 * @note Address: 0x80083E94
 * @note Size: 0x3CC
 * @note Match: 100%
 *
 * Draws this screen's 3D scene through scene view 1, DrawWorldHubScene's
 * twin (the two screens share their planet carousel): the selected planet
 * and the one being moved to are grown by their highlight, the background
 * model (render slot 10) is drawn without fog and the centre model (slot 2)
 * in fog, then each planet's spin advances and its rotation is rebuilt,
 * tilted by g_worldHubPlanetTilts about the axis perpendicular to its
 * position. Unlike the world hub's, the centre model does not spin here.
 */
void DrawPlanetSelectScene(PlanetSelectState *state, Scene *scene, f32 dt) {
    SceneView *view;
    Actor *planet;
    s32 i;
    Actor *slot;
    Vec axis;
    AlignedMtx44 rot;
    AlignedMtx44 tilt;

    view = ActivateSceneView(scene, 1);

    i = state->selectedIndex;
    planet = g_actorTable[PLANET_SELECT_FIRST_ACTOR + i];
    GrowPlanet(state, planet, i);
    if (i != state->targetIndex) {
        Actor *target;

        i = state->targetIndex;
        target = g_actorTable[PLANET_SELECT_FIRST_ACTOR + i];
        GrowPlanet(state, target, i);
    }

    SetChannelMtx(RS_MTX_PROJECTION, view->projMtx);
    BuildCameraViewMtx(&view->camera, view->viewMtx);
    SetChannelMtx(RS_MTX_VIEW, view->viewMtx);
    UpdateSceneViewPlanes(view);
    SetSceneLightEnabled(scene->lights, 0, FALSE);
    SetSceneLightEnabled(scene->lights, 3, TRUE);
    SubmitSceneLights(scene->lights, view);
    scene->activeView->drawStream = scene->drawStream;
    ClearDepthSortedDrawList(scene->drawStream);
    SetRenderOption(RENDER_OPTION_UNUSED_8B, 0);

    if ((slot = g_actorTable[10]) != NULL) {
        Actor *next = slot->next;

        slot->next = NULL;
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, FALSE);
        slot->flags &= ~ACTOR_FLAG_HIDDEN;
        DrawRenderTree(scene, g_actorTable[10]);
        slot->next = next;
        slot->flags |= ACTOR_FLAG_HIDDEN;
    }

    if ((slot = g_actorTable[2]) != NULL) {
        slot->flags &= ~ACTOR_FLAG_HIDDEN;
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, TRUE);
        SetRenderOption(RENDER_OPTION_FOG_START_Z, 0x42200000); /* 40.0f */
        SetRenderOption(RENDER_OPTION_FOG_END_Z, 0x428C0000);   /* 70.0f */
        SetRenderOption(RENDER_OPTION_FOG_COLOR, 0);
        SetRenderOption(RENDER_OPTION_FOG_TYPE, GX_FOG_PERSP_LIN);
        DrawRenderTree(scene, slot);
        DrawDepthSortedDrawList(view, scene->drawStream);
        slot->flags |= ACTOR_FLAG_HIDDEN;
    }

    SetSceneLightEnabled(scene->lights, 0, TRUE);
    SetSceneLightEnabled(scene->lights, 3, FALSE);

    for (i = 0; i < PLANET_SELECT_PLANET_COUNT; i++) {
        if ((slot = g_actorTable[PLANET_SELECT_FIRST_ACTOR + i]) != NULL) {
            state->slots[i].spinAngle = dt * state->slots[i].spinSpeed + state->slots[i].spinAngle;
            if (state->slots[i].spinAngle > (2.0f * PI_F)) {
                state->slots[i].spinAngle -= (2.0f * PI_F);
            } else if (state->slots[i].spinAngle < -(2.0f * PI_F)) {
                state->slots[i].spinAngle += (2.0f * PI_F);
            }
            RotYToMtx44(rot.m, state->slots[i].spinAngle);
            NormalizeVec3Into(&axis, &slot->pos);
            CrossVec(&g_unitAxes[1], &axis, &axis);
            NormalizeVec3(&axis);
            AxisAngleToMtx44(tilt.m, &axis, g_worldHubPlanetTilts[i]);
            ConcatMtx44(rot.m, rot.m, tilt.m);
            slot->rot[0] = *(Vec *) rot.m[0];
            slot->rot[1] = *(Vec *) rot.m[1];
            slot->rot[2] = *(Vec *) rot.m[2];
        }
    }
}

/* The prompt over the planets: one pair of its quads (which pair depends
 * on bit 0 of the transition flags), the second pulsing in alpha with
 * highlightPulsePhase. Called by UpdatePlanetSelectState. */
static void DrawPlanetSelectPrompt(PlanetSelectState *state) {
    f32 blend = (0.5f * SinPoly(8.0f * state->highlightPulsePhase)) + 0.5f;
    u32 tint;

    BindTexture(state->texCacheEntry16C.boundIndex);
    ClearVtxDesc(0);
    SetVtxAttr(0, 9, 1, 1, 3, 0);
    SetVtxAttr(0, 0xD, 1, 1, 3, 0xE);
    SetVtxAttr(0, 0xB, 1, 1, 5, 0);
    SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 4);
    SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_APREV, 0);
    FlushChannelState();

    tint = (u8) (s32) (255.0f * blend) | 0xFFFFFF00;
    if (!(g_levelTransitionParams.flags & LEVEL_TRANSITION_FLAG_NO_WIND)) {
        DrawColoredQuad(&g_planetSelectRects[0], 1, -1);
        DrawColoredQuad(&g_planetSelectRects[3], 1, tint);
    } else {
        DrawColoredQuad(&g_planetSelectRects[1], 1, -1);
        DrawColoredQuad(&g_planetSelectRects[2], 1, tint);
    }
}
