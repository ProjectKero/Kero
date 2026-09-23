#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/pad.h>
#include <dolphin/vi.h>
#include <string.h>
#include "game/game.h"
#include "game/GameSettings.h"
#include "game/GetLanguage.h"
#include "game/Message.h"
#include "game/GameState.h"
#include "game/SaveSlotState.h"
#include "game/RenderPipelineState.h"
#include "game/GameSystem.h"
#include "game/GameBoot.h"
#include "game/InitTextStringData.h"
#include "game/SeedRandomState.h"
#include "game/InitActorManager.h"
#include "game/StartDvdDriveStatusThread.h"
#include "game/UpdateAmbientSoundChannelAndMusicStream.h"
#include "game/InitSoundBankAndAmbientChannels.h"
#include "game/MTRandom.h"

extern u32 g_retraceCount;
extern u32 g_frameStartRetraceCount;
extern BOOL g_resetInProgress;
extern BOOL g_resetButtonPressed;
extern BOOL g_resetHandled;


/* real Mersenne Twister RNG, see game/MTRandom.c - ticked once per frame here (result discarded) to keep advancing regardless of whether anything explicitly requests a random value */
 /* self-contained delay/counter state machine, never reads its would-be argument register - see this file's own investigation */

extern PadSlot* g_padStatus;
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
extern s32 g_frameUpdateSuspended; /* CONFIRMED (relocation ground truth, see game/GameBoot.c's own comment) as the same global gating every "if (X == 0)" per-frame draw/update guard project-wide (game/GameBoot.c, game/BocapState_2.c, game/PicwickState_2.c, game/VsSetupState.c, game/ShopStateUpdate.c, game/LevelStateUpdate.c). Here specifically: while non-zero, MainLoop skips the text-target set, the entire per-state update+transition dispatch, and the normal VI-wait/frame-swap - instead just polling MaybeShowDiscErrorMessage(-1) every "frame" (which itself no-ops unless the DVD driver is actually in an error state). CONFIRMED specifically disc-error-driven, not a broader "system suspended" condition: the real setter is game/DvdDriveStatusThread.c's DvdDriveStatusThreadMain, a background thread (started below via StartDvdDriveStatusThread) that polls DVDGetDriveStatus() and sets this to 1 on a real drive-attention status (no disk/cover open/wrong disk/retry/fatal error), clearing it back to 0 once the drive reports normal again. */
extern s32 g_useAsyncDvdRead; /* reset to 0 (plain-sync default) once at boot below, right before RunBootSequence - see game/DvdReadMode.c's own extern comment for the confirmed polarity/full evidence chain */
extern s32 g_use60HzUpdate; /* engine scan-mode selector: 0 = interlaced (30 frames/sec, 2 fields per frame - hence here: the (elapsed+1)/2 average update arg, the VIWaitForRetrace field-wait before swapping, and game/HubTransitionUpdate.c's own 1/30 delta), non-zero = the engine's progressive (60 frames/sec) path (raw `elapsed` update arg, no field-wait, 1/60 delta). CONFIRMED always 0 in this game: the single store in the entire DOL is the `g_use60HzUpdate = 0` in this file's own boot block below (full text-section scan for st* and address-taken refs to 0x8029C06C, 2026-09-23) - Ribbit King shipped interlaced-only with no progressive support, so every non-zero branch keyed on it (here and in HubTransitionUpdate's delta ternary) is dead code. */
extern u32 g_resetComboHoldCounter; /* frames the reset pad-combo (held & 0x1600) has been continuously held this run; forces g_resetButtonPressed once it reaches 30. Resets to 0 whenever the combo isn't fully held. */
extern s8 lbl_8029C07C; /* purpose unconfirmed - adjacent .sbss field to g_resetComboHoldCounter/g_frameTimeNeedsReset, zeroed alongside them at boot here, but never read or written anywhere else in decompiled code found so far */
extern s8 lbl_8029C07D; /* purpose unconfirmed - see lbl_8029C07C's own comment; same situation */
extern s8 g_frameTimeNeedsReset; /* "elapsed needs clamping" flag: set to 1 here at boot and by game/LevelState.c's own per-level init (right before the level actually starts running). Whenever set (or `elapsed` exceeds 10 VI ticks, e.g. after a load-time stall), MainLoop clears it and forces that frame's `elapsed` to exactly 1, re-baselining the frame timer after a boot/level-load gap. */
extern f32 kTextClearDepthScale; /* CONFIRMED = 1.0 via DOL byte read (.sdata2:0x8029C8AC, see game/GameBoot.c's own comment). SetCopyClearParams's `b` arg: multiplied by lbl_8029FDF4 (an unnamed .sdata2 float, likely the max/far Z value) to produce g_renderState.clearZValue - i.e. a depth-clear scale fraction, always 1.0 (full/far) at every call site in this file and game/GameBoot.c. game/main.c/game/DiscErrorMessage.c use a different constant (kDiscErrorTextClearDepthScale) in this same argument slot for their own reset/disc-error text draws. */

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
 * `g_gameStateIndex = GAME_STATE_LOADING` - 0 - BEFORE this call, giving a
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
    g_resetHandled = 0;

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
    g_actorManager = InitActorManager();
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
    g_gameStateIndex = GAME_STATE_LOADING;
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
            SetCopyClearParams(CLEAR_PARAM_ENABLE_COPY_CLEAR | CLEAR_PARAM_ENABLE_Z_UPDATE, kTextClearDepthScale, g_textClearColor);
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
            if (g_gameStateIndex != GAME_STATE_LOADING && g_gameStateIndex != GAME_STATE_CHAMPION) {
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
            MaybeShowDiscErrorMessage(-1);
            do {
                g_retraceCount = VIGetRetraceCount();
            } while (g_retraceCount == g_frameStartRetraceCount);
            g_retraceCount = VIGetRetraceCount();
        }
    }
}
