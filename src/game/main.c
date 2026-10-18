#include <dolphin/types.h>
#include "game/DvdDriveStatusThread.h"
#include "game/main.h"
#include "game/StartDvdDriveStatusThread.h"
#include "dolphin/os/OSThread.h"
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <stddef.h>
#include "game/GameStates.h"
#include "game/game.h"
#include "game/GameInit.h"
#include "game/GameSystem.h"
#include "game/FrontEnd.h"
#include "game/Font.h"
#include "game/RenderPipeline.h"
#include "game/RenderPipelineState.h"
#include "dolphin/os/OSReset.h"
#include "dolphin/os/OSResetSW.h"
#include "dolphin/vi/vifuncs.h"

/**
 * @note Address: 0x800AE6E0
 * @note Size: 0x74
 * @note Match: 100%
 *
 * Starts DvdDriveStatusThreadMain as a background thread on its own stack,
 * after setting its command to 1 (poll DVDGetDriveStatus).
 */
s32 StartDvdDriveStatusThread(void) {
    DvdDriveStatusThreadState *state = &g_dvdDriveStatusThreadState;

    state->command = 1;
    if (OSCreateThread(&state->osThread, (void *(*)(void *)) DvdDriveStatusThreadMain, state, state->stack + sizeof(state->stack), sizeof(state->stack), 0x1E, 1)) {
        OSResumeThread(&state->osThread);
        return 1;
    }
    return 0;
}

DvdDriveStatusThreadState g_dvdDriveStatusThreadState;

/* Defined in reverse address order: MWCC lays out .sbss backwards. */

/* Draws the disc-error screen for DVD state `code` (the driver's own when
 * -1): cover open, no disc, wrong disc or retry. Other states draw nothing. */
static inline void DrawDiscErrorScreen(s32 code) {
    int i;
    int msgType;

    if (code == -1) {
        code = g_dvdDriveStatusThreadState.lastStatus;
    }
    switch (code) {
    case DVD_STATE_COVER_OPEN:
        msgType = 0;
        break;
    case DVD_STATE_NO_DISK:
        msgType = 1;
        break;
    case DVD_STATE_WRONG_DISK:
        msgType = 2;
        break;
    case DVD_STATE_RETRY:
        msgType = 3;
        break;
    default:
        return;
    }

    g_frameStartRetraceCount = g_retraceCount;

    SetCopyClearParams(CLEAR_PARAM_ENABLE_COPY_CLEAR | CLEAR_PARAM_ENABLE_Z_UPDATE, 0, 1.0f);
    ResetRenderState();
    SetScreenRenderState();
    SetFontAtlas(0);

    for (i = 0; i < 5; i++) {
        char *line = g_sysMessageStringTable.rows[GetLanguage()][msgType][i];
        if (line) {
            DrawTextLine(0xb0, 0xd2 + i * 0x18, 0x12, line, -1);
        }
    }

    RestoreRenderState();
    FinishFrameCopy();
    SwapFrameBuffer();
}

/* actual object is a 0x4328-byte DVD driver state block; only index[1] is
 * touched here (the active DVD_STATE_* code, dolphin/dvd.h) - not a
 * confirmed SDK global, so left local rather than moved to dvd.h. */


/**
 * @note Address: 0x800AE5B4
 * @note Size: 0x12C
 * @note Match: 100%
 *
 * Draws the disc-error screen for DVD state `code` (the driver's own when
 * -1), for MainLoop and the boot sequence while the drive needs attention.
 * The same logic as DrawDiscErrorScreen, which PollForResetOrDiscError
 * inlines; retail has the two as separate copies (routing this through the
 * helper changes its branch layout).
 */
void ShowDiscErrorMessage(s32 code) {
    int i;
    int msgType;

    switch (code == -1 ? g_dvdDriveStatusThreadState.lastStatus : code) {
    case DVD_STATE_COVER_OPEN:
        msgType = 0;
        break;
    case DVD_STATE_NO_DISK:
        msgType = 1;
        break;
    case DVD_STATE_WRONG_DISK:
        msgType = 2;
        break;
    case DVD_STATE_RETRY:
        msgType = 3;
        break;
    default:
        return;
    }

    g_frameStartRetraceCount = g_retraceCount;

    SetCopyClearParams(CLEAR_PARAM_ENABLE_COPY_CLEAR | CLEAR_PARAM_ENABLE_Z_UPDATE, 0, 1.0f);
    ResetRenderState();
    SetScreenRenderState();
    SetFontAtlas(0);

    for (i = 0; i < 5; i++) {
        char *line = g_sysMessageStringTable.rows[GetLanguage()][msgType][i];
        if (line) {
            DrawTextLine(0xb0, 0xd2 + i * 0x18, 0x12, line, -1);
        }
    }

    RestoreRenderState();
    FinishFrameCopy();
    SwapFrameBuffer();
}

/**
 * @note Address: 0x800AE5B0
 * @note Size: 0x4
 * @note Match: 100%
 *
 * Sibling of OnMovieDestroyed above (retail-contiguous, immediately
 * following it): another real no-op stub.
 */
void OnMoviePrepared(void) {
}

/**
 * @note Address: 0x800AE5AC
 * @note Size: 0x4
 * @note Match: 100%
 *
 * Real no-op stub, not an unclaimed function.
 */
void OnMovieDestroyed(void) {
}

/**
 * @note Address: 0x800AE4CC
 * @note Size: 0xE0
 * @note Match: 100%
 *
 * Background thread entry point started by StartDvdDriveStatusThread. Loops forever
 * on its own `command` field: 0 suspends itself (via OSSuspendThread -
 * resumed again by whatever sets `command`, not found in decompiled
 * code yet) and clears `busy`; 1 or 2 polls DVDGetDriveStatus() and
 * reacts to the result; any other value is ignored except 0x63, which
 * returns (thread exit). This is the real setter for
 * `g_frameUpdateSuspended` (MainLoop): DVD_STATE_NO_DISK/
 * COVER_OPEN/WRONG_DISK/RETRY/FATAL_ERROR (a real drive-attention
 * condition) sets it to 1 the first time the status changes to one of
 * those; DVD_STATE_END (drive normal) clears it back to 0 the first
 * time status returns to that. Every other status (BUSY/WAITING/
 * COVER_CLOSED/MOTOR_STOPPED/PAUSING/IGNORED/CANCELED) is a no-op poll.
 * This is exactly the mechanism MainLoop's own
 * ShowDiscErrorMessage(-1) call depends on.
 */
void *DvdDriveStatusThreadMain(DvdDriveStatusThreadState *state) {
    s32 status;

    for (;;) {
        switch (state->command) {
        case 0:
            OSSuspendThread(&state->osThread);
            state->busy = 0;
            break;
        case 1:
        case 2:
            status = DVDGetDriveStatus();
            switch (status) {
            case DVD_STATE_NO_DISK:
            case DVD_STATE_COVER_OPEN:
            case DVD_STATE_WRONG_DISK:
            case DVD_STATE_RETRY:
            case DVD_STATE_FATAL_ERROR:
                if (state->lastStatus != status) {
                    state->lastStatus = status;
                    g_frameUpdateSuspended = 1;
                }
                break;
            case DVD_STATE_END:
                if (state->lastStatus != DVD_STATE_END) {
                    state->lastStatus = DVD_STATE_END;
                    g_frameUpdateSuspended = 0;
                }
                state->busy = 0;
                break;
            default:
                break;
            }
            break;
        case 0x63:
            return NULL;
        default:
            break;
        }
    }
}

/**
 * @note Address: 0x800AE32C
 * @note Size: 0x1A0
 * @note Match: 100%
 *
 * Per-frame reset and disc check: on a released reset button (after it was
 * seen pressed) blanks the screen and resets the console unless a reset is
 * already being handled. Unless `dvdState` is 1, shows the disc-error
 * message for the current DVD state (the driver's own when `dvdState` is
 * -1): cover open, no disc, wrong disc or retry.
 */
void PollForResetOrDiscError(s32 dvdState)
{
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
    } else {
        if (OSGetResetButtonState()) {
            g_resetButtonPressed = TRUE;
        }
    }

    if (dvdState == 1) {
        return;
    }

    DrawDiscErrorScreen(dvdState);
    g_retraceCount = VIGetRetraceCount();
}

/**
 * @note Match: 100%
 */
void main(void)
{
    ClearStartupFlag(0);
    GameInit();
    DVDSetAutoFatalMessaging(1);
    SetDvdStreamStatusCallback(PollForResetOrDiscError);
    MainLoop();
    OSPanic("main.c", 46, "End of KeroKeroKingDX");
}
