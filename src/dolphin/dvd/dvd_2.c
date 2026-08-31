#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>

/* DI (DVD interface) hardware registers - see src/dolphin/dvd/dvdlow.c. */
#define __DIRegs ((vu32*)0xCC006000)
#define DI_COVER_STATUS 1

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
extern DVDCommandBlock DummyCommandBlock;
extern DVDCommandBlock* executing;
extern vu32 CurrCommand;
extern volatile BOOL PauseFlag;
extern volatile BOOL PausingFlag;
extern volatile BOOL FatalErrorFlag;
extern vu32 ResumeFromHere;
extern vu32 CancelLastError;
extern volatile BOOL AutoFinishing;
extern DVDOptionalCommandChecker checkOptionalCommand;

typedef void (*DVDStateFunc)(DVDCommandBlock* block);
extern DVDStateFunc DVDLastState;

/* forward declarations for local functions, as needed (matches pikmin2's own
 * dvd.c forward-declaration block). */
static void stateCoverClosed(void);
void stateReady(void);
void stateBusy(DVDCommandBlock* block);

/* Private/weak/not-yet-landed functions from other dvd*.c files. */
extern void __DVDClearWaitingQueue(void);
extern DVDCommandBlock* __DVDPopWaitingQueue(void);
extern BOOL __DVDCheckWaitingQueue(void* q);
extern void __DVDStoreErrorCode(s32 errCode);
extern void DVDReset(void);
extern BOOL DVDLowStopMotor(DVDLowCallback callback);
extern BOOL DVDLowWaitCoverClose(DVDLowCallback callback);
extern void cbForStateError(u32 p1); /* DVDLowStopMotor's callback for the ResumeFromHere==5/stateError(error) path */
extern void AlarmHandler(OSAlarm* alarm, OSContext* context); /* dvd.c */

/* Low-level DVD command dispatchers (dvdlow.c, not yet landed in this
 * session) - real identities confirmed via exact size + call-shape match
 * against projectPiki/pikmin2's DVDLowXxx functions, but left unrenamed
 * per this project's convention for functions outside the current
 * worklist scope (see kero_pikmin2_port_worklist memory). */
extern BOOL fn_800D7924(void* diskID, DVDLowCallback callback);  /* DVDLowReadDiskID, 0xA4 - exact size match */
extern BOOL fn_800D75CC(void* addr, u32 length, u32 offset, DVDLowCallback callback); /* DVDLowRead */
extern BOOL fn_800D7864(u32 offset, DVDLowCallback callback);    /* DVDLowSeek */
extern BOOL fn_800D7AE0(void* addr, DVDLowCallback callback);    /* DVDLowInquiry */
extern BOOL fn_800D7B7C(s32 type, u32 length, u32 offset, DVDLowCallback callback); /* DVDLowAudioStream */
extern BOOL fn_800D7C14(s32 type, DVDLowCallback callback);      /* DVDLowRequestAudioStatus */
extern BOOL fn_800D7CA0(u32 offset, u32 length, DVDLowCallback callback); /* DVDLowAudioBufferConfig */
extern void cbForStateBusy(u32 p1); /* fn_800D9DDC, 0x638 - confirmed via identical call-shape at every stateBusy call site */

/**
 * @note Address: N/A (always inlined into its two callers, exactly as in
 * pikmin2's own retail build - see cbForStateMotorStopped/stateReady)
 */
static void stateCoverClosed(void)
{
    DVDBB2* bb2 = &BB2;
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
 * 70% instruction match (18/60 mismatched, all confirmed real -O4
 * register-allocation differences via diff_symbol, no relocation/logic
 * mismatches beyond that - see stateCoverClosed's BB2 comment above).
 * Every field offset, branch target, and callee confirmed against
 * pikmin2's cbForStateMotorStopped/stateCoverClosed via m2c.
 */
void cbForStateMotorStopped(u32 p1)
{
    __DIRegs[DI_COVER_STATUS] = 0;
    executing->state = 3;
    stateCoverClosed();
}

/**
 * @note Address: 0x800D988C
 * @note Size: 0x230
 *
 * 73% instruction match (39/145 mismatched, all confirmed real -O4
 * register-allocation differences via diff_symbol - see stateCoverClosed's
 * BB2 comment above; logic/field-offsets/branch-targets confirmed 100%
 * against pikmin2's stateReady via m2c). ResumeFromHere==5's stateError()
 * call is hand-inlined exactly as pikmin2's own retail build inlines it
 * (its @note Address there is N/A).
 */
void stateReady(void)
{
    DVDBB2* bb2 = &BB2;
    DVDCommandBlock* finished;

    if (!__DVDCheckWaitingQueue(bb2)) {
        executing = (DVDCommandBlock*)0;
        return;
    }

    if (PauseFlag) {
        PausingFlag = TRUE;
        executing = (DVDCommandBlock*)0;
        return;
    }

    executing = __DVDPopWaitingQueue();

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
            stateCoverClosed();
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
        fn_800D7924(block->buffer, cbForStateBusy);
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
        fn_800D7864(block->offset, cbForStateBusy);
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
            fn_800D7C14(0, cbForStateBusy);
        } else {
            executing->current_transfer_size = 1;
            fn_800D7B7C(0, block->length, block->offset, cbForStateBusy);
        }
        break;

    case 7:
        __DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
        fn_800D7B7C(0x10000, 0, 0, cbForStateBusy);
        break;

    case 8:
        __DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
        AutoFinishing = TRUE;
        fn_800D7B7C(0, 0, 0, cbForStateBusy);
        break;

    case 9:
        __DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
        fn_800D7C14(0, cbForStateBusy);
        break;

    case 10:
        __DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
        fn_800D7C14(0x10000, cbForStateBusy);
        break;

    case 11:
        __DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
        fn_800D7C14(0x20000, cbForStateBusy);
        break;

    case 12:
        __DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
        fn_800D7C14(0x30000, cbForStateBusy);
        break;

    case 13:
        __DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
        fn_800D7CA0(block->offset, block->length, cbForStateBusy);
        break;

    case 14:
        __DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
        block->current_transfer_size = sizeof(DVDDriveInfo);
        fn_800D7AE0(block->buffer, cbForStateBusy);
        break;

    default:
        checkOptionalCommand(block, cbForStateBusy);
        break;
    }
}
