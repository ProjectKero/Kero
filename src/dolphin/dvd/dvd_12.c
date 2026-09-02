#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <dolphin/dvd/dvdlow.h>

extern DVDCommandBlock *executing;
extern DVDCommandBlock DummyCommandBlock;
extern vu32 Canceling;
extern DVDCBCallback CancelCallback;
extern vu32 ResumeFromHere;
extern vs32 NumInternalRetry;
extern void cbForStateError(u32 intType);
extern void stateReady(void);
extern void stateBusy(DVDCommandBlock *block);
extern void cbForStateGettingError(u32 intType);

/**
 * @note Address: 0x800D94D4
 * @note Size: 0xFC
 *
 * fn_800D75CC's (DVDLowRead's) callback for the stateCheckID2 cluster's
 * final disc-verification read. Same fatal(0x10)/bit0-retry/else-
 * re-request shape as the rest of this cluster; on retry, same Canceling/
 * CancelCallback/ResumeFromHere(=0 here)/DummyCommandBlock machinery,
 * falling through to stateBusy(executing) with state=1 on the normal
 * (non-canceled) path - the only member of this whole cluster that
 * resumes into stateBusy rather than stateMotorStopped/stateReady.
 */
void cbForStateCheckID3(u32 intType) {
    DVDCommandBlock *finished;
    BOOL canceled;

    if (intType == 0x10) {
        executing->state = -1;
        __DVDStoreErrorCode(0x1234568);
        DVDReset();
        cbForStateError(0);
        return;
    }

    if (!(intType & 1)) {
        DVDLowRequestError(cbForStateGettingError);
        return;
    }

    NumInternalRetry = 0;

    if (Canceling) {
        ResumeFromHere = 0;
        Canceling = FALSE;

        finished = executing;
        executing = &DummyCommandBlock;

        finished->state = 10;
        if (finished->callback) {
            (finished->callback)(-3, finished);
        }
        if (CancelCallback) {
            (CancelCallback)(0, finished);
        }
        stateReady();
        canceled = TRUE;
    } else {
        canceled = FALSE;
    }

    if (!canceled) {
        executing->state = 1;
        stateBusy(executing);
    }
}
