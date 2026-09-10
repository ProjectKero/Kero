#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <dolphin/dvd/dvdlow.h>
#include <dolphin/dvd/dvdqueue.h>
#include <dolphin/dvd/dvdstate.h>
#include <dolphin/hw_regs.h>

/* idk why this file insists on doing this in the opposite order (comment
 * kept from the pikmin2 reference source, see kero_pikmin2_sdk_match memory) */
#define DVDMIN(a, b) (((a) > (b)) ? (b) : (a))

/* dvd.c's own state-machine globals. Only the subset touched by
 * cbForStateMotorStopped/stateReady/stateBusy is declared here (as
 * `extern`, not `static`) since the rest of dvd.c (DVDInit, the
 * stateCheckID / stateGettingError / stateCoverClosed_CMD retry chain, etc.)
 * isn't landed in this file yet. Real names/addresses/layout confirmed via
 * projectPiki/pikmin2 src/Dolphin/dvd/dvd.c (exact SDK build match, see
 * kero_pikmin2_sdk_match memory) cross-referenced field-by-field against
 * config/GKREB2/symbols.txt (BB2/CurrDiskID/DummyCommandBlock/ResetAlarm
 * address arithmetic independently confirmed contiguous: BB2 0x8026AD40
 * (0x20) -> CurrDiskID 0x8026AD60 (0x20) -> DummyCommandBlock 0x8026AD80
 * (0x30) -> ResetAlarm 0x8026ADB0 (0x28, 4-byte alignment pad after
 * DummyCommandBlock accounted for)). */
extern DVDBB2 BB2;
/* In cbForStateMotorStopped/stateReady, DummyCommandBlock/ResetAlarm have no
 * independent relocation in the real binary - confirmed via diff_symbol:
 * retail addresses them as BB2-plus-constant-offset through one base
 * register already resident for other BB2-cluster work in those two
 * functions (same pattern as dvdlow.c's Prev/Curr relative to CommandList).
 * stateBusy has no other nearby BB2 need, so there retail uses
 * DummyCommandBlock's own plain symbol instead - it stays a normal extern
 * there. */
#define TheDummyCommandBlock(base) (*(DVDCommandBlock*)((u8*)(base) + 0x40))
#define TheResetAlarm(base) (*(OSAlarm*)((u8*)(base) + 0x70))
extern vu32 CurrCommand;
extern volatile BOOL PauseFlag;
extern volatile BOOL PausingFlag;
extern volatile BOOL FatalErrorFlag;
extern vu32 CancelLastError;
extern volatile BOOL AutoFinishing;
extern DVDOptionalCommandChecker checkOptionalCommand;

/* forward declarations for local functions, as needed (matches pikmin2's own
 * dvd.c forward-declaration block). stateReady/stateBusy are already
 * declared via dolphin/dvd/dvdstate.h - both are defined below, in this
 * file. */
static void InlinedStateCoverClosed(DVDBB2* bb2);

/* Private/weak/not-yet-landed functions from other dvd*.c files. */

/* Low-level DVD command dispatchers - DVDLowReadDiskID/DVDLowInquiry/
 * DVDLowAudioStream/DVDLowRequestAudioStatus/DVDLowAudioBufferConfig landed
 * in dvdlow_4.c this session (real names, true 100%, see that file's own
 * comment); prototypes now come from dolphin/dvd/dvdlow.h. */

/**
 * @note Address: N/A (always inlined into its two callers, exactly as in
 * pikmin2's own retail build - see cbForStateMotorStopped/stateReady)
 *
 * Takes `bb2` as a parameter (rather than computing its own `&BB2` local,
 * as the true out-of-line dvd.c stateCoverClosed does) so that at each
 * inlined call site the caller's own already-materialized BB2 pointer is
 * reused instead of getting recomputed - matches stateReady's real
 * instruction sequence, which reuses the r31 already loaded at function
 * entry rather than reloading it inside the inlined body (see stateReady's
 * own doc comment).
 */
static void InlinedStateCoverClosed(DVDBB2* bb2)
{
    DVDCommandBlock* cmdBlock;
    switch (CurrCommand) {
    case 4:
    case 5:
    case 13:
    case 15:
        __DVDClearWaitingQueue();
        cmdBlock = executing;
        executing = &TheDummyCommandBlock(bb2);
        if (cmdBlock->callback) {
            (cmdBlock->callback)(-4, cmdBlock);
        }
        stateReady();
        break;
    default:
        DVDReset();
        OSCreateAlarm(&TheResetAlarm(bb2));
        OSSetAlarm(&TheResetAlarm(bb2), OSMillisecondsToTicks(1150), AlarmHandler);
        break;
    }
}

/**
 * @note Address: 0x800D97A8
 * @note Size: 0xE4
 *
 * 98.14% fuzzy (was 90.95%, 18/60 mismatched instructions, before
 * InlinedStateCoverClosed was parameterized to take `bb2` - see that
 * function's own doc comment). Remaining 12/58 mismatches are entirely the
 * same known-accepted default-branch `&TheResetAlarm(bb2)` CSE gap
 * documented on dvd.c's real out-of-line stateCoverClosed (retail
 * recomputes `addi r3,r31,0x70` fresh for each of its 2 uses; our compile
 * CSEs it into one destructive `addi r31,r31,0x70` + a cheap copy) -
 * genuinely need to DEFEAT the optimizer's CSE across an identical macro
 * expansion, not something reachable by reordering/relocals; not chased
 * further here since the sibling function's comment already documents this
 * exact pattern as exhausted. Every field offset, branch target, and
 * callee confirmed against pikmin2's cbForStateMotorStopped/
 * stateCoverClosed via m2c.
 */
void cbForStateMotorStopped(u32 p1)
{
    DVDBB2* bb2 = &BB2;
    __DIRegs[DI_COVER_STATUS] = 0;
    executing->state = 3;
    InlinedStateCoverClosed(bb2);
}

/**
 * @note Address: 0x800D988C
 * @note Size: 0x230
 *
 * 99.24% fuzzy (was 97.81%, 39/145 mismatched instructions, before
 * InlinedStateCoverClosed was parameterized to take `bb2` - see that
 * function's own doc comment; this was the function that motivated the
 * change, since retail reuses the r31 already loaded at function entry for
 * the ResumeFromHere==1/7/6 case instead of recomputing `&BB2` the way our
 * old un-parameterized static helper's own local did). Remaining 34/141
 * mismatches are the same known-accepted default-branch `&TheResetAlarm`
 * CSE gap described on cbForStateMotorStopped above (dvd.c's real
 * out-of-line stateCoverClosed already documents this exact pattern as
 * exhausted) plus its downstream branch-offset ripple; logic/field-offsets/
 * branch-targets confirmed 100% against pikmin2's stateReady via m2c).
 * ResumeFromHere==5's stateError() call is hand-inlined exactly as
 * pikmin2's own retail build inlines it (its @note Address there is N/A).
 */
void stateReady(void)
{
    DVDBB2* bb2 = &BB2;
    DVDCommandBlock* finished;

    if (!__DVDCheckWaitingQueue()) {
        executing = (DVDCommandBlock*)0;
        return;
    }

    if (PauseFlag) {
        PausingFlag = TRUE;
        executing = (DVDCommandBlock*)0;
        return;
    }

    executing = (DVDCommandBlock*)__DVDPopWaitingQueue();

    if (FatalErrorFlag) {
        executing->state = -1;
        finished = executing;
        executing = &TheDummyCommandBlock(bb2);
        if (finished->callback) {
            (finished->callback)(-1, finished);
        }
        stateReady();
        return;
    }

    CurrCommand = executing->command;

    if (ResumeFromHere) {
        switch (ResumeFromHere) {
        case 2:
            executing->state = 11;
            DVDLowWaitCoverClose(cbForStateMotorStopped);
            break;

        case 3:
            executing->state = 4;
            DVDLowWaitCoverClose(cbForStateMotorStopped);
            break;

        case 4:
            executing->state = 5;
            DVDLowWaitCoverClose(cbForStateMotorStopped);
            break;
        case 1:
        case 7:
        case 6:
            executing->state = 3;
            InlinedStateCoverClosed(bb2);
            break;

        case 5:
            executing->state = -1;
            __DVDStoreErrorCode(CancelLastError);
            DVDLowStopMotor(cbForStateError);
            break;
        }

        ResumeFromHere = 0;

    } else {
        executing->state = 1;
        stateBusy(executing);
    }
}

/**
 * @note Address: 0x800D9ABC
 * @note Size: 0x320
 *
 * 58% instruction match (89/210 mismatched). Logic/field-offsets/branch
 * targets/callees confirmed 100% against pikmin2's stateBusy via m2c (every
 * case's DI_COVER_STATUS self-assign idiom, DVDMIN clamp, and callee
 * argument list matches exactly). Remaining gap is a real, not-yet-resolved
 * -O4 pattern: cbForStateBusy's address gets computed via a different
 * register-allocation strategy per call site than what MWCC chose here
 * (also the switch's jump table doesn't land at the real jumptable_80258EB0
 * address - claiming that .data range in splits.txt for this file did not
 * fix it, see kero_undecompiled_leads memory for what was tried).
 */
void stateBusy(DVDCommandBlock* block)
{
    DVDCommandBlock* finished;
    DVDLastState = stateBusy;
    switch (block->command) {
    case 5:
        __DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
        block->current_transfer_size = sizeof(DVDDiskID);
        DVDLowReadDiskID(block->buffer, cbForStateBusy);
        break;
    case 1:
    case 4:
        if (!block->length) {
            finished = executing;
            executing = &DummyCommandBlock;
            finished->state = 0;
            if (finished->callback) {
                finished->callback(0, finished);
            }
            stateReady();
        } else {
            __DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
            block->current_transfer_size = DVDMIN(block->length - block->transferred_size, 0x80000);
            fn_800D75CC((u8*)block->buffer + block->transferred_size, block->current_transfer_size,
                        block->offset + block->transferred_size, cbForStateBusy);
        }
        break;

    case 2:
        __DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
        DVDLowSeek(block->offset, cbForStateBusy);
        break;

    case 3:
        DVDLowStopMotor(cbForStateBusy);
        break;

    case 15:
        DVDLowStopMotor(cbForStateBusy);
        break;

    case 6:
        __DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
        if (AutoFinishing) {
            executing->current_transfer_size = 0;
            DVDLowRequestAudioStatus(0, cbForStateBusy);
        } else {
            executing->current_transfer_size = 1;
            DVDLowAudioStream(0, block->length, block->offset, cbForStateBusy);
        }
        break;

    case 7:
        __DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
        DVDLowAudioStream(0x10000, 0, 0, cbForStateBusy);
        break;

    case 8:
        __DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
        AutoFinishing = TRUE;
        DVDLowAudioStream(0, 0, 0, cbForStateBusy);
        break;

    case 9:
        __DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
        DVDLowRequestAudioStatus(0, cbForStateBusy);
        break;

    case 10:
        __DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
        DVDLowRequestAudioStatus(0x10000, cbForStateBusy);
        break;

    case 11:
        __DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
        DVDLowRequestAudioStatus(0x20000, cbForStateBusy);
        break;

    case 12:
        __DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
        DVDLowRequestAudioStatus(0x30000, cbForStateBusy);
        break;

    case 13:
        __DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
        DVDLowAudioBufferConfig(block->offset, block->length, cbForStateBusy);
        break;

    case 14:
        __DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
        block->current_transfer_size = sizeof(DVDDriveInfo);
        DVDLowInquiry(block->buffer, cbForStateBusy);
        break;

    default:
        checkOptionalCommand(block, cbForStateBusy);
        break;
    }
}
