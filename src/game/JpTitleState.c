#include <string.h>

#include "game/TextureCatalog.h"
#include "game/RenderPipeline.h"
#include "game/DrawTiledScrollBackground.h"
#include "game/Quads.h"
#include "game/JpTitleState.h"
#include "game/Font.h"
#include "game/GameStates.h"
#include "game/WidgetRecords.h"
#include "game/AmbientSoundChannel.h"
#include "game/Color4f.h"
#include "game/GameSystem.h"
#include "game/SoundPlayback.h"
#include "game/GameState.h"
#include "game/LevelTransitionParams.h"
#include "game/Movie.h"
#include "game/GimmickNatives.h"
#include "game/SaveSlotState.h"
#include "game/ScreenFadeOverlay.h"
#include "game/ScreenFade.h"
#include "game/PadRumble.h"
#include "game/main.h"
#include "game/FadeState.h"
#include "game/PadTriggerPopup.h"
#include "game/MathConstants.h"
#include "game/Scene.h"
#include "doom/z_zone.h"
#include "game/GameHeap.h"
#include "game/AssetTables.h"
#include "game/DvdReadMode.h"
#include "game/LoadLevelThread.h"
#include "game/TextureCacheFade.h"
#include "dolphin/gx/GXEnum.h"
#include "game/TextureCacheEntry.h"
#include "musyx/musyx.h"
#include "game/VertexFormats.h"
#include "game/SfxIds.h"
#include "game/GameSettings.h"

JpTitleState *g_jpTitleState;


typedef s32 (*JpTitlePhaseFunc)(void *ctx, PadSlot *pad, f32 dt);

/* The title screen's phase handlers in JpTitlePhase order, indexed by
 * JpTitleState.phase. */
JpTitlePhaseFunc g_jpTitlePhaseHandlers[6] = {
    UpdateJpTitleMenuPhase,
    UpdateJpTitleFadeToHubPhase,
    UpdateJpTitleMoviePhase,
    UpdateJpTitleMoviePhase,
    UpdateJpTitleFadeToVsSetupPhase,
    UpdateJpTitleOptionsPhase,
};

static const Color4f kFadeInStart = {0.0f, 0.0f, 0.0f, 1.0f};
static const Color4f kFadeInEnd = {0.0f, 0.0f, 0.0f, 0.0f};

/* The three menu lines' text. */
char *g_jpTitleMenuTexts[3] = {
    /* ケロフチャンピオンをめざすモードです。
（ひとりよう） */
    "\x83\x50\x83\x8D\x83\x74\x83\x60\x83\x83\x83\x93\x83\x73"
    "\x83\x49\x83\x93\x82\xF0\x82\xDF\x82\xB4\x82\xB7\x83\x82"
    "\x81\x5B\x83\x68\x82\xC5\x82\xB7\x81\x42\x0D\x81\x69\x82\xD0"
    "\x82\xC6\x82\xE8\x82\xE6\x82\xA4\x81\x6A",
    /* キャラクターをえらんで対戦します。
（ひとり～４にんよう） */
    "\x83\x4C\x83\x83\x83\x89\x83\x4E\x83\x5E\x81\x5B\x82\xF0"
    "\x82\xA6\x82\xE7\x82\xF1\x82\xC5\x91\xCE\x90\xED\x82\xB5"
    "\x82\xDC\x82\xB7\x81\x42\x0D\x81\x69\x82\xD0\x82\xC6\x82\xE8"
    "\x81\x60\x82\x53\x82\xC9\x82\xF1\x82\xE6\x82\xA4\x81\x6A",
    /* いろいろな設定をします。 */
    "\x82\xA2\x82\xEB\x82\xA2\x82\xEB\x82\xC8\x90\xDD\x92\xE8"
    "\x82\xF0\x82\xB5\x82\xDC\x82\xB7\x81\x42",
};

static const Color4f kFadeToHubStart = {0.0f, 0.0f, 0.0f, 0.0f};
static const Color4f kFadeToHubEnd = {0.0f, 0.0f, 0.0f, 1.0f};
static const Color4f kFadeToVsSetupStart = {0.0f, 0.0f, 0.0f, 0.0f};
static const Color4f kFadeToVsSetupEnd = {0.0f, 0.0f, 0.0f, 1.0f};

/* The title menu's quads, and the options screen's. */
TexturedRect g_jpTitleMenuRects[0xb] = {
    { 0, 0, 128, 64, 11008, 512, 15104, 4608 },
    { 168, 73, 472, 129, 0, 0, 9728, 3584 },
    { 192, 161, 448, 209, 0, 3584, 8192, 6656 },
    { 240, 216, 400, 256, 0, 9728, 5120, 12288 },
    { 238, 265, 406, 313, 5120, 9728, 10496, 12800 },
    { 192, 161, 448, 209, 0, 6656, 8192, 9728 },
    { 240, 216, 400, 256, 0, 12288, 5120, 14848 },
    { 238, 265, 406, 313, 5120, 12800, 10496, 15872 },
    { 96, 336, 128, 416, 8192, 3584, 9216, 8704 },
    { 128, 336, 144, 416, 9216, 3584, 9728, 8704 },
    { 512, 336, 544, 416, 9728, 3584, 10752, 8704 },
};

TexturedRect g_jpTitleOptionsRects[0x17] = {
    { 0, 0, 112, 56, 8192, 9898, 15360, 12288 },
    { 208, 65, 432, 129, 0, 0, 14336, 2730 },
    { 84, 166, 204, 206, 0, 6144, 7680, 7850 },
    { 103, 208, 183, 248, 8192, 7850, 13312, 9557 },
    { 84, 250, 204, 290, 7680, 6144, 15360, 7850 },
    { 288, 166, 408, 206, 0, 2730, 7680, 4437 },
    { 288, 166, 408, 206, 7680, 2730, 15360, 4437 },
    { 438, 166, 558, 206, 0, 4437, 7680, 6144 },
    { 438, 166, 558, 206, 7680, 4437, 15360, 6144 },
    { 315, 208, 379, 248, 0, 9557, 4096, 11264 },
    { 315, 208, 379, 248, 0, 7850, 4096, 9557 },
    { 467, 208, 531, 248, 4096, 9557, 8192, 11264 },
    { 467, 208, 531, 248, 4096, 7850, 8192, 9557 },
    { 315, 250, 379, 290, 0, 9557, 4096, 11264 },
    { 315, 250, 379, 290, 0, 7850, 4096, 9557 },
    { 467, 250, 531, 290, 4096, 9557, 8192, 11264 },
    { 467, 250, 531, 290, 4096, 7850, 8192, 9557 },
    { 96, 313, 128, 393, 8192, 12629, 10240, 16042 },
    { 128, 313, 144, 393, 10240, 12629, 11264, 16042 },
    { 512, 313, 544, 393, 11264, 12629, 13312, 16042 },
    { 40, 160, 88, 216, 13312, 12629, 16384, 15018 },
    { 0, 0, 128, 40, 0, 12970, 8192, 14677 },
    { 255, 398, 383, 438, 0, 11264, 8192, 12970 },
};

/* The three options-menu toggles, as the save slot keeps them: the sound
 * mode byte (toggle 0 is set when it reads 0), and bits 1 and 2 of the
 * slot's flags (toggles 1 and 2). */
static inline void LoadJpTitleOptions(JpTitleState *ctx) {
    if (g_currentSaveSlot != NULL) {
        ctx->option[0] = GetSoundMode() == 0;
        ctx->option[1] = (g_currentSaveSlot->flags >> 1) & 1;
        ctx->option[2] = (g_currentSaveSlot->flags >> 2) & 1;
    } else {
        ctx->option[2] = 1;
        ctx->option[1] = 1;
        ctx->option[0] = 1;
    }
}

/* Opens the menu's text panel: a 0x14-column, 2-row widget at (0x60, y)
 * with the framed look every title menu uses. */
static inline void OpenJpTitleMenuWidget(JpTitleState *ctx, s32 y) {
    ctx->widget = AllocWidgetRecord(0x60, y, 0x14, 2);
    if (ctx->widget != NULL) {
        ctx->widget->flags &= ~WIDGET_FLAG_OPENING;
        ctx->widget->flags |= WIDGET_FLAG_NO_WAIT | WIDGET_FLAG_NO_BOX | WIDGET_FLAG_REVEAL_ALL | WIDGET_FLAG_CLOSE_AT_ONCE;
        ctx->widget->color = -1;
    }
}

/**
 * @note Address: 0x80082D30
 * @note Size: 0x19C
 * @note Match: 100%
 *
 * Init handler for game state 12 (the JP title screen): allocates and
 * zeroes the 0x38-byte context (g_jpTitleState, freed by ExitJpTitleState),
 * resets the scene and font atlases and the widget and pad-popup records,
 * loads the mode-select catalog (two sub-images go into the texture cache),
 * applies the save slot's rumble flag, starts the fade-in and resets the
 * ambient sound channel.
 */
void InitJpTitleState(void) {
    Scene *scene = g_scene;
    JpTitleState *blob = Z_Malloc(sizeof(JpTitleState));
    s32 assetSize;
    u8 *asset;

    g_jpTitleState = blob;

    ResetScene(scene);
    ResetFontAtlases();

    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();

    memset(blob, 0, sizeof(JpTitleState));

    SetDvdReadMode(1);
    asset = LoadDvdAssetEntry(&g_modeSelCatPath, &assetSize);
    SetSyncDvdRead();

    if (asset != NULL) {
        TextureCatalog *catalog = (TextureCatalog *) asset;

        FlushTextureCacheEntry(&blob->tex[0], TextureCatalogImage(catalog, 0), TextureCatalogImageSize(catalog, 0), 0x430);
        FlushTextureCacheEntry(&blob->tex[1], TextureCatalogImage(catalog, 1), TextureCatalogImageSize(catalog, 1), 0x430);
    }
    blob->asset = asset;

    SetRumbleEnabled(&g_padRumbleChannels->enabled, (g_currentSaveSlot->flags & OPTION_FLAG_RUMBLE) != 0);

    {
        AlignedColor4f colorStart;
        AlignedColor4f colorEnd;

        colorStart.c = kFadeInStart;
        colorEnd.c = kFadeInEnd;
        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart.c, &colorEnd.c, 1.0f, 0.5f);
    }

    g_screenFadeOverlay.flags |= SCREEN_FADE_FLAG_STARTED;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;

    SetAmbientSoundChannel(0, 3);

    g_frameTimeNeedsReset = 1;
}

/**
 * @note Address: 0x80082CAC
 * @note Size: 0x84
 * @note Match: 100%
 *
 * GAME_STATE_JP_TITLE (12)'s exit handler: if the state's `widget` is
 * set, closes it via CloseWidgetRecord and clears it; calls
 * FreeAllWidgetRecords()/ReleaseAllPadTriggerPopupRecords(); resets the
 * scene; frees `asset` if set (clearing it); frees the whole state if set;
 * clears the state pointer.
 */
void ExitJpTitleState(void) {
    if (g_jpTitleState->widget != NULL) {
        CloseWidgetRecord(g_jpTitleState->widget);
        g_jpTitleState->widget = NULL;
    }
    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();
    ResetScene(g_scene);
    FREE_IF_USED(g_jpTitleState->asset);
    if (g_jpTitleState != NULL) {
        Z_Free(g_jpTitleState);
    }
    g_jpTitleState = NULL;
}

/**
 * @note Address: 0x80082AB4
 * @note Size: 0x1F8
 * @note Match: 100%
 *
 * Update handler for game state 12 (the JP title screen), run once per
 * elapsed frame: advances the state's timer by a fixed per-frame rate,
 * wrapping it past a threshold; then, each iteration, advances a wraparound
 * counter (+8, wraps at 0x780), refreshes the pad status
 * (GetPadState/g_padStatus) on every iteration after the first, and
 * dispatches through the 6-entry g_jpTitlePhaseHandlers (indexed by the
 * phase byte) - on a phase change, updates +0/+1/+2 (new/old phase + a reset
 * byte) - and calls UpdateActiveWidgetRecords/
 * UpdateActivePadTriggerPopupRecords with `(g_padStatus->trg, 1/30)`, the
 * fixed step every other caller of these 2 functions uses. Advances the
 * g_screenFadeOverlay/g_fadeState fade timers
 * (AdvanceScreenFadeOverlay/UpdateFadeState) once per iteration by the same
 * step.
 *
 * After the loop, unless frame updates are suspended
 * (g_frameUpdateSuspended): resets text windows/render state, dispatches on
 * the current phase (JP_TITLE_PHASE_MOVIE_NEW_GAME or
 * JP_TITLE_PHASE_MOVIE_CONTINUE: draw the movie, if any, with
 * DrawMovieFrame; otherwise DrawJpTitleState), calls
 * DrawActiveWidgetRecords/DrawActivePadTriggerPopupRecords, draws the
 * g_screenFadeOverlay/g_fadeState overlays, restores render state/finishes
 * the frame copy, and, if there is a movie, calls MovieDrawDone on it.
 */
void UpdateJpTitleState(s32 elapsedFrames) {
    s32 i;
    JpTitleState *blob = g_jpTitleState;
    f32 secondsPerFrame = 1.0f / 30.0f;

    blob->timer += elapsedFrames * secondsPerFrame;
    if (blob->timer > (12.0f * PI_F)) {
        blob->timer -= 37.699112f;
    }

    for (i = 0; i < elapsedFrames; i++) {
        s32 newState;

        if (++blob->wrapCounter >= 0x780) {
            blob->wrapCounter = 0;
        }

        if (i > 0) {
            g_padStatus = GetPadState(0);
        }

        newState = g_jpTitlePhaseHandlers[blob->phase](blob, g_padStatus, 1.0f / 30.0f);
        if (newState >= 0 && newState != blob->phase) {
            blob->prevPhase = blob->phase;
            blob->phase = newState;
            blob->step = 0;
        }

        UpdateActiveWidgetRecords(g_padStatus->trg, (1.0f / 30.0f));
        UpdateActivePadTriggerPopupRecords(1.0f / 30.0f, g_padStatus->trg);

        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            AdvanceScreenFadeOverlay(&g_screenFadeOverlay, (1.0f / 30.0f));
        }
        if (g_fadeState.phase != 0) {
            UpdateFadeState(&g_fadeState, (1.0f / 30.0f));
        }
    }

    if (!g_frameUpdateSuspended) {
        ResetRenderState();
        SetScreenRenderState();

        if (blob->phase == JP_TITLE_PHASE_MOVIE_NEW_GAME || blob->phase == JP_TITLE_PHASE_MOVIE_CONTINUE) {
            if (blob->movie != NULL) {
                DrawMovieFrame(blob->movie);
            }
        } else {
            DrawJpTitleState(blob);
        }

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

        {
            Movie *movie = blob->movie;
            if (movie != NULL) {
                MovieDrawDone(movie);
            }
        }
    }
}

/**
 * @note Address: 0x80082840
 * @note Size: 0x274
 * @note Match: 100%
 *
 * JP_TITLE_PHASE_MENU: the title screen's main menu, three rows
 * (continue/new game, the VS entry, options). Up/down move the highlight
 * with wrap-around and refresh the panel's text; A (0x100) picks: row 0
 * starts the game (JP_TITLE_PHASE_MOVIE_NEW_GAME for a fresh slot,
 * JP_TITLE_PHASE_MOVIE_CONTINUE once the final course is beaten and the
 * slot's byte at +0x42 lacks bit 0x40, otherwise JP_TITLE_PHASE_FADE_TO_HUB),
 * row 1 goes to JP_TITLE_PHASE_FADE_TO_VS_SETUP, row 2 loads the options
 * toggles and opens the options menu (JP_TITLE_PHASE_OPTIONS). Every choice
 * but the two fades closes the panel first. Returns the chosen phase or -1.
 */
s32 UpdateJpTitleMenuPhase(void *arg, PadSlot *pad, f32 dt) {
    JpTitleState *ctx = (JpTitleState *) arg;
    s32 sound = -1;
    s32 next;

    if (ctx->step == 0) {
        OpenJpTitleMenuWidget(ctx, 0x150);
        ConfigurePadRepeatState(1, 0xF0000F, 0x14, 0xA);
        SetWidgetRecordText(ctx->widget, g_jpTitleMenuTexts[ctx->menuIndex]);
        ctx->step = 1;
    }

    {
        s32 old = ctx->menuIndex;
        s32 index = old;

        if (pad->trg & (PAD_BUTTON_UP | PAD_SYNTH_STICK_UP)) {
            index = old - 1;
            if (index < 0) {
                index = 2;
            }
        }
        if (pad->trg & (PAD_BUTTON_DOWN | PAD_SYNTH_STICK_DOWN)) {
            index += 1;
            if (index > 2) {
                index = 0;
            }
        }
        if (index != old) {
            ctx->menuIndex = index;
            ClearWidgetRecordText(ctx->widget);
            SetWidgetRecordText(ctx->widget, g_jpTitleMenuTexts[index]);
            sound = SFX_MENU_CURSOR;
        }
    }

    next = -1;
    if (pad->trg & PAD_BUTTON_A) {
        switch (ctx->menuIndex) {
        case 0: {
            u8 flags = g_currentSaveSlot->championFlags;

            if (flags == 0) {
                next = JP_TITLE_PHASE_MOVIE_NEW_GAME;
            } else if (g_currentSaveSlot->progress == 0xF && !(flags & CHAMPION_FLAG_ENDING_SEEN)) {
                next = JP_TITLE_PHASE_MOVIE_CONTINUE;
            } else {
                next = JP_TITLE_PHASE_FADE_TO_HUB;
            }
            break;
        }
        case 1:
            next = JP_TITLE_PHASE_FADE_TO_VS_SETUP;
            break;
        case 2:
            LoadJpTitleOptions(ctx);
            next = JP_TITLE_PHASE_OPTIONS;
            ctx->optionIndex = 0;
            break;
        }
    }

    if (next != -1) {
        if (next != JP_TITLE_PHASE_FADE_TO_HUB && next != JP_TITLE_PHASE_FADE_TO_VS_SETUP) {
            CloseWidgetRecord(ctx->widget);
            ctx->widget = NULL;
        }
        ClearPadSlotFlags(1);
        sound = SFX_MENU_DECIDE;
    }

    if (sound >= 0) {
        PlayUISound(sound);
    }
    return next;
}

/**
 * @note Address: 0x80082730
 * @note Size: 0x110
 * @note Match: 100%
 *
 * JP_TITLE_PHASE_FADE_TO_HUB: the same fade-out as
 * JP_TITLE_PHASE_FADE_TO_VS_SETUP (UpdateJpTitleFadeToVsSetupPhase), ending
 * in the world hub.
 */
s32 UpdateJpTitleFadeToHubPhase(void *arg, PadSlot *pad, f32 dt) {
    JpTitleState *ctx = (JpTitleState *) arg;

    if (ctx->step == 0) {
        AlignedColor4f colorStart;
        AlignedColor4f colorEnd;

        colorStart.c = kFadeToHubStart;
        colorEnd.c = kFadeToHubEnd;

        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, SCREEN_FADE_OVERLAY_KIND_TIMER, &colorStart.c, &colorEnd.c, 0.5f, 0.1f);
        SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
        ctx->step = 1;
    }
    if (g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration) {
        g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
        g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
    }
    return -1;
}

/**
 * @note Address: 0x80082584
 * @note Size: 0x1AC
 * @note Match: 100%
 *
 * JP_TITLE_PHASE_MOVIE_NEW_GAME and JP_TITLE_PHASE_MOVIE_CONTINUE: plays a
 * full-screen movie. Step 0 only advances; step 1 creates the movie,
 * silences the ambient channel, opens the movie for the phase (NEW_GAME
 * plays the first path, CONTINUE the one at index 0x12) and starts it;
 * step 2 waits for it to stop, then closes it and starts the game: NEW_GAME
 * begins a level through the Champion/Stroke Play preset event, CONTINUE
 * returns to the world hub with the saved hole cleared and
 * bit 0x40 of the slot's byte at +0x42 set. Never changes phase itself.
 */
s32 UpdateJpTitleMoviePhase(void *arg, PadSlot *pad, f32 dt) {
    JpTitleState *ctx = (JpTitleState *) arg;

    switch (ctx->step) {
    case 0:
        ctx->step = 1;
        break;
    case 1:
        ctx->movie = CreateMovie();
        if (ctx->movie != NULL) {
            SetAmbientSoundChannel(0, 0);
            SetMovieDrawRect(ctx->movie, 0, 0, 0x280, 0x1E0);
            if (OpenMovie(ctx->movie, &g_moviePaths[ctx->phase == JP_TITLE_PHASE_MOVIE_NEW_GAME ? 0 : 0x12], 0, 0) != 0) {
                PlayMovie(ctx->movie);
            }
        }
        ctx->step += 1;
        break;
    case 2:
        UpdateMovieState(ctx->movie, dt);
        if ((s32) ctx->movie->state != MOVIE_PLAYING) {
            CloseMovie(ctx->movie);
            DestroyMovie(ctx->movie);
            ctx->movie = NULL;
            if (ctx->phase == JP_TITLE_PHASE_MOVIE_NEW_GAME) {
                s32 argList[3];

                memset(&g_levelTransitionParams, 0, sizeof(LevelTransitionParams));
                g_currentSaveSlot->courseHole = 0;
                argList[1] = 1;
                argList[2] = 1;
                OpStartChampionOrStrokePlayPreset(NULL, &argList[2]);
            } else {
                memset(&g_levelTransitionParams, 0, sizeof(LevelTransitionParams));
                g_currentSaveSlot->courseHole = 0;
                g_currentSaveSlot->championFlags |= CHAMPION_FLAG_ENDING_SEEN;
                g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
            }
        }
        break;
    }
    return -1;
}

/**
 * @note Address: 0x80082474
 * @note Size: 0x110
 * @note Match: 100%
 *
 * JP_TITLE_PHASE_FADE_TO_VS_SETUP: fades the screen out (the shared overlay used as a timer from
 * clear to opaque black) and then switches to the VS setup state.
 */
s32 UpdateJpTitleFadeToVsSetupPhase(void *arg, PadSlot *pad, f32 dt) {
    JpTitleState *ctx = (JpTitleState *) arg;

    if (ctx->step == 0) {
        AlignedColor4f colorStart;
        AlignedColor4f colorEnd;

        colorStart.c = kFadeToVsSetupStart;
        colorEnd.c = kFadeToVsSetupEnd;

        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, SCREEN_FADE_OVERLAY_KIND_TIMER, &colorStart.c, &colorEnd.c, 0.5f, 0.1f);
        SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
        ctx->step = 1;
    }
    if (g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration) {
        g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
        g_nextGameStateIndex = GAME_STATE_VS_SETUP;
    }
    return -1;
}

/**
 * @note Address: 0x800821B0
 * @note Size: 0x2C4
 * @note Match: 100%
 *
 * The title screen's options menu (JP_TITLE_PHASE_OPTIONS): three on/off rows. On entry it
 * opens the text panel, seeds the three toggles from the save slot's sound
 * mode and flags, and starts on the first row. Up/down (pad bits 0x100008 /
 * 0x200004) move the highlight with wrap-around, the confirm/direction bits
 * 0xC00003 flip the highlighted toggle, and A or B (0x300) close the menu:
 * A (not B, 0x200) stores the toggles back into the save slot and applies
 * them (sound mode, ambient channel, rumble). Returns the phase to switch to
 * (0 on closing) or -1 to stay; plays the cursor, toggle or close sound.
 */
s32 UpdateJpTitleOptionsPhase(void *arg, PadSlot *pad, f32 dt) {
    JpTitleState *ctx = (JpTitleState *) arg;
    s32 sound = -1;
    s32 next;

    if (ctx->step == 0) {
        OpenJpTitleMenuWidget(ctx, 0x139);
        ConfigurePadRepeatState(1, 0xF0000F, 0x14, 0xA);
        LoadJpTitleOptions(ctx);
        ctx->optionIndex = 0;
        ctx->step = 1;
    }

    {
        s32 old = ctx->optionIndex;
        s32 index = old;

        if (pad->trg & (PAD_BUTTON_UP | PAD_SYNTH_STICK_UP)) {
            index = old - 1;
            if (index < 0) {
                index = 2;
            }
        }
        if (pad->trg & (PAD_BUTTON_DOWN | PAD_SYNTH_STICK_DOWN)) {
            index += 1;
            if (index > 2) {
                index = 0;
            }
        }
        if (index != old) {
            ctx->optionIndex = index;
            sound = SFX_MENU_CURSOR;
        }
    }

    if (pad->trg & (PAD_BUTTON_LEFT | PAD_BUTTON_RIGHT | PAD_SYNTH_STICK_LEFT | PAD_SYNTH_STICK_RIGHT)) {
        sound = SFX_MENU_SELECT;
        ctx->option[ctx->optionIndex] = ctx->option[ctx->optionIndex] == 0;
    }

    next = -1;
    if (pad->trg & (PAD_BUTTON_A | PAD_BUTTON_B)) {
        CloseWidgetRecord(ctx->widget);
        ctx->widget = NULL;
        ClearPadSlotFlags(1);
        if (g_currentSaveSlot != NULL && !(pad->trg & PAD_BUTTON_B)) {
            if (ctx->option[0] != 0) {
                g_currentSaveSlot->flags |= OPTION_FLAG_MONO;
                SetSoundMode(0);
            } else {
                g_currentSaveSlot->flags &= ~OPTION_FLAG_MONO;
                SetSoundMode(1);
            }
            if (ctx->option[1] != 0) {
                if (!(g_currentSaveSlot->flags & OPTION_FLAG_BGM_ON)) {
                    SetAmbientSoundChannel(0, 3);
                }
                g_currentSaveSlot->flags |= OPTION_FLAG_BGM_ON;
            } else {
                g_currentSaveSlot->flags &= ~OPTION_FLAG_BGM_ON;
            }
            if (ctx->option[2] != 0) {
                g_currentSaveSlot->flags |= OPTION_FLAG_RUMBLE;
            } else {
                g_currentSaveSlot->flags &= ~OPTION_FLAG_RUMBLE;
            }
            SetRumbleEnabled(&g_padRumbleChannels->enabled, (g_currentSaveSlot->flags & OPTION_FLAG_RUMBLE) != 0);
        }
        sound = SFX_MENU_DECIDE;
        next = JP_TITLE_PHASE_MENU;
    }

    if (sound >= 0) {
        PlayUISound(sound);
    }
    return next;
}

/* Binds a loaded texture's GX index. */
static inline void BindLoadedTexture(TextureCacheEntry *entry) {
    BindTexture(entry->boundIndex);
}

/**
 * @note Address: 0x80081D94
 * @note Size: 0x41C
 * @note Match: 100%
 *
 * Draws the JP title screen over the gradient backdrop with the scrolling
 * tiled background. Every phase but JP_TITLE_PHASE_OPTIONS shows the main menu: the title banner
 * and three rows, the highlighted row drawn pulsed (its rectangle scaled about
 * its centre by 1.2f) instead of from the plain row rectangles, then
 * the footer strip. JP_TITLE_PHASE_OPTIONS shows the options menu: for each of the three
 * options the label and the on/off pair (the lit one chosen by the toggle),
 * the cursor bar at the highlighted option, and the three toggle markers.
 */
void DrawJpTitleState(JpTitleState *ctx) {
    s32 i;

    DrawFullscreenGradientQuad(0xA7D7FFFF, 0x12F2D2FF);
    BindLoadedTexture(&ctx->tex[ctx->phase == JP_TITLE_PHASE_OPTIONS]);
    SetPosS16TexVtxFormat();
    FlushChannelState();

    if ((s32) ctx->phase != JP_TITLE_PHASE_OPTIONS) {
        TexturedRect banner;

        DrawTiledScrollBackground(&g_jpTitleMenuRects[0], 1, ctx->wrapCounter, 0x80, 0x40);
        DrawQuad(&g_jpTitleMenuRects[1], 1);

        for (i = 0; i < 3; i++) {
            if (i == ctx->menuIndex) {
                TexturedRect pulsed;
                f32 centerX = 0.5f * (g_jpTitleMenuRects[i + 5].x0 + g_jpTitleMenuRects[i + 5].x1);
                f32 centerY = 0.5f * (g_jpTitleMenuRects[i + 5].y0 + g_jpTitleMenuRects[i + 5].y1);

                pulsed.x0 = (s32) (1.2f * (g_jpTitleMenuRects[i + 5].x0 - centerX) + centerX);
                pulsed.x1 = (s32) (1.2f * (g_jpTitleMenuRects[i + 5].x1 - centerX) + centerX);
                pulsed.y0 = (s32) (1.2f * (g_jpTitleMenuRects[i + 5].y0 - centerY) + centerY);
                pulsed.y1 = (s32) (1.2f * (g_jpTitleMenuRects[i + 5].y1 - centerY) + centerY);
                pulsed.u0 = g_jpTitleMenuRects[i + 5].u0;
                pulsed.v0 = g_jpTitleMenuRects[i + 5].v0;
                pulsed.u1 = g_jpTitleMenuRects[i + 5].u1;
                pulsed.v1 = g_jpTitleMenuRects[i + 5].v1;
                DrawQuad(&pulsed, 1);
            } else {
                DrawQuad(&g_jpTitleMenuRects[2 + i], 1);
            }
        }

        DrawQuad(&g_jpTitleMenuRects[8], 1);
        banner = g_jpTitleMenuRects[9];
        banner.x1 = banner.x0 + 0x180;
        DrawQuad(&banner, 1);
        DrawQuad(&g_jpTitleMenuRects[10], 1);
        return;
    }

    DrawTiledScrollBackground(&g_jpTitleOptionsRects[0], 1, ctx->wrapCounter, 0x70, 0x38);
    DrawQuad(&g_jpTitleOptionsRects[1], 1);

    for (i = 0; i < 3; i++) {
        u8 lit = ctx->option[i] != 0;

        DrawQuad(&g_jpTitleOptionsRects[2 + i], 1);
        DrawQuad(&g_jpTitleOptionsRects[5 + i * 4 + lit], 1);
        DrawQuad(&g_jpTitleOptionsRects[7 + i * 4 + (lit == 0)], 1);
    }

    DrawQuadOffsetY(&g_jpTitleOptionsRects[20], 1, ctx->optionIndex * 0x28);
    DrawQuadOffsetXY(&g_jpTitleOptionsRects[21], 1, ctx->option[0] != 0 ? 0x11E : 0x1B2, 0xA8);
    DrawQuadOffsetXY(&g_jpTitleOptionsRects[21], 1, ctx->option[1] != 0 ? 0x11E : 0x1B2, 0xD0);
    DrawQuadOffsetXY(&g_jpTitleOptionsRects[21], 1, ctx->option[2] != 0 ? 0x11E : 0x1B2, 0xF8);
    DrawQuad(&g_jpTitleOptionsRects[22], 1);
}
