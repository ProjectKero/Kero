#include <dolphin/types.h>
#include <dolphin/os.h>
#include "game/DvdDriveStatusThread.h"
#include "game/main.h"
#include "game/StartDvdDriveStatusThread.h"

/* Real backing storage is g_maybeDvdDriverState (u32[0x10CA] = 0x4328
 * bytes), declared as a raw array elsewhere since only this file and
 * game/DvdDriveStatusThread.c/game/DiscErrorMessage.c reference it, and
 * the bulk of it (everything past the DvdDriveStatusThreadState header)
 * is real stack memory for the thread this function starts, not
 * structured data. */
extern u32 g_maybeDvdDriverState[];

/**
 * @note Address: 0x800AE6E0
 * @note Size: 0x74
 * @note Match: 100% (fuzzy)
 *
 * Starts DvdDriveStatusThreadMain (game/DvdDriveStatusThread.c) as a
 * background thread: g_maybeDvdDriverState's own +0x10 bytes are the
 * OSThread control block, the array's own base is the
 * DvdDriveStatusThreadState the thread reads/writes, and its own
 * +0x4328 offset is the base of a 0x4000-byte stack (the array's
 * declared 0x4328-byte size exactly matches this stack-base offset -
 * the whole rest of the array beyond the state header is real stack
 * memory). Sets the thread's own `command` field to 1 (start polling
 * DVDGetDriveStatus - see DvdDriveStatusThreadMain's own comment)
 * before creating the thread. Sole caller: MainLoop.c.
 */
s32 StartDvdDriveStatusThread(void) {
    DvdDriveStatusThreadState *state = (DvdDriveStatusThreadState *) g_maybeDvdDriverState;

    state->command = 1;
    if (OSCreateThread(&state->osThread, (void *(*)(void *)) DvdDriveStatusThreadMain, state, (u8 *) state + 0x4328, 0x4000, 0x1E, 1)) {
        OSResumeThread(&state->osThread);
        return 1;
    }
    return 0;
}
