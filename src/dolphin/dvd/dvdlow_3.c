#include <dolphin/types.h>
#include <dolphin/dvd/dvdlow.h>

extern u32 StopAtNextInt;
extern DVDLowCallback Callback;
extern u32 WaitingCoverClose;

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
 */
BOOL DVDLowWaitCoverClose(DVDLowCallback callback) {
    Callback = callback;
    WaitingCoverClose = TRUE;
    StopAtNextInt = FALSE;
    __DIRegs[1] = 2;
    return TRUE;
}
