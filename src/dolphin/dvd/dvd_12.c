#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <dolphin/dvd/dvdlow.h>

extern DVDCommandBlock *executing;
extern DVDCommandBlock DummyCommandBlock;
extern DVDBB2 BB2;
extern OSBootInfo *bootInfo;
extern vu32 Canceling;
extern DVDCBCallback CancelCallback;
extern vu32 ResumeFromHere;
extern vs32 NumInternalRetry;
extern void cbForStateError(u32 intType);
extern void stateReady(void);
extern void stateBusy(DVDCommandBlock *block);
extern void cbForStateGettingError(u32 intType);

typedef void (*DVDStateFunc)(DVDCommandBlock *block);
extern DVDStateFunc DVDLastState;
extern void fn_800D88F8(DVDCommandBlock *cmdBlock); /* not yet independently landed - assigned to DVDLastState, same DVDStateFunc-compatible-signature convention as dvd_7.c's own stateCheckID2a/stateCheckID3 extern declarations */
extern void fn_800D898C(u32 intType); /* not yet independently landed - fn_800D75CC's callback below */
extern BOOL fn_800D75CC(void *addr, u32 length, u32 offset, DVDLowCallback callback); /* DVDLowRead, not yet landed */

/**
 * @note Address: 0x800D93F0
 * @note Size: 0xE4
 *
 * Real context confirmed via its own embedded OSPanic string, read
 * directly from the retail DOL: "dvd.c" / "DVDChangeDisk(): FST in the
 * new disc is too big.   " - this whole stateCheckID retry cluster
 * (dvd_7.c/dvd_11.c/this file) is the real DVDChangeDisk() disc-swap
 * verification/retry state machine, not a generic error-retry chain.
 * Same fatal(0x10)/bit0-retry/else-re-request shape as the rest of the
 * cluster; on retry, sets DVDLastState to the not-yet-landed fn_800D88F8,
 * resets NumInternalRetry, and either panics (if the new disc's FST
 * won't fit the existing bootInfo->fst_max_length budget) or re-reads the
 * FST from disc (fn_800D75CC/DVDLowRead, BB2.fst_position for
 * BB2.fst_length bytes rounded up to 32, into bootInfo->fst_location,
 * chaining to the not-yet-landed fn_800D898C).
 */
void cbForStateCheckID2(u32 intType) {
    if (intType == 0x10) {
        executing->state = -1;
        __DVDStoreErrorCode(0x1234568);
        DVDReset();
        cbForStateError(0);
        return;
    }

    if (intType & 1) {
        DVDLastState = fn_800D88F8;
        NumInternalRetry = 0;

        if (bootInfo->fst_max_length >= BB2.fst_length) {
            fn_800D75CC(bootInfo->fst_location, (BB2.fst_length + 0x1f) & ~0x1f, BB2.fst_position, fn_800D898C);
        } else {
            OSPanic("dvd.c", 650, "DVDChangeDisk(): FST in the new disc is too big.   ");
        }
        return;
    }

    DVDLowRequestError(cbForStateGettingError);
}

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
