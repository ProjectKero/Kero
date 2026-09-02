#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

void TRKNubWelcome(void) {
    TRK_board_display("MetroTRK for GAMECUBE v2.6");
}

DSError TRKTerminateNub(void) {
    TRKTerminateSerialHandler();
    return DS_NoError;
}

extern void usr_put_initialize(void);
extern DSError TRKInitializeIntDrivenUART(u32 baud, u32 clk, u32 pin, void *r5);
extern BOOL gTRKBigEndian;

/* TRKInitializeEndian (pikmin2, Address: N/A) has no real address of its own
 * - retail's -O4/-inline auto fully inlines it here, confirmed via disasm
 * before writing this (kept as its own function, matching pikmin2's source,
 * same "inline auto folds a single-caller static/N-A function without
 * changing codegen vs. manually flattening it" finding as InitMetroTRK). */
BOOL TRKInitializeEndian(void) {
    u8 bendian[4];
    BOOL result = FALSE;
    gTRKBigEndian = TRUE;

    bendian[0] = 0x12;
    bendian[1] = 0x34;
    bendian[2] = 0x56;
    bendian[3] = 0x78;

    if (*(u32 *)bendian == 0x12345678) {
        gTRKBigEndian = TRUE;
    } else if (*(u32 *)bendian == 0x78563412) {
        gTRKBigEndian = FALSE;
    } else {
        result = TRUE;
    }
    return result;
}

/* real Kero disasm confirms MWTRACE and InitializeProgramEndTrap (both
 * debug-only in the reference decomp) are absent here - not called at all,
 * not just no-op macros; retail's compiled code has no trace of either.
 * Also a real (not just codegen) divergence from pikmin2's source order:
 * retail calls the UART-init block right after TRKInitializeDispatcher,
 * BEFORE TRKInitializeSerialHandler/TRKInitializeTarget, not after them -
 * confirmed via the relocation order in retail's own compiled object,
 * not assumed from the reference decomp's literal statement order.
 *
 * gTRKBigEndian's small-vs-far addressing gap is fixed via this file's
 * -sdata 0/-sdata2 0 extra_cflags (configure.py) - it's genuinely too far
 * (~0x38 KB) from both SDA bases for sda21 addressing to be valid at all.
 * Remaining gap is a real, isolated register-allocation/spill-scheduling
 * tie (retail interleaves the r31 spill-save with `result`'s first write,
 * freeing r31 a few instructions earlier than our compile does, which
 * needs a temporary register in the interim) - every instruction past the
 * merge point is byte-identical. Not source-fixable: tried 17 manual
 * variants and ~11,500 permuter iterations, no valid improvement found. */
DSError TRKInitializeNub(void) {
    DSError ret;
    DSError uartErr;

    ret = TRKInitializeEndian();

    if (ret == DS_NoError) {
        usr_put_initialize();
    }
    if (ret == DS_NoError) {
        ret = TRKInitializeEventQueue();
    }
    if (ret == DS_NoError) {
        ret = TRKInitializeMessageBuffers();
    }
    if (ret == DS_NoError) {
        ret = TRKInitializeDispatcher();
    }
    if (ret == DS_NoError) {
        uartErr = TRKInitializeIntDrivenUART(0x0000e100, 1, 0, &gTRKInputPendingPtr);
        TRKTargetSetInputPendingPtr(gTRKInputPendingPtr);
        if (uartErr != DS_NoError) {
            ret = uartErr;
        }
    }
    if (ret == DS_NoError) {
        ret = TRKInitializeSerialHandler();
    }
    if (ret == DS_NoError) {
        ret = TRKInitializeTarget();
    }
    return ret;
}
