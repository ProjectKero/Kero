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
#include <dolphin/pad.h>
#include "game/GameSettings.h"
#include "game/GameState.h"
#include "game/SaveSlotState.h"
#include "game/InitTextStringData.h"
#include "game/SeedRandomState.h"
#include "game/InitScene.h"
#include "game/StartDvdDriveStatusThread.h"
#include "game/UpdateAmbientSoundChannelAndMusicStream.h"
#include "game/InitSoundBankAndAmbientChannels.h"
#include "game/MTRandom.h"

// FIXME: stale comments below (presumably the code moved and the comments did not)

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
 * (the same byte FrontEndFirstBoot, game/FrontEndPhases.c, also
 * touches - the two subsystems coordinate through it) and advances to
 * state 1 (the interactive toggle loop); returns 0 while running, 1 once
 * confirmed (state 2). Runs once here in the boot sequence's own case 3,
 * and again later via g_frontEndLayout' phase 8
 * (UpdateLanguageSettingScreen) - confirmed via its own disasm to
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
 * that table (see game/LogoState.c / game/FrontEndPhases.c's own comments)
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
    TextureCacheEntry languageMenuTextureCache; /* real type confirmed via include/game/TextureCacheEntry.h's own cross-reference to game/LanguageSelectMenuDraw.c - passed here uninitialized (never memset, and FlushTextRingSegment1/2 below ignore their own dead argument), so its own +8 boundIndex is genuinely garbage the very first time DrawBootSplashBackground/DrawLanguageSelectMenu read it */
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

    GameHeapFree(cardState);
}

/* real Mersenne Twister RNG, see game/MTRandom.c - ticked once per frame here (result discarded) to keep advancing regardless of whether anything explicitly requests a random value */
 /* self-contained delay/counter state machine, never reads its would-be argument register - see this file's own investigation */

/* real role still unconfirmed. InitSoundEngineState.c zeroes this alongside
 * g_currentSaveSlot at boot-time save-slot init; game/sweep/sweep_8009C48C.c's
 * own fn_8009C48C (the real Memory Card slot-picker handler) later
 * publishes it as `lbl_8029C03C = g_currentSaveSlot;` - i.e. it's a second,
 * conditionally-set alias of the live g_currentSaveSlot pointer, NULL until
 * a save slot has actually been picked/created. Here it gates a real
 * per-frame tick: while non-NULL, accumulates `elapsed` VI-retrace ticks and,
 * once >= 1 second's worth have built up, increments the active save slot's
 * own `playSeconds` field (SaveSlotState.h's real, confirmed +0x78 "seconds
 * played" counter - see that header's own comment) once per elapsed real
 * second (an 8-at-a-time unrolled loop) - the exact reason for a separate
 * alias (instead of just checking g_currentSaveSlot directly) remains
 * unconfirmed. */
extern SaveSlotData* lbl_8029C03C;
extern s32 g_textClearColor;   /* CONFIRMED via game/RenderPipelineState.c's own SetCopyClearParams(u32 clearMode, f32 b, s32 c): this is the `c` arg, stored verbatim into g_renderState.clearColor. Every confirmed write site (here, game/LevelState.c's per-level init, game/LevelStateExit.c's per-level exit) sets it to 0 (black); never observed non-zero. */
extern s32 g_frameUpdateSuspended; /* CONFIRMED (relocation ground truth, see game/GameBoot.c's own comment) as the same global gating every "if (X == 0)" per-frame draw/update guard project-wide (game/GameBoot.c, game/BocapState_2.c, game/PicwickState_2.c, game/VsSetupState.c, game/ShopStateUpdate.c, game/LevelStateUpdate.c). Here specifically: while non-zero, MainLoop skips the text-target set, the entire per-state update+transition dispatch, and the normal VI-wait/frame-swap - instead just polling ShowDiscErrorMessage(-1) every "frame" (which itself no-ops unless the DVD driver is actually in an error state). CONFIRMED specifically disc-error-driven, not a broader "system suspended" condition: the real setter is game/DvdDriveStatusThread.c's DvdDriveStatusThreadMain, a background thread (started below via StartDvdDriveStatusThread) that polls DVDGetDriveStatus() and sets this to 1 on a real drive-attention status (no disk/cover open/wrong disk/retry/fatal error), clearing it back to 0 once the drive reports normal again. */
extern s32 g_useAsyncDvdRead; /* reset to 0 (plain-sync default) once at boot below, right before RunBootSequence - see game/DvdReadMode.c's own extern comment for the confirmed polarity/full evidence chain */
extern s8 lbl_8029C07C; /* purpose unconfirmed - adjacent .sbss field to g_resetComboHoldCounter/g_frameTimeNeedsReset, zeroed alongside them at boot here, but never read or written anywhere else in decompiled code found so far */
extern s8 lbl_8029C07D; /* purpose unconfirmed - see lbl_8029C07C's own comment; same situation */

/**
 * @note Address: 0x80005DFC
 * @note Size: 0x43C
 * @note Match: 91.76% (fuzzy)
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
 * all (the boot-time init call site's own residual is (a) below). Retail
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
 * Remaining residual (91.76% fuzzy_match_percent) is 4 extra instructions
 * plus instruction-count-equal register/scheduling ties, not logic gaps
 * (measured 2026-09-23 via tools/elfutil.py's own diff against the retail
 * split object - this compile is 1100 bytes vs retail's 1084):
 * (a) the boot-time `g_gameStates[g_gameStateIndex].init()` dispatch: retail
 * constant-folds the index (its own source assigns
 * `g_gameStateIndex = GAME_STATE_FRONT_END` - 0 - BEFORE this call, giving a
 * bare `li r6,0x0` shared with the zero stores, and that call's own `sth`
 * scheduled before the `bctrl`), while this file keeps the assignment AFTER
 * the call (moving it before makes MWCC constant-fold the whole indexed load
 * into a single `lwz r12,0(r3)`, dropping retail's real `mulli`+`lwzx`
 * shape - re-verified cast-free 2026-09-23) and thus emits a real
 * `lha r0,g_gameStateIndex` (+1 instruction net);
 * (b) `avgTicks = accumTicks / 60` strength-reduces to a magic-number
 * `lis`+`addi`+`mulhwu`+shift sequence under this file's real `-O4,p` flags
 * (required for the surrounding 8-at-a-time loop-unroll retail's own disasm
 * shows), while plain `-O4` reproduces retail's literal `divwu` but drops
 * the unroll entirely - confirmed no flag combination reproduces both
 * (+3 instructions);
 * (c) instruction-count-equal ties: the g_gameSettings.bgmVolume/
 * soundModeOffset/seVolume/controllerType store order (retail interleaves
 * the `sth` after the first `stb`, this compile emits it last) and register
 * choices in the playSeconds 8-at-a-time unroll (retail r3/r4 vs this
 * compile's r4/r0). The 4 in-loop dispatch call sites (update x2, exit,
 * transition init) match retail instruction-for-instruction. */
void MainLoop(void) {
    s16 soundModeOffset;
    s32 elapsed;
    s32 accumTicks;
    u32 avgTicks;
    PadSlot* padStatus;

    g_resetInProgress = 0;
    g_resetButtonPressed = 0;
    g_resetHandled = FALSE;

    soundModeOffset = (OSGetSoundMode() != 0) + 4;
    g_gameSettings.bgmVolume = 3;
    g_gameSettings.soundModeOffset = soundModeOffset;
    g_gameSettings.seVolume = 3;
    g_gameSettings.controllerType = 0;
    ResetLanguageToDefault();

    InitSoundBankAndAmbientChannels();
    g_useAsyncDvdRead = 0;
    g_frameUpdateSuspended = 0;
    g_use60HzUpdate = 0;
    lbl_8029C03C = NULL;
    g_currentSaveSlot = 0;
    memset(&g_levelTransitionParams, 0, 0xAC);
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
    lbl_8029C07C = 0;
    lbl_8029C07D = 0;
    g_prevGameStateIndex = -1;
    g_gameStates[g_gameStateIndex].init();
    g_gameStateIndex = GAME_STATE_FRONT_END;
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
            g_resetButtonPressed = 1;
        }

        if (g_frameUpdateSuspended == 0) {
            SetCopyClearParams(CLEAR_PARAM_ENABLE_COPY_CLEAR | CLEAR_PARAM_ENABLE_Z_UPDATE, 1.0f, g_textClearColor);
        }

        MTRandomSmall(); /* confirmed via ground-truth disasm: retail's real main loop unconditionally calls bl 0x8014126C at 0x80005F6C, right after the frameUpdateSuspended block, and never reads r3 afterward - the result really is discarded */

        elapsed = g_retraceCount - g_frameStartRetraceCount;

        if (lbl_8029C03C != NULL) {
            accumTicks += elapsed;
            if (accumTicks >= 0x3C) {
                avgTicks = (u32) accumTicks / 60;
                accumTicks += avgTicks * -0x3C;
                while (avgTicks != 0) {
                    lbl_8029C03C->playSeconds += 1;
                    avgTicks--;
                }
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
                    g_resetButtonPressed = 1;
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
