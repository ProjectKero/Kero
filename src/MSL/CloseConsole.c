#include <dolphin/types.h>
#include <MSL/uart_console_io.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

extern s32 MaybeGetTrkDispatchWord(void); /* game/SetTrkDispatchWord.c - real IsTRKConnected getter */

/**
 * __close_console (was fn_800F73F8) - the MSL C runtime's `close` handler
 * for the UART/TRK debug console device, sibling of MSL/uart_console_io.c's
 * __write_console (see that file's own comment: this address was already
 * identified there as __close_console by data cross-reference against the
 * __files[] table's `close` function-pointer slot, +0x44 of each of the 3
 * stdin/stdout/stderr entries - just not independently landed until now).
 * Not address-contiguous with uart_console_io.c's own claimed range, own
 * file. Real logic: issues TRKCloseFile(DSMSG_CloseFile, handle) - a real
 * TRK protocol call this target's SDK build never implements (see
 * TRK_MINNOW_DOLPHIN/Portable/targimpl_6.c's own comment on TRKCloseFile,
 * and include/TRK_MINNOW_DOLPHIN/trk.h's own comment on the whole
 * TRKAccessFile/TRKOpenFile/TRKCloseFile/TRKPositionFile family - real
 * names/shapes confirmed via ac-decomp's own targsupp.s, byte-identical
 * unconditional-trap bodies in the same source order) - and classifies the
 * result byte, matching the shape of ac-decomp's real
 * TRK_MINNOW_DOLPHIN/mslsupp.c __access_file (GetTRKConnected check, trap
 * call, switch on result byte).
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
