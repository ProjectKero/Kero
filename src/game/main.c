#include <dolphin/types.h>
#include "game/MainLoop.h"
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <dolphin/vi.h>
#include "game/game.h"
#include "game/GameInit.h"
#include "game/GameSystem.h"
#include "game/GameSettings.h"
#include "game/GetLanguage.h"
#include "game/Message.h"
#include "game/RenderPipelineState.h"
#include "main.h"
#include "game/DvdDriveStatusThread.h"

void main(void)
{
    ClearStartupFlag(0);
    GameInit();
    DVDSetAutoFatalMessaging(1);
    SetDvdStreamStatusCallback(PollForResetOrDiscError);
    MainLoop();
    OSPanic("main.c", 46, "End of KeroKeroKingDX");
}

volatile BOOL g_resetInProgress;
BOOL g_resetButtonPressed;
static u32 unk_8029C054;
volatile BOOL g_resetHandled;
static u32 unk_8029C05C;

/* actual object is a 0x4328-byte DVD driver state block; only index[1] is
 * touched here (the active DVD_STATE_* code, dolphin/dvd.h) - not a
 * confirmed real SDK global (no match in pikmin2/tww/ac-decomp), so left
 * local rather than moved to dvd.h. */
extern u32 g_maybeDvdDriverState[];

/**
 * @note Address: 0x800AE32C
 * @note Size: 0x1A0
 * @note Match: 97.34% (fuzzy)
 *
 * Per-frame reset and disc check: on a released reset button (after it was
 * seen pressed) blanks the screen and resets the console unless a reset is
 * already being handled. Unless `dvdState` is 1, shows the disc-error
 * message for the current DVD state (the driver's own when `dvdState` is
 * -1): cover open, no disc, wrong disc or retry.
 */
void PollForResetOrDiscError(s32 dvdState)
{
    int msgType;
    s32 state;
    int i, id, counter;
    char* row;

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

    state = dvdState;
    if (state == -1) {
        state = g_maybeDvdDriverState[1];
    }
    switch (state) {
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
        goto skip_update;
    }

    g_frameStartRetraceCount = g_retraceCount;

    SetCopyClearParams(CLEAR_PARAM_ENABLE_COPY_CLEAR | CLEAR_PARAM_ENABLE_Z_UPDATE, 1.0f, 0);
    ResetRenderState();
    SetTextRenderState();
    SetFontAtlas(0);

    row = (char*) &g_sysMessageStringTable + msgType * 0x14;

    for (i = 0, counter = 0, id = 0xd2; i < 5; i++) {
        int language = GetLanguage();
        char* line = *(char**) (row + language * 0x64 + counter);
        if (line) {
            DrawTextLine(0xb0, id, 0x12, line, -1);
        }
        id += 0x18;
        counter += 4;
    }

    RestoreRenderState();
    FinishFrameCopy();
    SwapFrameBuffer();

skip_update:
    g_retraceCount = VIGetRetraceCount();
}

extern s32 g_frameUpdateSuspended;

/**
 * @note Address: 0x800AE4CC
 * @note Size: 0xE0
 * @note Match: 100% (fuzzy)
 *
 * Background thread entry point started by StartDvdDriveStatusThread. Loops forever
 * on its own `command` field: 0 suspends itself (via OSSuspendThread -
 * resumed again by whatever sets `command`, not found in decompiled
 * code yet) and clears `busy`; 1 or 2 polls DVDGetDriveStatus() and
 * reacts to the result; any other value is ignored except 0x63, which
 * returns (thread exit). This is the real setter for
 * `g_frameUpdateSuspended` (game/MainLoop.c): DVD_STATE_NO_DISK/
 * COVER_OPEN/WRONG_DISK/RETRY/FATAL_ERROR (a real drive-attention
 * condition) sets it to 1 the first time the status changes to one of
 * those; DVD_STATE_END (drive normal) clears it back to 0 the first
 * time status returns to that. Every other status (BUSY/WAITING/
 * COVER_CLOSED/MOTOR_STOPPED/PAUSING/IGNORED/CANCELED) is a no-op poll.
 * This is exactly the mechanism MainLoop.c's own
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
 * @note Address: 0x800AE5AC
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * Real no-op stub, not an unclaimed function.
 */
void Nop_800AE5AC(void) {
}

/**
 * @note Address: 0x800AE5B0
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * Sibling of Nop_800AE5AC above (retail-contiguous, immediately
 * following it): another real no-op stub.
 */
void Nop_800AE5B0(void) {
}

/* actual object is a 0x4328-byte DVD driver state block; only index[1] is
 * touched here (the active DVD_STATE_* code, dolphin/dvd.h) - not a
 * confirmed real SDK global (no match in pikmin2/tww/ac-decomp), so left
 * local rather than moved to dvd.h. */


/**
 * @note Address: 0x800AE5B4
 * @note Size: 0x12C
 * @note Match: 98.84% (fuzzy)
 *
 * Real logic near-identical to PollForResetOrDiscError's own disc-error-
 * message drawing block (same -1 sentinel reload, same DVD_STATE_* ->
 * msgType mapping, same 5-line draw loop) but a real standalone function
 * called directly from MainLoop/GameBoot's reset-in-progress path, not via
 * the SetDvdStreamStatusCallback hook - confirmed via disasm, not just
 * size/shape similarity. Real name unconfirmed.
 *
 * Was missing the `g_frameStartRetraceCount = g_retraceCount;` line
 * PollForResetOrDiscError's own copy of this block has (a real bug, not
 * a scheduling tie - confirmed via retail's relocation table showing a
 * g_frameStartRetraceCount store right after the g_retraceCount load,
 * absent from this compile entirely); adding it dropped the gap from
 * 119 to 91 raw_bytes_match diffs. */
void ShowDiscErrorMessage(s32 code) {
    int msgType;
    int i, id, counter;
    char* row;

    switch (code == -1 ? g_maybeDvdDriverState[1] : code) {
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

    SetCopyClearParams(CLEAR_PARAM_ENABLE_COPY_CLEAR | CLEAR_PARAM_ENABLE_Z_UPDATE, 1.0f, 0);
    ResetRenderState();
    SetTextRenderState();
    SetFontAtlas(0);

    row = (char*) &g_sysMessageStringTable + msgType * 0x14;

    for (i = 0, counter = 0, id = 0xd2; i < 5; i++) {
        int language = GetLanguage();
        char* line = *(char**) (row + language * 0x64 + counter);
        if (line) {
            DrawTextLine(0xb0, id, 0x12, line, -1);
        }
        id += 0x18;
        counter += 4;
    }

    RestoreRenderState();
    FinishFrameCopy();
    SwapFrameBuffer();
}
