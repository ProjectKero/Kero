#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>
#include <TRK_MINNOW_DOLPHIN/trkenum.h>
#include <TRK_MINNOW_DOLPHIN/nubevent.h>

/* gTRKCPUState: real global, size 0x430, SEPARATE from gTRKState (0xA4,
 * different address - confirmed via symbols.txt: gTRKState@0x8026D27C ends
 * exactly where gTRKCPUState@0x8026D320 begins). Reusing TRKState's shape
 * here since this function only touches the first 0x84 bytes (gpr[]/lr),
 * which match TRKState's own layout exactly at the same offsets (0xC/0x10/
 * 0x14/0x18/0x80, confirmed via m2c/real disasm) - gTRKCPUState's full real
 * type (likely a union of register-set views, given pikmin2's
 * `.Default.GPR[]` access) is not otherwise landed/typed yet. */
extern TRKState gTRKCPUState;

extern DSError fn_800F495C(u32 fd, u8 mode, s32 arg2, u8 *ioResult);   /* HandleOpenFileSupportRequest */
extern DSError fn_800F483C(u32 fd, u8 *ioResult);                     /* HandleCloseFileSupportRequest */
extern DSError fn_800F46AC(u32 fd, u32 *offset, u8 whence, u8 *ioResult); /* HandlePositionFileSupportRequest */
extern DSError fn_800F4CA8(u8 fd, u8 *buffer, u32 *length, u8 *ioResult, BOOL exists, BOOL isRead); /* TRKSuppAccessFile */

/**
 * @note Address: 0x800F5784
 * @note Size: 0x208
 *
 * Ported from pikmin2's real source (targimpl.c). gTRKCPUState.Default.
 * GPR[3..6] map to gTRKCPUState.gpr[3..6] and PC to gTRKCPUState.lr - a
 * real, separate global from gTRKState (see its extern declaration above),
 * confirmed via m2c cross-check (offsets 0xC/0x10/0x14/0x18/0x80 in the
 * real disasm). fn_800F495C/
 * fn_800F483C/fn_800F46AC/fn_800F4CA8 (HandleOpenFileSupportRequest/
 * HandleCloseFileSupportRequest/HandlePositionFileSupportRequest/
 * TRKSuppAccessFile) are not independently decompiled - referenced by
 * address only per this project's convention for functions outside the
 * current worklist scope.
 */
DSError TRKTargetSupportRequest(void) {
    u8 ioResult;
    u32 *length;
    DSError error;
    u32 position;
    TRKEvent event;
    u8 commandId = (u8) gTRKCPUState.gpr[3];

    if (commandId != DSMSG_ReadFile && commandId != DSMSG_WriteFile && commandId != DSMSG_OpenFile &&
        commandId != DSMSG_CloseFile && commandId != DSMSG_PositionFile) {
        TRKConstructEvent(&event, 4);
        TRKPostEvent(&event);
        return DS_NoError;
    } else if (commandId == DSMSG_OpenFile) {
        error = fn_800F495C(gTRKCPUState.gpr[4], (u8) gTRKCPUState.gpr[5], gTRKCPUState.gpr[6], &ioResult);

        if (ioResult == DS_IONoError && error != DS_NoError) {
            ioResult = DS_IOError;
        }

        gTRKCPUState.gpr[3] = ioResult;
    } else if (commandId == DSMSG_CloseFile) {
        error = fn_800F483C(gTRKCPUState.gpr[4], &ioResult);

        if (ioResult == DS_IONoError && error != DS_NoError) {
            ioResult = DS_IOError;
        }

        gTRKCPUState.gpr[3] = ioResult;
    } else if (commandId == DSMSG_PositionFile) {
        position = *(u32 *) gTRKCPUState.gpr[5];
        error = fn_800F46AC(gTRKCPUState.gpr[4], &position, (u8) gTRKCPUState.gpr[6], &ioResult);

        if (ioResult == DS_IONoError && error != DS_NoError) {
            ioResult = DS_IOError;
        }

        gTRKCPUState.gpr[3] = ioResult;
        *(u32 *) gTRKCPUState.gpr[5] = position;
    } else {
        length = (u32 *) gTRKCPUState.gpr[5];
        error = fn_800F4CA8((u8) gTRKCPUState.gpr[4], (u8 *) gTRKCPUState.gpr[6], length, &ioResult, TRUE, commandId == DSMSG_ReadFile);

        if (ioResult == DS_IONoError && error != DS_NoError) {
            ioResult = DS_IOError;
        }

        gTRKCPUState.gpr[3] = ioResult;

        if (commandId == DSMSG_ReadFile) {
            TRK_flush_cache(gTRKCPUState.gpr[6], *length);
        }
    }

    gTRKCPUState.lr += 4;
    return error;
}
