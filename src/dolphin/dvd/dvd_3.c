#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <dolphin/dvd/dvdlow.h>
#include "dolphin/dvd/dvdstate.h"

extern DVDCommandBlock *executing;
extern DVDCommandBlock DummyCommandBlock;
extern BOOL FatalErrorFlag;
extern vu32 Canceling;
extern DVDCBCallback CancelCallback;

void cbForStateError(u32 intType) {
    DVDCommandBlock *finished;

    if (intType == 16) {
        executing->state = -1;
        stateTimeout();
        return;
    }

    Maybe__DVDPrintFatalMessage();

    FatalErrorFlag = TRUE;
    finished = executing;
    executing = &DummyCommandBlock;
    if (finished->callback) {
        (finished->callback)(-1, finished);
    }

    if (Canceling) {
        Canceling = FALSE;
        if (CancelCallback) {
            (CancelCallback)(0, finished);
        }
    }

    stateReady();
}

void stateTimeout(void) {
    __DVDStoreErrorCode(0x1234568);
    DVDReset();
    cbForStateError(0);
}

/**
 * @note Address: 0x800D8AF8
 * @note Size: 0x28
 *
 * Confirmed real name/behavior via m2c against pikmin2's real dvd.c
 * stateGettingError (address N/A there, but exact 0x28-byte size match).
 * Trivial one-line state entry: hands off to DVDLowRequestError with
 * cbForStateGettingError (dvd.c) as the completion callback. Address-
 * contiguous with this file's own stateTimeout immediately above
 * (0x800D8AF8) and with dvd.c's own range immediately after
 * (0x800D8AF8+0x28 == 0x800D8B20), so folded into this file rather than a
 * new sibling - same pattern as dvdlow.c's own contiguous-function
 * grouping.
 */
void stateGettingError(void) {
    DVDLowRequestError(cbForStateGettingError);
}
