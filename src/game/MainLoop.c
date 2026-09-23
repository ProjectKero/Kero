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
extern s32 g_use60HzUpdate; /* CONFIRMED via game/HubTransitionUpdate.c's own delta-time select (`(g_use60HzUpdate != 0) ? 1/60 : 1/30`): 0 = 30Hz update (also here: waits for the correct VI field via VIWaitForRetrace before swapping), non-zero = 60Hz update (skips that field-wait). Also selects which of the 2 call shapes below g_gameStates[].update is invoked with; which shape corresponds to which rate, and where this flag is ever set non-zero, are still unconfirmed. */
extern u32 g_resetComboHoldCounter; /* frames the reset pad-combo (held & 0x1600) has been continuously held this run; forces g_resetButtonPressed once it reaches 30. Resets to 0 whenever the combo isn't fully held. */
extern s8 lbl_8029C07C; /* purpose unconfirmed - adjacent .sbss field to g_resetComboHoldCounter/g_frameTimeNeedsReset, zeroed alongside them at boot here, but never read or written anywhere else in decompiled code found so far */
extern s8 lbl_8029C07D; /* purpose unconfirmed - see lbl_8029C07C's own comment; same situation */
extern s8 g_frameTimeNeedsReset; /* "elapsed needs clamping" flag: set to 1 here at boot and by game/LevelState.c's own per-level init (right before the level actually starts running). Whenever set (or `elapsed` exceeds 10 VI ticks, e.g. after a load-time stall), MainLoop clears it and forces that frame's `elapsed` to exactly 1, re-baselining the frame timer after a boot/level-load gap. */
extern f32 kTextClearDepthScale; /* CONFIRMED = 1.0 via DOL byte read (.sdata2:0x8029C8AC, see game/GameBoot.c's own comment). SetCopyClearParams's `b` arg: multiplied by lbl_8029FDF4 (an unnamed .sdata2 float, likely the max/far Z value) to produce g_renderState.clearZValue - i.e. a depth-clear scale fraction, always 1.0 (full/far) at every call site in this file and game/GameBoot.c. game/main.c/game/DiscErrorMessage.c use a different constant (kDiscErrorTextClearDepthScale) in this same argument slot for their own reset/disc-error text draws. */

/**
 * @note Address: 0x80005DFC
 * @note Size: 0x43C
 * @note Match: 88.86% (fuzzy)
 *
 * Real per-frame game loop, called once from main() after GameInit(). Drives
 * the top-level game-state machine (g_gameStates, see GameState.h): each
 * state's `update` function pointer is called once per real frame (the
 * two different call shapes below - (elapsed, self) vs (avg, byteOffset,
 * signBit, elapsed+1) - are both confirmed via disasm, and g_use60HzUpdate
 * is now confirmed to select between them - see that global's own comment
 * above - but WHICH shape corresponds to 30Hz vs 60Hz is still unconfirmed).
 * The else-branch `byteOffset` arg is a plain `g_gameStateIndex * sizeof(
 * GameStateEntry)` (a `mulli`), NOT a pointer-subtraction from a shared
 * `stateEntry` local - retail recomputes `&g_gameStates[g_gameStateIndex]`
 * independently in each branch/call site (own `lis`/`addi` pair each time,
 * confirmed via separate relocation entries at each site), so there is no
 * real cached `stateEntry` variable in the source at all; each of the 4
 * call sites (`init` x2, `update` x2, `exit`) writes out its own array
 * subscript inline. A state requests a transition by setting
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
 * Remaining residual (88.86% fuzzy_match_percent) is scattered
 * register-numbering/scheduling ties, not logic gaps - each individually
 * confirmed via direct manual reordering AND an 18,000+-iteration genetic
 * permuter search (2 scaffolds) that never found a valid structural fix:
 * (a) the boot-time `g_gameStates[g_gameStateIndex].init(...)` dispatch's
 * subscript arithmetic now genuinely reproduces retail's `mulli`+`lwzx`
 * instruction selection (moving the `g_gameStateIndex = GAME_STATE_LOADING`
 * assignment to AFTER this call, instead of before, stops MWCC from
 * constant-folding the whole indexed load into a single `lwzu` - retail's
 * real shape) but retail additionally uses a bare `li r6,0x0` for the
 * index register where this compile still needs a real
 * `lha r6, g_gameStateIndex` load; (b) `avgTicks = accumTicks / 60`
 * strength-reduces to `mulhwu`+shift under this file's real `-O4,p` flags
 * (required for the surrounding 8-at-a-time loop-unroll retail's own
 * disasm shows), while plain `-O4` reproduces retail's literal `divwu`
 * but drops the unroll entirely - confirmed no flag combination
 * reproduces both; (c) a handful of independent-store instruction-
 * scheduling ties (the g_gameSettings.bgmVolume/soundModeOffset store
 * order, SetCopyClearParams's 3 argument-load order, 2 small
 * register-choice swaps in the per-frame update dispatch). */
void MainLoop(void) {
    s16 soundModeOffset;
    s32 elapsed;
    s32 accumTicks;
    u32 avgTicks;
    u32 signBit;
    u32 byteOffset;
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
    ((void (*)(void*, s32, s32, s32)) g_gameStates[g_gameStateIndex].init)(&g_gameStates[0], -1, 1, g_gameStateIndex);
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
                ((void (*)(s32, void*)) g_gameStates[g_gameStateIndex].update)(elapsed, &g_gameStates[g_gameStateIndex]);
            } else {
                s32 elapsedPlus1 = elapsed + 1;
                signBit = (u32) elapsedPlus1 >> 31;
                byteOffset = g_gameStateIndex * sizeof(GameStateEntry);
                ((void (*)(s32, u32, u32, u32)) g_gameStates[g_gameStateIndex].update)(
                    (s32) (signBit + elapsedPlus1) >> 1, byteOffset, signBit, elapsedPlus1);
            }

            UpdateAmbientSoundChannelAndMusicStream(elapsed);

            if ((g_gameStateFlags & 0xF000) && (g_gameStateFlags & GAME_STATE_FLAG_TRANSITION_PENDING)) {
                g_prevGameStateIndex = g_gameStateIndex;
                ((void (*)(void*, s16)) g_gameStates[g_gameStateIndex].exit)(&g_gameStates[g_gameStateIndex], g_gameStateIndex);
                g_gameStateIndex = g_nextGameStateIndex;
                if (g_nextGameStateIndex >= 0) {
                    ((void (*)(void*)) g_gameStates[g_nextGameStateIndex].init)(&g_gameStates[0]);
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
