#include <dolphin/types.h>
#include "game/MainLoop.h"
#include <dolphin/os.h>
#include <dolphin/vi.h>
#include <string.h>
#include "game/game.h"
#include "game/DvdReadMode.h"
#include "game/Message.h"
#include "game/GameHeap.h"
#include "game/RenderPipelineState.h"
#include "game/LanguageMenu.h"
#include "game/GameSystem.h"
#include "game/ScreenFadeOverlay.h"
#include "game/GameBoot.h"
#include "game/AmbientSoundChannel_2.h"
#include "game/DrawBootSplashBackground.h"
#include "game/LanguageSelectMenuDraw.h"
#include "game/InitMusicStreamStateThunk.h"
#include "game/UpdateCardBootLoad.h"
#include "game/InitResourceSlotTable.h"
#include "game/SetGameLanguage.h"
#include "game/GetLanguage.h"
#include "game/StartBootFinalLoadFade.h"
#include "game/StartBootSplashExitFade.h"
#include "game/StopCardWorkerThread.h"
#include "game/CardWorkerJobs.h"
#include "game/ResetResourceRecordManager.h"
#include "game/ResetPadTriggerRecordManager.h"
#include "game/SongBank.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/InitPadRumbleChannelTable.h"
#include "game/TextureCacheEntry.h"
#include "main.h"

/* real global pad-state cache, mirrored right after every UpdatePadSystem
 * call - see game/MainLoop.c's own `g_padStatus = padStatus;` for the
 * confirmed twin pattern this one follows. */

/* Real interactive language-select menu (found via user recollection that
 * one exists right after the boot splash, before the main menu) - a 2-way
 * D-pad toggle between exactly 2 language codes (a local array in
 * UpdateLanguageSelectMenu), with a confirm button and a smooth highlight-scale
 * animation between the 2 choices (shared animation-target constants
 * g_menuCursorScaleMax/g_menuCursorScaleMin - the same ones UpdateMainMenuState's own
 * highlight animation uses). Confirmed via full m2c decompile: on first
 * call (state 0) seeds the cursor from those codes[g_gameSettings.language]
 * (the same byte MaybeHubTransitionFirstBoot, game/HubTransition.c, also
 * touches - the two subsystems coordinate through it) and advances to
 * state 1 (the interactive toggle loop); returns 0 while running, 1 once
 * confirmed (state 2). Runs once here in the boot sequence's own case 3,
 * and again later via g_hubTransitionHandlers' phase 8
 * (MaybeUpdateLanguageSettingScreen) - confirmed via its own disasm to
 * embed ANOTHER UpdateLanguageSelectMenu instance, and on confirm map the
 * 0/1 cursor through a separate local {1, 2} array into the real active-language byte
 * (g_gameSettings.language, falls back to 1 if the mapped value isn't 1 or 2),
 * applying it via the already-confirmed SetLanguageStringTables, then
 * showing a brief "applying" transition before returning to phase 7. So
 * the same interactive widget IS genuinely reused somewhere beyond the
 * one-time boot prompt - but NOT confirmed to be the real Options menu:
 * the user checked the actual retail Options screen (Sound/BGM/SE/
 * Vibration/Controller Type) and found no path back to a language picker
 * from it. This phase's real trigger is still unconfirmed - could be
 * region-specific, debug-only, or reached through some other screen not
 * yet found. Named descriptively based on confirmed BEHAVIOR only, not a
 * confirmed reachability claim. See game/LanguageMenu.h for
 * UpdateLanguageSelectMenu's real declaration. */
 /* formerly fn_8014003C, now landed - game/AdvanceGrowState.c */

/* Real shared fade-overlay struct - see include/game/ScreenFadeOverlay.h
 * for the full confirmed field map (kind/easingType/elapsed/duration/etc). */

/* Real "suppress in-game text/pad rendering, per-state update, and normal
 * VI frame-swap" guard flag (named g_frameUpdateSuspended - see
 * game/MainLoop.c's own comment for the full cross-file confirmation) -
 * same global game/MainLoop.c's own `if (g_frameUpdateSuspended == 0)`
 * checks (confirmed via relocation ground truth: this file's own 2 guard
 * checks resolve to g_frameUpdateSuspended, NOT g_padRumbleChannels - a real bug,
 * conflating it with the unrelated global below, that raw_bytes_match's
 * relocation-aware diff caught after a naive mnemonic-only diff missed it
 * entirely). */
extern s32 g_frameUpdateSuspended;
/* Real per-loading-stage-machine result cache for InitPadRumbleChannelTable - a genuinely
 * separate global from g_frameUpdateSuspended above, confirmed via the same
 * relocation ground truth (only case 8's store resolves here). */

/* The language each boot language-select choice sets (cursor 0 -> 1,
 * cursor 1 -> 2). Wrapped in a struct so the local copy is one
 * assignment, as in retail. */
typedef struct { u8 codes[2]; } LanguageCodePair;
static const LanguageCodePair sLanguageCodes = {{1, 2}};

/**
 * @note Address: 0x800059C0
 * @note Size: 0x43C
 * @note Match: 99.87% (fuzzy)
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
 * that table (see game/LogoState.c / game/HubTransition.c's own comments)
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
 *
 * Remaining gap: which of r29/r30 holds `&g_screenFadeOverlay` versus
 * `cardState + 0x2E0000` (a register tie).
 */
void RunBootSequence(void) {
    BootStage tableOffset;
    void* saveBlob;
    BOOL done;
    BootCardState* cardState;
    PadSlot* pad;
    TextureCacheEntry languageMenuTextureCache; /* real type confirmed via include/game/TextureCacheEntry.h's own cross-reference to game/LanguageSelectMenuDraw.c - passed here uninitialized (never memset, and FlushTextRingSegment1/2 below ignore their own dead argument), so its own +8 boundIndex is genuinely garbage the very first time MaybeDrawBootSplashBackground/MaybeDrawLanguageSelectMenu read it */
    TextureCacheEntry splashTextureCache;
    LanguageCodePair languageCode;
    f32 elapsedSeconds;
    f32 elapsedAccum;
    f32 targetSeconds;

    tableOffset = BOOT_STAGE_SPLASH;
    g_resetInProgress = 0;
    elapsedAccum = 0.0f;
    done = FALSE;
    g_resetButtonPressed = 0;
    languageCode = sLanguageCodes;
    g_retraceCount = 0;
    g_frameStartRetraceCount = 0;
    g_resetHandled = FALSE;

    ResetFontAtlases();
    FlushTextRingSegment1(&languageMenuTextureCache);
    FlushTextRingSegment2(&splashTextureCache);

    saveBlob = GameHeapAlloc(0x800000);
    cardState = GameHeapAlloc(sizeof(BootCardState)); /* == 0x2E39A0, confirmed via a real compile-time check */
    GameHeapFree(saveBlob);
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
            g_resetButtonPressed = 1;
        }

        if (g_frameUpdateSuspended == 0) {
            SetCopyClearParams(CLEAR_PARAM_ENABLE_COPY_CLEAR | CLEAR_PARAM_ENABLE_Z_UPDATE, 1.0f, 0);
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
                        SetGameLanguage(*((u8*) cardState + 0x2E31F0));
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
                MaybePlayAmbientTrack(0, 0x14);
                tableOffset++;
                break;
            case BOOT_STAGE_AMBIENT_TRACK_B:
                MaybePlayAmbientTrack(1, 0);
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
                MaybeDrawBootSplashBackground(&splashTextureCache);
            } else {
                MaybeDrawLanguageSelectMenu(&languageMenuTextureCache, &cardState->languageMenu);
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
            MaybeShowDiscErrorMessage(-1);
            do {
                g_retraceCount = VIGetRetraceCount();
            } while (g_retraceCount == g_frameStartRetraceCount);
            g_retraceCount = VIGetRetraceCount();
        }
    }

    GameHeapFree(cardState);
}
