#include <dolphin/types.h>
#include <dolphin/dvd/dvdlow.h>

extern u32 StopAtNextInt;
extern DVDLowCallback Callback;
extern u32 WaitingCoverClose;

BOOL DVDLowWaitCoverClose(DVDLowCallback callback) {
    Callback = callback;
    WaitingCoverClose = TRUE;
    StopAtNextInt = FALSE;
    __DIRegs[1] = 2;
    return TRUE;
}
