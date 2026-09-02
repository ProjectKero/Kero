#ifndef _DOLPHIN_DVDSTATE_H
#define _DOLPHIN_DVDSTATE_H

#include <dolphin/types.h>
#include <dolphin/dvd.h>

/* Shared globals/prototypes for dvd.c's own DVDChangeDisk() disc-swap
 * verification/error-retry state machine, split across dvd_2.c/dvd_6.c/
 * dvd_7.c/dvd_8.c/dvd_10.c/dvd_11.c/dvd_12.c (see kero_undecompiled_leads
 * memory). Every one of these `extern`s used to be hand-copied verbatim
 * into each of those files - consolidated here instead. A given .c file
 * only needs a subset of these; leaving the rest as unused externs is
 * harmless (matches the project's existing per-file `extern` convention,
 * just de-duplicated). Types/const-qualifiers here (vu32 vs u32, etc.)
 * were cross-checked against every file's own pre-existing declaration
 * before consolidating - none of them disagreed. */
extern DVDCommandBlock *executing;
extern DVDCommandBlock DummyCommandBlock;
extern vu32 Canceling;
extern DVDCBCallback CancelCallback;
extern vu32 ResumeFromHere;
extern vs32 NumInternalRetry;

typedef void (*DVDStateFunc)(DVDCommandBlock *block);
extern DVDStateFunc DVDLastState;

extern void cbForStateError(u32 intType);
extern void stateReady(void);
extern void stateMotorStopped(void);
extern void stateBusy(DVDCommandBlock *block);

/* Confirmed byte-identical via raw_bytes_match across every one of its 9
 * real call sites: dvd_6.c's cbForStateGettingError, dvd_8.c's
 * cbForStateCoverClosed, dvd_10.c's cbForUnrecoveredError/
 * cbForUnrecoveredErrorRetry/cbForStateGoToRetry, dvd_11.c's
 * cbForStateCheckID2a/cbForStateCheckID1, dvd_12.c's cbForStateCheckID2/
 * cbForStateCheckID3. This is DVDLowRequestError/DVDLowStopMotor/etc.'s
 * shared "intType==0x10" fatal-timeout path: force a disc reset and fail
 * through cbForStateError. */
#define DVD_FATAL_RESET_CHECK(intType) \
    do { \
        if ((intType) == 0x10) { \
            executing->state = -1; \
            __DVDStoreErrorCode(0x1234568); \
            DVDReset(); \
            cbForStateError(0); \
            return; \
        } \
    } while (0)

/* Confirmed byte-identical via raw_bytes_match, but only at ONE real call
 * site so far: dvd_11.c's cbForStateCheckID1. A few sibling functions hit
 * the same conceptual "intType&2" fatal-error condition (dvd_6.c's
 * cbForStateGettingError, dvd_10.c's cbForUnrecoveredErrorRetry/
 * cbForStateGoToRetry) but route it through their own file-local
 * `stateError()` helper, or set `executing->state=-1` unconditionally
 * before the `if` instead of inside it - a genuinely different literal
 * shape - so they're intentionally left hand-written rather than forced
 * into this macro. */
#define DVD_BIT2_ERROR_CHECK(intType) \
    do { \
        if ((intType) & 2) { \
            executing->state = -1; \
            __DVDStoreErrorCode(0x1234567); \
            DVDLowStopMotor(cbForStateError); \
            return; \
        } \
    } while (0)

/* Confirmed byte-identical via raw_bytes_match across 3 real call sites,
 * modulo the ResumeFromHere value: dvd_10.c's cbForStateGoToRetry
 * (resumeVal 2), dvd_11.c's cbForStateCheckID1 (resumeVal 1), dvd_12.c's
 * cbForStateCheckID3 (resumeVal 0). Sets `canceledVar` and leaves the
 * differing final action (stateMotorStopped() vs stateBusy(executing),
 * each with its own `executing->state` value) to be written by hand right
 * after the macro call, guarded by `if (!canceledVar)` - folding that
 * differing tail into the macro too would need an awkward statement
 * argument, and isn't worth it for 3 call sites. Requires a
 * `DVDCommandBlock *finished;` local already in scope (same as before this
 * macro existed). */
#define DVD_CANCEL_RESUME_CHECK(resumeVal, canceledVar) \
    do { \
        if (Canceling) { \
            ResumeFromHere = (resumeVal); \
            Canceling = FALSE; \
            finished = executing; \
            executing = &DummyCommandBlock; \
            finished->state = 10; \
            if (finished->callback) { \
                (finished->callback)(-3, finished); \
            } \
            if (CancelCallback) { \
                (CancelCallback)(0, finished); \
            } \
            stateReady(); \
            (canceledVar) = TRUE; \
        } else { \
            (canceledVar) = FALSE; \
        } \
    } while (0)

#endif
