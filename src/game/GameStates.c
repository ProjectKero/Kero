/* Real definition of g_gameStates[23] (see include/game/GameState.h for the
   full identification writeup and the GameStateIndex enum this table is
   indexed by). This is the top-level MainLoop game-state dispatch table -
   every entry below is a CONFIRMED real relocation, extracted directly from
   decomp-toolkit's own relocation-table analysis of the retail DOL (the
   auto-generated reference object for this span carries a full symbol
   table + relocation entries for every word here - see tools/elfutil.py's
   read_relocations()); nothing here is guessed. Entry order/count (23,
   0-21 real states + one sentinel) and every one of these 64 distinct
   function names were already established by this project's own
   GameState.h/MainLoop.c investigation - this file just supplies the
   actual byte-exact table storage that was still living in the unclaimed
   auto_05_80164600_data blob.

   Most of the 64 distinct init/update/exit targets referenced here are NOT
   yet independently ported to C (still full auto-.text-blob addresses,
   confirmed real names via config/GKREB2/symbols.txt manual renames) - each
   gets its own local `extern void Name(void);` forward declaration in this
   file only (never included elsewhere), since only its ADDRESS is used
   here, matching this project's own established convention for this exact
   situation. Where a
   target already has a real, independently-decompiled signature elsewhere
   in the project (e.g. UpdateFrontEndState(s32) in
   game/FrontEnd.c), this file's own local placeholder
   declaration doesn't conflict with it - each .c file's declarations are
   scoped to itself, and only the address is taken here (stored through its
   own typed slot pointer), never called. */

#include <dolphin/types.h>
#include "game/DispatchActorMovementState.h"
#include "game/GameState.h"
#include "game/ExitLevelState.h"
#include "game/ExitLevelStateStrokePlay.h"
#include "game/InitLevelState.h"
#include "game/InitLevelStateStrokePlay.h"
#include "game/ExitBottleCapState.h"
#include "game/ExitEndingState.h"
#include "game/ExitHolePreviewState.h"
#include "game/ExitLevelStateAttractMode.h"
#include "game/ExitNowLoadingState.h"
#include "game/ExitPicwickState.h"
#include "game/ExitResultsState.h"
#include "game/ExitScorecardState.h"
#include "game/ExitShopState.h"
#include "game/ExitSoundTestState.h"
#include "game/InitLevelStateAttractMode.h"
#include "game/InitNowLoadingState.h"
#include "game/InitPicwickState.h"
#include "game/InitResultsState.h"
#include "game/InitScorecardState.h"
#include "game/InitShopState.h"
#include "game/InitVsArenaState.h"
#include "game/InitVsSetupState.h"
#include "game/UpdateNowLoadingState.h"
#include "game/PlanetSelectState.h"
#include "game/WorldHubState.h"
#include "game/HolePreviewState.h"
#include "game/UpdateFrontEndState.h"
#include "game/NoStateHandler.h"
#include "game/ExitGashaponState.h"
#include "game/ExitFrontEndState.h"
#include "game/ExitSaveScreenState.h"
#include "game/ExitSaveSlotSelectState.h"
#include "game/ExitJpTitleState.h"
#include "game/ExitVsArenaState.h"
#include "game/ExitVsSetupState.h"
#include "game/InitBottleCapState.h"
#include "game/InitEndingState.h"
#include "game/InitGashaponState.h"
#include "game/InitHolePreviewState.h"
#include "game/InitFrontEndState.h"
#include "game/InitSaveScreenState.h"
#include "game/InitSaveSlotSelectState.h"
#include "game/InitJpTitleState.h"
#include "game/InitSoundTestState.h"
#include "game/UpdateEndingState.h"
#include "game/UpdateGashaponState.h"
#include "game/UpdateLevelStateAttractMode.h"
#include "game/UpdateResultsState.h"
#include "game/UpdateSaveScreenState.h"
#include "game/UpdateSaveSlotSelectState.h"
#include "game/UpdateScorecardState.h"
#include "game/UpdateShopState.h"
#include "game/UpdateJpTitleState.h"
#include "game/UpdateSoundTestState.h"
#include "game/UpdateVsArenaState.h"
#include "game/UpdateBottleCapState.h"
#include "game/UpdateLevelState.h"
#include "game/UpdateLevelStateStrokePlay.h"
#include "game/UpdatePicwickState.h"
#include "game/UpdateVsSetupState.h"
#include "game/FadeColors.h"
#include "game/GameBoot.h"
#include "game/UpdateSuddenDeathThrowResult.h"
#include "game/sweep_data/StepActorTrailTasks.h"
#include "game/UpdateModelActor.h"
#include "game/sweep_data/UpdateMotionNode.h"
#include "game/sweep_data/DispatchActorTick.h"
#include "game/NumberPopup.h"
#include "game/sweep_data/TickPositionedSoundEmitter.h"
#include "game/TickCollisionTreeSiblings.h"
#include "game/TickActorTrailPools.h"
#include "game/SetActorReactionKindAndSwitchAnim.h"
#include "game/UpdateChampionCourseIntro.h"

#pragma force_active on

/* Real calling convention for g_gameStates' slots - resolved from MainLoop's
 * dispatch disasm cross-checked against every entry function's own
 * decompiled body (see the resolved note below the table). The convention is
 * uniform PER SLOT (not per function):
 *   init:   void       r3 holds the table base only as an indirect-call
 *                      pointer-load artifact; the boot path's extra r4/r5/r6
 *                      (-1/1/index) are never read by any init function.
 *   update: (s32)      r3 = the elapsed/frame tick count (the one real
 *                      argument); r4/r5/r6 in both the 60Hz and 30Hz paths
 *                      are pointer-load / (elapsed+1)/2-division artifacts,
 *                      never read by any update function.
 *   exit:   void       r3/r4 hold &entry/index only as pointer-load
 *                      artifacts, never read by any exit function.
 * These local externs are address-taking only (the table below stores each
 * through its own typed slot pointer - see game/GameState.h's
 * GameStateInitFunc/GameStateUpdateFunc/GameStateExitFunc - and MainLoop
 * casts to the exact dispatch shape it issues at each call site), so they
 * document the real slot signature rather than being called through
 * directly. */
/* Every state uses the same slot signatures: init void(void), update
 * void(s32 elapsedFrames), exit void(void). The extra values MainLoop
 * appears to pass are leftovers of its own indirect-call setup; no state
 * function reads them. */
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
    /* The sentinel row is one no-op at one retail address in all three
     * slots; update's slot takes the frame count, hence its cast. */
    {NoStateHandler, (GameStateUpdateFunc) NoStateHandler, NoStateHandler}, /* 22 GAME_STATE_COUNT (sentinel) */
};

/* ---- formerly game/sweep_data/sweep_data_80164714.c (same retail translation unit) ---- */

/* Real relocation-resolved claim of a sub-range of the former
 * auto_05_80164714_data unclaimed .data span (see
 * src/game/ActorInitValueHandlers.c / FrontEnd.c /
 * BannerLocalizedText.c / LanguagePreviewStrings.c for the real
 * structures independently identified elsewhere in this same
 * original span - this file covers what's left AROUND those).
 * Every relocation entry here (`void*` array elements pointing at a
 * real named function or data symbol, with a real byte addend where
 * the target is a switch-statement jump table landing mid-function)
 * is a CONFIRMED real R_PPC_ADDR32 relocation extracted directly
 * from decomp-toolkit's own auto-generated reference object for this
 * span (tools/elfutil.py's read_relocations()) - not guessed. Words with
 * NO relocation are plain data (verified: not a pointer at that
 * word) - represented as `u32` (portable 32-bit words, correct for
 * any target endianness) since individual field-level semantics for
 * this non-pointer data were not recoverable in the time available
 * (checked for a consistent record stride and for embedded text;
 * found one real string table - see g_langFileSuffixes below - but
 * nothing else - see the per-symbol names/sizes below, which ARE
 * decomp-toolkit's own real confirmed symbol boundaries, not
 * arbitrary chunking). Also cross-referenced every symbol name
 * against the whole existing codebase for an already-known real
 * type/accessor before finalizing - see individual symbol comments
 * below where one was found and retyped accordingly.
 *
 * Every local `extern void Name(void);` below is a pure address-taking
 * placeholder for a `(void*)Name` (or `(void*)((u8*)Name + offset)`)
 * relocation-table entry, never actually called through this
 * declaration - so it doesn't matter that several of these targets'
 * real, independently-decompiled signatures elsewhere take real
 * arguments; only the address is ever used here. Same convention as
 * game/ActorInitValueHandlers.c's own top comment for the same
 * pattern. */


#include "game/CheckObjectTrigger.h"
#include "game/GetLevelDataValue.h" /* real 2-arg signature - only ever address-taken here for dispatch-table storage */
#include "game/MainLoop.h"
#include <dolphin/os.h>
#include <dolphin/vi.h>
#include <string.h>
#include "game/game.h"
#include "game/DvdReadMode.h"
#include "game/Message.h"
#include "doom/z_zone.h"
#include "game/RenderPipelineState.h"
#include "game/LanguageMenu.h"
#include "game/GameSystem.h"
#include "game/ScreenFadeOverlay.h"
#include "game/AmbientSoundChannel_2.h"
#include "game/DrawBootSplashBackground.h"
#include "game/LanguageSelectMenuDraw.h"
#include "game/InitMusicStreamStateThunk.h"
#include "game/UpdateCardBootLoad.h"
#include "game/ResourceSlotTable.h"
#include "game/SetGameLanguage.h"
#include "game/GetLanguage.h"
#include "game/StartBootFinalLoadFade.h"
#include "game/StartBootSplashExitFade.h"
#include "game/StopCardWorkerThread.h"
#include "game/CardWorkerJobs.h"
#include "game/ResetResourceRecordManager.h"
#include "game/PadTriggerPopup.h"
#include "game/SongBank.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/InitPadRumbleChannelTable.h"
#include "game/TextureCacheEntry.h"
#include "main.h"
#include <dolphin/pad.h>
#include "game/GameSettings.h"
#include "game/WorldHubCourse.h"
#include "game/SaveSlotState.h"
#include "game/InitTextStringData.h"
#include "game/SeedRandomState.h"
#include "game/InitScene.h"
#include "game/StartDvdDriveStatusThread.h"
#include "game/UpdateAmbientSoundChannelAndMusicStream.h"
#include "game/InitSoundBankAndAmbientChannels.h"
#include "game/MTRandom.h"

/* Real localized-asset-filename language-suffix table (found via this
 * file's own string scan - each entry is a real 4-byte, NUL-padded ASCII
 * suffix): "_en"/"_sp"/"_fr"/"_ge"/"_it", almost certainly appended to a
 * base filename to pick a per-language DVD asset (matches this project's
 * other confirmed EN/ES/FR/DE/IT localization tables, e.g.
 * g_sysMessageStringTable in game/MessageStrings.c). Entry 0 is a real
 * 4-byte NUL run, not a language code - likely a "no suffix"/default slot.
 * CONFIRMED as this exact address+content by game/FormatLangSuffixedFilename.c
 * (an independently m2c-derived TRUE 100% function that reads this same
 * 6-entry table by index) - that file now `extern`s this real global
 * instead of duplicating it as an address-less local static. */
char g_langFileSuffixes[6][4] = {
    "", "_en", "_sp", "_fr", "_ge", "_it",
};

/* This unit's .sbss, defined last-first: MWCC emits uninitialized small data in reverse order. */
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
 * cursor 1 -> 2). Wrapped in a struct so the local copy is one
 * assignment, as in retail. */
typedef struct { u8 codes[2]; } LanguageCodePair;
static const LanguageCodePair sLanguageCodes = {{1, 2}};

/**
 * @note Address: 0x800059C0
 * @note Size: 0x43C
 * @note Match: 100.00% (fuzzy)
 *
 * Real game boot/loading state machine, called once from MainLoop before its
 * own real per-frame loop starts. Allocates the game heap (8MB) and a second
 * ~3MB cardState blob, then runs an 11-stage switch (0-10) once per real
 * frame, advancing to the next stage only when each stage's own real
 * completion condition is met (a timer for stage 0, an elapsed-vs-target
 * progress compare via AdvanceScreenFadeOverlay/g_screenFadeOverlay for stages 2 and 10, the
 * real interactive language-select menu - see UpdateLanguageSelectMenu's
 * own comment - for stage 3, which only runs on the very first boot: this
 * is the ONE-TIME, non-state-machine "language menu right after the boot
 * splash" the user remembers, confirmed by disasm; it is NOT anywhere in
 * the reusable g_gameStates machine, which is why earlier searches through
 * that table (see game/NowLoadingState.c / game/FrontEndPhases.c's own comments)
 * never found it). All 11 stages now have real names and confirmed
 * behavior - see include/game/GameBoot.h's own BootStage enum.
 *
 * `cardState`'s own confirmed layout is now a real `BootCardState` (game/
 * GameBoot.h) all the way through its full sizeof (== 0x2E39A0, confirmed
 * via a real compile-time check):
 *   +0x00 u8  started      - set by game/UpdateCardBootLoad.c's own phase 0
 *   +0x01 u8  phase        - UpdateCardBootLoad's own sub-state cursor, 0-5
 *   +0x02 u8  cardMounted
 *   +0x03 u8  saveLoaded   - gates the language-byte read below
 *   +0x04 u8  done
 *   +0x08 s32 recordCount
 *   +0x0C      LanguageMenuState languageMenu (0x1C bytes, see
 *              game/LanguageMenu.h)
 *   +0xC0      `records`: CardFileRecord[127] - the scanned card directory
 *              (game/CardFileRecordScan.c), immediately followed by:
 *   +0x2D4580  `workArea`: opaque CARD work area (CARD_WORKAREA_SIZE
 *              = 0xA000, no defined fields in dolphin/card.h)
 *   +0x2DF580  `worker.stack`: the card worker thread's own
 *              stack (u8[0x1000])
 *   +0x2DF9A0  `save.data`: a found RibbitKing save file's own
 *              read destination - modeled as a union with the stack above
 *              since it's a genuine TEMPORAL reuse of the same bytes (see
 *              game/UpdateCardBootLoad.c's own top comment), not a
 *              transcription error
 *   +0x2E31F0  that same loaded save file's own persisted
 *              language-preference byte (0x3850 bytes into the read
 *              data) - read here and applied via SetGameLanguage once
 *              `cardSaveLoaded` confirms a save was actually found. NOT
 *              an arbitrary offset into an unstructured blob: fully
 *              reconciled against a real, named save-file format (see
 *              include/game/SaveSlotState.h) via 2 independent reference
 *              points: game/BuildOrRepairSaveRecord.c/game/sweep/sweep_8009C960.c both
 *              confirm their own analogous ~3MB card-scan buffers hold a
 *              verbatim copy of the real `g_saveDataBuffer` global (0x4-byte
 *              CRC32 checksum, then a 0x414-byte payload whose own +0x10 is
 *              confirmed - BuildOrRepairSaveRecord.c - to be this exact active-language
 *              byte) at a shared absolute `+0x2E3220` (checksum) /
 *              `+0x2E3224` (payload) offset. THIS file's own buffer uses the
 *              identical template, just shifted by a confirmed flat -0x40:
 *              sweep_8009C960.c's own analogous RibbitKing-file read
 *              destination is `arg0+0x2DF9E0`, exactly 0x40 bytes LATER
 *              than this file's own `+0x2DF9A0` (both land inside the same
 *              worker-thread stack region, just at different sub-offsets) -
 *              every downstream offset shifts by that same 0x40, so
 *              `+0x2E3230` (the other files' own language-byte position,
 *              0x2E3220 + 0x10) - 0x40 = `+0x2E31F0`, an EXACT match to
 *              this file's own confirmed read site. Gap fully closed, not
 *              just plausible.
 * All bytes not listed above (including most of the space between
 * +0x28 and +0xC0, and after +0x2E31F1) are never read or written by
 * this file and remain unconfirmed.
 */
void RunBootSequence(void) {
    BootStage tableOffset;
    void* saveBlob;
    BOOL done;
    BootCardState* cardState;
    PadSlot* pad;
    TextureCacheEntry languageMenuTextureCache;
    TextureCacheEntry splashTextureCache;
    LanguageCodePair languageCode;
    f32 elapsedSeconds;
    f32 elapsedAccum;
    f32 targetSeconds;

    tableOffset = BOOT_STAGE_SPLASH;
    g_resetInProgress = 0;
    elapsedAccum = 0.0f;
    done = FALSE;
    g_resetButtonPressed = FALSE;
    languageCode = sLanguageCodes;
    g_retraceCount = 0;
    g_frameStartRetraceCount = 0;
    g_resetHandled = FALSE;

    ResetFontAtlases();
    FlushTextRingSegment1(&languageMenuTextureCache);
    FlushTextRingSegment2(&splashTextureCache);

    saveBlob = Z_Malloc(0x800000);
    cardState = Z_Malloc(sizeof(BootCardState));
    Z_Free(saveBlob);
    memset(cardState, 0, sizeof(BootCardState));
    ConfigurePadRepeatState(1, 0xF, 0x14, 0xF);
    cardState->languageMenu.cursor = -1;
    targetSeconds = 60.0f;

    while (!done) {
        elapsedSeconds = (f32) (s32) (g_retraceCount - g_frameStartRetraceCount) / targetSeconds;
        g_frameStartRetraceCount = g_retraceCount;

        if (g_resetButtonPressed) {
            if (!OSGetResetButtonState()) {
                g_resetInProgress = 1;
                if (!g_resetHandled) {
                    VISetBlack(TRUE);
                    VIFlush();
                    VIWaitForRetrace();
                    OSResetSystem(0, 0, 0);
                }
            }
        } else if (OSGetResetButtonState()) {
            g_resetButtonPressed = TRUE;
        }

        if (g_frameUpdateSuspended == 0) {
            SetCopyClearParams(CLEAR_PARAM_ENABLE_COPY_CLEAR | CLEAR_PARAM_ENABLE_Z_UPDATE, 0, 1.0f);
        }

        pad = UpdatePadSystem(0);
        g_padStatus = pad;

        switch (tableOffset) {
            case BOOT_STAGE_SPLASH:
                elapsedAccum += elapsedSeconds;
                if (elapsedAccum <= 1.5f) {
                    break;
                }
                tableOffset++;
                /* fallthrough */
            case BOOT_STAGE_SPLASH_EXIT:
                StartBootSplashExitFade();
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
                     * mode (see game/DvdReadMode.c's own extern comment)
                     * for the rest of the boot sequence's own loading work
                     * below (stages 3-9, including LoadSongBank());
                     * restored to the plain-sync default once stage 10's
                     * own fade-out timer (see game/StartBootFinalLoadFade.c)
                     * completes. */
                    SetDvdReadMode(1);
                    tableOffset++;
                }
                break;
            case BOOT_STAGE_LANGUAGE_SELECT:
                /* real language-select menu (see this file's own extern
                 * comment) - runs until the player confirms a choice */
                if (UpdateLanguageSelectMenu(pad, &cardState->languageMenu, elapsedSeconds) != 0) {
                    SetGameLanguage(languageCode.codes[cardState->languageMenu.cursor]);
                    InitResourceSlotTable();
                    ResetResourceRecordManager(4);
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
                InitMusicStreamStateThunk();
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
            SetTextRenderState();
            if (tableOffset == BOOT_STAGE_SPLASH) {
                DrawBootSplashBackground(&splashTextureCache);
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


/**
 * @note Address: 0x80005DFC
 * @note Size: 0x43C
 * @note Match: 99.26% (fuzzy)
 *
 * Real per-frame game loop, called once from main() after GameInit(). Drives
 * the top-level game-state machine (g_gameStates, see GameState.h): each
 * state's `update` slot is called once per real frame through its own typed
 * `GameStateUpdateFunc` pointer (see game/GameState.h) with its one real s32
 * argument - raw `elapsed` on the g_use60HzUpdate != 0 branch, the
 * (elapsed+1)/2 average on the 0 branch. The non-zero branch is the engine's
 * progressive-scan (60 frames/sec) path and the 0 branch its interlaced
 * (30 frames/sec, 2 fields per frame - hence the average) path, but
 * g_use60HzUpdate is always 0 in this game (see its own comment above), so
 * only the interlaced branch ever executes; the init and exit slots are
 * called with no arguments at all. Retail's extra r4-r6 values at the
 * dispatch call sites (self pointer / byte offset / sign bit / elapsed+1)
 * are pointer-load and division artifacts never read by any entry function,
 * and this file's 4 in-loop dispatch call sites (update x2, exit, transition
 * init) reproduce retail instruction-for-instruction, subscript loads and
 * all. Retail
 * also computes a `g_gameStateIndex * sizeof(GameStateEntry)` `mulli` in the
 * interlaced branch (one of those artifact args) and recomputes
 * `&g_gameStates[g_gameStateIndex]` independently in each branch/call site
 * (own `lis`/`addi` pair each time, confirmed via separate relocation
 * entries at each site), so there is no real cached `stateEntry` variable
 * in the source at all; each call site writes out its own array subscript
 * inline. A state requests a transition by setting
 * GAME_STATE_FLAG_TRANSITION_PENDING (0x1000) in g_gameStateFlags; MainLoop
 * then calls the old state's `exit`, advances g_gameStateIndex to
 * g_nextGameStateIndex, and calls the new state's `init`.
 *
 * OPEN QUESTION: the real transition-dispatch guard is
 * `(g_gameStateFlags & 0xF000) && (g_gameStateFlags & 0x1000)` (confirmed
 * via disasm, not a simplification) - the outer 0xF000 mask covers bits
 * 0x1000/0x2000/0x4000/0x8000, but nothing anywhere in the project's
 * decompiled source ever sets 0x2000/0x4000/0x8000 (grepped project-wide,
 * zero hits). Either those 3 bits are set by a still-undecompiled function,
 * or the 0xF000 check reflects some other real higher-level condition this
 * project hasn't identified yet. Don't assume they're dead/meaningless -
 * this is a real, confirmed-present check in retail's own compiled code,
 * just not yet explained. Revisit if a future decompile turns up a write
 * to any of those 3 bits.
 *
 * Play time: the save slot's playSeconds advances once per 60 retraces
 * through a subtract loop, which MWCC compiles to a divwu trip count and an
 * 8x unrolled increment; there is no division in the source.
 *
 * NonMatching: retail stores g_gameSettings.soundModeOffset between the
 * two volume bytes; no statement order or chained form reproduces it.
 */
void MainLoop(void) {
    s16 soundModeOffset;
    s32 elapsed;
    s32 accumTicks;
    PadSlot* padStatus;

    g_resetInProgress = 0;
    g_resetButtonPressed = FALSE;
    g_resetHandled = FALSE;

    soundModeOffset = (OSGetSoundMode() != 0) + 4;
    g_gameSettings.bgmVolume = g_gameSettings.seVolume = 3;
    g_gameSettings.soundModeOffset = soundModeOffset;
    g_gameSettings.controllerType = 0;
    ResetLanguageToDefault();

    InitSoundBankAndAmbientChannels();
    g_useAsyncDvdRead = 0;
    g_frameUpdateSuspended = 0;
    g_use60HzUpdate = 0;
    g_playTimeSaveSlot = NULL;
    g_currentSaveSlot = 0;
    memset(&g_levelTransitionParams, 0, sizeof(g_levelTransitionParams));
    SeedRandomState(0x12B9B0A1);
    InitTextStringData();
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
                VISetBlack(TRUE);
                VIFlush();
                VIWaitForRetrace();
                OSResetSystem(0, 0, 0);
            }
        } else if (OSGetResetButtonState()) {
            g_resetButtonPressed = TRUE;
        }

        if (g_frameUpdateSuspended == 0) {
            SetCopyClearParams(CLEAR_PARAM_ENABLE_COPY_CLEAR | CLEAR_PARAM_ENABLE_Z_UPDATE, g_textClearColor, 1.0f);
        }

        MTRandomSmall(); /* confirmed via ground-truth disasm: retail's real main loop unconditionally calls bl 0x8014126C at 0x80005F6C, right after the frameUpdateSuspended block, and never reads r3 afterward - the result really is discarded */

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

        padStatus = UpdatePadSystem(0);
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
