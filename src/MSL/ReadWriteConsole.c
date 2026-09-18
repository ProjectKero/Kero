#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>
#include <TRK_MINNOW_DOLPHIN/trkenum.h>
#include "game/MaybeGetTrkDispatchWord.h"

/* Real MSL runtime functions (sibling of MSL/CloseConsole.c's
 * __close_console/MSL/uart_console_io.c's __write_console - see those
 * files' own comments), landed against ac-decomp's real source
 * (TRK_MINNOW_DOLPHIN/mslsupp.c). __access_file/__read_file/__write_file
 * are all real "Address: N/A" functions in ac-decomp's own source (fully
 * inlined at their sole call sites, no standalone retail symbol exists
 * for any of them - confirmed via this file's own size: 0xBC each,
 * consistent with __access_file's full body folded in rather than a
 * thin 2-line forward). GetTRKConnected/SetTRKConnected are ac-decomp's
 * own real names for the same MaybeIsTRKConnected flag Kero's
 * game/SetTrkDispatchWord.c already exposes as MaybeGetTrkDispatchWord/
 * MaybeSetTrkDispatchWord (still Maybe-prefixed placeholders, pending a
 * future rename pass). */

/**
 * @note Address: 0x800F747C
 * @note Size: 0xBC
 * @note Match: 100% (fuzzy)
 *
 * Own file - sandwiched exactly between MSL/CloseConsole.c and
 * Runtime.PPCEABI.H/__va_arg.c (contiguous with both).
 */
DSIOResult __TRK_write_console(u32 handle, u8 *buffer, u32 *count, void *ref_con) {
    u32 countTemp;
    u32 r0;

    if (GetUseSerialIO() == 0) {
        return DS_IOError;
    }

    if (MaybeGetTrkDispatchWord() == DS_NoError) {
        return DS_IOError;
    }

    countTemp = *count;
    r0 = TRKAccessFile(DSMSG_WriteFile, DS_Stdout, &countTemp, buffer);
    *count = countTemp;

    switch ((u8) r0) {
    case DS_IONoError:
        return DS_IONoError;
    case DS_IOEOF:
        return DS_IOEOF;
    }

    return DS_IOError;
}

/**
 * @note Address: 0x800F7538
 * @note Size: 0xBC
 * @note Match: 100% (fuzzy)
 *
 * Appended, exactly contiguous with __TRK_write_console above.
 */
DSIOResult __read_console(u32 handle, u8 *buffer, u32 *count, void *ref_con) {
    u32 countTemp;
    u32 r0;

    if (GetUseSerialIO() == 0) {
        return DS_IOError;
    }

    if (MaybeGetTrkDispatchWord() == DS_NoError) {
        return DS_IOError;
    }

    countTemp = *count;
    r0 = TRKAccessFile(DSMSG_ReadFile, DS_Stdin, &countTemp, buffer);
    *count = countTemp;

    switch ((u8) r0) {
    case DS_IONoError:
        return DS_IONoError;
    case DS_IOEOF:
        return DS_IOEOF;
    }

    return DS_IOError;
}
