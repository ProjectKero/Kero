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
extern vu32 LastError;
extern vs32 NumInternalRetry;
extern void cbForStateError(u32 intType);
extern void stateReady(void);
extern void stateGoToRetry(void);
extern void cbForUnrecoveredError(u32 intType);
extern void stateMotorStopped(void);
extern void stateCoverClosed(void);

typedef void (*DVDStateFunc)(DVDCommandBlock *block);
extern DVDStateFunc DVDLastState;

/* real pikmin2 helper (Address: N/A there - matches this project's own
 * "may or may not be independently addressed" inline-helper class). Used
 * by cbForStateGettingError at 3 call sites; whether it's a real bl or
 * inlined per-call-site in Kero's own retail build isn't confirmed either
 * way here (factoring it out this way vs. hand-inlining each call site
 * made no difference to cbForStateGettingError's own raw_bytes_match
 * result - see that function's own comment). */
static void stateError(u32 error) {
    __DVDStoreErrorCode(error);
    DVDLowStopMotor(cbForStateError);
}

/* Confirmed real name/behavior via m2c against pikmin2's real dvd.c
 * CategorizeError (static, address N/A in that reference - but it's a real,
 * separately-addressed 0xB4-byte function here, address/size confirmed via
 * disasm before landing). Classifies a just-read DI error code into a retry
 * strategy: 1 = fatal, 0 = ignorable, 2/3 = internal-retry-then-escalate.
 * True 100% (raw_bytes_match). */
static u32 CategorizeError(u32 error) {
    if (error == 0x20400) {
        LastError = error;
        return 1;
    }

    error &= 0xFFFFFF;
    if (error == 0x62800 || error == 0x23A00 || error == 0xB5A01) {
        return 0;
    }

    NumInternalRetry++;
    if (NumInternalRetry == 2) {
        if (error == LastError) {
            LastError = error;
            return 1;
        }
        LastError = error;
        return 2;
    }

    LastError = error;
    if (error == 0x31100 || executing->command == 5) {
        return 2;
    }
    return 3;
}

/* Confirmed real name/behavior via m2c against pikmin2's real dvd.c
 * cbForStateGettingError (0x800DD0D4, size 0x294 - exact size match).
 * DVDLowRequestError's callback: reads the DI immediate-command error code,
 * categorizes it via CategorizeError, and either escalates to a fatal error,
 * hands off to a retry state, or (errorCategory 0/no-op categories) resumes
 * whichever real state the error code's status byte selects. stateGoToRetry/
 * cbForUnrecoveredError/stateCoverClosed/stateMotorStopped (real names,
 * confirmed via m2c+pikmin2 cross-check, see kero_undecompiled_leads memory)
 * aren't independently landed yet - referenced here by real name/address
 * only (symbols.txt renamed, no C body written). */
void cbForStateGettingError(u32 intType) {
    DVDCommandBlock *finished;
    u32 error;
    u32 status;
    u32 errorCategory;
    s32 resume;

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

    error = __DIRegs[2];
    status = error & 0xFF000000;
    errorCategory = CategorizeError(error);

    if (errorCategory == 1) {
        executing->state = -1;
        stateError(error);
        return;
    }

    if (errorCategory == 2 || errorCategory == 3) {
        resume = 0;
    } else if (status == 0x01000000) {
        resume = 4;
    } else if (status == 0x02000000) {
        resume = 6;
    } else if (status == 0x03000000) {
        resume = 3;
    } else {
        resume = 5;
    }

    if (Canceling) {
        ResumeFromHere = resume;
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
        return;
    }

    if (errorCategory == 2) {
        __DVDStoreErrorCode(error);
        stateGoToRetry();
        return;
    }

    if (errorCategory == 3) {
        if ((error & 0xFFFFFF) == 0x31100) {
            DVDLowSeek(executing->offset, cbForUnrecoveredError);
        } else {
            DVDLastState(executing);
        }
        return;
    }

    if (status == 0x01000000) {
        executing->state = 5;
        stateMotorStopped();
    } else if (status == 0x02000000) {
        executing->state = 3;
        stateCoverClosed();
    } else if (status == 0x03000000) {
        executing->state = 4;
        stateMotorStopped();
    } else {
        executing->state = -1;
        stateError(0x1234567);
    }
}
