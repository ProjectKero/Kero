#include <dolphin/types.h>
#include "game/CharacterNameTable.h"
#include <string.h>
#include "game/WorldHubState.h"
#include "game/SelectScreenState.h"
#include "game/Scene.h"
#include "game/CollisionNode.h"
#include "game/SaveSlotState.h"
#include "game/RenderPipelineState.h"
#include "game/DrawItemListSetup.h"
#include "game/DolphinRuntimeState.h"
#include "game/ActivateSceneView.h"
#include "game/SceneCamera.h"
#include "game/SceneViewHelpers.h"
#include "game/UpdateSceneViewProjection.h"
#include "game/SetVec3Fields.h"
#include "game/CheckRenderSlotState.h"
#include "game/GetTextureCacheSlot.h"
#include "game/GetNodePrimitiveTextureId.h"
#include "game/SceneLight.h"
#include "game/SinCosPoly.h"
#include "game/MTRandomFloat.h"
#include "game/HermiteBasis.h"
#include "game/SetChannelMtx.h"
#include "game/ClearStreamBuffer.h"
#include "game/DrawRenderTree.h"
#include "game/fn_8012DD0C.h"
#include "game/CollisionTree.h"
#include "game/BuildRotationMatrices.h"
#include "game/NormalizeVec3Into.h"
#include "game/Vec3NormalizeH.h"
#include "game/MtxRowConcat.h"
#include "game/UnitAxes.h"
#include "game/PsVec.h"
#include "game/AlignedMtx44.h"
#include "game/fabsf.h"
#include "game/DrawQuad.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawEngineFlush.h"
#include "game/Message.h"
#include "game/ResourceSlotTable.h"
#include "game/GetLanguage.h"
#include "game/UpdateTextScrollTimer.h"
#include "game/SetupHelpPopupWidget.h"
#include "game/PadTriggerPopup.h"
#include "game/PlayUISound.h"
#include "game/macros.h"
#include "game/MTRandom.h"
#include "game/WorldHubCourse.h"
#include "game/LevelTransitionParams.h"
#include "game/GameState.h"
#include "game/Movie.h"
#include "game/HeapFreeThunk.h"
#include "thp/THPPlayer.h"
#include "game/GetGlobalStateField.h"
#include "game/sweep_80043D68.h"
#include "game/CreateTextWindow.h"
#include "game/SetTextWindowBuffer.h"
#include "game/fn_800482D4.h"
#include "game/AmbientSoundChannel.h"
#include "game/RenderSlotPose.h"

extern const f32 lbl_8029D384; /* 1.0f */
extern const f32 lbl_8029D390; /* 0.0f */
extern const f32 lbl_8029D39C; /* 0.87266463f: 50 degrees */
extern const f32 lbl_8029D3A0; /* 0.1f */
extern const f32 lbl_8029D3A4; /* 200.0f */
extern const f32 lbl_8029D3A8; /* -40.0f */
extern const f32 lbl_8029D3AC; /* pi */
extern const f32 lbl_8029D3B0; /* 180.0f */
extern const f32 lbl_8029D3B4; /* 15.0f */
extern const f32 lbl_8029D3B8; /* 5.0f */
extern const f32 lbl_8029D3BC; /* pi / 2 */
extern const f32 lbl_8029D3C0; /* pi / 6 */
extern const f32 lbl_8029D3C4; /* pi / 12 */
extern const f32 lbl_8029D3C8; /* 0.5f */
extern const f32 lbl_8029D3CC; /* 2 pi */
extern const f32 lbl_8029D3D0; /* -2 pi */
extern const f32 lbl_8029D3D4; /* 322.0f */
extern const f32 lbl_8029D3D8; /* 2.0f */


/* The world hub's render slots: 2 the centre model, 3 and 4 models whose
 * textures it rebinds, 10 the background, and the carousel planets at
 * WORLD_HUB_PLANET_SLOT + world. */
#define WORLD_HUB_PLANET_SLOT 5
#define WORLD_HUB_WORLD_COUNT 5

/**
 * @note Address: 0x80043D4C
 * @note Size: 0x1C
 * @note Match: 100.00% (fuzzy)
 *
 * Returns g_selectScreenState's own +0x1C field if g_selectScreenState is non-NULL, else
 * NULL. Sole caller is CheckObjectTrigger (game/ObjectTriggerCheck.c),
 * which uses the result as a target object pointer when g_gameStateIndex is
 * GAME_STATE_WORLD_HUB (3).
 */
void *GetGlobalStateField(void) {
    if (g_selectScreenState.courseSelect != NULL) {
        return g_selectScreenState.courseSelect->field0x1C;
    }
    return NULL;
}

/**
 * @note Address: 0x80043D68
 * @note Size: 0x14C
 * @note Match: 100% (fuzzy)
 *
 * Plays movie `movieIndex` (with its subtitles) on the world hub, which
 * enters phase 9 to show it; does nothing if that movie slot is empty or
 * the movie can't be opened. Reached from the actor-event opcode
 * OpForwardActorInitValue3.
 */
void PlayWorldHubMovie(s32 movieIndex) {
    WorldHubState *state = g_selectScreenState.courseSelect;
    char **path;
    Movie *movie;
    TextWindowState *textWindow;

    state->movie = NULL;
    path = &g_moviePaths[movieIndex];
    state->textWindow = NULL;
    if (*path != NULL && (movie = CreateMovie()) != NULL) {
        SetAmbientSoundChannel(0, 0);
        SetMovieDrawRect(movie, 0, 0, 640, 480);
        if (OpenMovie(movie, path, FALSE, FALSE)) {
            THPPlayerSetVolume(movie->player, 100, 0);
            PlayMovie(movie);
            textWindow = CreateTextWindow(movieIndex, GetLanguage(), 0x18B, 0x280, 0x1A4, 0x280);
            state->textWindow = textWindow;
            if (textWindow != NULL) {
                SetTextWindowBuffer(state->textWindow, 1);
            }
            state->movieIndex = movieIndex;
            state->movie = movie;
            state->prevPhase = state->phase;
            state->phase = 9;
            state->phaseEntered = 0;
            fn_800482D4(state->field0x1CC, 0);
            SetRenderSlotPose(state->posedActor, 0);
            return;
        }
        DestroyMovie(movie);
    }
}

/**
 * @note Address: 0x80043EB4
 * @note Size: 0xE8
 *
 * World hub phase 9, entered by PlayWorldHubMovie: plays movie
 * `movieIndex` (one of Champion mode's cutscenes, started by the hub's
 * event scripts) with its subtitles. When it stops playing, or START is
 * pressed on a movie already watched, closes it, frees the subtitles,
 * marks the movie watched in the save slot and returns to the phase the
 * hub came from.
 */
s32 UpdateWorldHubMovie(WorldHubState *state, PadSlot *pad, f32 dt) {
    UpdateMovieState(state->movie, dt);
    if (state->textWindow != NULL) {
        UpdateTextScrollTimer(state->textWindow, state->movie);
    }
    if (((g_padStatus->trg & PAD_BUTTON_START) && (g_currentSaveSlot->moviesSeen & (1 << state->movieIndex))) ||
        GetMovieState(state->movie) != MOVIE_PLAYING) {
        CloseMovie(state->movie);
        DestroyMovie(state->movie);
        if (state->textWindow != NULL) {
            HeapFreeThunk(state->textWindow);
            state->textWindow = NULL;
        }
        g_currentSaveSlot->moviesSeen |= 1 << state->movieIndex;
        state->field0x14F = 1;
        state->movie = NULL;
        return state->prevPhase;
    }
    return -1;
}

/**
 * @note Address: 0x80043F9C
 * @note Size: 0x4A0
 * @note Match: 99.71% (fuzzy)
 *
 * Sets up the world hub's 3D scene: scene view 1 as a 512x512 camera
 * looking at the carousel, a camera light, the five planets spaced 72
 * degrees apart on a circle of radius 15, random spins for the centre
 * model (render slot 2) and each planet, and each world's course list:
 * every course the save slot's progress has reached, plus two fixed rows
 * for every world that has one (or is in the save slot's own world mask).
 *
 * NonMatching: register numbering only (the scene view and the planet
 * loop's counters), plus the (f32) cast's int-to-float bias constant,
 * which retail takes from the TU's pool (lbl_8029D388).
 */
void SetupWorldHubScene(WorldHubState *state, Scene *scene) {
    SceneView *view;
    CollisionNode *slot;
    SceneLight *light;
    WorldHubCourse *course;
    WorldHubWorld *world;
    f32 sinAngle;
    f32 cosAngle;
    s32 i;

    if ((slot = (CollisionNode *) g_renderSlotHandleTable[2]) != NULL) {
        slot->flags |= 0x40;
        slot->treeState = 9;
    }
    if ((slot = (CollisionNode *) g_renderSlotHandleTable[9]) != NULL) {
        CollisionNode *source = (CollisionNode *) g_renderSlotHandleTable[19];

        slot->pos = source->pos;
        source->pos.x = lbl_8029D390;
        source->pos.y = lbl_8029D390;
        source->pos.z = lbl_8029D390;
        CheckRenderSlotState((void **) slot);
    }

    state->overrideTextureId = -1;
    view = ActivateSceneView(scene, 1);
    memset(view, 0, sizeof(SceneView));
    SetSceneViewViewport(view, 0x200, 0x200, 0x100, 0x100, lbl_8029D39C);
    SetSceneViewDepthRange(view, 0, 0xFFFFFF, lbl_8029D3A0, lbl_8029D3A4);
    ResetSceneViewCameraAxes(view);
    SetVecXYZ(&view->camera.eye.x, lbl_8029D390, lbl_8029D390, lbl_8029D3A8);
    UpdateSceneViewProjection(view);
    BuildCameraViewMtx(&view->camera, view->viewMtx);
    fn_800BDA6C(view);

    if (state->overrideTextureId != -1 && (slot = (CollisionNode *) g_renderSlotHandleTable[3]) != NULL) {
        DrawItemList *binding = GetTextureCacheSlot(
            g_renderState.texBindingCache, g_scene->shapeTable->entries[slot->shapeIndex].shape->firstPrimitive.textureId);

        binding->items->unk8 = g_selectScreenState.courseSelect->overrideTextureId;
    }

    if ((light = AddSceneLight(scene->lights)) != NULL) {
        light->desc.type = LIGHT_CAMERA;
        light->desc.unk0C = 0x3F3F47;
        *(u32 *) &light->desc.color = 0xFFFFFF00;
        light->desc.flags &= ~SCENE_LIGHT_ENABLED;
    }

    for (i = 0; i < WORLD_HUB_WORLD_COUNT; i++) {
        if ((slot = (CollisionNode *) g_renderSlotHandleTable[WORLD_HUB_PLANET_SLOT + i]) != NULL) {
            SinCosPoly(&sinAngle, &cosAngle, (lbl_8029D3AC * (f32) (i * 72)) / lbl_8029D3B0);
            slot->pos.x = lbl_8029D3B4 * sinAngle;
            slot->pos.z = lbl_8029D3B4 * cosAngle;
            slot->pos.y = lbl_8029D390;
            slot->flags |= 0x08000000;
        }
    }

    if ((slot = (CollisionNode *) g_renderSlotHandleTable[4]) != NULL) {
        state->field0x4C = GetNodePrimitiveTextureId(slot, 0);
    }

    state->spinRate.x = (lbl_8029D3AC * (lbl_8029D3B8 * MTRandomFloat())) / lbl_8029D3B0;
    state->spinRate.y = (lbl_8029D3AC * (lbl_8029D3B8 * MTRandomFloat())) / lbl_8029D3B0;
    state->spinRate.z = (lbl_8029D3AC * (lbl_8029D3B8 * MTRandomFloat())) / lbl_8029D3B0;

    for (i = 0; i < WORLD_HUB_WORLD_COUNT; i++) {
        world = &state->worldSlots[i];
        world->spinAngle = lbl_8029D3BC * MTRandomFloat();
        world->spinSpeed = lbl_8029D3C0 * MTRandomFloat() - lbl_8029D3C4;
        world->highlight = lbl_8029D390;
        world->courseCount = 0;
    }

    state->worldMask = 0;
    course = g_worldHubCourses;
    for (i = 0; i < WORLD_HUB_COURSE_COUNT; i++, course++) {
        if (course->requiredProgress > g_currentSaveSlot->progress) {
            break;
        }
        state->worldMask |= 1 << course->world;
        {
            WorldHubWorld *listed = &state->worldSlots[course->world];

            if (listed->courseCount < 7) {
                listed->courses[listed->courseCount].characterId = course->characterId;
                listed->courses[listed->courseCount].courseIndex = i;
                listed->courseCount++;
            }
        }
    }

    state->worldMask |= g_currentSaveSlot->worldMask;
    for (i = 0; i < WORLD_HUB_WORLD_COUNT; i++) {
        if (state->worldMask & (1 << i)) {
            world = &state->worldSlots[i];
            world->courses[world->courseCount].characterId = 1;
            world->courses[world->courseCount].courseIndex = -1;
            world->courses[world->courseCount + 1].characterId = 0;
            world->courses[world->courseCount + 1].courseIndex = -1;
            world->courseCount += 2;
        }
    }
}

/* Scales carousel planet `world` up by its selection highlight. */
static inline void GrowPlanet(WorldHubState *state, s32 world) {
    CollisionNode *planet = (CollisionNode *) g_renderSlotHandleTable[WORLD_HUB_PLANET_SLOT + world];
    f32 scale;

    planet->flags |= 0x10000000;
    scale = lbl_8029D3C8 * GetHermiteWeight01(state->worldSlots[world].highlight) + lbl_8029D384;
    planet->scale.z = scale;
    planet->scale.y = scale;
    planet->scale.x = scale;
}

/**
 * @note Address: 0x8004443C
 * @note Size: 0x410
 * @note Match: 99.04% (fuzzy)
 *
 * Draws the world hub's 3D scene through scene view 1, lit by scene light
 * 3 instead of light 0: the displayed planet (and the one the carousel is
 * turning to) grown by its selection highlight, the background model
 * (render slot 10) without fog, then the spinning centre model (render
 * slot 2) in fog. Afterwards advances each planet's spin and rebuilds its
 * rotation, tilted by g_worldHubPlanetTilts about the axis perpendicular
 * to its position.
 *
 * NonMatching: register numbering only (the centre model and loop
 * counter swap r25/r26, the planet-table bases r27/r31).
 */
void DrawWorldHubScene(WorldHubState *state, Scene *scene, f32 dt) {
    SceneView *view;
    s32 current;
    s32 i;
    CollisionNode *slot;
    Vec axis;
    Vec dir;
    AlignedMtx44 spin;
    AlignedMtx44 rot;
    AlignedMtx44 tilt;

    view = ActivateSceneView(scene, 1);

    current = state->currentWorldIndex;
    GrowPlanet(state, current);
    if (current != state->targetWorldIndex) {
        GrowPlanet(state, state->targetWorldIndex);
    }

    SetChannelMtx(2, view->projMtx);
    BuildCameraViewMtx(&view->camera, view->viewMtx);
    SetChannelMtx(1, view->viewMtx);
    UpdateSceneViewPlanes(view);
    SetSceneLightEnabled(scene->lights, 0, FALSE);
    SetSceneLightEnabled(scene->lights, 3, TRUE);
    SubmitSceneLights(scene->lights, view);
    scene->activeView->drawStream = scene->streamBuffer;
    ClearStreamBuffer(scene->streamBuffer);
    SetRenderOption(RENDER_OPTION_0x8B, 0);

    if ((slot = (CollisionNode *) g_renderSlotHandleTable[10]) != NULL) {
        CollisionNode *next = slot->next;

        slot->next = NULL;
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, FALSE);
        slot->flags &= ~0x40;
        DrawRenderTree(scene, (CollisionNode *) g_renderSlotHandleTable[10]);
        slot->next = next;
        slot->flags |= 0x40;
    }

    if ((slot = (CollisionNode *) g_renderSlotHandleTable[2]) != NULL) {
        slot->flags &= ~0x40;
        if (state->phase < 5) {
            RotZXYToMtx44(spin.m, state->spinRate.x * dt, state->spinRate.y * dt, state->spinRate.z * dt);
            RotateCollisionTree(slot, spin.m, FALSE);
        }
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, TRUE);
        SetRenderOption(RENDER_OPTION_FOG_START_Z, 0x42200000); /* 40.0f */
        SetRenderOption(RENDER_OPTION_FOG_END_Z, 0x428C0000);   /* 70.0f */
        SetRenderOption(RENDER_OPTION_FOG_COLOR, 0);
        SetRenderOption(RENDER_OPTION_FOG_TYPE, 2);
        DrawRenderTree(scene, slot);
        fn_8012DD0C(view, scene->streamBuffer);
        slot->flags |= 0x40;
    }

    SetSceneLightEnabled(scene->lights, 0, TRUE);
    SetSceneLightEnabled(scene->lights, 3, FALSE);

    for (i = 0; i < WORLD_HUB_WORLD_COUNT; i++) {
        if ((slot = (CollisionNode *) g_renderSlotHandleTable[WORLD_HUB_PLANET_SLOT + i]) != NULL) {
            state->worldSlots[i].spinAngle = dt * state->worldSlots[i].spinSpeed + state->worldSlots[i].spinAngle;
            if (state->worldSlots[i].spinAngle > lbl_8029D3CC) {
                state->worldSlots[i].spinAngle -= lbl_8029D3CC;
            } else if (state->worldSlots[i].spinAngle < lbl_8029D3D0) {
                state->worldSlots[i].spinAngle += lbl_8029D3CC;
            }
            RotYToMtx44(rot.m, state->worldSlots[i].spinAngle);
            NormalizeVec3Into(&dir, &slot->pos);
            CrossVec(&g_unitAxes[1], &dir, &axis);
            NormalizeVec3(&axis);
            AxisAngleToMtx44(tilt.m, &axis, g_worldHubPlanetTilts[i]);
            ConcatMtx44(rot.m, rot.m, tilt.m);
            slot->basisRow0 = *(Vec *) rot.m[0];
            slot->basisRow1 = *(Vec *) rot.m[1];
            slot->basisRow2 = *(Vec *) rot.m[2];
        }
    }

    ActivateSceneView(scene, 0);
}

/**
 * @note Address: 0x8004484C
 * @note Size: 0x328
 * @note Match: 98.15% (fuzzy)
 *
 * Draws the displayed world's course list (switching to the target world
 * halfway through a carousel turn), slid in from the right as the planet
 * tilt finishes: each row with its rival's icon and name, a mark on
 * courses the save slot hasn't cleared yet, and the cursor on
 * cursorCourseIndex; then the prompt frame.
 *
 * NonMatching: register numbering only (world and the row loops' counters).
 */
void DrawWorldHubCourseList(WorldHubState *state) {
    WorldHubWorld *world;
    s32 slideX;
    s32 y;
    s32 i;
    f32 blend;

    slideX = lbl_8029D3D4 * (lbl_8029D384 - GetHermiteWeight01(state->orientationBlend));
    world = &state->worldSlots[state->currentWorldIndex];
    blend = state->worldTransitionBlend;
    if (lbl_8029D390 != blend) {
        f32 progress = fabsf(blend);

        if (progress >= lbl_8029D3C8) {
            progress = lbl_8029D384 - progress;
            world = &state->worldSlots[state->targetWorldIndex];
            state->cursorCourseIndex = 0;
        }
        slideX = lbl_8029D3D4 * GetHermiteWeight01(lbl_8029D3D8 * progress);
    }

    if (world->courseCount != 0) {
        BindTextTexture(state->texCache[0].boundIndex);
        ClearVtxDesc(0);
        SetVtxAttr(0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
        SetVtxAttr(0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
        FlushChannelState();

        for (i = 0, y = 0; i < world->courseCount; y += 0x38, i++) {
            s32 character = world->courses[i].characterId;

            DrawQuadOffsetXY(&g_worldHubCourseListRects[0], 1, slideX, y);
            if (character > 1 &&
                !(g_currentSaveSlot->clearedCourses[world->courses[i].courseIndex >> 3] &
                  (1 << (world->courses[i].courseIndex & 7)))) {
                DrawQuadOffsetXY(&g_worldHubCourseListRects[1], 1, slideX, y);
            }
            if (character < 9) {
                DrawQuadOffsetXYU(&g_worldHubCourseListRects[2], 1, slideX, y, (s16) ((character * 0xE0000) / 512));
            } else {
                DrawQuadOffsetXYU(&g_worldHubCourseListRects[3], 1, slideX, y, (s16) (((character - 9) * 0xE0000) / 512));
            }
        }
        if (world->courseCount != 0) {
            DrawQuadOffsetXY(&g_worldHubCourseListRects[4], 1, slideX, state->cursorCourseIndex * 0x38);
        }

        SetFontAtlas(0);
        for (i = 0, y = 0x3E; i < world->courseCount; y += 0x38, i++) {
            DrawTextLine(slideX + 0x1BF, y, 0x12, ((char **) g_characterNameTable[GetLanguage()])[world->courses[i].characterId], -1);
        }
    }

    LoadResourceSlot(9);
    BindTextTexture(GetResourceSlotBinding(9));
    ClearVtxDesc(0);
    SetVtxAttr(0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
    SetVtxAttr(0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    FlushChannelState();
    DrawQuad(&g_worldHubCourseListPromptRect, 100);
}

/**
 * @note Address: 0x80044B74
 * @note Size: 0x3C8
 *
 * World hub phase 11, entered from the idle phase while the save slot has
 * a notice pending: shows the "New BottleCap!" popup for
 * `bottleCapNotice`, the same popup for `unlocksNotice` and then applies
 * `pendingUnlocks`, and "Got a new clip!" for `clipNotice`, one popup at a
 * time; confirming one clears its flag. Returns to the idle phase once
 * none is left.
 *
 * NonMatching: register numbering, and retail keeps the unlock loop's
 * counter in the register it also stores the cleared popup pointer and
 * flag from.
 */
s32 UpdateWorldHubUnlockNotices(WorldHubState *state, PadSlot *pad, f32 dt) {
    s32 result;
    u32 i;

    switch (state->phaseEntered) {
    case 0:
        if (g_currentSaveSlot->bottleCapNotice != 0) {
            state->phaseEntered = 1;
        } else if (g_currentSaveSlot->unlocksNotice != 0) {
            state->phaseEntered = 2;
        } else if (g_currentSaveSlot->clipNotice != 0) {
            state->phaseEntered = 3;
        } else {
            return 0;
        }
        break;
    case 1:
        if (state->activePopupWidget == NULL) {
            state->activePopupWidget = SetupHelpPopupWidget(14, 0, GetResourceSlot(9));
            PlayUISound(0x182);
            state->activePopupWidget->flags &= ~0x4000;
        } else if (GetPadTriggerPopupResult(state->activePopupWidget, &result)) {
            if (result == 0) {
                ReleasePadTriggerPopupRecord(state->activePopupWidget);
                PlayUISound(0x181);
                state->activePopupWidget = NULL;
                g_currentSaveSlot->bottleCapNotice = 0;
                if (g_currentSaveSlot->unlocksNotice != 0) {
                    state->phaseEntered = 2;
                } else {
                    return 0;
                }
            } else {
                state->activePopupWidget->flags &= ~0x8000;
            }
        }
        break;
    case 2:
        if (state->activePopupWidget == NULL) {
            state->activePopupWidget = SetupHelpPopupWidget(15, 0, GetResourceSlot(9));
            PlayUISound(0x182);
            state->activePopupWidget->flags &= ~0x4000;
        } else if (GetPadTriggerPopupResult(state->activePopupWidget, &result)) {
            if (result == 0) {
                ReleasePadTriggerPopupRecord(state->activePopupWidget);
                PlayUISound(0x181);
                state->activePopupWidget = NULL;
                g_currentSaveSlot->unlocksNotice = 0;
                for (i = 0; i < ARRAY_COUNT(g_currentSaveSlot->pendingUnlocks); i++) {
                    SaveSlotData *slot = g_currentSaveSlot;
                    u8 id = slot->pendingUnlocks[i];
                    s32 n;
                    s64 bit;

                    if (id == 0) {
                        break;
                    }
                    n = id - 0x33;
                    if (n >= 0x22) {
                        bit = (s64) 1 << n;
                        if ((slot->hintSeen & bit) == 0) {
                            slot->hintSeen |= bit;
                            if (g_currentSaveSlot->keyProgress[n - 0x17] == 0) {
                                g_currentSaveSlot->keyProgress[n - 0x17] = 1;
                            }
                        }
                    } else {
                        bit = (s64) 1 << n;
                        slot->hintSeen |= bit;
                        g_currentSaveSlot->fuvObjectsShown &= ~bit;
                        ToggleFuvObject(state, n);
                    }
                }
                memset(g_currentSaveSlot->pendingUnlocks, 0, sizeof(g_currentSaveSlot->pendingUnlocks));
                if (g_currentSaveSlot->clipNotice != 0) {
                    state->phaseEntered = 3;
                } else {
                    return 0;
                }
            } else {
                state->activePopupWidget->flags &= ~0x8000;
            }
        }
        break;
    case 3:
        if (state->activePopupWidget == NULL) {
            state->activePopupWidget = SetupHelpPopupWidget(16, 0, GetResourceSlot(9));
            PlayUISound(0x182);
            state->activePopupWidget->flags &= ~0x4000;
        } else if (GetPadTriggerPopupResult(state->activePopupWidget, &result)) {
            if (result == 0) {
                ReleasePadTriggerPopupRecord(state->activePopupWidget);
                PlayUISound(0x181);
                state->activePopupWidget = NULL;
                g_currentSaveSlot->clipNotice = 0;
                return 0;
            }
            state->activePopupWidget->flags &= ~0x8000;
        }
        break;
    }
    return -1;
}

/**
 * @note Address: 0x80044F3C
 * @note Size: 0x290
 *
 * World hub phase 10: starts the Champion mode course picked on the hub.
 * The first time through (field0x14F clear) it makes the course active:
 * g_worldHubCourses[field0x14E], or for -1 a generated course of four
 * random holes on the planet the carousel faces. If the course has a
 * rival intro cutscene it plays that first (phase 9 comes back here with
 * field0x14F set); otherwise, or once it is over, it sets up the course's
 * first hole and leaves for the level.
 *
 * NonMatching: register numbering only.
 */
s32 StartChampionCourse(WorldHubState *state, PadSlot *pad, f32 dt) {
    if (state->field0x14F == 0) {
        if ((s8) state->field0x14E == -1) {
            WorldHubCourse *course = &g_generatedCourse;
            s32 usedMask;
            s32 i;

            course->characterId = state->field0x14D;
            course->introMovie = -1;
            course->requiredProgress = 0;
            course->world = state->targetWorldIndex;
            course->number = 0;
            for (i = usedMask = 0; i < 4; i++) {
                s32 draw;
                s32 bit;

                do {
                    draw = MTRandomSmall() & 3;
                    bit = 1 << draw;
                } while (usedMask & bit);
                usedMask |= bit;
                course->holes[i].stage = draw + state->targetWorldIndex * 4 + 8;
                course->holes[i].mode = MTRandomSmall() % 6;
            }
            g_activeCourse = course;
        } else {
            g_activeCourse = &g_worldHubCourses[(s8) state->field0x14E];
        }
        if (g_activeCourse->introMovie != -1) {
            PlayWorldHubMovie(g_activeCourse->introMovie);
            return -1;
        }
    }
    memset(&g_levelTransitionParams, 0, sizeof(g_levelTransitionParams));
    g_currentSaveSlot->courseHole = 0;
    g_pendingStageIndex = g_activeCourse->holes[0].stage;
    SetupChampionCourseHole(g_activeCourse, 0, 0);
    g_nextGameStateIndex = GAME_STATE_LOGO;
    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
    return -1;
}
