#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/ActivateSceneView.h"
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildRotationMatrices.h"
#include "game/CharacterSelectState.h"
#include "game/ClearDepthSortedDrawList.h"
#include "game/DrawRenderTree.h"
#include "game/DrawCharacterSelectScene.h"
#include "game/HermiteBasis.h"
#include "game/MathConstants.h"
#include "game/MtxRowConcat.h"
#include "game/NormalizeVec3Into.h"
#include "game/PsVec.h"
#include "game/RenderPipelineState.h"
#include "game/Scene.h"
#include "game/SceneCamera.h"
#include "game/SceneLight.h"
#include "game/SceneViewHelpers.h"
#include "game/SetChannelMtx.h"
#include "game/UnitAxes.h"
#include "game/Vec3NormalizeH.h"
#include "game/DrawDepthSortedDrawList.h"

#define CHARACTER_SELECT_PLANET_SLOT 5
#define CHARACTER_SELECT_PLANET_COUNT 5
#include "game/DvdAssetPaths.h"
#include "game/StateAssetTable.h"
#include "game/MainLoop.h"
#include "game/DvdReadMode.h"
#include <string.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/SelectScreenState.h"
#include "game/PlayUISound.h"
#include "game/MTRandom.h"
#include "game/ScreenFadeOverlay.h"
#include "game/TickChampionSceneFrame.h"
#include "game/ResetScene.h"
#include "game/Message.h"
#include "game/FreeAllWidgetRecords.h"
#include "game/PadTriggerPopup.h"
#include "game/SetupHelpPopupWidget.h"
#include "game/UpdateActiveWidgetRecords.h"
#include "game/DrawActiveWidgetRecords.h"
#include "game/FadeState.h"
#include "game/SinPoly.h"
#include "game/LoadStateScene.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawQuad.h"
#include "game/game.h"
#include "game/SetSlotOption.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/AllocWidgetRecord.h"
#include "doom/z_zone.h"
#include "game/AmbientSoundChannel.h"
#include "game/GetLanguage.h"
#include "game/ToggleRecordFlagAndTeardown.h"
#include "game/SetScreenFadeOverlayEasingType.h"
#include "game/SaveSlotState.h"
#include "m2c_macros.h"
#include "game/LanguageStringTables.h"
#include "game/sweep/fn_800BA768.h"
#include "game/SetWidgetRecordCellSize.h"
#include "game/FlushMessageTextureCacheEntry.h"
#include "game/FadeColors.h"
#include "game/DolphinRuntimeState.h"

extern Actor *g_actorTable[];


extern f32 g_worldHubPlanetTilts[5];



typedef s32 (*CharacterSelectPhaseFn)(CharacterSelectState *state, s32 trgOr, s32 heldOr, f32 dt);


/* Defined after its user, which loads it as retail does. */
CharacterSelectPhaseFn g_characterSelectPhaseHandlers[2] = {
    CharacterSelectPickPhase,
    CharacterSelectConfirmPhase,
};

/* Scales planet `index` up by its selection highlight. */
TexturedRect lbl_8016D8E0[4] = {
    { 424, 43, 624, 107, 0, 0, 12800, 8192 },
    { 424, 43, 624, 107, 0, 8192, 12800, 16384 },
    { 499, 27, 547, 51, 12800, 0, 15872, 3072 },
    { 499, 107, 547, 131, 12800, 3072, 15872, 6144 },
};

TexturedRect lbl_8016D920 = { 81, 59, 177, 91, 0, 12288, 12288, 16384 };

static inline void GrowPlanet(CharacterSelectState *state, s32 index) {
    Actor *planet = g_actorTable[CHARACTER_SELECT_PLANET_SLOT + index];
    f32 scale;

    planet->flags |= 0x10000000;
    scale = 0.5f * GetHermiteWeight01(state->slots[index].highlight) + 1.0f;
    planet->scale.z = scale;
    planet->scale.y = scale;
    planet->scale.x = scale;
}

/**
 * @note Address: 0x80083E94
 * @note Size: 0x3CC
 *
 * Draws this screen's 3D scene through scene view 1, DrawWorldHubScene's
 * twin (the two screens share their planet carousel): the selected planet
 * and the one being moved to are grown by their highlight, the background
 * model (render slot 10) is drawn without fog and the centre model (slot 2)
 * in fog, then each planet's spin advances and its rotation is rebuilt,
 * tilted by g_worldHubPlanetTilts about the axis perpendicular to its
 * position. Unlike the world hub's, the centre model does not spin here.
 *
 * NonMatching first cut.
 */
void DrawCharacterSelectScene(CharacterSelectState *state, Scene *scene, f32 dt) {
    SceneView *view;
    s32 current;
    s32 i;
    Actor *slot;
    Vec axis;
    Vec dir;
    AlignedMtx44 rot;
    AlignedMtx44 tilt;

    view = ActivateSceneView(scene, 1);

    current = state->selectedIndex;
    GrowPlanet(state, current);
    if (current != state->targetIndex) {
        GrowPlanet(state, state->targetIndex);
    }

    SetChannelMtx(2, view->projMtx);
    BuildCameraViewMtx(&view->camera, view->viewMtx);
    SetChannelMtx(1, view->viewMtx);
    UpdateSceneViewPlanes(view);
    SetSceneLightEnabled(scene->lights, 0, FALSE);
    SetSceneLightEnabled(scene->lights, 3, TRUE);
    SubmitSceneLights(scene->lights, view);
    scene->activeView->drawStream = scene->drawStream;
    ClearDepthSortedDrawList(scene->drawStream);
    SetRenderOption(RENDER_OPTION_0x8B, 0);

    if ((slot = g_actorTable[10]) != NULL) {
        Actor *next = slot->next;

        slot->next = NULL;
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, FALSE);
        slot->flags &= ~0x40;
        DrawRenderTree(scene, g_actorTable[10]);
        slot->next = next;
        slot->flags |= 0x40;
    }

    if ((slot = g_actorTable[2]) != NULL) {
        slot->flags &= ~0x40;
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, TRUE);
        SetRenderOption(RENDER_OPTION_FOG_START_Z, 0x42200000); /* 40.0f */
        SetRenderOption(RENDER_OPTION_FOG_END_Z, 0x428C0000);   /* 70.0f */
        SetRenderOption(RENDER_OPTION_FOG_COLOR, 0);
        SetRenderOption(RENDER_OPTION_FOG_TYPE, 2);
        DrawRenderTree(scene, slot);
        DrawDepthSortedDrawList(view, scene->drawStream);
        slot->flags |= 0x40;
    }

    SetSceneLightEnabled(scene->lights, 0, TRUE);
    SetSceneLightEnabled(scene->lights, 3, FALSE);

    for (i = 0; i < CHARACTER_SELECT_PLANET_COUNT; i++) {
        if ((slot = g_actorTable[CHARACTER_SELECT_PLANET_SLOT + i]) != NULL) {
            state->slots[i].spinAngle = dt * state->slots[i].spinSpeed + state->slots[i].spinAngle;
            if (state->slots[i].spinAngle > (2.0f * PI_F)) {
                state->slots[i].spinAngle -= (2.0f * PI_F);
            } else if (state->slots[i].spinAngle < -(2.0f * PI_F)) {
                state->slots[i].spinAngle += (2.0f * PI_F);
            }
            RotYToMtx44(rot.m, state->slots[i].spinAngle);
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
}

/* Real per-call-site 4-arg shape of FlushTextureCacheEntry, as
 * used by InitCharacterSelectState below - differs from
 * include/game/FlushMessageTextureCacheEntry.h's own established 3-arg
 * (entry, value, flags) signature used by every OTHER known caller; ground-
 * truth disasm here confirms a real 4th argument (a byte COUNT computed as
 * `nextOffset - offset`, inserted between `value` and `flags`) that the
 * existing header's other call sites don't pass. Declared locally rather
 * than changing the shared header (which would need re-verifying every
 * other already-landed caller). */

/* Real per-call-site 4-word rodata source pair for
 * CharacterSelectConfirmPhase's own SetScreenFadeOverlayThresholds setup call - CONFIRMED
 * via direct DOL byte read: lbl_8014A9C0 = {0,0,0,0}, lbl_8014A9D0 =
 * {0,0,0,0x3F800000(1.0f)} - the exact same shape as
 * game/FrontEndAwaitSaveSlotSelectLoad.c's own lbl_801436A0/lbl_801436B0 pair
 * for the SAME SetScreenFadeOverlayThresholds(overlay, 2, ...) "kind 2 = non-visual completion
 * gate" call. */

/**
 * @note Address: 0x80084260
 * @note Size: 0x110
 * @note Match: 100.00% (fuzzy)
 *
 * g_characterSelectPhaseHandlers phase-handler table entry 1 - runs once
 * CharacterSelectPickPhase (entry 0, below) confirms a pick and returns
 * 1. Real behavior: the exact same SetScreenFadeOverlayThresholds/SetScreenFadeOverlayEasingType
 * ScreenFadeOverlay non-visual completion gate (SCREEN_FADE_OVERLAY_KIND_TIMER)
 * idiom as game/FrontEndAwaitSaveSlotSelectLoad.c's own
 * FrontEndAwaitSaveSlotSelectLoad (identical g_screenFadeOverlay,
 * identical kind=2 call shape, identical `>=` elapsed/duration completion
 * test). On its own first tick (state->unk2==0, reset by the phase change
 * into here) it sets up the shared overlay once; every tick after that it
 * checks whether the elapsed/duration timer has completed, and once it has, queues the actual
 * game-state transition (`g_nextGameStateIndex = GAME_STATE_LOGO`,
 * `g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING`) and leaves this whole state entirely via
 * MainLoop's own pending-transition mechanism - NOT via this handler's own
 * return value, which always stays -1 (this phase never advances
 * g_characterSelectPhaseHandlers's own index again). This is the exact GAME_STATE_LOGO
 * transition site include/game/UpdateVsSetupWizard.h's own top comment
 * already found via an exhaustive scan and flagged as consistent-with but
 * not-yet-traced-to the 14->19 chain - CONFIRMED now to be this function.
 */
s32 CharacterSelectConfirmPhase(CharacterSelectState *state, s32 trgOr, s32 heldOr, f32 dt) {
    if (state->unk2 == 0) {
        AlignedColor4f colorStart;
        AlignedColor4f colorEnd;

        colorStart.c = lbl_8014A9C0;
        colorEnd.c = lbl_8014A9D0;
        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 2, &colorStart.c, &colorEnd.c, 1.0f, 0.1f);
        SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
        state->unk2 = 1;
    }

    if (g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration) {
        g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
        g_nextGameStateIndex = GAME_STATE_LOGO;
    }

    return -1;
}

/* see game/DrawableQuadSetters.c's own real definition */
/* see game/sweep/sweep_800BA768.c - return type unconfirmed (M2C_UNK there), used here as void */
/* real 3-arg signature confirmed via this call site only - no other known caller yet */

/**
 * @note Address: 0x80084370
 * @note Size: 0x620
 * @note Match: 89.65% (fuzzy)
 *
 * g_characterSelectPhaseHandlers phase-handler table entry 0 - the real main character-select
 * screen: a flat 5-entry (0-4, wraps both directions) selection cursor, NOT
 * a rotating 3D carousel (the earlier "carousel" naming for this whole
 * state was based only on the unrelated highlightPulsePhase field - see
 * that field's own comment - and did not survive decompiling this
 * function's own real disasm).
 *
 * On phase 0's own first tick (state->unk2==0, reset by any phase change
 * into here) it one-time-allocates a UI widget (state->widget,
 * AllocWidgetRecord), configures it via the same +0x1C/+0x1D/+0x20/+0x38 fields
 * game/DrawableQuadSetters.c/game/fn_8006F690.c's own identical widgets use,
 * fetches the current language via GetLanguage and shows planet 0's
 * name and description (lbl_8016977C[lang][0]) in it via
 * SetWidgetRecordText, resets selectedIndex/targetIndex to 0, and seeds
 * slots[0].highlight to 1.0 (the other 4 slots stay 0.0 from the state's own
 * Init-time zero-fill).
 *
 * Every tick: `heldOr & PAD_BUTTON_X` requests the help overlay
 * (state->unk154 = 1, early return -1) - otherwise state->unk154 is cleared.
 * If selectedIndex != targetIndex, a move is already in progress: eases
 * transitionBlend by +=/-= dt away from 0.0 toward whichever of +-1.0
 * matches the move's own direction, calls RotateWorldCarousel(selectedIndex,
 * targetIndex, transitionBlend) every tick (real purpose unconfirmed - no
 * other caller yet), and crossfades slots[selectedIndex].highlight down /
 * slots[targetIndex].highlight up by dt each tick. Once transitionBlend
 * reaches/passes +-1.0 the move COMMITS: both slots snap to their final
 * 0.0/1.0 values, selectedIndex := targetIndex, transitionBlend resets to
 * 0.0, and (unless the newly-committed index is a locked one - index 4
 * gated on `g_currentSaveSlot+0x4E`, index 2 gated on `g_currentSaveSlot+0x5C`
 * (both real u16 fields, not-yet-named save-slot unlock flags - see
 * include/game/SaveSlotState.h's own updated comment) the widget's
 * planet text is refreshed the same way as the initial setup.
 *
 * If idle (selectedIndex == targetIndex) instead: `trgOr & PAD_BUTTON_A`
 * attempts to CONFIRM the current pick. If the pick is locked (same +0x4E/
 * +0x5C gate as above), plays an error sound (0x17C) and returns -1
 * (stays). Otherwise: frees state->widget, then builds a real "pending
 * round setup" descriptor at the shared `g_generatedCourse` blob (the exact same
 * one game/ResultsStateExit.c's own g_activeCourse alias reads back after the
 * round to grant rewards) - byte 3's top 3 bits latch selectedIndex itself
 * (the "unlock group" ResultsStateExit.c's comment already documents from
 * the read side), then 4 loop iterations assign each of up to 4
 * opponents/holes a DISTINCT randomly-shuffled course index in the range
 * `selectedIndex*4+8 .. +11` (bytes 4/6/8/0xA) plus an independent
 * MTRandomSmall()%6 byte (bytes 5/7/9/0xB) each - the SAME
 * `(courseIndex-8)/4` course-group-of-4 layout game/ResultsStateExit.c's own
 * comment already documents from the opposite (reward-time) side. This
 * CONFIRMS selectedIndex doubles as a course-group selector (0-4, one of
 * the 5 groups ResultsStateExit.c already names): it is the planet whose
 * name and description lbl_8016977C holds.
 * g_activeCourse is then pointed at this freshly-filled descriptor,
 * several `g_levelTransitionParams` byte/word fields are zeroed, `[1]` and
 * `g_pendingStageIndex` both get the first opponent's own assigned course index,
 * `[0x94]/[0x95]` get a RANDOM (not selection-derived) pair from
 * `lbl_80169560` (meaning beyond "a distinct byte pair" unconfirmed), a
 * save-slot byte (`+0x41`) is cleared, a confirm sound (0x179) plays, and
 * the function returns 1 - advancing g_characterSelectPhaseHandlers's own phase index to
 * CharacterSelectConfirmPhase.
 *
 * If NOT confirming: `heldOr & (PAD_SYNTH_STICK_LEFT | PAD_BUTTON_LEFT)`
 * starts a move to selectedIndex+1 (wrapping 5->0); `heldOr &
 * (PAD_SYNTH_STICK_RIGHT | PAD_BUTTON_RIGHT)` starts a move to
 * selectedIndex-1 (wrapping -1->4) - NOTE these 2 checks use `heldOr`
 * (held, not just-pressed), unlike every other bit test in this function -
 * either way only `targetIndex` changes this tick, so the "in progress"
 * branch above picks it up next tick. Then,
 * independently of any move: `trgOr & (PAD_SYNTH_STICK_UP|PAD_BUTTON_UP)`
 * clears bit 0 of `g_levelTransitionParams[0x96]`, `trgOr &
 * (PAD_SYNTH_STICK_DOWN|PAD_BUTTON_DOWN)` sets it - this is the SAME flag
 * bit game/CharacterSelectState.c's own UpdateCharacterSelectState
 * already reads to pick which of the 2 highlight-pulse quad pairs
 * (lbl_8016D8E0[0]/[3] vs [1]/[2]) to draw, i.e. an UP/DOWN tab toggle for
 * a second on-screen panel. Either the tab toggle OR a just-started move
 * plays UI sound 0x177 (fn_800BA768(state->widget) also runs on a
 * just-started move, real purpose unconfirmed).
 *
 * NonMatching, not yet byte-diffed against retail.
 */
s32 CharacterSelectPickPhase(CharacterSelectState *state, s32 trgOr, s32 heldOr, f32 dt) {
    WorldHubCourse *course = &g_generatedCourse;

    if (state->unk2 == 0) {
        state->widget = AllocWidgetRecord(0x4A, 0x13C, 0xE, 5);
        if (state->widget != NULL) {
            state->widget->flags &= ~0x2000;
            state->widget->flags |= 0x8C20;
            SetWidgetTextOrigin(state->widget, 8, 8);
            state->widget->color = 0xFFFFFFFF;
            SetWidgetRecordCellSize(state->widget, 0x12, 0x18);
        }

        {
            s32 lang = GetLanguage();
            SetWidgetRecordText(state->widget, lbl_8016977C[lang][state->selectedIndex]);
        }

        state->selectedIndex = 0;
        state->targetIndex = 0;
        state->slots[0].highlight = 1.0f;
        state->unk2 = 1;
    }

    if (heldOr & PAD_BUTTON_X) {
        state->unk154 = 1;
        return -1;
    }
    state->unk154 = 0;

    if (state->selectedIndex != state->targetIndex) {
        if (state->transitionBlend > 0.0f) {
            state->transitionBlend += dt;
            RotateWorldCarousel(state->selectedIndex, state->targetIndex, state->transitionBlend);
            if (state->transitionBlend >= 1.0f) {
                state->slots[state->selectedIndex].highlight = 0.0f;
                state->slots[state->targetIndex].highlight = 1.0f;
                state->selectedIndex = state->targetIndex;
                state->transitionBlend = 0.0f;

                if ((*(u16 *) ((u8 *) g_currentSaveSlot + 0x5C) != 0 || state->selectedIndex != 2) &&
                    (*(u16 *) ((u8 *) g_currentSaveSlot + 0x4E) != 0 || state->selectedIndex != 4)) {
                    s32 lang = GetLanguage();
                    SetWidgetRecordText(state->widget, lbl_8016977C[lang][state->selectedIndex]);
                }
            } else {
                state->slots[state->selectedIndex].highlight -= dt;
                state->slots[state->targetIndex].highlight += dt;
            }
        } else if (state->transitionBlend < 0.0f) {
            state->transitionBlend -= dt;
            RotateWorldCarousel(state->selectedIndex, state->targetIndex, state->transitionBlend);
            if (state->transitionBlend <= -1.0f) {
                state->slots[state->selectedIndex].highlight = 0.0f;
                state->slots[state->targetIndex].highlight = 1.0f;
                state->selectedIndex = state->targetIndex;
                state->transitionBlend = 0.0f;

                if ((*(u16 *) ((u8 *) g_currentSaveSlot + 0x5C) != 0 || state->selectedIndex != 2) &&
                    (*(u16 *) ((u8 *) g_currentSaveSlot + 0x4E) != 0 || state->selectedIndex != 4)) {
                    s32 lang = GetLanguage();
                    SetWidgetRecordText(state->widget, lbl_8016977C[lang][state->selectedIndex]);
                }
            } else {
                state->slots[state->selectedIndex].highlight -= dt;
                state->slots[state->targetIndex].highlight += dt;
            }
        }
        return -1;
    }

    {
        s32 soundId = -1;
        s8 oldTarget = state->targetIndex;

        if (trgOr & PAD_BUTTON_A) {
            if ((*(u16 *) ((u8 *) g_currentSaveSlot + 0x5C) == 0 && oldTarget == 2) ||
                (*(u16 *) ((u8 *) g_currentSaveSlot + 0x4E) == 0 && oldTarget == 4)) {
                PlayUISound(0x17C);
                return -1;
            }

            if (state->widget != NULL) {
                ToggleRecordFlagAndTeardown(state->widget);
                state->widget = NULL;
            }

            {
                s32 usedMask = 0;
                s32 i;

                course->characterId = g_levelTransitionParams.players[0].id;
                course->introMovie = -1;
                course->requiredProgress = 0;
                course->world = state->targetIndex;

                /* CONFIRMED via real disasm: `draw` is reused BOTH as the
                 * bit-exclusion test AND as the assigned course offset -
                 * a single-random-source reject-and-retry technique that
                 * collectively assigns a random PERMUTATION of {0,1,2,3}
                 * across the 4 iterations, not 2 independent draws. */
                for (i = 0; i < 4; i++) {
                    s32 draw;
                    s32 bit;
                    do {
                        draw = MTRandomSmall() & 3;
                        bit = 1 << draw;
                    } while (usedMask & bit);
                    usedMask |= bit;
                    course->holes[i].stage = draw + (state->targetIndex * 4 + 8);
                    course->holes[i].mode = MTRandomSmall() % 6;
                }

                g_activeCourse = course;
                g_levelTransitionParams.players[0].score = 0;
                g_levelTransitionParams.players[0].unk9 = 0;
                g_levelTransitionParams.players[0].unk1 = 0;
                g_levelTransitionParams.players[1].score = 0;
                g_levelTransitionParams.players[1].unk9 = 0;
                g_levelTransitionParams.players[1].unk1 = 0;
                g_levelTransitionParams.players[2].score = 0;
                g_levelTransitionParams.players[2].unk9 = 0;
                g_levelTransitionParams.players[2].unk1 = 0;
                g_levelTransitionParams.players[3].score = 0;
                g_levelTransitionParams.players[3].unk9 = 0;
                g_levelTransitionParams.players[3].unk1 = 0;
                g_levelTransitionParams.courseIndex = course->holes[0].stage;
                g_pendingStageIndex = course->holes[0].stage;
                g_levelTransitionParams.mode0 = lbl_80169560[course->holes[0].mode][0];
                g_levelTransitionParams.mode1 = lbl_80169560[course->holes[0].mode][1];
                g_currentSaveSlot->courseHole = 0;
            }

            PlayUISound(0x179);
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

        if (g_levelTransitionParams.flags & 1) {
            if (trgOr & (PAD_SYNTH_STICK_UP | PAD_BUTTON_UP)) {
                soundId = 0x177;
                g_levelTransitionParams.flags &= ~1;
            }
        } else if (trgOr & (PAD_SYNTH_STICK_DOWN | PAD_BUTTON_DOWN)) {
            soundId = 0x177;
            g_levelTransitionParams.flags |= 1;
        }

        if (state->selectedIndex != state->targetIndex) {
            soundId = 0x177;
            fn_800BA768(state->widget);
        }

        if (soundId != -1) {
            PlayUISound(soundId);
        }
    }

    return -1;
}

/**
 * @note Address: 0x80084E30
 * @note Size: 0x224
 * @note Match: 80.11% (fuzzy)
 *
 * See game/CharacterSelectState.h for the real Init/Update/Exit writeup
 * and the CharacterSelectState struct's own field-by-field evidence.
 */
void InitCharacterSelectState(void) {
    Scene *scene = g_scene;
    CharacterSelectState *state;
    s32 sizeOut;
    void *asset;

    state = (CharacterSelectState *) Z_Malloc(sizeof(CharacterSelectState));
    g_selectScreenState.characterSelect = state;
    memset(state, 0, sizeof(CharacterSelectState));
    state->phase = 0;

    ResetScene(scene);
    ResetFontAtlases();
    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();
    SetDvdReadMode(1);
    LoadStateScene(scene, g_stateAssetTable, FALSE, NULL);

    asset = LoadDvdAssetEntry(&g_mapSelCatPath, &sizeOut);
    if (asset != NULL) {
        u8 *base = (u8 *) asset;
        s32 off0 = *(s32 *) (base + 8);
        s32 off1 = *(s32 *) (base + 0xC);
        s32 off2 = *(s32 *) (base + 0x10);
        FlushTextureCacheEntry(&state->texCacheEntry16C, base + off0, off1 - off0, 0x530);
        FlushTextureCacheEntry(&state->texCacheEntry178, base + off1, off2 - off1, 0x530);
    }
    state->dvdAssetEntry = asset;

    *(u8 *) ((u8 *) scene->activeView + 0x2F0) = 0;
    {
        Actor *slot0 = g_actorTable[0];
        Actor *slot2 = g_actorTable[2];
        slot0->flags |= 0x20000000 | 0x40;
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
    g_levelTransitionParams.flags = 1; /* real store is a halfword, matches this field's already-documented "+0x96 flag bit" role */

    {
        AlignedColor4f groupB; /* real source: lbl_8014A9A0 */
        AlignedColor4f groupA; /* real source: lbl_8014A9B0 */
        groupB.c = lbl_8014A9A0;
        groupA.c = lbl_8014A9B0;
        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &groupB.c, &groupA.c, 1.0f, 0.5f);
    }

    g_frameTimeNeedsReset = 1;
    g_screenFadeOverlay.flags |= 1;
    g_fadeState.phase = 0;
}

/**
 * @note Address: 0x80084990
 * @note Size: 0x424
 * @note Match: 61.78% (fuzzy)
 *
 * See game/CharacterSelectState.h for the full writeup.
 */
void UpdateCharacterSelectState(s32 elapsedFrames) {
    CharacterSelectState *state = g_selectScreenState.characterSelect;
    Scene *scene = g_scene;
    s32 tick;
    s32 newPhase;

    state->highlightPulsePhase += (f32) elapsedFrames * (1.0f / 30.0f);
    if (state->highlightPulsePhase > (12.0f * PI_F)) {
        state->highlightPulsePhase -= (12.0f * PI_F);
    }

    for (tick = 0; tick < elapsedFrames; tick++) {
        s32 input;
        s32 heldOr;
        s32 i;
        u8 *rec;

        if (tick > 0) {
            state->pads[0] = UpdatePadSystem(0);
        } else {
            state->pads[0] = g_padStatus;
        }
        state->pads[1] = UpdatePadSystem(1);
        state->pads[2] = UpdatePadSystem(2);
        state->pads[3] = UpdatePadSystem(3);

        /* OR together every active player's own `trg` (and, separately,
         * `held`) bits - real per-record shape of g_levelTransitionParams'
         * own stride-0x24 player array not independently confirmed, raw
         * offset casts flagged honestly (same as
         * game/UpdateVsArenaSetupState.c's own per-player record
         * accesses). */
        input = 0;
        heldOr = 0;
        rec = (u8 *) &g_levelTransitionParams;
        for (i = 0; i < (s8) g_levelTransitionParams.playerCount; i++) {
            s8 padSlot = (s8) rec[0xC];
            if (padSlot >= 0) {
                input |= state->pads[(u32) padSlot]->trg;
                heldOr |= state->pads[(u32) padSlot]->held;
            }
            rec += 0x24;
        }

        /* The 3rd argument here is `heldOr` - CONFIRMED (2026-09-05, after
         * decompiling both phase handlers) to be a real, meaningfully-
         * consumed argument, NOT a coincidentally-live register as this
         * comment originally speculated before either target was
         * decompiled: CharacterSelectPickPhase (phase 0) tests it
         * directly for PAD_BUTTON_X (help overlay) and the synthesized-
         * stick-or-dpad left/right move bits. CharacterSelectConfirmPhase
         * (phase 1) ignores both trg and held entirely. */
        newPhase = g_characterSelectPhaseHandlers[state->phase](state, input, heldOr, (1.0f / 30.0f));
        if (newPhase >= 0 && newPhase != state->phase) {
            state->prevPhase = state->phase;
            state->phase = (u8) newPhase;
            state->unk2 = 0;
            state->unk154 = 0;
        }

        if (state->unk154 != 0) {
            if (state->helpOverlayHandle == 0) {
                state->helpOverlayHandle = (u32) SetupHelpPopupWidget(4, -1, &state->texCacheEntry178);
            }
        } else if (state->helpOverlayHandle != 0) {
            ReleasePadTriggerPopupRecord((void *) state->helpOverlayHandle);
            state->helpOverlayHandle = 0;
        }

        TickChampionSceneFrame(scene, (1.0f / 30.0f));
        UpdateActiveWidgetRecords(input, (1.0f / 30.0f));
        UpdateActivePadTriggerPopupRecords(input, (1.0f / 30.0f));
        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            AdvanceScreenFadeOverlay(&g_screenFadeOverlay, (1.0f / 30.0f));
        }
        if (g_fadeState.phase != 0) {
            UpdateFadeState(&g_fadeState, (1.0f / 30.0f));
        }
    }

    ResetRenderState();
    DrawCharacterSelectScene(state, scene, (1.0f / 30.0f));
    SetTextRenderState();

    {
        f32 blend = (0.5f * SinPoly(8.0f * state->highlightPulsePhase)) + 0.5f;
        u32 tint = ((u32) (s32) (255.0f * blend) & 0xFF) | 0xFFFF0000;

        BindTextTexture((s32) state->texCacheEntry16C.boundIndex);
        ClearVtxDesc(0);
        SetVtxAttr(0, 9, 1, 1, 3, 0);
        SetVtxAttr(0, 0xD, 1, 1, 3, 0xE);
        SetVtxAttr(0, 0xB, 1, 1, 5, 0);
        SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 4);
        SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 2);
        SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_APREV, 0);
        FlushChannelState();

        if (!(g_levelTransitionParams.flags & 1)) {
            DrawColoredQuad(&lbl_8016D8E0[0], 1, (u32) -1);
            DrawColoredQuad(&lbl_8016D8E0[3], 1, tint);
        } else {
            DrawColoredQuad(&lbl_8016D8E0[1], 1, (u32) -1);
            DrawColoredQuad(&lbl_8016D8E0[2], 1, tint);
        }
    }

    BindTextTexture((s32) state->texCacheEntry178.boundIndex);
    ClearVtxDesc(0);
    SetVtxAttr(0, 9, 1, 1, 3, 0);
    SetVtxAttr(0, 0xD, 1, 1, 3, 0xE);
    FlushChannelState();
    DrawQuad(&lbl_8016D920, 1);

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

/**
 * @note Address: 0x80084DB4
 * @note Size: 0x7C
 * @note Match: 100.00% (fuzzy)
 *
 * See game/CharacterSelectState.h for the full writeup. Retail re-reads
 * `g_selectScreenState` fresh at each field access rather than caching it in a
 * local - reproducing that (no `state` local at all) closed most of the
 * residual (86.39% -> 99.94%). The final 2-word gap turned out to be a
 * REAL struct bug, not a compiler quirk: `texId174`/`texId180` were
 * declared as separate scalar fields, but they're really the `boundIndex`
 * member (+0x8) of the already-declared `texCacheEntry16C`/
 * `texCacheEntry178` TextureCacheEntry structs (0x16C+8=0x174,
 * 0x178+8=0x180, confirmed against retail's own `lwz r3, 0x174(r28)`/
 * `0x180(r28)` in UpdateCharacterSelectState). Declaring both offsets
 * a 2nd time out of true memory order corrupted every subsequent field's
 * computed offset, including dvdAssetEntry (+8 too high). Retyping those
 * 2 fields as TextureCacheEntry and reading `.boundIndex` fixed the real
 * layout everywhere at once. rawdiff IDENTICAL.
 */
void ExitCharacterSelectState(void) {
    SetAmbientSoundChannel(0, 0);

    if ((g_selectScreenState.characterSelect)->helpOverlayHandle != 0) {
        ReleasePadTriggerPopupRecord((void *) (g_selectScreenState.characterSelect)->helpOverlayHandle);
    }
    if ((g_selectScreenState.characterSelect)->dvdAssetEntry != NULL) {
        Z_Free((g_selectScreenState.characterSelect)->dvdAssetEntry);
        (g_selectScreenState.characterSelect)->dvdAssetEntry = NULL;
    }

    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();
    ResetScene(g_scene);

    Z_Free(g_selectScreenState.characterSelect);
    g_selectScreenState.characterSelect = NULL;
}
