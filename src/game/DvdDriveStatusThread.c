#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include "game/DvdDriveStatusThread.h"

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
 * MaybeShowDiscErrorMessage(-1) call depends on.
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
