#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>
#include <TRK_MINNOW_DOLPHIN/trkenum.h>
#include <TRK_MINNOW_DOLPHIN/nubevent.h>
#include <TRK_MINNOW_DOLPHIN/FileSupportRequests.h>

/* gTRKCPUState: real global, size 0x430, SEPARATE from gTRKState (0xA4,
 * different address - confirmed via symbols.txt: gTRKState@0x8026D27C ends
 * exactly where gTRKCPUState@0x8026D320 begins). Reusing TRKState's shape
 * here since this function only touches the first 0x84 bytes (gpr[]/lr),
 * which match TRKState's own layout exactly at the same offsets (0xC/0x10/
 * 0x14/0x18/0x80, confirmed via m2c/real disasm) - gTRKCPUState's full real
 * type (likely a union of register-set views, given pikmin2's
 * `.Default.GPR[]` access) is not otherwise landed/typed yet. */
extern TRKState gTRKCPUState;

/**
 * @note Address: 0x800F5784
 * @note Size: 0x208
 * @note Match: 100% (fuzzy)
 *
 * Dispatches a file-support command (read/write/open/close/position,
 * read from gTRKCPUState.gpr[3]) to the matching Handle*FileSupportRequest/
 * TRKSuppAccessFile helper using the following GPRs as arguments, writes
 * the resulting io status back to gTRKCPUState.gpr[3] (and, for
 * position/read, the updated position/flushes the destination cache),
 * then advances gTRKCPUState.lr past the trapping instruction. Posts a
 * TRKEvent instead if the command isn't one of the 5 recognized ones.
 */
DSError TRKTargetSupportRequest(void) {
    DSError error;
    u32 position;
    u32 *length;
    MessageCommandID commandId;
    TRKEvent event;
    u8 ioResult;

    commandId = (u8) gTRKCPUState.gpr[3];
    if ((u32) commandId != DSMSG_ReadFile && (u32) commandId != DSMSG_WriteFile && (u32) commandId != DSMSG_OpenFile &&
        (u32) commandId != DSMSG_CloseFile && (u32) commandId != DSMSG_PositionFile) {
        TRKConstructEvent(&event, 4);
        TRKPostEvent(&event);
        return DS_NoError;
    } else if ((u32) commandId == DSMSG_OpenFile) {
        error = HandleOpenFileSupportRequest((const char *) gTRKCPUState.gpr[4], (u8) gTRKCPUState.gpr[5], (u32 *) gTRKCPUState.gpr[6], &ioResult);

        if (ioResult == DS_IONoError && error != DS_NoError) {
            ioResult = DS_IOError;
        }

        gTRKCPUState.gpr[3] = ioResult;
    } else if ((u32) commandId == DSMSG_CloseFile) {
        error = HandleCloseFileSupportRequest(gTRKCPUState.gpr[4], &ioResult);

        if (ioResult == DS_IONoError && error != DS_NoError) {
            ioResult = DS_IOError;
        }

        gTRKCPUState.gpr[3] = ioResult;
    } else if ((u32) commandId == DSMSG_PositionFile) {
        position = *(u32 *) gTRKCPUState.gpr[5];
        error = HandlePositionFileSupportRequest(gTRKCPUState.gpr[4], &position, (u8) gTRKCPUState.gpr[6], &ioResult);

        if (ioResult == DS_IONoError && error != DS_NoError) {
            ioResult = DS_IOError;
        }

        gTRKCPUState.gpr[3] = ioResult;
        *(u32 *) gTRKCPUState.gpr[5] = position;
    } else {
        /* the `length = ...` assignment MUST be inline as this 3rd call
         * argument, not a separate statement before the call - retail's
         * real compile evaluates GPR[4] (arg 1) before GPR[5] (this
         * arg), and only an inline assignment-expression here (not a
         * preceding `length = ...;` statement, which schedules its own
         * load wherever a plain earlier statement naturally lands)
         * reproduces that real argument-evaluation order byte-exactly. */
        error = TRKSuppAccessFile((u8) gTRKCPUState.gpr[4], (u8 *) gTRKCPUState.gpr[6], length = (u32 *) gTRKCPUState.gpr[5], &ioResult, TRUE, commandId == DSMSG_ReadFile);

        if (ioResult == DS_IONoError && error != DS_NoError) {
            ioResult = DS_IOError;
        }

        gTRKCPUState.gpr[3] = ioResult;

        if ((u32) commandId == DSMSG_ReadFile) {
            TRK_flush_cache(gTRKCPUState.gpr[6], *length);
        }
    }

    gTRKCPUState.lr += 4;
    return error;
}
