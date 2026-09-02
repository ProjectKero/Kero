#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <dolphin/dvd/dvdlow.h>
#include <dolphin/hw_regs.h>

extern DVDCommandBlock *executing;
extern DVDCommandBlock DummyCommandBlock;
extern vu32 Canceling;
extern DVDCBCallback CancelCallback;
extern vu32 ResumeFromHere;
extern vu32 CurrCommand;
extern vs32 NumInternalRetry;
extern u32 ResetRequired;
extern void cbForStateError(u32 intType);
extern void stateReady(void);
extern void stateMotorStopped(void);
extern void cbForStateGoToRetry(u32 intType);
extern void cbForUnrecoveredErrorRetry(u32 intType);
extern void stateGoToRetry(void);

/* Same shape as dvd_6.c's own file-scope `stateError` helper (real pikmin2
 * helper, address N/A there) - kept as its own static copy rather than
 * cross-referencing dvd_6.c's, since whether it's a real standalone `bl` or
 * inlined per call site isn't independently confirmed either way (same
 * caveat as dvd_6.c's own comment on this exact helper shape). */
static void stateError(u32 error) {
    __DVDStoreErrorCode(error);
    DVDLowStopMotor(cbForStateError);
}

/**
 * @note Address: 0x800D8E68
 * @note Size: 0x68
 *
 * Confirmed real name/behavior via fresh disasm, cross-checked against
 * dvd_6.c's cbForStateGettingError's own identical 3-way fatal/retry/
 * re-request shape. DVDLowRequestError's callback for the "go to retry"
 * path: intType==0x10 is the fatal-reset path (same body as
 * cbForStateGettingError's own); bit 0 set escalates to stateGoToRetry();
 * otherwise re-requests the error via DVDLowRequestError, this time with
 * cbForUnrecoveredErrorRetry as the next callback.
 */
void cbForUnrecoveredError(u32 intType) {
    if (intType == 0x10) {
        executing->state = -1;
        __DVDStoreErrorCode(0x1234568);
        DVDReset();
        cbForStateError(0);
        return;
    }

    if (intType & 1) {
        stateGoToRetry();
        return;
    }

    DVDLowRequestError(cbForUnrecoveredErrorRetry);
}

/**
 * @note Address: 0x800D8ED0
 * @note Size: 0x98
 *
 * DVDLowRequestError's 2nd-stage callback (chained from
 * cbForUnrecoveredError above). Same fatal-reset path for intType==0x10;
 * always marks executing->state=-1 before branching on bit 1 (0x2) - set
 * uses a fixed error code (0x1234567), clear reads the DI's own hardware
 * status register (__DIRegs[8], confirmed via disasm - a different index
 * than cbForStateGettingError's own __DIRegs[2] read) as the real error
 * code. Both paths funnel into the same stateError(error) shape as
 * dvd_6.c's cbForStateGettingError.
 */
void cbForUnrecoveredErrorRetry(u32 intType) {
    if (intType == 0x10) {
        executing->state = -1;
        __DVDStoreErrorCode(0x1234568);
        DVDReset();
        cbForStateError(0);
        return;
    }

    executing->state = -1;

    if (intType & 2) {
        stateError(0x1234567);
        return;
    }

    stateError(__DIRegs[8]);
}

/**
 * @note Address: 0x800D8F68
 * @note Size: 0x28
 *
 * Trivial one-line state entry, same shape as dvd_8.c's stateCoverClosed_CMD:
 * just stops the motor and chains to cbForStateGoToRetry as its callback.
 */
void stateGoToRetry(void) {
    DVDLowStopMotor(cbForStateGoToRetry);
}

/**
 * @note Address: 0x800D8F90
 * @note Size: 0x158
 *
 * DVDLowStopMotor's callback for the retry-succeeded path. Same fatal/
 * bit-1-error preamble as cbForUnrecoveredErrorRetry above, then: resets
 * NumInternalRetry, flags ResetRequired for 4 specific real commands
 * (4/5/13/15 - matches dvd_2.c's stateCoverClosed's own identical command
 * set), and either honors a pending cancel (same Canceling/CancelCallback/
 * ResumeFromHere=2/state=10 shape as dvd_6.c's cbForStateGettingError,
 * confirmed field-for-field via disasm) or falls through to
 * stateMotorStopped() with state=11 for the normal resume path. CurrCommand
 * is genuinely re-read from memory at each of its 4 comparisons in retail
 * (confirmed via disasm - not a single cached load) - its own `vu32`
 * volatile type already reproduces this without any special handling.
 */
void cbForStateGoToRetry(u32 intType) {
    DVDCommandBlock *finished;
    BOOL canceled;

    if (intType == 0x10) {
        executing->state = -1;
        __DVDStoreErrorCode(0x1234568);
        DVDReset();
        cbForStateError(0);
        return;
    }

    if (intType & 2) {
        executing->state = -1;
        stateError(0x1234567);
        return;
    }

    NumInternalRetry = 0;

    if (CurrCommand == 4 || CurrCommand == 5 || CurrCommand == 13 || CurrCommand == 15) {
        ResetRequired = TRUE;
    }

    if (Canceling) {
        ResumeFromHere = 2;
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
        executing->state = 11;
        stateMotorStopped();
    }
}
