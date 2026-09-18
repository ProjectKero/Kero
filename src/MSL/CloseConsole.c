#include <dolphin/types.h>
#include <MSL/uart_console_io.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>
#include "game/MaybeGetTrkDispatchWord.h"

/* game/SetTrkDispatchWord.c - real IsTRKConnected getter */

/**
 * @note Address: 0x800F73F8
 * @note Size: 0x84
 * @note Match: 100% (fuzzy)
 *
 * The MSL C runtime's `close` handler for the UART/TRK debug console
 * device. Returns 1 immediately if not TRK-connected; otherwise issues
 * TRKCloseFile(DSMSG_CloseFile, handle) and classifies the result byte
 * (0/2 pass through, everything else including 1 becomes 1).
 */
s32 __close_console(s32 handle) {
    u8 result;

    if (MaybeGetTrkDispatchWord() == 0) {
        return 1;
    }

    result = (u8) TRKCloseFile(DSMSG_CloseFile, handle);
    switch (result) {
    case 0:
        return 0;
    case 2:
        return 2;
    case 1:
    default:
        return 1;
    }
}
