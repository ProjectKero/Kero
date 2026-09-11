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
 *
 * Ported from ac-decomp's real source (targimpl.c), the correct reference
 * for this whole cluster (see this project's TRK_MINNOW_DOLPHIN cluster
 * notes) - pikmin2 ships an older/minimal MetroTRK build. gTRKCPUState.
 * Default.GPR[3..6] map to gTRKCPUState.gpr[3..6] and PC to
 * gTRKCPUState.lr - a real, separate global from gTRKState (see its
 * extern declaration above), confirmed via m2c cross-check (offsets
 * 0xC/0x10/0x14/0x18/0x80 in the real disasm). `commandId`'s real type
 * is `MessageCommandID` (assigned via an explicit `(u8)` truncation),
 * compared via `(u32) commandId == ...` at every site, NOT a bare `u8`
 * compared directly - this exact type+cast shape (matching ac-decomp,
 * not pikmin2) is what closes the r27-vs-r28 register-numbering swap
 * documented below. HandleOpenFileSupportRequest/HandleCloseFileSupportRequest/HandlePositionFileSupportRequest/TRKSuppAccessFile are not
 * independently decompiled - referenced by address only per this
 * project's convention for functions outside the current worklist scope.
 *
 * CLOSED 2026-09-05: true 100% (raw_bytes_match confirmed, full DOL link
 * verified). The final 4-raw-diff gap was a call-argument evaluation-
 * order tie in the TRKSuppAccessFile branch below - see that call's own
 * comment for the fix (an inline assignment-expression as the 3rd
 * argument, not a separate statement before the call).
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
