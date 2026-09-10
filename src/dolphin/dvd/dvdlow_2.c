#include <dolphin/types.h>
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/dvd.h>
#include <dolphin/dvd/dvdlow.h>
#include <dolphin/hw_regs.h>

/* Same Callback/WaitingCoverClose globals dvdlow.c's own DVDLowWaitCoverClose
 * uses - real storage lives there, referenced here via extern (matches this
 * subsystem's established per-file `extern` convention). */
extern DVDLowCallback Callback;
extern u32 WaitingCoverClose;

/**
 * @note Address: 0x800D7E0C
 * @note Size: 0x1C
 *
 * Confirmed real name/behavior via m2c against pikmin2's real dvdlow.c
 * DVDLowClearCallback (WEAKFUNC there, exact 0x1C-byte size match): clears
 * the DI cover-interrupt-mask register, snapshots and clears the pending
 * low-level callback, and clears the wait-for-cover-close flag - returns
 * the previous callback. Address-contiguous with this file's own
 * __DVDLowSetWAType immediately below (0x800D7E0C+0x1C == 0x800D7E28) and
 * with dvdlow.c's own DVDLowBreak immediately above (dvd/sweep's own
 * sweep_800D7DF8.c) - extended backward into this file rather than a new
 * sibling, same pattern as dvd.c's own stateCoverClosed.
 */
DVDLowCallback DVDLowClearCallback(void) {
    DVDLowCallback old;

    __DIRegs[1] = 0;
    old = Callback;
    Callback = NULL;
    WaitingCoverClose = FALSE;
    return old;
}

/* left extern (not claimed via splits.txt) - matching the same link-order
 * cycle risk as CommandList/NextCommandNumber in dvdlow_1.c, not tested
 * further since the safe fallback is well-established at this point. */
extern u32 WorkAroundType;
extern u32 WorkAroundSeekLocation;

void __DVDLowSetWAType(u32 type, u32 location) {
    BOOL enabled;
    enabled = OSDisableInterrupts();
    WorkAroundType = type;
    WorkAroundSeekLocation = location;
    OSRestoreInterrupts(enabled);
}
