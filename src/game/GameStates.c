#include <dolphin/types.h>

#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/ChampionLevel.h"
#include "game/StrokePlay.h"
#include "game/BottleCapGallery.h"
#include "game/Ending.h"
#include "game/HolePreview.h"
#include "game/AttractMode.h"
#include "game/PicwickScreen.h"
#include "game/Results.h"
#include "game/Scorecard.h"
#include "game/Shop.h"
#include "game/SoundTest.h"
#include "game/VsArena.h"
#include "game/VsSetupWizard.h"
#include "game/PlanetSelect.h"
#include "game/WorldHub.h"
#include "game/FrontEnd.h"
#include "game/Gashapon.h"
#include "game/SaveScreen.h"
#include "game/SaveSlotSelect.h"
#include "game/JpTitleState.h"

/* The sentinel row's update slot takes the frame count. On the console it
 * shares the other slots' no-op; a call through a function pointer must match the
 * callee's type, so the port gives the slot its own. */
#ifdef KERO_PORT
static void NoStateUpdateHandler(s32 elapsedTicks) {}
#define NO_STATE_UPDATE_HANDLER NoStateUpdateHandler
#else
#define NO_STATE_UPDATE_HANDLER (GameStateUpdateFunc) NoStateHandler
#endif
#include "game/GameBoot.h"
#include "game/PortHooks.h"
#include <dolphin/os/OSReset.h>
#include <dolphin/os/OSResetSW.h>
#include <dolphin/vi/vifuncs.h>
#include "game/LevelTransitionParams.h"
#include "game/VibrationWaveformChannel.h"
#include "musyx/musyx.h"

#pragma force_active on

/* Every state uses the same slot signatures: init void(void), update
 * void(s32 elapsedFrames), exit void(void). */
GameStateEntry g_gameStates[23] = {
    {InitFrontEndState, UpdateFrontEndState, ExitFrontEndState}, /* 0 GAME_STATE_FRONT_END */
    {InitNowLoadingState, UpdateNowLoadingState, ExitNowLoadingState}, /* 1 GAME_STATE_NOW_LOADING */
    {InitLevelState, UpdateLevelState, ExitLevelState}, /* 2 GAME_STATE_CHAMPION */
    {InitWorldHubState, UpdateWorldHubState, ExitWorldHubState}, /* 3 GAME_STATE_WORLD_HUB */
    {InitPicwickState, UpdatePicwickState, ExitPicwickState}, /* 4 GAME_STATE_PICWICK */
    {InitShopState, UpdateShopState, ExitShopState}, /* 5 GAME_STATE_SHOP */
    {InitSoundTestState, UpdateSoundTestState, ExitSoundTestState}, /* 6 GAME_STATE_SOUND_TEST */
    {InitResultsState, UpdateResultsState, ExitResultsState}, /* 7 GAME_STATE_RESULTS */
    {InitGashaponState, UpdateGashaponState, ExitGashaponState}, /* 8 GAME_STATE_GASHAPON */
    {InitScorecardState, UpdateScorecardState, ExitScorecardState}, /* 9 GAME_STATE_SCORECARD */
    {InitSaveScreenState, UpdateSaveScreenState, ExitSaveScreenState}, /* 10 GAME_STATE_SAVE_SCREEN */
    {InitSaveSlotSelectState, UpdateSaveSlotSelectState, ExitSaveSlotSelectState}, /* 11 GAME_STATE_SAVE_SLOT_SELECT */
    {InitJpTitleState, UpdateJpTitleState, ExitJpTitleState}, /* 12 GAME_STATE_JP_TITLE */
    {InitVsSetupState, UpdateVsSetupState, ExitVsSetupState}, /* 13 GAME_STATE_VS_SETUP */
    {InitPlanetSelectState, UpdatePlanetSelectState, ExitPlanetSelectState}, /* 14 GAME_STATE_PLANET_SELECT */
    {InitBottleCapState, UpdateBottleCapState, ExitBottleCapState}, /* 15 GAME_STATE_BOTTLE_CAP */
    {InitLevelStateAttractMode, UpdateLevelStateAttractMode, ExitLevelStateAttractMode}, /* 16 GAME_STATE_ATTRACT_MODE */
    {InitLevelStateStrokePlay, UpdateLevelStateStrokePlay, ExitLevelStateStrokePlay}, /* 17 GAME_STATE_STROKE_PLAY */
    {InitEndingState, UpdateEndingState, ExitEndingState}, /* 18 GAME_STATE_ENDING */
    {InitHolePreviewState, UpdateHolePreviewState, ExitHolePreviewState}, /* 19 GAME_STATE_HOLE_PREVIEW */
    {InitVsArenaState, UpdateVsArenaState, ExitVsArenaState}, /* 20 GAME_STATE_VS_ARENA */
    {InitSaveSlotSelectState, UpdateSaveSlotSelectState, ExitSaveSlotSelectState}, /* 21 GAME_STATE_SAVE_SLOT_DELETE */
    /* The sentinel row is one no-op in all three slots. */
    {NoStateHandler, NO_STATE_UPDATE_HANDLER, NoStateHandler}, /* 22 GAME_STATE_COUNT (sentinel) */
};

#include <dolphin/os.h>
#include <string.h>
#include <dolphin/pad.h>

#include "game/main.h"
#include "game/StreamBuffer.h"
#include "game/Font.h"
#include "game/RenderPipeline.h"
#include "doom/z_zone.h"
#include "game/RenderPipelineState.h"
#include "game/GameSystem.h"
#include "game/ScreenFadeOverlay.h"
#include "game/ScreenFade.h"
#include "game/SoundPlayback.h"
#include "game/UpdateCardBootLoad.h"
#include "game/ResourceSlotTable.h"
#include "game/CardWorker.h"
#include "game/WidgetRecords.h"
#include "game/PadTriggerPopup.h"
#include "game/PadRumble.h"
#include "game/TextureCacheEntry.h"
#include "game/GameSettings.h"
#include "game/WorldHubCourse.h"
#include "game/SaveSlotState.h"
#include "game/TextWindow.h"
#include "perlin/noise.h"
#include "game/Scene.h"
#include "game/RandomAndFloatSplitUtils.h"

/* The language suffixes of localized asset file names, "_en"/"_sp"/"_fr"/
 * "_ge"/"_it": appended to a base file name to pick a per-language DVD asset
 * (the same EN/ES/FR/DE/IT order as the other localization tables, e.g.
 * g_sysMessageStringTable in MessageStrings). Entry 0 is empty, likely a
 * "no suffix" default. Read by index in game/FormatLangSuffixedFilename.c. */
char g_langFileSuffixes[6][4] = {
    "", "_en", "_sp", "_fr", "_ge", "_it",
};

u32 g_frameStartRetraceCount;
u32 g_retraceCount;
s8 g_frameTimeNeedsReset;
u8 g_unusedBootFlag1;
u8 g_unusedBootFlag0;
u32 g_resetComboHoldCounter;
Scene *g_scene;
u16 g_pendingStageIndex;
BOOL g_use60HzUpdate;
PadRumbleTable *g_padRumbleChannels;
GameSettings g_gameSettings;
BOOL g_bootSaveLoaded;
volatile BOOL g_resetHandled;
BOOL g_useAsyncDvdRead;
BOOL g_resetButtonPressed;
volatile BOOL g_resetInProgress;
volatile BOOL g_frameUpdateSuspended;
s32 g_textClearColor;
WorldHubCourse *g_activeCourse;
SaveSlotData *g_playTimeSaveSlot;
SaveSlotData *g_currentSaveSlot;

/* The language each boot language-select choice sets (cursor 0 -> 1,
 * cursor 1 -> 2). */
typedef struct { u8 codes[2]; } LanguageCodePair;
static const LanguageCodePair sLanguageCodes = {{1, 2}};

/* Blacks the screen out and resets the console. */
static inline void ResetToBoot(void) {
    VISetBlack(TRUE);
    VIFlush();
    VIWaitForRetrace();
    OSResetSystem(0, 0, 0);
}

/**
 * @note Address: 0x80005DFC
 * @note Size: 0x43C
 *
 * The per-frame game loop, called once from main() after GameInit(). Drives
 * the top-level game-state machine (g_gameStates, see GameState.h): each
 * state's `update` slot is called once per frame with the elapsed ticks -
 * raw `elapsed` when g_use60HzUpdate is set, the (elapsed+1)/2 average
 * otherwise. The first is the engine's progressive-scan (60 frames/sec)
 * path and the second its interlaced (30 frames/sec, 2 fields per frame -
 * hence the average) path, but g_use60HzUpdate is always 0 in this game, so
 * only the interlaced path ever runs. A state requests a transition by
 * setting GAME_STATE_FLAG_TRANSITION_PENDING (0x1000) in g_gameStateFlags;
 * MainLoop then calls the old state's `exit`, advances g_gameStateIndex to
 * g_nextGameStateIndex, and calls the new state's `init`.
 *
 * The transition guard also tests `g_gameStateFlags & 0xF000`; nothing is
 * known to set 0x2000, 0x4000 or 0x8000.
 *
 * Play time: the save slot's playSeconds advances once per 60 retraces.
 */
void MainLoop(void) {
    u16 optionFlags;
    u16 stereo;
    s32 elapsed;
    s32 accumTicks;
    PadSlot* padStatus;

    g_resetInProgress = 0;
    g_resetButtonPressed = FALSE;
    g_resetHandled = FALSE;

    stereo = OSGetSoundMode() != 0;
    optionFlags = 4;
    optionFlags += stereo;
    g_gameSettings.bgmVolume = 3;
    g_gameSettings.optionFlags = optionFlags;
    g_gameSettings.seVolume = 3;
    g_gameSettings.controllerLayout = 0;
    ResetLanguageToDefault();

    InitSoundBankAndAmbientChannels();
    g_useAsyncDvdRead = 0;
    g_frameUpdateSuspended = 0;
    g_use60HzUpdate = 0;
    g_playTimeSaveSlot = NULL;
    g_currentSaveSlot = 0;
    memset(&g_levelTransitionParams, 0, sizeof(g_levelTransitionParams));
    SeedRandomState(0x12B9B0A1);
    InitFontAndBootImages();
    StartDvdDriveStatusThread();
    g_scene = InitScene();
    RunBootSequence();

    g_retraceCount = 0;
    g_frameStartRetraceCount = 0;
    accumTicks = 0;
    g_frameTimeNeedsReset = 1;
    g_textClearColor = 0;
    g_unusedBootFlag0 = 0;
    g_unusedBootFlag1 = 0;
    g_prevGameStateIndex = -1;
    g_gameStates[g_gameStateIndex = GAME_STATE_FRONT_END].init();
    g_resetComboHoldCounter = 0;

    for (;;) {
        if (g_resetButtonPressed) {
            if (!OSGetResetButtonState() && !g_resetHandled) {
                ResetToBoot();
            }
        } else if (OSGetResetButtonState()) {
            g_resetButtonPressed = TRUE;
        }

        if (g_frameUpdateSuspended == 0) {
            SetCopyClearParams(CLEAR_PARAM_ENABLE_COPY_CLEAR | CLEAR_PARAM_ENABLE_Z_UPDATE, g_textClearColor, 1.0f);
        }

        MTRandomSmall(); /* the result is unused */

        elapsed = g_retraceCount - g_frameStartRetraceCount;

        if (g_playTimeSaveSlot != NULL) {
            accumTicks += elapsed;
            while (accumTicks >= 60) {
                accumTicks -= 60;
                g_playTimeSaveSlot->playSeconds++;
            }
        }

        if (elapsed > 0xA || g_frameTimeNeedsReset) {
            g_frameTimeNeedsReset = 0;
            elapsed = 1;
            g_frameStartRetraceCount = g_retraceCount;
        } else {
            g_frameStartRetraceCount = g_retraceCount;
        }

        padStatus = GetPadState(0);
        g_padStatus = padStatus;

        if ((padStatus->held & (PAD_BUTTON_START | PAD_BUTTON_X | PAD_BUTTON_B)) == (PAD_BUTTON_START | PAD_BUTTON_X | PAD_BUTTON_B)) {
            if (g_gameStateIndex != GAME_STATE_FRONT_END && g_gameStateIndex != GAME_STATE_CHAMPION) {
                g_resetComboHoldCounter += elapsed;
                if (g_resetComboHoldCounter >= 0x1E) {
                    g_resetButtonPressed = TRUE;
                }
            }
        } else {
            g_resetComboHoldCounter = 0;
        }

        if (g_frameUpdateSuspended == 0) {
            if (g_use60HzUpdate != 0) {
                g_gameStates[g_gameStateIndex].update(elapsed);
            } else {
                g_gameStates[g_gameStateIndex].update((elapsed + 1) / 2);
            }

            UpdateAmbientSoundChannelAndMusicStream(elapsed);

            if ((g_gameStateFlags & 0xF000) && (g_gameStateFlags & GAME_STATE_FLAG_TRANSITION_PENDING)) {
                g_prevGameStateIndex = g_gameStateIndex;
                g_gameStates[g_gameStateIndex].exit();
                g_gameStateIndex = g_nextGameStateIndex;
                if (g_nextGameStateIndex >= 0) {
                    g_gameStates[g_nextGameStateIndex].init();
                }
                g_gameStateFlags &= ~GAME_STATE_FLAG_TRANSITION_PENDING;
            }
        }

        if (g_frameUpdateSuspended == 0) {
            if (g_use60HzUpdate == 0 && VIGetNextField() == 1) {
                VIWaitForRetrace();
            }
            do {
                g_retraceCount = VIGetRetraceCount();
            } while (g_retraceCount == g_frameStartRetraceCount);
            SwapFrameBuffer();
            g_retraceCount = VIGetRetraceCount();
        } else {
            ShowDiscErrorMessage(-1);
            do {
                g_retraceCount = VIGetRetraceCount();
            } while (g_retraceCount == g_frameStartRetraceCount);
            g_retraceCount = VIGetRetraceCount();
        }
    }
}

/**
 * @note Address: 0x800059C0
 * @note Size: 0x43C
 *
 * The boot sequence, called once from MainLoop before its per-frame loop
 * starts. Allocates the game heap (8MB) and a second ~3MB cardState block,
 * then runs an 11-stage switch (0-10) once per frame, advancing to the next
 * stage when each stage's completion condition is met: a timer for stage 0,
 * the screen fade (AdvanceScreenFadeOverlay/g_screenFadeOverlay) for stages
 * 2 and 10, the language-select menu (UpdateLanguageSelectMenu) for stage
 * 3. Stage 3 only runs on the very first boot: it is the one-time language
 * menu right after the "Licensed by Nintendo" screen, outside the g_gameStates machine. The
 * stages are named by include/game/GameBoot.h's BootStage enum.
 *
 * `cardState` is a BootCardState (game/GameBoot.h, 0x2E39A0 bytes):
 *   +0x00 u8  started      - set by UpdateCardBootLoad's step 0
 *   +0x01 u8  phase        - UpdateCardBootLoad's step, 0-5
 *   +0x02 u8  cardMounted
 *   +0x03 u8  saveLoaded   - gates the language-byte read below
 *   +0x04 u8  done
 *   +0x08 s32 recordCount
 *   +0x0C      LanguageMenuState languageMenu (0x1C bytes, see
 *              game/LanguageMenu.h)
 *   +0xC0      `records`: CardFileRecord[127] - the scanned card directory
 *              (ScanCardFileRecords, game/CardWorker.c)
 *   +0x2D4580  `workArea`: the CARD work area (CARD_WORKAREA_SIZE = 0xA000)
 *   +0x2DF580  `worker.stack`: the card worker thread's stack (u8[0x1000])
 *   +0x2DF9A0  `save.data`: where a found RibbitKing save file is read; it
 *              reuses the bytes of the stack above (see
 *              game/UpdateCardBootLoad.c's own top comment)
 *   +0x2E31F0  that save file's language byte (0x3850 bytes into it; see
 *              include/game/SaveSlotState.h for the save format), applied
 *              with SetGameLanguage once `saveLoaded` shows a save was
 *              found
 * The bytes not listed above are unknown.
 */
void RunBootSequence(void) {
    BootStage tableOffset;
    void* saveBlob;
    BOOL done;
    BootCardState* cardState;
    PadSlot* pad;
    TextureCacheEntry languageMenuTextureCache;
    TextureCacheEntry licenseTextureCache;
    LanguageCodePair languageCode;
    f32 elapsedSeconds;
    f32 elapsedAccum;
    f32 targetSeconds;

    tableOffset = KERO_FIRST_BOOT_STAGE;
    g_resetInProgress = 0;
    elapsedAccum = 0.0f;
    done = FALSE;
    g_resetButtonPressed = FALSE;
    languageCode = sLanguageCodes;
    g_retraceCount = 0;
    g_frameStartRetraceCount = 0;
    g_resetHandled = FALSE;

    ResetFontAtlases();
    LoadLanguageMenuImage(&languageMenuTextureCache);
    LoadLicenseScreenImage(&licenseTextureCache);

    saveBlob = Z_Malloc(0x800000);
    cardState = Z_Malloc(sizeof(BootCardState));
    Z_Free(saveBlob);
    memset(cardState, 0, sizeof(BootCardState));
    ConfigurePadRepeatState(1, 0xF, 0x14, 0xF);
    cardState->languageMenu.cursor = -1;
    targetSeconds = 60.0f;

    while (!done) {
        elapsedSeconds = (s32) (g_retraceCount - g_frameStartRetraceCount) / targetSeconds;
        g_frameStartRetraceCount = g_retraceCount;

        if (g_resetButtonPressed) {
            if (!OSGetResetButtonState()) {
                g_resetInProgress = 1;
                if (!g_resetHandled) {
                    ResetToBoot();
                }
            }
        } else if (OSGetResetButtonState()) {
            g_resetButtonPressed = TRUE;
        }

        if (g_frameUpdateSuspended == 0) {
            SetCopyClearParams(CLEAR_PARAM_ENABLE_COPY_CLEAR | CLEAR_PARAM_ENABLE_Z_UPDATE, 0, 1.0f);
        }

        pad = GetPadState(0);
        g_padStatus = pad;

        switch (tableOffset) {
            case BOOT_STAGE_LICENSE_SCREEN:
                elapsedAccum += elapsedSeconds;
                if (elapsedAccum <= 1.5f) {
                    break;
                }
                tableOffset++;
                /* fallthrough */
            case BOOT_STAGE_LICENSE_SCREEN_EXIT:
                StartFadeInFromBlack();
                tableOffset++;
                break;
            case BOOT_STAGE_CARD_LOAD:
                UpdateCardBootLoad(cardState);
                AdvanceScreenFadeOverlay(&g_screenFadeOverlay, elapsedSeconds / 3.0f);
                if (g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration) {
                    if (cardState->cardMounted != 0) {
                        SubmitCardUnmountJob(0);
                        cardState->cardMounted = 0;
                    }
                    if (cardState->started != 0) {
                        StopCardWorkerThread(0);
                        cardState->started = 0;
                    }
                    if (cardState->saveLoaded == 0) {
                        ResetLanguageToDefault();
                    } else {
                        u8 *saveFile = cardState->save.data;
                        SetGameLanguage(saveFile[0x3850]);
                    }
                    /* switches to the async DVD-read+disc-error-polling
                     * mode (see g_useAsyncDvdRead) for the rest of the boot sequence's own loading work
                     * below (stages 3-9, including LoadSongBank());
                     * restored to the plain-sync default once stage 10's
                     * own fade-out timer (see StartBootFinalLoadFade)
                     * completes. */
                    SetDvdReadMode(1);
                    tableOffset++;
                }
                break;
            case BOOT_STAGE_LANGUAGE_SELECT:
                /* the language-select menu: runs until the player confirms
                 * a choice */
                if (UpdateLanguageSelectMenu(pad, &cardState->languageMenu, elapsedSeconds) != 0) {
                    SetGameLanguage(languageCode.codes[cardState->languageMenu.cursor]);
                    InitResourceSlotTable();
                    ResetWidgetRecordManager(4);
                    ResetPadTriggerRecordManager(8);
                    tableOffset++;
                }
                break;
            case BOOT_STAGE_AMBIENT_TRACK_A:
                PlayAmbientTrack(0, 0x14);
                tableOffset++;
                break;
            case BOOT_STAGE_AMBIENT_TRACK_B:
                PlayAmbientTrack(1, 0);
                tableOffset++;
                break;
            case BOOT_STAGE_SONG_BANK_LOAD:
                LoadSongBank();
                tableOffset++;
                break;
            case BOOT_STAGE_MUSIC_STREAM_INIT:
                InitMusicStream();
                tableOffset++;
                break;
            case BOOT_STAGE_PAD_RUMBLE_INIT:
                g_padRumbleChannels = InitPadRumbleChannelTable();
                tableOffset++;
                break;
            case BOOT_STAGE_FINAL_LOAD_FADE:
                StartBootFinalLoadFade();
                tableOffset++;
                break;
            case BOOT_STAGE_FINAL_LOAD:
                AdvanceScreenFadeOverlay(&g_screenFadeOverlay, elapsedSeconds);
                if (g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration) {
                    done = TRUE;
                    SetSyncDvdRead();
                }
                break;
        }

        if (g_frameUpdateSuspended == 0) {
            ResetRenderState();
            SetScreenRenderState();
            if (tableOffset == BOOT_STAGE_LICENSE_SCREEN) {
                DrawLicenseScreen(&licenseTextureCache);
            } else {
                DrawLanguageSelectMenu(&languageMenuTextureCache, &cardState->languageMenu);
            }
            if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
                DrawScreenFadeOverlay(&g_screenFadeOverlay);
            }
            RestoreRenderState();
            FinishFrameCopy();
            do {
                g_retraceCount = VIGetRetraceCount();
            } while (g_retraceCount == g_frameStartRetraceCount);
            SwapFrameBuffer();
            g_retraceCount = VIGetRetraceCount();
        } else {
            ShowDiscErrorMessage(-1);
            do {
                g_retraceCount = VIGetRetraceCount();
            } while (g_retraceCount == g_frameStartRetraceCount);
            g_retraceCount = VIGetRetraceCount();
        }
    }

    Z_Free(cardState);
}
