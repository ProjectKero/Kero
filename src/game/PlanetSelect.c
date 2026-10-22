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

static const Color4f kGroupBColor = {0.0f, 0.0f, 0.0f, 1.0f};
static const Color4f kGroupAColor = {0.0f, 0.0f, 0.0f, 0.0f};
static const Color4f kFadeOutStart = {0.0f, 0.0f, 0.0f, 0.0f};
static const Color4f kFadeOutEnd = {0.0f, 0.0f, 0.0f, 1.0f};

extern Actor *g_actorTable[];

extern f32 g_worldHubPlanetTilts[5];

typedef s32 (*PlanetSelectPhaseFn)(PlanetSelectState *state, s32 trgOr, s32 heldOr, f32 dt);

/* Defined after its user, which loads it as retail does. */
PlanetSelectPhaseFn g_planetSelectPhaseHandlers[2] = {
    PlanetSelectPickPhase,
    PlanetSelectConfirmPhase,
};

/* Scales planet `index` up by its selection highlight. */
TexturedRect g_planetSelectRects[4] = {
    { 424, 43, 624, 107, 0, 0, 12800, 8192 },
    { 424, 43, 624, 107, 0, 8192, 12800, 16384 },
    { 499, 27, 547, 51, 12800, 0, 15872, 3072 },
    { 499, 107, 547, 131, 12800, 3072, 15872, 6144 },
};

TexturedRect g_planetSelectBackRect = { 81, 59, 177, 91, 0, 12288, 12288, 16384 };

static inline void GrowPlanet(PlanetSelectState *state, s32 index) {
    Actor *planet = g_actorTable[PLANET_SELECT_FIRST_ACTOR + index];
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
 * See game/PlanetSelectState.h for the real Init/Update/Exit writeup
 * and the PlanetSelectState struct's own field-by-field evidence.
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

    scene->activeView->status = 0;
    {
        Actor *slot0 = g_actorTable[0];
        Actor *slot2;
        slot0->flags |= ACTOR_FLAG_DISABLED | 0x40;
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
    g_levelTransitionParams.flags = 1; /* real store is a halfword, matches this field's already-documented "+0x96 flag bit" role */

    {
        AlignedColor4f groupB;
        AlignedColor4f groupA;

        groupB.c = kGroupBColor;
        groupA.c = kGroupAColor;
        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &groupB.c, &groupA.c, 1.0f, 0.5f);
    }

    g_screenFadeOverlay.flags |= 1;
    g_fadeState.phase = 0;
    g_frameTimeNeedsReset = 1;
}

/**
 * @note Address: 0x80084DB4
 * @note Size: 0x7C
 * @note Match: 100%
 *
 * See game/PlanetSelectState.h for the full writeup. Retail re-reads
 * `g_selectScreenState` fresh at each field access rather than caching it in a
 * local - reproducing that (no `state` local at all) closed most of the
 * residual (86.39% -> 99.94%). The final 2-word gap turned out to be a
 * REAL struct bug, not a compiler quirk: `texId174`/`texId180` were
 * declared as separate scalar fields, but they're really the `boundIndex`
 * member (+0x8) of the already-declared `texCacheEntry16C`/
 * `texCacheEntry178` TextureCacheEntry structs (0x16C+8=0x174,
 * 0x178+8=0x180, confirmed against retail's own `lwz r3, 0x174(r28)`/
 * `0x180(r28)` in UpdatePlanetSelectState). Declaring both offsets
 * a 2nd time out of true memory order corrupted every subsequent field's
 * computed offset, including dvdAssetEntry (+8 too high). Retyping those
 * 2 fields as TextureCacheEntry and reading `.boundIndex` fixed the real
 * layout everywhere at once.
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

    Z_Free(g_selectScreenState.planetSelect);
    g_selectScreenState.planetSelect = NULL;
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

/* see DrawableQuadSetters's own real definition */
/* Return type unconfirmed; used here as void. */
/* real 3-arg signature confirmed via this call site only - no other known caller yet */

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
 * On phase 0's own first tick (state->unk2==0, reset by any phase change
 * into here) it one-time-allocates a UI widget (state->widget,
 * AllocWidgetRecord), configures it via the same +0x1C/+0x1D/+0x20/+0x38 fields
 * DrawableQuadSetters/game/CreateResultsWidget.c's own identical widgets use,
 * fetches the current language via GetLanguage and shows planet 0's
 * name and description (g_selectionDescriptions[lang][0]) in it via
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
 * one ResultsStateExit's own g_activeCourse alias reads back after the
 * round to grant rewards) - byte 3's top 3 bits latch selectedIndex itself
 * (the "unlock group" ResultsStateExit.c's comment already documents from
 * the read side), then 4 loop iterations assign each of up to 4
 * opponents/holes a DISTINCT randomly-shuffled course index in the range
 * `selectedIndex*4+8 .. +11` (bytes 4/6/8/0xA) plus an independent
 * MTRandomSmall()%6 byte (bytes 5/7/9/0xB) each - the SAME
 * `(courseIndex-8)/4` course-group-of-4 layout ResultsStateExit's own
 * comment already documents from the opposite (reward-time) side. This
 * CONFIRMS selectedIndex doubles as a course-group selector (0-4, one of
 * the 5 groups ResultsStateExit.c already names): it is the planet whose
 * name and description g_selectionDescriptions holds.
 * g_activeCourse is then pointed at this freshly-filled descriptor,
 * several `g_levelTransitionParams` byte/word fields are zeroed, `[1]` and
 * `g_pendingStageIndex` both get the first opponent's own assigned course index,
 * `[0x94]/[0x95]` get a RANDOM (not selection-derived) pair from
 * `g_holeModePairs` (meaning beyond "a distinct byte pair" unconfirmed), a
 * save-slot byte (`+0x41`) is cleared, a confirm sound (0x179) plays, and
 * the function returns 1 - advancing g_planetSelectPhaseHandlers's own phase index to
 * PlanetSelectConfirmPhase.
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
 * bit PlanetSelectState's own UpdatePlanetSelectState
 * already reads to pick which of the 2 highlight-pulse quad pairs
 * (g_planetSelectRects[0]/[3] vs [1]/[2]) to draw, i.e. an UP/DOWN tab toggle for
 * a second on-screen panel. Either the tab toggle OR a just-started move
 * plays UI sound 0x177 (ClearWidgetRecordText(state->widget) also runs on a
 * just-started move, real purpose unconfirmed).
 */
s32 PlanetSelectPickPhase(PlanetSelectState *state, s32 trgOr, s32 heldOr, f32 dt) {
    if (state->unk2 == 0) {
        state->widget = AllocWidgetRecord(0x4A, 0x13C, 0xE, 5);
        if (state->widget != NULL) {
            state->widget->flags &= ~0x2000;
            state->widget->flags |= 0x8C20;
            SetWidgetTextOrigin(state->widget, 8, 8);
            state->widget->color = 0xFFFFFFFF;
            SetWidgetRecordCellSize(state->widget, 0x12, 0x18);
            SetWidgetRecordText(state->widget, g_selectionDescriptions[GetLanguage()][state->selectedIndex]);
        }

        state->selectedIndex = 0;
        state->targetIndex = 0;
        state->slots[state->selectedIndex].highlight = 1.0f;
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

                if ((g_currentSaveSlot->rivalWins[11] != 0 || state->selectedIndex != 2) &&
                    (g_currentSaveSlot->rivalWins[4] != 0 || state->selectedIndex != 4)) {
                    SetWidgetRecordText(state->widget, g_selectionDescriptions[GetLanguage()][state->selectedIndex]);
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

                if ((g_currentSaveSlot->rivalWins[11] != 0 || state->selectedIndex != 2) &&
                    (g_currentSaveSlot->rivalWins[4] != 0 || state->selectedIndex != 4)) {
                    SetWidgetRecordText(state->widget, g_selectionDescriptions[GetLanguage()][state->selectedIndex]);
                }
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
                PlayUISound(0x17C);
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

                /* CONFIRMED against retail: `draw` is reused BOTH as the
                 * bit-exclusion test AND as the assigned course offset -
                 * a single-random-source reject-and-retry technique that
                 * collectively assigns a random PERMUTATION of {0,1,2,3}
                 * across the 4 iterations, not 2 independent draws. */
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
                g_levelTransitionParams.mode0 = g_holeModePairs[course->holes[0].mode][0];
                g_levelTransitionParams.mode1 = g_holeModePairs[course->holes[0].mode][1];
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
            ClearWidgetRecordText(state->widget);
        }

        if (soundId != -1) {
            PlayUISound(soundId);
        }
    }

    return -1;
}

/* Real per-call-site 4-arg shape of FlushTextureCacheEntry, as
 * used by InitPlanetSelectState below - differs from
 * include/game/TextureCacheFade.h's own established 3-arg
 * (entry, value, flags) signature used by every OTHER known caller; ground-
 * truth disasm here confirms a real 4th argument (a byte COUNT computed as
 * `nextOffset - offset`, inserted between `value` and `flags`) that the
 * existing header's other call sites don't pass. Declared locally rather
 * than changing the shared header (which would need re-verifying every
 * other caller). */

/* Real per-call-site 4-word rodata source pair for
 * PlanetSelectConfirmPhase's own SetScreenFadeOverlayThresholds setup call - CONFIRMED
 * via direct DOL byte read: kPlanetSelectFadeColorStart = {0,0,0,0}, kPlanetSelectFadeColorEnd =
 * {0,0,0,0x3F800000(1.0f)} - the exact same shape as
 * game/FrontEnd.c's StartBootFinalLoadFade colors
 * for the SAME SetScreenFadeOverlayThresholds(overlay, 2, ...) "kind 2 = non-visual completion
 * gate" call. */

/**
 * @note Address: 0x80084260
 * @note Size: 0x110
 * @note Match: 100%
 *
 * g_planetSelectPhaseHandlers phase-handler table entry 1 - runs once
 * PlanetSelectPickPhase (entry 0, below) confirms a pick and returns
 * 1. Real behavior: the exact same SetScreenFadeOverlayThresholds/SetScreenFadeOverlayEasingType
 * ScreenFadeOverlay non-visual completion gate (SCREEN_FADE_OVERLAY_KIND_TIMER)
 * idiom as FrontEndAwaitSaveSlotSelectLoad's own
 * FrontEndAwaitSaveSlotSelectLoad (identical g_screenFadeOverlay,
 * identical kind=2 call shape, identical `>=` elapsed/duration completion
 * test). On its own first tick (state->unk2==0, reset by the phase change
 * into here) it sets up the shared overlay once; every tick after that it
 * checks whether the elapsed/duration timer has completed, and once it has, queues the actual
 * game-state transition (`g_nextGameStateIndex = GAME_STATE_NOW_LOADING`,
 * `g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING`) and leaves this whole state entirely via
 * MainLoop's own pending-transition mechanism - NOT via this handler's own
 * return value, which always stays -1 (this phase never advances
 * g_planetSelectPhaseHandlers's own index again). This is the exact GAME_STATE_NOW_LOADING
 * transition site UpdateVsSetupWizard's own top comment
 * already found via an exhaustive scan and flagged as consistent-with but
 * not-yet-traced-to the 14->19 chain - CONFIRMED now to be this function.
 */
s32 PlanetSelectConfirmPhase(PlanetSelectState *state, s32 trgOr, s32 heldOr, f32 dt) {
    if (state->unk2 == 0) {

        {
            AlignedColor4f colorStart;
            AlignedColor4f colorEnd;

            colorStart.c = kFadeOutStart;
            colorEnd.c = kFadeOutEnd;
            SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 2, &colorStart.c, &colorEnd.c, 1.0f, 0.1f);
        }
        SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
        state->unk2 = 1;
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
 * @note Match: 99.57% (fuzzy) 18 (objcmp) 18 (rawdiff) equivalent
 *
 * Draws this screen's 3D scene through scene view 1, DrawWorldHubScene's
 * twin (the two screens share their planet carousel): the selected planet
 * and the one being moved to are grown by their highlight, the background
 * model (render slot 10) is drawn without fog and the centre model (slot 2)
 * in fog, then each planet's spin advances and its rotation is rebuilt,
 * tilted by g_worldHubPlanetTilts about the axis perpendicular to its
 * position. Unlike the world hub's, the centre model does not spin here.
 *
 * NonMatching.
 *
 * Tried without gain: the same tie in both units' inlined `GrowPlanet`:
 * retail colors the hoisted `&g_actorTable[5]` base first (r28), the
 * caller's index next (r27) and the planet pointer last (r26); ours planet,
 * base, index. In PlanetSelect nothing moves it: `scale` declared first, a
 * named `planets` base in either order, `planet` assigned after its
 * declaration, the index as `s8`, a caller local for the target index (all
 * 18); the planet through a pointer-returning inline helper, with or
 * without the named base (18); passing the planet in, dropping the local,
 * or a named slot index (209-220). Fixing one unit's GrowPlanet should
 * carry to the other.
 */
void DrawPlanetSelectScene(PlanetSelectState *state, Scene *scene, f32 dt) {
    SceneView *view;
    s32 i;
    Actor *slot;
    Vec axis;
    AlignedMtx44 rot;
    AlignedMtx44 tilt;

    view = ActivateSceneView(scene, 1);

    i = state->selectedIndex;
    GrowPlanet(state, i);
    if (i != state->targetIndex) {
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
        SetRenderOption(RENDER_OPTION_FOG_TYPE, 2);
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
 * highlightPulsePhase. A plain static after DrawPlanetSelectScene, as
 * retail's pool shows: compiled first (deferred functions go in reverse),
 * then inlined into UpdatePlanetSelectState; the linker strips the unused
 * copy. */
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
    if (!(g_levelTransitionParams.flags & 1)) {
        DrawColoredQuad(&g_planetSelectRects[0], 1, -1);
        DrawColoredQuad(&g_planetSelectRects[3], 1, tint);
    } else {
        DrawColoredQuad(&g_planetSelectRects[1], 1, -1);
        DrawColoredQuad(&g_planetSelectRects[2], 1, tint);
    }
}
