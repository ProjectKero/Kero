#include <dolphin/types.h>
#include "main.h"
#include "game/StateAssetTable.h"
#include "game/GameState.h"
#include "game/DvdReadMode.h"
#include "game/HolePreviewState.h"
#include "game/RenderPipelineState.h"
#include "game/DrawGradientQuad.h"
#include "game/DrawQuadAtCorners.h"
#include "game/DrawOffsetQuad.h"
#include "game/SetTevPresetA.h"
#include "game/Message.h"
#include "game/Movie.h"
#include "game/InitTextRenderState.h"
#include "game/ScreenFadeOverlay.h"
#include "game/FadeState.h"
#include "game/DrawMultilineText.h"
#include "game/LanguageStringTables.h"
#include "game/Scene.h"
#include "game/Actor.h"

#include <string.h>
#include "game/AmbientSoundChannel.h"
#include "game/GetLanguage.h"
#include "game/ActorEventRecord.h"
#include "game/HeapFreeThunk.h"
#include "game/SetTextWindowBuffer.h"
#include "game/CreateTextWindow.h"
#include "game/UpdateTextScrollTimer.h"
#include "game/OpStartChampionOrStrokePlayPreset.h"
#include <dolphin/pad.h>
#include "game/GameSystem.h"
#include "game/PlayUISound.h"
#include "game/MTRandom.h"
#include "game/TickChampionSceneFrame.h"
#include "game/MTRandomFloat.h"
#include "game/OverlayFade.h"
#include "game/SaveSlotState.h"
#include "game/DrawQuad.h"
#include "doom/z_zone.h"
#include "game/ResetScene.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/LoadStateScene.h"
#include "game/SetBgmVolume.h"
#include "game/SetSeVolume.h"
#include "game/InitHolePreviewState.h"
#include "game/game.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/LevelTransitionParams.h"
#include "game/Color4f.h"

/* confirmed real .sdata2 float constants, see build/GKREB2/asm/auto_09_8029C8A0_sdata2.s */

/* The 32 movie file names ("movie/01_en.thp", ...), defined in
 * game/sweep_data/sweep_data_80167448.c. game/GetGlobalStateField.c's
 * PlayWorldHubMovie indexes it by a caller-supplied movie number; here the
 * index comes from state->pendingAction (0 for "no course cleared yet",
 * 0x12 for "tutorial not yet done"). The same index picks the subtitles. */

#include "game/SetScreenFadeOverlayEasingType.h"
#include "game/StereoMonoModeThunk.h"
#include "game/DolphinRuntimeState.h"
#include "game/ExitHolePreviewState.h"

HolePreviewState *g_holePreviewState;

/* The fade-in pair InitHolePreviewState copies: opaque black to clear. */
const Color4f kHolePreviewFadeColorStart = {0.0f, 0.0f, 0.0f, 1.0f};
const Color4f kHolePreviewFadeColorEnd = {0.0f, 0.0f, 0.0f, 0.0f};

/* The course select panels: scrolling background and the two mode panels. */
TexturedRect g_holePreviewPanelRects[12] = {
    { 0, 0, 128, 64, 8448, 4096, 12544, 8192 },
    { 112, 73, 528, 129, 0, 0, 13312, 3584 },
    { 275, 420, 371, 452, 13312, 0, 16384, 2048 },
    { 0, 0, 32, 80, 12800, 3584, 13824, 8704 },
    { 0, 0, 16, 80, 13824, 3584, 14336, 8704 },
    { 0, 0, 32, 80, 14336, 3584, 15360, 8704 },
    { 0, 0, 256, 48, 0, 3584, 8192, 6656 },
    { 0, 0, 256, 48, 0, 9728, 8192, 12800 },
    { 0, 0, 256, 48, 8192, 8704, 16384, 11776 },
    { 0, 0, 256, 48, 0, 6656, 8192, 9728 },
    { 0, 0, 256, 48, 0, 12800, 8192, 15872 },
    { 0, 0, 256, 48, 8192, 11776, 16384, 14848 },
};

/* The aerial map's "<world> / hole N" quads. */
TexturedRect g_holePreviewMapRects[18] = {
    { 0, 0, 32, 56, 0, 0, 4096, 7168 },
    { 0, 0, 32, 8, 0, 7168, 4096, 8192 },
    { 0, 0, 32, 32, 0, 8192, 4096, 12288 },
    { 0, 0, 8, 56, 4096, 0, 5120, 7168 },
    { 0, 0, 8, 8, 4096, 7168, 5120, 8192 },
    { 0, 0, 8, 32, 4096, 8192, 5120, 12288 },
    { 0, 0, 32, 56, 5120, 0, 9216, 7168 },
    { 0, 0, 32, 8, 5120, 7168, 9216, 8192 },
    { 0, 0, 32, 32, 5120, 8192, 9216, 12288 },
    { 0, 0, 64, 32, 4096, 12288, 12288, 16384 },
    { 0, 0, 32, 32, 12288, 3072, 16384, 7168 },
    { 0, 0, 32, 32, 12288, 7168, 16384, 11264 },
    { 0, 0, 24, 24, 9216, 0, 12288, 3072 },
    { 0, 0, 24, 24, 9216, 3072, 12288, 6144 },
    { 0, 0, 24, 24, 9216, 6144, 12288, 9216 },
    { 0, 0, 24, 24, 9216, 9216, 12288, 12288 },
    { 0, 0, 32, 24, 12288, 0, 16384, 3072 },
    { 0, 0, 96, 32, 0, 12288, 12288, 16384 },
};

/**
 * @note Address: 0x800C5ABC
 * @note Size: 0x3A0
 * @note Match: 100.00% (fuzzy)
 * GAME_STATE_HOLE_PREVIEW (19)'s real per-frame update - see
 * include/game/GameState.h's own enum comment and
 * include/game/HolePreviewState.h for the full evidence trail this pass
 * confirmed. `elapsedFrames` is the standard `GameStateUpdateFunc` slot
 * shape's only argument (`&g_gameStates[19]` itself, the 2nd MainLoop
 * argument, is never read here).
 *
 * Gated on `g_holePreviewState->pendingAction` (see HolePreviewState.h): while
 * clear, this runs the NORMAL per-frame path - ticks
 * UpdateHolePreviewLogic (the real pad/mode-dispatch driver, formerly
 * fn_800C6080) once per catch-up frame, then, when frame updates aren't
 * suspended, draws a fullscreen gradient backdrop, the "Hole N" banner
 * content (DrawHolePreviewModeSelector), and - ONLY while X is held on pad 0
 * (state->xHeld) - the full 15-quad aerial course-layout map atlas
 * (g_holePreviewMapRects) plus the active player's own render-slot portrait
 * texture and a "Hole N" text label. Once `pendingAction` becomes nonzero
 * (UpdateHolePreviewLogic's own mode-0-confirm special cases), this
 * instead runs the alternate per-catch-up-frame branch (AdvanceHolePreviewPendingAction, a
 * still-unclaimed neighbor) with a much simpler draw/text-window
 * teardown tail - presumably a one-shot "not ready yet" bounce/fade
 * before falling back to Course Select. */
void UpdateHolePreviewState(s32 elapsedFrames) {
    ShapeRecord *shape;
    HolePreviewState *state = g_holePreviewState;
    s32 tick;

    if (state->pendingAction == 0) {
        UpdateHolePreviewLogic(state, elapsedFrames);

        if (g_frameUpdateSuspended == 0) {
            ResetRenderState();
            SetTextRenderState();
            DrawFullscreenGradientQuad(0xA1D8E1FF, 0x33A5CBFF);
            DrawHolePreviewModeSelector(state);

            if (state->xHeld != 0) {
                /* The active player's portrait: render slot 7, the camera
                 * target slot Champion mode and
                 * game/LevelStateUpdateAttractMode.c also use. */
                Actor *slot = g_actorTable[7];

                shape = g_scene->shapeTable->entries[slot->param2].shape;

                EnableBlendingB();
                BindTextTexture(shape->firstPrimitive.textureId);
                SetTevPresetB(1);

                DrawQuadOffsetXY(&g_holePreviewMapRects[0], 1, 0xC8, 0x96);
                DrawQuadAtCorners(&g_holePreviewMapRects[1], 1, 0xC8, 0xCE, 0xE8, 0x106);
                DrawQuadOffsetXY(&g_holePreviewMapRects[2], 1, 0xC8, 0x106);
                DrawQuadAtCorners(&g_holePreviewMapRects[3], 1, 0xE8, 0x96, 0x190, 0xCE);
                DrawQuadAtCorners(&g_holePreviewMapRects[4], 1, 0xE8, 0xCE, 0x190, 0x106);
                DrawQuadAtCorners(&g_holePreviewMapRects[5], 1, 0xE8, 0x106, 0x190, 0x126);
                DrawQuadOffsetXY(&g_holePreviewMapRects[6], 1, 0x190, 0x96);
                DrawQuadAtCorners(&g_holePreviewMapRects[7], 1, 0x190, 0xCE, 0x1B0, 0x106);
                DrawQuadOffsetXY(&g_holePreviewMapRects[8], 1, 0x190, 0x106);
                DrawQuadOffsetXY(&g_holePreviewMapRects[9], 1, 0x11E, 0x9C);
                DrawQuadOffsetXY(&g_holePreviewMapRects[10], 1, 0xF7, 0x9A);
                DrawQuadOffsetXY(&g_holePreviewMapRects[10], 1, 0x164, 0x9A);
                DrawQuadOffsetXY(&g_holePreviewMapRects[11], 1, 0xE0, 0xA1);
                DrawQuadOffsetXY(&g_holePreviewMapRects[11], 1, 0x181, 0xA1);
                DrawQuadOffsetXY(&g_holePreviewMapRects[12], 1, 0xEB, 0xC9);
                DrawQuadOffsetXY(&g_holePreviewMapRects[13], 1, 0xEB, 0xE1);
                DrawQuadOffsetXY(&g_holePreviewMapRects[14], 1, 0xEB, 0xF9);

                SetFontAtlas(0);
                DrawMultilineText(0x117, 0xCB, 0x12, 0x18, 1,
                    g_activeVsSetupStringTable->holePreviewPrompt, 0x1E6173FF);
            }

            if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
                DrawScreenFadeOverlay(&g_screenFadeOverlay);
            }
            if (g_fadeState.phase != 0) {
                DrawFadeState(&g_fadeState);
            }

            RestoreRenderState();
            FinishFrameCopy();
        }
    } else {
        for (tick = 0; tick < elapsedFrames; tick++) {
            if (tick > 0) {
                g_padStatus = UpdatePadSystem(0);
            }
            AdvanceHolePreviewPendingAction(state, g_padStatus, (1.0f / 30.0f));
        }

        ResetRenderState();
        SetTextRenderState();
        if (state->movie != NULL) {
            DrawMovieFrame(state->movie);
        }
        if (state->textWindow != NULL) {
            InitTextRenderState(state->textWindow);
        }
        RestoreRenderState();
        FinishFrameCopy();
        if (state->movie != NULL) {
            MovieDrawDone(state->movie);
        }
    }
}

/**
 * @note Address: 0x800C5E5C
 * @note Size: 0x224
 * @note Match: 99.18% (fuzzy)
 *
 * AdvanceHolePreviewPendingAction (was fn_800C5E5C) - the "not ready yet" one-shot deferred-action
 * state machine UpdateHolePreviewState (game/UpdateHolePreviewState.c)
 * runs once per catch-up tick while state->pendingAction is nonzero,
 * instead of the normal per-frame draw path.
 *
 * A 4-phase sub-state machine keyed on state->promptPhase:
 *   phase 0: arms itself (promptPhase = 1) and returns - a one-tick delay
 *     before doing any real work.
 *   phase 1: creates the prompt movie (state->movie) and, if that
 *     succeeds, mutes the ambient sound, sizes it full screen and opens
 *     movie 0 (pendingAction==1, "no course cleared yet") or movie 0x12
 *     (pendingAction==2, "tutorial not yet done") from g_moviePaths,
 *     playing it once it opens; then creates the matching subtitle text
 *     window (CreateTextWindow) into state->textWindow, wiring its
 *     scroll buffer if created. Advances to phase 2 regardless of
 *     whether create/open succeeded (no retry on failure).
 *   phase 2: ticks UpdateMovieState/UpdateTextScrollTimer on the movie
 *     and its subtitles, then waits for the movie to stop reporting
 *     MOVIE_PLAYING before tearing everything down: closes and
 *     destroys the movie, frees the text window if one was created, clears both
 *     tracking fields, clears g_currentSaveSlot's own +0x41 byte, and
 *     dispatches the real followup per state->pendingAction -
 *     pendingAction==1 auto-starts a default Stroke Play preset via
 *     OpStartChampionOrStrokePlayPreset (nothing else world-mapped to
 *     try yet); any other value (==2, "tutorial not yet done") instead
 *     sets the save slot's tutorial-completed bit (g_currentSaveSlot's
 *     own +0x42 & 0x40 - see include/game/SaveSlotState.h/
 *     game/UpdateHolePreviewLogic.c's own comment) and requests
 *     GAME_STATE_WORLD_HUB (3). Advances to phase 3 (done) only once
 *     this teardown actually runs (stays at phase 2 while the movie
 *     plays).
 *   phase 3+: no-op (falls through as an empty switch case - the state
 *     machine has finished and UpdateHolePreviewLogic is expected
 *     to clear pendingAction once it detects this).
 *
 * `pad`/`dt` are read by neither confirmed call site (always
 * `g_padStatus`/the fixed 1/30s tick constant) - real per-tick purpose
 * unconfirmed, flagged honestly rather than dropped from the signature.
 * Decompiled via m2c + ground-truth disasm cross-check.
 *
 * NonMatching: retail computes msgSet in a scratch register and copies it
 * into r30, and places argList 4 bytes higher in the frame.
 */
s32 AdvanceHolePreviewPendingAction(HolePreviewState *state, PadSlot *pad, f32 dt) {
    s32 msgSet;

    switch (state->promptPhase) {
    case 0:
        state->promptPhase = 1;
        break;
    case 1:
        state->movie = CreateMovie();
        if (state->movie != NULL) {
            SetAmbientSoundChannel(0, 0);
            SetMovieDrawRect(state->movie, 0, 0, 0x280, 0x1E0);

            msgSet = (state->pendingAction == 1) ? 0 : 0x12;
            if (OpenMovie(state->movie, &g_moviePaths[msgSet], FALSE, FALSE)) {
                PlayMovie(state->movie);
            }
        }

        if (state->movie != NULL) {
            TextWindowState *textWindow = CreateTextWindow(msgSet, GetLanguage(), 0x18B, 0x280, 0x1A4, 0x280);
            state->textWindow = textWindow;
            if (textWindow != NULL) {
                SetTextWindowBuffer(state->textWindow, 1);
            }
        }
        state->promptPhase += 1;
        break;
    case 2:
        UpdateMovieState(state->movie, dt);
        if (state->textWindow != NULL) {
            UpdateTextScrollTimer(state->textWindow, state->movie);
        }

        if (GetMovieState(state->movie) != MOVIE_PLAYING) {
            CloseMovie(state->movie);
            DestroyMovie(state->movie);
            if (state->textWindow != NULL) {
                HeapFreeThunk(state->textWindow);
                state->textWindow = NULL;
            }
            state->movie = NULL;
            *((u8 *) g_currentSaveSlot + 0x41) = 0;

            if (state->pendingAction == 1) {
                s32 argList[2];
                memset(&g_levelTransitionParams, 0, sizeof(g_levelTransitionParams));
                argList[1] = 1;
                argList[0] = 1;
                OpStartChampionOrStrokePlayPreset(NULL, &argList[1]);
            } else {
                memset(&g_levelTransitionParams, 0, sizeof(g_levelTransitionParams));
                g_currentSaveSlot->championFlags |= 0x40;
                g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
            }

            state->promptPhase += 1;
        }
        break;
    }

    return -1;
}

/**
 * @note Address: 0x800C6080
 * @note Size: 0x438
 * @note Match: 100.00% (fuzzy)
 *
 * See game/HolePreviewState.h for the full writeup of this function's real
 * mode-dispatch/timer/fade mechanism (was fn_800C6080).
 */
void UpdateHolePreviewLogic(HolePreviewState *state, s32 catchUpFrames) {
    s32 tick;
    s8 stickX;
    s8 stickY;
    PadSlot *pad0;
    u32 input;
    u32 held;
    u8 flags;

    for (tick = 0; tick < catchUpFrames; tick++) {
        if (tick > 0) {
            state->pads[0] = UpdatePadSystem(0);
        } else {
            state->pads[0] = g_padStatus;
        }
        state->pads[1] = UpdatePadSystem(1);
        state->pads[2] = UpdatePadSystem(2);
        state->pads[3] = UpdatePadSystem(3);

        pad0 = state->pads[0];
        input = pad0->trg;
        held = pad0->held;

        /* Same "accumulate stick tilt into a synthetic phantom-d-pad trg
         * bit" idiom as VsArenaSetupState.stickXAccum/stickYAccum. */
        stickX = pad0->prevStickX;
        if (stickX < -0x1E) {
            if (state->stickXAccum == 0) {
                input |= 1; /* phantom LEFT */
            }
            state->stickXAccum = stickX + state->stickXAccum + 0x1E;
        } else if (stickX > 0x1E) {
            if (state->stickXAccum == 0) {
                input |= 2; /* phantom RIGHT */
            }
            state->stickXAccum = (stickX + state->stickXAccum) - 0x1E;
        } else {
            state->stickXAccum = 0;
        }

        stickY = pad0->prevStickY;
        if (stickY < -0x1E) {
            if (state->stickYAccum == 0) {
                input |= 4; /* phantom DOWN */
            }
            state->stickYAccum = stickY + state->stickYAccum + 0x1E;
        } else if (stickY > 0x1E) {
            if (state->stickYAccum == 0) {
                input |= 8; /* phantom UP */
            }
            state->stickYAccum = (stickY + state->stickYAccum) - 0x1E;
        } else {
            state->stickYAccum = 0;
        }

        if (state->stickXAccum < -500) {
            input |= 1;
            state->stickXAccum += 200;
        } else if (state->stickXAccum > 500) {
            input |= 2;
            state->stickXAccum -= 200;
        }

        if (state->stickYAccum < -500) {
            input |= 4;
            state->stickYAccum += 200;
        } else if (state->stickYAccum > 500) {
            input |= 8;
            state->stickYAccum -= 200;
        }

        state->xHeld = (u8) ((held & PAD_BUTTON_X) != 0);
        if (state->xHeld == 0) {
            if (input & PAD_BUTTON_B) {
                g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                g_nextGameStateIndex = GAME_STATE_SAVE_SLOT_SELECT;
            } else if (input & PAD_BUTTON_A) {
                PlayUISound(0x178);
                switch (state->mode) {
                case 0: /* Course Select choice */
                    flags = g_currentSaveSlot->championFlags;
                    if (flags == 0) {
                        state->pendingAction = 1;
                    } else if (g_currentSaveSlot->progress == 0xF
                               && !(flags & 0x40)) {
                        state->pendingAction = 2;
                    } else {
                        g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                        g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
                    }
                    break;
                case 1: /* VS Arena choice - the confirmed 19->20 edge */
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                    g_nextGameStateIndex = GAME_STATE_VS_ARENA;
                    break;
                case 2: /* internal-only pending sentinel */
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                    g_nextGameStateIndex = GAME_STATE_FRONT_END;
                    break;
                }
            } else if (input & 8) { /* down: move cursor toward mode 0 */
                if (state->mode != 0) {
                    state->mode -= 1;
                    PlayUISound(0x177);
                } else {
                    PlayUISound(0x17C);
                }
            } else if (input & 4) { /* up: move cursor toward mode 1 */
                if (state->mode < 1) {
                    state->mode += 1;
                    PlayUISound(0x177);
                } else {
                    PlayUISound(0x17C);
                }
            }
        }

        if (state->mode != 0) {
            FadeUpOverlay(&state->fadeB, (1.0f / 6.0f));
            FadeDownOverlay(&state->fadeA, 0.10000001f);
        } else {
            FadeUpOverlay(&state->fadeA, (1.0f / 6.0f));
            FadeDownOverlay(&state->fadeB, 0.10000001f);
        }

        state->frameCounter += 1;
        state->timer -= (1.0f / 30.0f);
        if (state->timer < 0.0f) {
            if (state->useRandomRetarget != 0) {
                state->useRandomRetarget = 0;
                state->timer = (10.0f * MTRandomFloat()) + 15.0f;
            } else {
                state->useRandomRetarget = (u8) ((MTRandomSmall() & 1) + 1);
                state->timer = (4.0f * MTRandomFloat()) + 2.0f;
            }
        }

        TickChampionSceneFrame(g_scene, (1.0f / 30.0f));
        AdvanceScreenFadeOverlay(&g_screenFadeOverlay, (1.0f / 30.0f));
    }
}

/**
 * @note Address: 0x800C64B8
 * @note Size: 0x214
 * @note Match: 100.00% (fuzzy)
 *
 * GAME_STATE_HOLE_PREVIEW (19)'s "mode panel" content draw - was
 * fn_800C64B8. Called every normal-path frame by
 * UpdateHolePreviewState (game/UpdateHolePreviewState.c) once
 * frame updates aren't suspended.
 *
 * Draws (in order): the active player's own render-slot portrait texture
 * (same g_actorTable render-slot-handle array UpdateHolePreviewState's
 * own aerial-map block uses, but slot index 4 here rather than that
 * block's slot 7). Then a
 * 9-row x 6-column scrolling tiled background (the SAME single source
 * quad, g_holePreviewPanelRects[0], redrawn 54 times via DrawQuadOffsetXY at an
 * animated per-tile offset derived from state->frameCounter - a
 * conveyor-belt/diagonal-scroll wallpaper effect, tile pitch 128x64,
 * wrapping via the `& 0x7F`/`& 0x3F` masks); 3 fixed static quads/frame
 * pieces (g_holePreviewPanelRects[1]/[2], an offset quad [3], a 4-corner quad [4],
 * another offset quad [5]); and finally, gated on state->mode (the 2-
 * choice Course-Select/VS-Arena cursor - see HolePreviewState.h), EXACTLY
 * ONE of a highlighted-selection 4-corner quad (mode's own choice,
 * g_holePreviewPanelRects[9] mode 0 / g_holePreviewPanelRects[0xA] mode 1) and the OTHER mode's
 * plain unhighlighted offset quad (g_holePreviewPanelRects[6] mode 0 / g_holePreviewPanelRects[7]
 * mode 1) - i.e. whichever mode is currently selected gets the "at
 * corners" highlighted treatment, the other gets the plain small quad.
 * Finishes with the mode-specific text label (DrawMultilineText,
 * `g_activeVsSetupStringTable->modeDescription[state->mode]` - mode 0/1
 * give the real "Try to become the Frolf Champion!"/"Select a character
 * and compete." blurbs, see include/game/LanguageStringTables.h).
 *
 * `g_activeVsSetupStringTable` is a real `VsSetupStringTable *`
 * (include/game/LanguageStringTables.h,
 * [[kero_exploded_struct_to_array_pattern]]), indexed as
 * `->modeDescription[state->mode]` - this is why that site matches; an
 * untyped hand-rolled offset there used to produce a real byte diff.
 */
void DrawHolePreviewModeSelector(HolePreviewState *state) {
    ShapeRecord *shape;
    s32 dy;
    s32 col;
    Actor *slot;
    s32 row;

    slot = g_actorTable[4];
    shape = g_scene->shapeTable->entries[slot->param2].shape;
    EnableBlendingB();
    BindTextTexture(shape->firstPrimitive.textureId);
    SetTevPresetB(1);

    for (row = 0, dy = 0; row < 9; row++, dy += 0x40) {
        for (col = 0; col < 6; col++) {
            u8 scroll = state->frameCounter;
            s32 dx = (scroll & 0x7F) + ((col - 1) << 7);
            DrawQuadOffsetXY(&g_holePreviewPanelRects[0], 1, dx, dy - (scroll & 0x3F));
        }
    }

    DrawQuad(&g_holePreviewPanelRects[1], 1);
    DrawQuad(&g_holePreviewPanelRects[2], 1);
    DrawQuadOffsetXY(&g_holePreviewPanelRects[3], 1, 0x60, 0x150);
    DrawQuadAtCorners(&g_holePreviewPanelRects[4], 1, 0x80, 0x150, 0x200, 0x1A0);
    DrawQuadOffsetXY(&g_holePreviewPanelRects[5], 1, 0x200, 0x150);

    if (state->mode == 0) {
        DrawQuadAtCorners(&g_holePreviewPanelRects[9], 1, 0xA6, 0xBA, 0x1DA, 0xF4);
    } else {
        DrawQuadOffsetXY(&g_holePreviewPanelRects[6], 1, 0xC0, 0xBF);
    }

    if (state->mode == 1) {
        DrawQuadAtCorners(&g_holePreviewPanelRects[10], 1, 0xA6, 0xF0, 0x1DA, 0x12A);
    } else {
        DrawQuadOffsetXY(&g_holePreviewPanelRects[7], 1, 0xC0, 0xF5);
    }

    SetFontAtlas(0);
    DrawMultilineText(0x78, 0x15F, 0x12, 0x1A, 1,
        g_activeVsSetupStringTable->modeDescription[state->mode], 0xFFFFFFFF);
}

/**
 * @note Address: 0x800C66CC
 * @note Size: 0x3C
 * @note Match: 100.00% (fuzzy)
 *
 * Exit handler for game state 19 (hole preview): clears pad-slot 0x1F's
 * flags, resets the scene, then frees and clears this state's own
 * context (g_holePreviewState, allocated by InitHolePreviewState below).
 */
void ExitHolePreviewState(void) {
    ClearPadSlotFlags(0x1FU);

    ResetScene(g_scene);

    Z_Free(g_holePreviewState);

    g_holePreviewState = 0;

}

/**
 * @note Address: 0x800C6708
 * @note Size: 0x180
 * @note Match: 97.92% (fuzzy)
 *
 * Init handler for game state 19 (hole preview) - allocates+zeroes this
 * state's own 0x40-byte context (Z_Malloc, stored to g_holePreviewState,
 * freed by ExitHolePreviewState above), resets scene/font
 * atlases, sets a computed float into its own +0x1c field, forces
 * synchronous DVD reads (SetDvdReadMode(1)/LoadStateScene(g_scene,
 * g_stateAssetTable+0xC8, 0, 0)/SetSyncDvdRead - same shared
 * per-state-entry DVD-load pattern game/InitVsArenaState.c's own
 * comment already documents), sets up the shared g_screenFadeOverlay
 * fade-in (same SetScreenFadeOverlayThresholds kind=1
 * {0,0,0,1}->{0,0,0,0} pattern as the newly-landed
 * game/SoundTestState.c's own InitSoundTestState), then re-syncs
 * live audio to the current save slot's own saved settings
 * (ForwardOneArgToSetSoundModeByte/SetBgmVolume/SetSeVolume from
 * g_currentSaveSlot's real SaveSlotData fields, matching game/
 * OptionsMenu.c's own "back button" resync) and resets the ambient
 * sound channel.
 *
 * NonMatching: every confirmed-named callee/global matches disasm
 * exactly; ConfigurePadRepeatState's own real role is unconfirmed (kept opaque, same
 * class of gap this project already accepts for the sibling
 * InitSoundTestState) - not chased further.
 */
void InitHolePreviewState(void) {
    Scene *scene = g_scene;
    void *ctx = Z_Malloc(0x40);

    memset(ctx, 0, 0x40);
    ((HolePreviewState *) ctx)->timer = 20.0f;
    g_holePreviewState = ctx;

    ResetScene(scene);
    ResetFontAtlases();

    SetDvdReadMode(1);
    LoadStateScene(scene, &g_stateAssetTable[50], FALSE, NULL);
    SetSyncDvdRead();

    {
        AlignedColor4f colorStart;
        AlignedColor4f colorEnd;

        colorStart.c = kHolePreviewFadeColorStart;
        colorEnd.c = kHolePreviewFadeColorEnd;
        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart.c, &colorEnd.c, 1.0f, 0.5f);
    }

    g_screenFadeOverlay.flags |= 1;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;

    ForwardOneArgToSetSoundModeByte((g_currentSaveSlot->flags & 1) ^ 1);
    SetBgmVolume(g_currentSaveSlot->bgmVolume);
    SetSeVolume(g_currentSaveSlot->seVolume);

    SetAmbientSoundChannel(0, 3);
    ConfigurePadRepeatState(0x1f, 0xf, 8, 4);
}
