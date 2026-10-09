#include <dolphin/types.h>
#include <dolphin/os.h>
#include "game/DvdDriveStatusThread.h"
#include "game/main.h"
#include "game/StartDvdDriveStatusThread.h"
#include "game/DolphinRuntimeState.h"

/**
 * @note Address: 0x800AE6E0
 * @note Size: 0x74
 * @note Match: 100% (fuzzy)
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
