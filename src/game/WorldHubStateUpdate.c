#include <dolphin/types.h>
#include "main.h"
#include "game/SelectScreenState.h"
#include "game/Scene.h"
#include "game/WorldHubState.h"
#include "game/GameSystem.h"
#include "game/ScreenFadeOverlay.h"
#include "game/FadeState.h"
#include "game/RenderPipelineState.h"
#include "game/Message.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawTiledScrollBackground.h"
#include "game/DrawQuad.h"
#include "game/DrawOffsetQuad.h"
#include "game/MTRandom.h"
#include "game/DrawActiveWidgetRecords.h"
#include "game/PadTriggerPopup.h"
#include "game/DrawIndexedLevelBox.h"
#include "game/ActivateSceneView.h"
#include "game/DrawChampionSceneFrame.h"
#include "game/Movie.h"
#include "game/InitTextRenderState.h"
#include "game/SetupHelpPopupWidget.h"
#include "game/UpdateActiveWidgetRecords.h"
#include "game/TickChampionSceneFrame.h"
#include "game/DrawRenderTree.h"

extern const f32 lbl_8029D390; /* 0.0 */
extern const f32 lbl_8029D394; /* -1.0 */

#pragma force_active on

Vec g_worldHubCameraRestPos = {0.0f, 1.2f, -4.5f};
Vec g_worldHubCameraTiltPos = {1.65f, 1.69f, -0.39f};

static WorldHubSubstepFn sWorldHubSubsteps[12] = {
    UpdateCourseSelectIdle,
    UpdateCourseSelectHintMenu,
    UpdateCourseSelectHintSubmenu,
    UpdateCourseSelectHintCategoryBrowser,
    UpdateCourseSelectTransitionOut,
    UpdateCourseSelectPlanetTilt,
    UpdateCourseSelectPlanetTilt,
    UpdateCourseSelectSelection,
    fn_800451CC,
    UpdateWorldHubMovie,
    StartChampionCourse,
    UpdateWorldHubUnlockNotices,
};

f32 g_worldHubCarouselAngles[6] = {
    3.1415927f, 1.8849556f, 0.62831855f, -0.62831855f, -1.8849556f, -3.1415927f,
};

/* PAD_BUTTON_A, Y, B, X, then the D-pad right, left, down, up; no reader
 * found. */
u16 lbl_80168560[8] = {
    0x0100, 0x0800, 0x0200, 0x0400, 0x0002, 0x0001, 0x0004, 0x0008,
};

/* pi/12, -pi/6, pi/12, -pi/9, pi/9; also read by fn_80083E94. */
f32 g_worldHubPlanetTilts[5] = {
    0.2617994f, -0.5235988f, 0.2617994f, -0.34906587f, 0.34906587f,
};

TexturedRect g_worldHubCourseListPromptRect = {0x51, 0x3B, 0xB5, 0x5B, 0x0000, 0x3000, 0x3200, 0x4000};
TexturedRect g_worldHubCourseListRects[5] = {
    {0x177, 0x30, 0x277, 0x60, 0x0000, 0x1800, 0x2000, 0x2400},
    {0x13E, 0x0E, 0x18E, 0x56, 0x0000, 0x2400, 0x0A00, 0x3600},
    {0x185, 0x31, 0x1BD, 0x61, 0x0000, 0x0000, 0x0700, 0x0C00},
    {0x185, 0x31, 0x1BD, 0x61, 0x0000, 0x0C00, 0x0700, 0x1800},
    {0x149, 0x31, 0x179, 0x69, 0x0A00, 0x2400, 0x1000, 0x3200},
};

/* Phase 5's scrolling background tile. */
static TexturedRect sScrollTileRect = {0, 0, 0x80, 0x80, 0x0000, 0x0000, 0x4000, 0x4000};

/* Six float-positioned rects (x, y, w, h as f32, then u0, v0, u1, v1);
 * no reader found. */
u32 lbl_801685F4[36] = {
    0x00000000, 0x00000000, 0x42800000, 0x42400000, 0x00000000, 0x10001800,
    0x00000000, 0x00000000, 0x41000000, 0x42400000, 0x10000000, 0x12001800,
    0x00000000, 0x00000000, 0x41C00000, 0x42400000, 0x12000000, 0x18001800,
    0x00000000, 0x00000000, 0x42800000, 0x42400000, 0x18000000, 0x28001800,
    0x00000000, 0x00000000, 0x41000000, 0x42400000, 0x28000000, 0x2A001800,
    0x00000000, 0x00000000, 0x41C00000, 0x42400000, 0x2A000000, 0x30001800,
};

/* Phase 8's panel ([0]) and its 8 glyphs, indexed by digitGlyphIndices. */
static TexturedRect sGlyphRects[9] = {
    {0x137, 0x119, 0x247, 0x151, 0x0A00, 0x0000, 0x2C00, 0x1C00},
    {0x143, 0x121, 0x16B, 0x149, 0x2C00, 0x0000, 0x3100, 0x1400},
    {0x143, 0x121, 0x16B, 0x149, 0x3600, 0x0000, 0x3B00, 0x1400},
    {0x143, 0x121, 0x16B, 0x149, 0x3100, 0x0000, 0x3600, 0x1400},
    {0x143, 0x121, 0x16B, 0x149, 0x3B00, 0x0000, 0x4000, 0x1400},
    {0x143, 0x121, 0x16B, 0x149, 0x0A00, 0x1C00, 0x0F00, 0x3000},
    {0x143, 0x121, 0x16B, 0x149, 0x0F00, 0x1C00, 0x1400, 0x3000},
    {0x143, 0x121, 0x16B, 0x149, 0x1900, 0x1C00, 0x1E00, 0x3000},
    {0x143, 0x121, 0x16B, 0x149, 0x1400, 0x1C00, 0x1900, 0x3000},
};

/* Five more TexturedRects, then a zero word; no reader found. */
u32 lbl_80168714[21] = {
    0x00000000, 0x00300060, 0x00000000, 0x06003000,
    0x00300000, 0x01380060, 0x06000000, 0x07003000,
    0x01380000, 0x01500060, 0x07000000, 0x0A003000,
    0x003B002F, 0x005B004F, 0x1E001C00, 0x22002C00,
    0x00AD002F, 0x00CD004F, 0x1E001C00, 0x22002C00,
    0x00000000,
};

#pragma force_active reset

/* Pad 0 connected, phase 0 and the pause menu up. UpdateWorldHubState
 * only asks while the pause menu is down, so there it is always FALSE. */
static inline BOOL IsWorldHubSubstepHeld(WorldHubState *state) {
    if (state->pads[0] == NULL) {
        return FALSE;
    }
    if (state->phase != 0) {
        return FALSE;
    }
    return state->paused;
}

/**
 * @note Address: 0x80046A8C
 * @note Size: 0x4B0
 * @note Match: 98.23% (fuzzy)
 *
 * GAME_STATE_WORLD_HUB (3)'s per-frame update. Advances pulsePhase, then
 * once per elapsed frame refreshes the 4 pads and either runs the current
 * phase's substep (switching phase when it returns a new one, and opening
 * or closing the help overlay) or, while the pause menu is up,
 * UpdateWorldHubPauseMenu instead, then ticks the popups and both fades.
 *
 * The draw pass renders the scene (phase 7 through DrawWorldHubScene) or,
 * in phases 8-10, the movie and its subtitles; then phase 5's scrolling
 * tile, phase 7's course list or phase 8's digit panel; then widgets,
 * popups, the pause boxes (box 0 for a plain pause, box 1 for the quit
 * Yes/No) and both fades.
 *
 * NonMatching: register numbering only in the pulsePhase float math and
 * the glyph loop's dx counter (li instead of mr), plus DrawIndexedLevelBox's
 * third argument, which retail leaves unset (the callee never reads it).
 */
void UpdateWorldHubState(s32 elapsedFrames) {
    s32 tick;
    WorldHubState *state = g_selectScreenState.courseSelect;
    Scene *scene = g_scene;
    f32 elapsedDt = (f32) elapsedFrames * kWorldHubTickSeconds;

    state->pulsePhase += elapsedDt;
    if (state->pulsePhase > kWorldHubPulsePeriod) {
        state->pulsePhase -= kWorldHubPulsePeriod;
    }

    for (tick = 0; tick < elapsedFrames; tick++) {
        if (tick > 0) {
            state->pads[0] = UpdatePadSystem(0);
        } else {
            state->pads[0] = g_padStatus;
        }
        state->pads[1] = UpdatePadSystem(1);
        state->pads[2] = UpdatePadSystem(2);
        state->pads[3] = UpdatePadSystem(3);

        if (state->paused == 0) {
            if (!IsWorldHubSubstepHeld(state)) {
                s32 newPhase = sWorldHubSubsteps[state->phase](state, state->pads[0], kWorldHubTickSeconds);

                if (newPhase >= 0 && newPhase != state->phase) {
                    state->prevPhase = state->phase;
                    state->phase = newPhase;
                    state->phaseEntered = 0;
                    state->helpOverlayWanted = 0;
                }

                if (state->helpOverlayWanted != 0) {
                    if (state->helpOverlayHandle == 0) {
                        state->helpOverlayHandle = (u32) SetupHelpPopupWidget(3, -1, &state->texCache[2]);
                    }
                } else if (state->helpOverlayHandle != 0) {
                    ReleasePadTriggerPopupRecord((void *) state->helpOverlayHandle);
                    state->helpOverlayHandle = 0;
                }

                TickChampionSceneFrame(scene, kWorldHubTickSeconds);
                UpdateActiveWidgetRecords((s32) state->pads[0]->trg, kWorldHubTickSeconds);
            }
        } else {
            UpdateWorldHubPauseMenu(state, state->pads[0], kWorldHubTickSeconds);
        }

        UpdateActivePadTriggerPopupRecords((s32) state->pads[0]->trg, kWorldHubTickSeconds);

        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            AdvanceScreenFadeOverlay(&g_screenFadeOverlay, kWorldHubTickSeconds);
        }
        if (g_fadeState.phase != 0) {
            UpdateFadeState(&g_fadeState, kWorldHubTickSeconds);
        }
    }

    if (!g_frameUpdateSuspended) {
        ResetRenderState();

        if (state->phase != 9 && state->phase != 8 && state->phase != 10) {
            if (state->phase == 7) {
                DrawWorldHubScene(state, scene, elapsedDt);
            } else {
                f32 plane[4];

                ActivateSceneView(scene, 0);
                plane[0] = lbl_8029D390;
                plane[1] = lbl_8029D394;
                plane[2] = lbl_8029D390;
                plane[3] = lbl_8029D390;
                DrawReflectedSceneFrame(scene, plane);
                DrawChampionSceneFrame(scene);
            }
            SetTextRenderState();
        } else {
            SetTextRenderState();
            SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 0);
            if (state->movie != NULL) {
                DrawMovieFrame(state->movie);
            }
            if (state->textWindow != NULL) {
                InitTextRenderState(state->textWindow);
            }
        }

        switch (state->phase) {
        case 5:
            if (state->phaseEntered == 2 && state->field0x224 != 0) {
                BindTextTexture(state->texCache[5].boundIndex);
                ClearVtxDesc(0);
                SetVtxAttr(0, 9, 1, 1, 3, 0);
                SetVtxAttr(0, 0xD, 1, 1, 3, 0xE);
                FlushChannelState();
                DrawTiledScrollBackground(&sScrollTileRect, 1, MTRandomSmall() & 0x7F, 0x80, 0x80);
            }
            break;
        case 7:
            if (state->field0x150 == 0) {
                DrawWorldHubCourseList(state);
            }
            break;
        case 8:
            switch (state->phaseEntered) {
            case 3:
            case 4:
            case 5:
            case 6: {
                s32 i;
                s32 dx;

                BindTextTexture(state->texCache[4].boundIndex);
                FlushChannelState();
                DrawQuad(&sGlyphRects[0], 1);

                for (i = 0, dx = 0; i < 8; i++, dx += 42) {
                    s32 glyph = state->digitGlyphIndices[i];

                    if (glyph != 0) {
                        DrawQuadOffsetX(&sGlyphRects[glyph], 1, dx);
                    }
                }
                break;
            }
            }
            break;
        }

        DrawActiveWidgetRecords();
        DrawActivePadTriggerPopupRecords();

        if (state->paused != 0) {
            if (state->pauseMenuStep == 0) {
                DrawIndexedLevelBox(0, -1, 0);
            }
            if (state->pauseMenuStep > 2) {
                DrawIndexedLevelBox(1, -1, 0);
            }
        }

        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            DrawScreenFadeOverlay(&g_screenFadeOverlay);
        }
        if (g_fadeState.phase != 0) {
            DrawFadeState(&g_fadeState);
        }
        RestoreRenderState();
        FinishFrameCopy();

        if (state->phase == 9) {
            MovieDrawDone(state->movie);
        }
    }
}
