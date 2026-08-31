#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <dolphin/dvd/dvdlow.h>

extern DVDCommandBlock *executing;
extern DVDCommandBlock DummyCommandBlock;
extern BOOL FatalErrorFlag;
extern vu32 Canceling;
extern DVDCBCallback CancelCallback;
extern void stateReady(void);
extern void stateTimeout(void);

/* real name unconfirmed - a simple "call through a global function pointer
 * if non-null" hook, called right before FatalErrorFlag is set. Matches the
 * shape/position of pikmin2's __DVDPrintFatalMessage() call, but that
 * function isn't defined anywhere in pikmin2's own dvd.c (likely a separate
 * debug-only translation unit there), so this is confirmed by address/size/
 * call-site only, not by a byte-for-byte reference body. */
extern void Maybe__DVDPrintFatalMessage(void);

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

extern void __DVDStoreErrorCode(u32 error);
extern void DVDReset(void);

void stateTimeout(void) {
    __DVDStoreErrorCode(0x1234568);
    DVDReset();
    cbForStateError(0);
}
