#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/os/OSAlarm.h>
#include <dolphin/os/OSTime.h>
#include <dolphin/dvd.h>
#include <dolphin/dvd/dvdlow.h>
#include <dolphin/hw_regs.h>
#include <dolphin/dvd/dvdstate.h>

extern u32 StopAtNextInt;
extern DVDLowCallback Callback;
extern u32 WaitingCoverClose;
extern OSAlarm AlarmForTimeout;

/* SetTimeoutAlarm (pikmin2, Address: N/A) has no real address of its own -
 * retail's -O4/-inline auto fully inlines it at every call site, matching
 * the InitMetroTRK/TRKInitializeEndian pattern elsewhere in this project.
 * Defined here (before its first use) rather than only forward-declared
 * so MWCC's own inliner can see the body at DVDLowSeek's call site below -
 * a plain prototype-only forward declaration left DVDLowSeek's own call
 * un-inlined (a real `bl SetTimeoutAlarm` retail doesn't have). */
static void SetTimeoutAlarm(OSTime timeout) {
    OSCreateAlarm(&AlarmForTimeout);
    OSSetAlarm(&AlarmForTimeout, timeout, AlarmHandlerForTimeout);
}

/**
 * @note Address: 0x800D7864
 * @note Size: 0x94
 *
 * Real verbatim port of pikmin2's own dvdlow.c DVDLowSeek (same address-
 * contiguous placement, right before DVDLowWaitCoverClose below, and same
 * exact 0x94 size). Previously-unclaimed gap, already real-named via
 * symbols.txt.
 */
BOOL DVDLowSeek(u32 offset, DVDLowCallback callback) {
    StopAtNextInt = FALSE;
    Callback = callback;
    __DIRegs[2] = 0xab000000;
    __DIRegs[3] = offset / 4;
    __DIRegs[7] = 1;
    SetTimeoutAlarm(OSSecondsToTicks(10));
    return TRUE;
}

/**
 * @note Address: 0x800D78F8
 * @note Size: 0x2C
 *
 * Real logic 100% (4 assignments + return, ported verbatim). Retail
 * computes the WaitingCoverClose=TRUE and StopAtNextInt=FALSE constants
 * both into r0 (sequential reuse, one store between them); this compile
 * computes them into r4/r0 (both live before either store) - confirmed
 * pure register-scheduling tie via 20 manual source variants and two
 * decomp-permuter runs (~20000 iterations, base score 80 throughout,
 * never improved), not chased further.
 *
 * NonMatching (4/11 raw_bytes_match words differ, real gap per above).
 * CORRECTED 2026-09-04: dolphin/dvd/dvdlow.c's own Object() was found
 * wrongly marked Matching despite this function's own gap being
 * documented right here the whole time - reclassified to NonMatching so
 * the real retail passthrough covers this function again (every other
 * function in the file is still a genuine byte-identical match).
 *
 * RECHECKED 2026-09-10: 2 more statement-order variants tried (DIRegs[1]
 * write moved between WaitingCoverClose/StopAtNextInt stores; WaitingCoverClose
 * write moved before Callback write) - both regressed to more real diffs (7)
 * or left the count unchanged (4); reverted to the version below. Still a
 * confirmed scheduler tie-break, not chased further.
 */
BOOL DVDLowWaitCoverClose(DVDLowCallback callback) {
    Callback = callback;
    WaitingCoverClose = TRUE;
    StopAtNextInt = FALSE;
    __DIRegs[1] = 2;
    return TRUE;
}

/* Confirmed via m2c against pikmin2's real dvdlow.c DVDLowReadDiskID -
 * identical DI-register writes (cmd 0xa8000040, offset 0, diskID ptr/len at
 * DIRegs[4..6], DIRegs[7]=3) and identical size (0xA4). Address-contiguous
 * with DVDLowStopMotor immediately below (fn_800D7924..0x800D79C8), so
 * folded into this same file/Object() rather than a new sibling. */
BOOL DVDLowReadDiskID(DVDDiskID *diskID, DVDLowCallback callback) {
    StopAtNextInt = FALSE;
    Callback = callback;
    __DIRegs[2] = 0xa8000040;
    __DIRegs[3] = 0;
    __DIRegs[4] = sizeof(DVDDiskID);
    __DIRegs[5] = (u32)diskID;
    __DIRegs[6] = sizeof(DVDDiskID);
    __DIRegs[7] = 3;
    SetTimeoutAlarm(OSSecondsToTicks(10));
    return TRUE;
}

BOOL DVDLowStopMotor(DVDLowCallback callback) {
    StopAtNextInt = FALSE;
    Callback = callback;
    __DIRegs[2] = 0xe3000000;
    __DIRegs[7] = 1;
    SetTimeoutAlarm(OSSecondsToTicks(10));
    return TRUE;
}

/* Confirmed via m2c against pikmin2's real dvdlow.c DVDLowRequestError -
 * identical DI-register write sequence (DIRegs[2]=0xe0000000, DIRegs[7]=1)
 * and identical size (0x8C). */
BOOL DVDLowRequestError(DVDLowCallback callback) {
    StopAtNextInt = FALSE;
    Callback = callback;
    __DIRegs[2] = 0xe0000000;
    __DIRegs[7] = 1;
    SetTimeoutAlarm(OSSecondsToTicks(10));
    return TRUE;
}

/* Confirmed via disasm against pikmin2's real dvdlow.c DVDLowInquiry -
 * identical DI-register writes (cmd 0x12000000, info ptr/len at
 * DIRegs[4..6], DIRegs[7]=3) and identical size (0x9C). */
BOOL DVDLowInquiry(DVDDriveInfo *info, DVDLowCallback callback) {
    StopAtNextInt = FALSE;
    Callback = callback;
    __DIRegs[2] = 0x12000000;
    __DIRegs[4] = sizeof(DVDDriveInfo);
    __DIRegs[5] = (u32)info;
    __DIRegs[6] = sizeof(DVDDriveInfo);
    __DIRegs[7] = 3;
    SetTimeoutAlarm(OSSecondsToTicks(10));
    return TRUE;
}

/* Confirmed via disasm against pikmin2's real dvdlow.c DVDLowAudioStream -
 * identical DI-register writes (subcmd|0xe1000000, offset>>2, length,
 * DIRegs[7]=1) and identical size (0x98). */
BOOL DVDLowAudioStream(u32 subcmd, u32 length, u32 offset, DVDLowCallback callback) {
    StopAtNextInt = FALSE;
    Callback = callback;
    __DIRegs[2] = subcmd | 0xe1000000;
    __DIRegs[3] = offset >> 2;
    __DIRegs[4] = length;
    __DIRegs[7] = 1;
    SetTimeoutAlarm(OSSecondsToTicks(10));
    return TRUE;
}

/* Confirmed via disasm against pikmin2's real dvdlow.c
 * DVDLowRequestAudioStatus - identical DI-register writes
 * (subcmd|0xe2000000, DIRegs[7]=1) and identical size (0x8C). */
BOOL DVDLowRequestAudioStatus(u32 subcmd, DVDLowCallback callback) {
    StopAtNextInt = FALSE;
    Callback = callback;
    __DIRegs[2] = subcmd | 0xe2000000;
    __DIRegs[7] = 1;
    SetTimeoutAlarm(OSSecondsToTicks(10));
    return TRUE;
}

/* Confirmed via disasm against pikmin2's real dvdlow.c
 * DVDLowAudioBufferConfig - identical DI-register write
 * (0xe4000000 | (enable ? 0x10000 : 0) | size, DIRegs[7]=1) and identical
 * size (0x9C). Together with the other 4 functions above, this exactly
 * fills the former 0x2E8-byte unclaimed gap between DVDLowStopMotor and
 * DVDLowReset below - a clean whole-gap match, no leftover bytes. */
BOOL DVDLowAudioBufferConfig(BOOL enable, u32 size, DVDLowCallback callback) {
    StopAtNextInt = FALSE;
    Callback = callback;
    __DIRegs[2] = 0xe4000000 | (enable != 0 ? 0x10000 : 0) | size;
    __DIRegs[7] = 1;
    SetTimeoutAlarm(OSSecondsToTicks(10));
    return TRUE;
}

/* Real storage for these two - this file's .sbss claim in splits.txt covers
 * their exact address range (0x8029C2B8-0x8029C2C4). dvdlow_6.c references
 * them via its own `extern` declarations. */
volatile OSTime LastResetEnd;
vu32 ResetOccurred;

/**
 * @note Address: 0x800D7D3C
 * @note Size: 0xBC
 *
 * True 100% (raw_bytes_match). Real logic verbatim matches pikmin2,
 * confirmed via disasm before writing (including the compile-time-folded
 * OSMicrosecondsToTicks(12) constant and the 64-bit OSTime subtraction
 * codegen). __PIRegs[9]'s bits aren't named in either reference decomp
 * (pikmin2 uses the bare index too).
 */
void DVDLowReset(void) {
    u32 reg;
    OSTime resetStart;

    __DIRegs[1] = 2;
    reg = __PIRegs[9];
    __PIRegs[9] = (reg & ~4) | 1;

    resetStart = __OSGetSystemTime();
    while ((__OSGetSystemTime() - resetStart) < OSMicrosecondsToTicks(12))
        ;

    __PIRegs[9] = reg | 5;
    ResetOccurred = TRUE;
    LastResetEnd = __OSGetSystemTime();
}
