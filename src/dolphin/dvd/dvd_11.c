#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <dolphin/dvd/dvdlow.h>

extern DVDCommandBlock *executing;
extern DVDCommandBlock DummyCommandBlock;
extern DVDDiskID *IDShouldBe;
extern DVDBB2 BB2;
extern vu32 Canceling;
extern DVDCBCallback CancelCallback;
extern vu32 ResumeFromHere;
extern vs32 NumInternalRetry;
extern void cbForStateError(u32 intType);
extern void stateReady(void);
extern void stateMotorStopped(void);
extern void cbForStateGettingError(u32 intType);
extern void cbForStateCheckID1(u32 intType);
extern void cbForStateCheckID2a(u32 intType);
extern void cbForStateCheckID2(u32 intType);
extern void cbForStateCheckID3(u32 intType);
extern void stateCheckID2(void);
extern BOOL fn_800D75CC(void *addr, u32 length, u32 offset, DVDLowCallback callback); /* DVDLowRead, not yet landed */

/**
 * @note Address: 0x800D91C8
 * @note Size: 0x34
 *
 * Confirmed real name/behavior via fresh disasm. Rest of the stateCheckID
 * retry-chain cluster dvd_7.c's own stateCheckID flagged as "identified,
 * not independently landed". Configures the audio streaming buffer based
 * on the just-accepted disk's own is_streaming flag, chaining to
 * cbForStateCheckID3.
 */
void stateCheckID3(void) {
    DVDLowAudioBufferConfig(IDShouldBe->is_streaming, 0xa, cbForStateCheckID3);
}

/**
 * @note Address: 0x800D91FC
 * @note Size: 0x34
 *
 * Same shape as stateCheckID3 above, chaining to cbForStateCheckID2a
 * instead.
 */
void stateCheckID2a(void) {
    DVDLowAudioBufferConfig(IDShouldBe->is_streaming, 0xa, cbForStateCheckID2a);
}

/**
 * @note Address: 0x800D9230
 * @note Size: 0x74
 *
 * DVDLowAudioBufferConfig's callback for the stateCheckID2a path. Same
 * fatal(0x10)/bit0-retry/else-re-request 3-way shape as dvd_10.c's
 * cbForUnrecoveredError, escalating to stateCheckID2 on retry.
 */
void cbForStateCheckID2a(u32 intType) {
    if (intType == 0x10) {
        executing->state = -1;
        __DVDStoreErrorCode(0x1234568);
        DVDReset();
        cbForStateError(0);
        return;
    }

    if (intType & 1) {
        NumInternalRetry = 0;
        stateCheckID2();
        return;
    }

    DVDLowRequestError(cbForStateGettingError);
}

/**
 * @note Address: 0x800D92A4
 * @note Size: 0x38
 *
 * Reads 0x20 bytes from disc offset 0x420 into BB2 (a small header/
 * metadata block right after the disk ID region, matching pikmin2's own
 * disk-verification convention), chaining to cbForStateCheckID2.
 */
void stateCheckID2(void) {
    fn_800D75CC(&BB2, 0x20, 0x420, cbForStateCheckID2);
}

/**
 * @note Address: 0x800D92DC
 * @note Size: 0x114
 *
 * fn_800D75CC's callback for the stateCheckID2 read above. Same fatal
 * (0x10)/bit1-error(fixed code 0x1234567, DVDLowStopMotor(cbForStateError))
 * preamble as dvd_10.c's cbForUnrecoveredErrorRetry, then the same
 * Canceling/CancelCallback/ResumeFromHere/DummyCommandBlock cancel-resume
 * shape as that cluster (ResumeFromHere=1 here, vs 2 in
 * cbForStateGoToRetry - the two share the exact same machinery for a
 * different resume target), falling through to stateMotorStopped() with
 * state=6 on the normal path.
 */
void cbForStateCheckID1(u32 intType) {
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
        __DVDStoreErrorCode(0x1234567);
        DVDLowStopMotor(cbForStateError);
        return;
    }

    NumInternalRetry = 0;

    if (Canceling) {
        ResumeFromHere = 1;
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
        executing->state = 6;
        stateMotorStopped();
    }
}
