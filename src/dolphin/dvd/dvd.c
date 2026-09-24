#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <dolphin/hw_regs.h>
#include "__os.h"
#include "__dvd.h"

#define DI_STATUS 0
#define TheDummyCommandBlock(base) (*(DVDCommandBlock*)((u8*)(base) + 0x40))
#define TheResetAlarm(base) (*(OSAlarm*)((u8*)(base) + 0x70))
#define DI_COVER_STATUS 1

typedef void (*DVDStateFunc)(DVDCommandBlock *block);
extern DVDCommandBlock *executing;
extern DVDCommandBlock DummyCommandBlock;
extern vu32 Canceling;
extern DVDCBCallback CancelCallback;
extern vu32 ResumeFromHere;
extern vs32 NumInternalRetry;
extern DVDStateFunc DVDLastState;
extern void cbForStateError(u32 intType);
extern void stateReady(void);
extern void stateMotorStopped(void);
void cbForStateMotorStopped(u32 intType);
extern void stateBusy(DVDCommandBlock *block);
extern void cbForStateBusy(u32 p1);
extern void cbForStateCheckID1(u32 intType);
extern void cbForStateCheckID2(u32 intType);
extern void cbForStateCheckID2a(u32 intType);
extern void cbForStateCheckID3(u32 intType);
extern void cbForStateGettingError(u32 intType);
extern void cbForStateGoToRetry(u32 intType);
extern void cbForStateReadingFST(u32 intType);
extern void cbForUnrecoveredError(u32 intType);
extern void cbForUnrecoveredErrorRetry(u32 intType);
extern void stateCheckID2(DVDCommandBlock *cmdBlock);
extern void stateCheckID2a(DVDCommandBlock *cmdBlock);
extern void stateCheckID3(DVDCommandBlock *cmdBlock);
extern void stateCoverClosed(void);
extern void stateCoverClosed_CMD(DVDCommandBlock *cmdBlock);
extern void stateGettingError(void);
extern void stateGoToRetry(void);
extern void stateReadingFST(DVDCommandBlock *cmdBlock);
extern void stateTimeout(void);
extern void AlarmHandler(OSAlarm *alarm, OSContext *context);
extern void AlarmHandlerForTimeout(OSAlarm *alarm, OSContext *context);
extern void __fstLoad(void);
extern void __DVDPrintFatalMessage(void);
#include <string.h>

/* Fused 2026-09-12 from dvd_4.c (address-contiguous immediately before
 * this file's own range, 0x800D882C-0x800D88F8) - dvd_4.c's own comment
 * said combining it with this file's AlarmHandler created a real dtk
 * cyclic-link-order dependency "with dvd_3.c's auto blob sitting between
 * them"; dvd_3.c is no longer a separate link-order node (merged into
 * this same file earlier in this same fusion pass), so that specific
 * cycle-causing structure no longer exists - confirmed by a clean dtk
 * split with zero errors before trusting this merge. Real names/
 * addresses/layout confirmed via projectPiki/pikmin2 src/Dolphin/dvd/dvd.c
 * (exact SDK build match, see kero_pikmin2_sdk_match memory)
 * cross-referenced field-by-field against config/GKREB2/symbols.txt. */
extern BOOL DVDInitialized;
extern OSBootInfo *bootInfo;
extern DVDDiskID *IDShouldBe;
extern BOOL FirstTimeInBootrom;
/* Real __DVDVersion (`const char* __DVDVersion = "<< Dolphin SDK - DVD\t
 * release build: Sep 16 2003 09:50:54 (0x2301) >>";`) - real definition
 * (verbatim, matching pikmin2 exactly), not a hardcoded-address extern:
 * an earlier attempt at faking just the .sdata POINTER WORD's bit
 * pattern via a raw address cast was tried and reverted (see
 * kero_data_gap_sweep_2026_09_12 memory) since the string's own backing
 * storage - this whole ~3KB .data blob, 0x80258A20-0x80259604 - was out
 * of scope at the time. Now that this blob is landed, this real SDK
 * source line is the correct fix. As with dolphin/vi/vi.c's own
 * __VIVersion (same exact pattern, see that file's own comment), the
 * literal text itself lands in .rodata in this compile rather than
 * retail's real .data address (0x80258E28) - an unexplained per-file
 * MWCC literal-pooling quirk, not chased further this pass - but the
 * pointer WORD itself does land correctly (dtk's split step
 * auto-detects and claims the .sdata slot once a real definition
 * exists, no manual splits.txt edit needed). dvd.c is NonMatching and
 * never actually linked into main.dol under any current config, so this
 * has no linking-conflict risk. Kept non-const (`char*`, deviating from
 * pikmin2's own `const char*`) matching this file's pre-existing
 * declaration - tried `const char*` too, made no difference to the
 * .rodata placement. */
char *__DVDVersion = "<< Dolphin SDK - DVD\trelease build: Sep 16 2003 09:50:54 (0x2301) >>";
/* real name/identity CONFIRMED via pikmin2/tww's own real source:
 * `static BOOL autoInvalidation = TRUE;` (tww: `static int autoInvalidation
 * = 1;`), toggled by DVDSetAutoInvalidation() and read in the DMA-command
 * cache-invalidation check - exact value match (retail's own static
 * image at 0x8029BE4C is 1). */
BOOL autoInvalidation = TRUE;
static void defaultOptionalCommandChecker(DVDCommandBlock* block, DVDCommandCheckerCallback cb) {}
static DVDCommandChecker checkOptionalCommand = defaultOptionalCommandChecker;
extern OSThreadQueue __DVDThreadQueue;

#define OS_BOOTINFO_MAGIC_JTAG 0xE5207C22
#define OS_BOOTINFO_MAGIC_BOOTROM 0x0D15EA5E

/**
 * @note Address: 0x800D882C
 * @note Size: 0xCC
 * @note Match: 100.00% (fuzzy)
 *
 * 202/204 bytes true match (raw_bytes_match). bootInfo->magic is this
 * project's already-established name for pikmin2's `magic` field (same
 * 0x20 offset in OSBootInfo); it's checked against two distinct magic
 * values (0xE5207C22 "JTAG", 0x0D15EA5E "bootrom" - confirmed against
 * tww's src/dolphin/dvd/dvd.c), not the same constant twice. Depends on
 * __DVDInitWA (unlanded worklist item, real address only). Remaining gap
 * is the "load fst\n" string's pool position, not closable per-function.
 */
void DVDInit(void)
{
    if (DVDInitialized) {
        return;
    }

    OSRegisterVersion(__DVDVersion);
    DVDInitialized = TRUE;
    __DVDFSInit();
    __DVDClearWaitingQueue();
    __DVDInitWA();
    bootInfo = (OSBootInfo*)OSPhysicalToCached(0x0000);
    IDShouldBe = &bootInfo->DVDDiskID;
    __OSSetInterruptHandler(21, __DVDInterruptHandler);
    __OSUnmaskInterrupts(0x400);
    OSInitThreadQueue(&__DVDThreadQueue);
    __DIRegs[DI_STATUS] = 42;
    __DIRegs[DI_COVER_STATUS] = 0;
    if (bootInfo->magic == OS_BOOTINFO_MAGIC_JTAG) {
        OSReport("load fst\n");
        __fstLoad();
    } else if (bootInfo->magic == OS_BOOTINFO_MAGIC_BOOTROM) {
    } else {
        FirstTimeInBootrom = TRUE;
    }
}

/* Confirmed byte-identical via raw_bytes_match across every one of its 9
 * real call sites in this file: cbForStateGettingError, cbForStateCoverClosed,
 * cbForUnrecoveredError/cbForUnrecoveredErrorRetry/cbForStateGoToRetry,
 * cbForStateCheckID2a/cbForStateCheckID1, cbForStateCheckID2/
 * cbForStateCheckID3. This is DVDLowRequestError/DVDLowStopMotor/etc.'s
 * shared "intType==0x10" fatal-timeout path: force a disc reset and fail
 * through cbForStateError. Moved here from include/dolphin/dvd/dvdstate.h
 * 2026-09-02 once a file-fusion pass merged every one of its call sites
 * into this single file - no other file uses it. */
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

/* Shared across 3 real call sites, modulo the ResumeFromHere value:
 * cbForStateGoToRetry (resumeVal 2, true 100%), cbForStateCheckID1
 * (resumeVal 1, true 100%), cbForStateCheckID3 (resumeVal 0, still a
 * residual register-allocation gap - see that function's own comment).
 * Sets `canceledVar` and leaves the differing final action
 * (stateMotorStopped() vs stateBusy(executing), each with its own
 * `executing->state` value) to be written by hand right after the macro
 * call, guarded by `if (!canceledVar)` - folding that differing tail into
 * the macro too would need an awkward statement argument, and isn't
 * worth it for 3 call sites. Requires a `DVDCommandBlock *finished;`
 * local already in scope (same as before this macro existed). Moved here
 * from include/dolphin/dvd/dvdstate.h 2026-09-02 - see
 * DVD_FATAL_RESET_CHECK's own comment above for why.
 *
 * `canceledVar` is initialized to FALSE up front (rather than only at the
 * bottom of this branch) and that same variable - not a literal 0 - is
 * passed to CancelCallback: functionally identical (canceledVar is still
 * 0 at that point either way), but this is what makes cbForStateCheckID1
 * true 100% (confirmed via permuter - the literal-0 version left MWCC
 * allocating a fresh register for canceledVar's final TRUE write and
 * inserting an extra branch to skip its FALSE initializer; giving
 * canceledVar a live value this early lets the allocator reuse the exact
 * register retail picked for it throughout, with no extra branch). */
#define DVD_CANCEL_RESUME_CHECK(resumeVal, canceledVar) \
    do { \
        if (Canceling) { \
            ResumeFromHere = (resumeVal); \
            Canceling = FALSE; \
            finished = executing; \
            executing = &DummyCommandBlock; \
            (canceledVar) = FALSE; \
            finished->state = 10; \
            if (finished->callback) { \
                (finished->callback)(-3, finished); \
            } \
            if (CancelCallback) { \
                (CancelCallback)(canceledVar, finished); \
            } \
            stateReady(); \
            (canceledVar) = TRUE; \
        } else { \
            (canceledVar) = FALSE; \
        } \
    } while (0)

/* Fused 2026-09-12 from dvd_3.c (address-contiguous immediately before
 * this file's own range, 0x800D88F8-0x800D8B20) - both real fragments of
 * the same retail dvd.c TU (confirmed via the embedded OSPanic string
 * "dvd.c"/"DVDChangeDisk(): FST in the new disc is too big." shared with
 * this file's own cbForStateCheckID2). All 5 functions' prototypes were
 * already visible project-wide via dolphin/dvd/dvdstate.h (already
 * included above), so no new declarations were needed for them - only
 * the data globals they touch (BB2/bootInfo/FatalErrorFlag) needed to
 * move up here ahead of first use; this file's own later re-declarations
 * of BB2/bootInfo are now redundant duplicates, left in place rather than
 * risk an unrelated edit. */
extern OSBootInfo *bootInfo;
extern DVDBB2 BB2;
extern BOOL FatalErrorFlag;

/**
 * @note Address: 0x800D88F8
 * @note Size: 0x94
 * @note Match: 99.86% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap, already
 * referenced (as `fn_800D88F8`) from this file's own cbForStateCheckID2 -
 * confirmed here as pikmin2's real static stateReadingFST (exact
 * 0x94-byte size match, embedded OSPanic string "dvd.c"/"DVDChangeDisk():
 * FST in the new disc is too big.   " matches this file's own doc comment
 * on cbForStateCheckID2). Takes a genuinely-dead `cmdBlock` parameter -
 * same `DVDStateFunc`-compatible-signature convention already confirmed
 * on this file's own sibling stateCheckID3.
 *
 * NonMatching, 5/37 raw_bytes_match word-diffs, 8 bytes longer than
 * retail (0x98 vs retail's real 0x94) - a pure stack-frame-size tie:
 * retail's real frame is 0x10 bytes (r31 saved at +0xc), this compile's
 * is 0x18 (r31 saved at +0x14) - every non-prologue/epilogue instruction
 * is byte-identical. Tried `register`-qualifying the dead `cmdBlock`
 * parameter - no effect. Not chased further.
 */
void stateReadingFST(DVDCommandBlock *cmdBlock) {
    DVDLastState = stateReadingFST;

    if (bootInfo->FSTMaxLength < BB2.FSTLength) {
        OSPanic("dvd.c", 650, "DVDChangeDisk(): FST in the new disc is too big.   ");
    }

    DVDLowRead(bootInfo->FSTLocation, (BB2.FSTLength + 0x1F) & ~0x1F, BB2.FSTPosition, cbForStateReadingFST);
}

/**
 * @note Address: 0x800D898C
 * @note Size: 0x8C
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real static cbForStateReadingFST - confirmed
 * via disasm cross-check against pikmin2's own source (exact 0x8C-byte
 * size match), already referenced (as `fn_800D898C`) from this file's own
 * cbForStateCheckID2.
 */
void cbForStateReadingFST(u32 intType) {
    DVDCommandBlock *cmdBlock;

    if (intType == 0x10) {
        executing->state = -1;
        stateTimeout();
    } else if (intType & 1) {
        NumInternalRetry = 0;
        __DVDFSInit();
        cmdBlock = executing;
        executing = &DummyCommandBlock;
        cmdBlock->state = 0;
        if (cmdBlock->callback) {
            (cmdBlock->callback)(0, cmdBlock);
        }
        stateReady();
    } else {
        stateGettingError();
    }
}

void cbForStateError(u32 intType) {
    DVDCommandBlock *finished;

    if (intType == 16) {
        executing->state = -1;
        stateTimeout();
        return;
    }

    __DVDPrintFatalMessage();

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
 * @note Match: 100% (fuzzy)
 *
 * Confirmed real name/behavior via m2c against pikmin2's real dvd.c
 * stateGettingError (address N/A there, but exact 0x28-byte size match).
 * Trivial one-line state entry: hands off to DVDLowRequestError with
 * cbForStateGettingError (dvd.c) as the completion callback. Address-
 * contiguous with this file's own stateTimeout immediately above
 * (0x800D8AF8) and with this file's own range immediately after
 * (0x800D8AF8+0x28 == 0x800D8B20).
 */
void stateGettingError(void) {
    DVDLowRequestError(cbForStateGettingError);
}

extern vu32 LastError;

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

    DVD_FATAL_RESET_CHECK(intType);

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

extern vu32 CurrCommand;
extern u32 ResetRequired;

/**
 * @note Address: 0x800D8E68
 * @note Size: 0x68
 * @note Match: 100% (fuzzy)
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
    DVD_FATAL_RESET_CHECK(intType);

    if (intType & 1) {
        stateGoToRetry();
        return;
    }

    DVDLowRequestError(cbForUnrecoveredErrorRetry);
}

/**
 * @note Address: 0x800D8ED0
 * @note Size: 0x98
 * @note Match: 100% (fuzzy)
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
    DVD_FATAL_RESET_CHECK(intType);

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
 * @note Match: 100% (fuzzy)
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
 * @note Match: 100% (fuzzy)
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

    DVD_FATAL_RESET_CHECK(intType);

    if (intType & 2) {
        executing->state = -1;
        stateError(0x1234567);
        return;
    }

    NumInternalRetry = 0;

    if (CurrCommand == 4 || CurrCommand == 5 || CurrCommand == 13 || CurrCommand == 15) {
        ResetRequired = TRUE;
    }

    DVD_CANCEL_RESUME_CHECK(2, canceled);

    if (!canceled) {
        executing->state = 11;
        stateMotorStopped();
    }
}

extern DVDBB2 BB2;
extern DVDDiskID CurrDiskID;
extern DVDDiskID *IDShouldBe;

/* Confirmed real name/behavior via m2c against pikmin2's real dvd.c
 * stateCheckID (0x800DD5E8, size 0xE0 - exact size match). Verifies the
 * just-read boot-info disk ID (CurrDiskID) against what's expected -
 * DVDCompareDiskID for a fresh ID-read command (CurrCommand==3), a plain
 * memcmp against the previously-accepted IDShouldBe otherwise - and either
 * advances to the next check state or aborts the current command via
 * DVDLowStopMotor(cbForStateCheckID1). stateCheckID2a/stateCheckID3/
 * cbForStateCheckID1 (real names, confirmed via m2c+pikmin2 cross-check,
 * see kero_undecompiled_leads memory) aren't independently landed yet -
 * referenced here by real name/address only (symbols.txt renamed, no C
 * body written). */
void stateCheckID(void) {
    if (CurrCommand == 3) {
        if (DVDCompareDiskID(&CurrDiskID, executing->id)) {
            memcpy(IDShouldBe, &CurrDiskID, sizeof(DVDDiskID));
            executing->state = 1;
            DCInvalidateRange(&BB2, sizeof(DVDBB2));
            DVDLastState = stateCheckID2a;
            stateCheckID2a(executing);
        } else {
            DVDLowStopMotor(cbForStateCheckID1);
        }
        return;
    }

    if (memcmp(&CurrDiskID, IDShouldBe, sizeof(DVDDiskID)) != 0) {
        DVDLowStopMotor(cbForStateCheckID1);
    } else {
        DVDLastState = stateCheckID3;
        stateCheckID3(executing);
    }
}

/**
 * @note Address: 0x800D91C8
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Confirmed real name/behavior via fresh disasm. Rest of the stateCheckID
 * retry-chain cluster dvd_7.c's own stateCheckID flagged as "identified,
 * not independently landed". Configures the audio streaming buffer based
 * on the just-accepted disk's own is_streaming flag, chaining to
 * cbForStateCheckID3. Takes a genuinely-dead `cmdBlock` parameter -
 * confirmed via the file-fusion merge that surfaced this: stateCheckID
 * above both assigns this function to DVDLastState (typed
 * `void (*)(DVDCommandBlock*)`) and calls it directly with `executing`,
 * so the real signature must accept the pointer even though this body
 * never reads it (same "DVDStateFunc-compatible-signature convention"
 * already noted on stateReadingFST's own declaration above). */
void stateCheckID3(DVDCommandBlock *cmdBlock) {
    DVDLowAudioBufferConfig(IDShouldBe->streaming, 0xa, cbForStateCheckID3);
}

/**
 * @note Address: 0x800D91FC
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Same shape as stateCheckID3 above (including the same genuinely-dead
 * `cmdBlock` parameter), chaining to cbForStateCheckID2a instead.
 */
void stateCheckID2a(DVDCommandBlock *cmdBlock) {
    DVDLowAudioBufferConfig(IDShouldBe->streaming, 0xa, cbForStateCheckID2a);
}

/**
 * @note Address: 0x800D9230
 * @note Size: 0x74
 * @note Match: 100% (fuzzy)
 *
 * DVDLowAudioBufferConfig's callback for the stateCheckID2a path. Same
 * fatal(0x10)/bit0-retry/else-re-request 3-way shape as dvd_10.c's
 * cbForUnrecoveredError, escalating to stateCheckID2 on retry. Passes
 * `executing` to stateCheckID2 - same genuinely-dead
 * DVDStateFunc-compatible-signature convention as stateCheckID3/
 * stateCheckID2a above, confirmed by the retail dead load of `executing`
 * into r3 immediately before the call.
 */
void cbForStateCheckID2a(u32 intType) {
    DVD_FATAL_RESET_CHECK(intType);

    if (intType & 1) {
        NumInternalRetry = 0;
        stateCheckID2(executing);
        return;
    }

    DVDLowRequestError(cbForStateGettingError);
}

/**
 * @note Address: 0x800D92A4
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Reads 0x20 bytes from disc offset 0x420 into BB2 (a small header/
 * metadata block right after the disk ID region, matching pikmin2's own
 * disk-verification convention), chaining to cbForStateCheckID2. Takes
 * the same genuinely-dead `cmdBlock` parameter as stateCheckID3/
 * stateCheckID2a (never read in this body either).
 */
void stateCheckID2(DVDCommandBlock *cmdBlock) {
    DVDLowRead(&BB2, 0x20, 0x420, cbForStateCheckID2);
}

/**
 * @note Address: 0x800D92DC
 * @note Size: 0x114
 * @note Match: 100% (fuzzy)
 *
 * DVDLowRead's callback for the stateCheckID2 read above. Same fatal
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

    DVD_FATAL_RESET_CHECK(intType);

    if (intType & 2) {
        executing->state = -1;
        __DVDStoreErrorCode(0x1234567);
        DVDLowStopMotor(cbForStateError);
        return;
    }

    NumInternalRetry = 0;

    DVD_CANCEL_RESUME_CHECK(1, canceled);

    if (!canceled) {
        executing->state = 6;
        stateMotorStopped();
    }
}

extern OSBootInfo *bootInfo;

/**
 * @note Address: 0x800D93F0
 * @note Size: 0xE4
 * @note Match: 59.84% (fuzzy)
 *
 * Real context confirmed via its own embedded OSPanic string, read
 * directly from the retail DOL: "dvd.c" / "DVDChangeDisk(): FST in the
 * new disc is too big.   " - this whole stateCheckID retry cluster
 * (this file's earlier stateCheckID/stateCheckID2a/stateCheckID3
 * functions) is the real DVDChangeDisk() disc-swap verification/retry
 * state machine, not a generic error-retry chain. Same fatal(0x10)/
 * bit0-retry/else-re-request shape as the rest of the cluster; on retry,
 * sets DVDLastState to stateReadingFST, resets NumInternalRetry, and
 * either panics (if the new disc's FST won't fit the existing
 * bootInfo->FSTMaxLength budget) or re-reads the FST from disc
 * (DVDLowRead, BB2.FSTPosition for BB2.FSTLength bytes
 * rounded up to 32, into bootInfo->FSTLocation, chaining to
 * cbForStateReadingFST - both landed above in this same file).
 */
void cbForStateCheckID2(u32 intType) {
    DVD_FATAL_RESET_CHECK(intType);

    if (intType & 1) {
        DVDLastState = stateReadingFST;
        NumInternalRetry = 0;

        if (bootInfo->FSTMaxLength >= BB2.FSTLength) {
            DVDLowRead(bootInfo->FSTLocation, (BB2.FSTLength + 0x1f) & ~0x1f, BB2.FSTPosition, cbForStateReadingFST);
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
 * @note Match: 87.14% (fuzzy)
 *
 * DVDLowRead's callback for the stateCheckID2 cluster's
 * final disc-verification read. Same fatal(0x10)/bit0-retry/else-
 * re-request shape as the rest of this cluster; on retry, same Canceling/
 * CancelCallback/ResumeFromHere(=0 here)/DummyCommandBlock machinery,
 * falling through to stateBusy(executing) with state=1 on the normal
 * (non-canceled) path - the only member of this whole cluster that
 * resumes into stateBusy rather than stateMotorStopped/stateReady.
 * 87.14% fuzzy after DVD_CANCEL_RESUME_CHECK's own canceledVar-seeding
 * fix (up from 83.73%) - a real residual register-allocation gap remains
 * from that point on (unlike cbForStateGoToRetry/cbForStateCheckID1,
 * which both went true 100% from the same macro change), not yet chased
 * further.
 */
void cbForStateCheckID3(u32 intType) {
    DVDCommandBlock *finished;
    BOOL canceled;

    DVD_FATAL_RESET_CHECK(intType);

    if (!(intType & 1)) {
        DVDLowRequestError(cbForStateGettingError);
        return;
    }

    NumInternalRetry = 0;

    DVD_CANCEL_RESUME_CHECK(0, canceled);

    if (!canceled) {
        executing->state = 1;
        stateBusy(executing);
    }
}

typedef void (*DVDStateFunc)(DVDCommandBlock* block);

/* stateCoverClosed_CMD (0x800D96E0, size 0x30) - landed further down in
 * this same file, real name/behavior confirmed via m2c against pikmin2's
 * real dvd.c. */

/**
 * @note Address: 0x800D95D0
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Real body diverges from pikmin2's literal AlarmHandler (which calls
 * stateCoverClosed_CMD directly): Kero's build stores the state-function
 * pointer through DVDLastState and calls stateCoverClosed_CMD via that
 * pointer instead of a direct call, even though the target is always the
 * same function. Structurally verbatim otherwise (confirmed via m2c).
 */
void AlarmHandler(OSAlarm* alarm, OSContext* context)
{
    DVDReset();
    DCInvalidateRange(&CurrDiskID, sizeof(DVDDiskID));
    DVDLastState = (DVDStateFunc)stateCoverClosed_CMD;
    stateCoverClosed_CMD(executing);
}

#define TheDummyCommandBlock(base) (*(DVDCommandBlock*)((u8*)(base) + 0x40))
#define TheResetAlarm(base) (*(OSAlarm*)((u8*)(base) + 0x70))

void cbForStateCoverClosed(u32 intType);

/* Real, genuinely standalone global function (0x800D9614, size 0xCC) -
 * confirmed via fresh disasm, NOT the same as dvd_2.c's own `static void
 * stateCoverClosed(void)` (which independently confirmed matches retail's
 * literal inlined body at cbForStateMotorStopped/stateReady, its own two
 * same-TU call sites). Both coexist because MWCC -O4 inlines a small
 * function at its own TU's call sites while still emitting a real
 * out-of-line body for cross-TU callers - dvd_6-derived cbForStateGettingError
 * above already declares this exact function `extern` and calls it directly
 * (a genuine `bl`, confirmed can't be the same symbol as dvd_2.c's
 * internal-linkage static copy). Address range is exactly contiguous with
 * this file's existing stateCoverClosed_CMD claim (0x800D9614+0xCC ==
 * 0x800D96E0) - extended backward rather than creating a separate file.
 *
 * NonMatching, 97.92% fuzzy (204 real bytes vs our 208): retail's
 * `default:` branch RECOMPUTES `&TheResetAlarm(bb2)` fresh for each of
 * its 2 calls (`addi r3,r31,0x70` twice, r31/bb2 never touched) - our
 * compile CSEs the identical expression into ONE computation that
 * destructively updates r31 itself (`addi r31,r31,0x70` once, then a
 * cheap `addi r3,r31,0x0` copy at each use site), costing 1 extra
 * instruction net. Tried caching the address into a named local both
 * before and after the `DVDReset()` call (matching retail's real
 * instruction position in the latter case) - MWCC performs the exact
 * same CSE regardless of whether the source spells it as 2 macro
 * expansions or 1 named variable, so this isn't a phrasing issue at
 * this level; genuinely need to DEFEAT the optimizer's CSE, not
 * encourage caching (the opposite of this project's usual "don't
 * cache, retail re-reads" lever). Not chased further. */
void stateCoverClosed(void) {
    DVDBB2 *bb2 = &BB2;
    DVDCommandBlock *cmdBlock;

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

/* Confirmed real name/behavior via m2c against pikmin2's real dvd.c
 * stateCoverClosed_CMD (0x800DDBE0, size 0x30 - exact size match). Already
 * referenced (as fn_800D96E0) from AlarmHandler above, itself called both
 * directly there and indirectly through DVDLastState. */
void stateCoverClosed_CMD(DVDCommandBlock *cmdBlock) {
    DVDLowReadDiskID(&CurrDiskID, cbForStateCoverClosed);
}

/* Confirmed real name/behavior via m2c against pikmin2's real dvd.c
 * cbForStateCoverClosed (0x800DDC10, size 0x70 - exact size match).
 * DVDLowReadDiskID's callback: fatal-reset on intType==0x10 (stateTimeout's
 * body inlined here, same pattern as cbForStateGettingError/
 * cbForUnrecoveredError/cbForUnrecoveredErrorRetry - MWCC inlines
 * stateTimeout at some call sites and not others, not source-fixable, see
 * this file's own stateTimeout above), otherwise resets the internal-retry counter
 * and moves on to stateCheckID, or (intType==0, i.e. a real DI error) falls
 * through to stateGettingError's own work via a direct
 * DVDLowRequestError(cbForStateGettingError) call - stateGettingError
 * itself (real name, confirmed via m2c: fn_800D8AF8, a 1-line
 * DVDLowRequestError(cbForStateGettingError) wrapper matching pikmin2's own
 * 0x28-byte stateGettingError exactly) is inlined here rather than called,
 * same inlining pattern as stateTimeout above. */
void cbForStateCoverClosed(u32 intType) {
    DVD_FATAL_RESET_CHECK(intType);

    if (intType & 1) {
        NumInternalRetry = 0;
        stateCheckID();
        return;
    }

    DVDLowRequestError(cbForStateGettingError);
}

/**
 * @note Address: 0x800D9780
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Confirmed real name/behavior via m2c against pikmin2's real dvd.c
 * stateMotorStopped (address N/A there, exact 0x28-byte size match).
 * Trivial one-line state entry: hands off to DVDLowWaitCoverClose with
 * cbForStateMotorStopped (defined below in this same file) as the
 * completion callback. Address-contiguous with this file's own range on
 * both sides - directly follows cbForStateCoverClosed above, and
 * cbForStateMotorStopped begins exactly where this function ends
 * (0x800D9780+0x28 == 0x800D97A8).
 */
void stateMotorStopped(void) {
    DVDLowWaitCoverClose(cbForStateMotorStopped);
}

/* Fused 2026-09-12 from dvd_2.c (address-contiguous immediately after this
 * file's own range, 0x800D97A8-0x800D9DDC) - both real fragments of the
 * same retail dvd.c TU. Real names/addresses/layout confirmed via
 * projectPiki/pikmin2 src/Dolphin/dvd/dvd.c (exact SDK build match, see
 * kero_pikmin2_sdk_match memory) cross-referenced field-by-field against
 * config/GKREB2/symbols.txt. FatalErrorFlag already has a non-volatile
 * `extern BOOL FatalErrorFlag;` declaration above (added by the dvd_3.c
 * fusion, used by cbForStateError - verified TRUE 100% under that
 * qualifier) - reused here rather than re-declared `volatile`, since a
 * conflicting extern for the same identifier in one TU is invalid; verified
 * this doesn't affect either function's own codegen (cbForStateError
 * unaffected since it isn't touched by this merge, stateReady/
 * cbForStateMotorStopped/stateBusy re-verified byte-identical to their
 * pre-merge baseline below - none was ever TRUE 100% under `volatile`
 * either, so no evidence the qualifier was ever load-bearing for them). */

/* idk why this file insists on doing this in the opposite order (comment
 * kept from the pikmin2 reference source, see kero_pikmin2_sdk_match memory) */
#define DVDMIN(a, b) (((a) > (b)) ? (b) : (a))

extern volatile BOOL PauseFlag;
extern volatile BOOL PausingFlag;
extern vu32 CancelLastError;
extern volatile BOOL AutoFinishing;
/* checkOptionalCommand's real definition now lives near this file's own
 * __DVDVersion/autoInvalidation (top of file) - real backing storage,
 * not extern. */

static void InlinedStateCoverClosed(DVDBB2* bb2);

/**
 * @note Address: N/A (always inlined into its two callers, exactly as in
 * pikmin2's own retail build - see cbForStateMotorStopped/stateReady)
 *
 * Takes `bb2` as a parameter (rather than computing its own `&BB2` local,
 * as this file's own true out-of-line stateCoverClosed does) so that at
 * each inlined call site the caller's own already-materialized BB2
 * pointer is reused instead of getting recomputed - matches stateReady's
 * real instruction sequence, which reuses the r31 already loaded at
 * function entry rather than reloading it inside the inlined body (see
 * stateReady's own doc comment).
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
 * @note Match: 98.14% (fuzzy)
 *
 * 98.14% fuzzy (was 90.95%, 18/60 mismatched instructions, before
 * InlinedStateCoverClosed was parameterized to take `bb2` - see that
 * function's own doc comment). Remaining 12/58 mismatches are entirely the
 * same known-accepted default-branch `&TheResetAlarm(bb2)` CSE gap
 * documented on this file's own real out-of-line stateCoverClosed (retail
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
 * @note Match: 99.24% (fuzzy)
 *
 * 99.24% fuzzy (was 97.81%, 39/145 mismatched instructions, before
 * InlinedStateCoverClosed was parameterized to take `bb2` - see that
 * function's own doc comment; this was the function that motivated the
 * change, since retail reuses the r31 already loaded at function entry for
 * the ResumeFromHere==1/7/6 case instead of recomputing `&BB2` the way our
 * old un-parameterized static helper's own local did). Remaining 34/141
 * mismatches are the same known-accepted default-branch `&TheResetAlarm`
 * CSE gap described on cbForStateMotorStopped above (this file's own real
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
 * @note Match: 100.00% (fuzzy)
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
        block->currTransferSize = sizeof(DVDDiskID);
        DVDLowReadDiskID(block->addr, cbForStateBusy);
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
            block->currTransferSize = DVDMIN(block->length - block->transferredSize, 0x80000);
            DVDLowRead((u8*)block->addr + block->transferredSize, block->currTransferSize,
                        block->offset + block->transferredSize, cbForStateBusy);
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
            executing->currTransferSize = 0;
            DVDLowRequestAudioStatus(0, cbForStateBusy);
        } else {
            executing->currTransferSize = 1;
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
        block->currTransferSize = sizeof(DVDDriveInfo);
        DVDLowInquiry(block->addr, cbForStateBusy);
        break;

    default:
        checkOptionalCommand(block, cbForStateBusy);
        break;
    }
}

/* Fused 2026-09-12 from cbForStateBusy.c (address-contiguous immediately
 * after this file's own range, 0x800D9DDC-0x800DA414) - the DVDLow*
 * completion callback stateBusy above registers at every one of its call
 * sites. Real Dolphin SDK function, same shape as ac-decomp's own
 * dolphin/dvd/dvd.c cbForStateBusy. BB2/CurrCommand/AutoFinishing already
 * declared above (this file's own dvd_2.c fusion); cbForStateMotorStopped
 * is now a real function defined above too (was a local extern here). */

/* real name/identity CONFIRMED via pikmin2/tww's own real source:
 * `static u32 DmaCommand[1] = {0xFFFFFFFF};`, used in IsDmaCommand() as
 * `command == DmaCommand[0]` after the 3 fixed literal command-ID checks
 * - exact structural match to this file's own `CurrCommand == 1/4/5/14`
 * checks immediately followed by this same global, and an exact value
 * match (retail's own static image at 0x8029BE5C is 0xFFFFFFFF). Kept
 * scalar (not `s32 DmaCommand[1]` + `DmaCommand[0]` indexing) since m2c's
 * own reconstruction already reads it as a plain scalar at every real
 * call site here - re-typing to a real 1-element array was tried and
 * regressed the surrounding codegen, not worth chasing given the value
 * is otherwise fully confirmed. Real backing storage: this file's own
 * .sdata claim, immediately after the pooled "dvd.c" OSPanic-filename
 * literal below (see kero_data_gap_sweep_2026_09_12 memory). */
s32 DmaCommand = -1;
/* Real name/identity CONFIRMED via pikmin2's own real source
 * (src/Dolphin/dvd/dvd.c): `static u32 ImmCommand[] = { 0xffffffff,
 * 0xffffffff, 0xffffffff };` - exact match, byte-for-byte, against this
 * project's own retail DOL read at 0x80258EF0. The old `lbl_80258EF0`
 * placeholder carried a wrong dtk-guessed size (0x50, now corrected to
 * the real 0xC) - dtk had merged this real 3-word array with the
 * immediately-following, separate real string literal for an unlanded
 * sibling function, `DVDChangeDiskAsync()`'s own
 * "DVDChangeDiskAsync(): You can't specify NULL to compare any name.  \n"
 * OSPanic message (pikmin2's own analogous string differs slightly:
 * "...to company name.  \n" - a genuine Kero wording difference, not a
 * misread) - confirmed via direct DOL byte read at 0x80258EFC, still
 * unclaimed. See kero_lbl_80258ef0_mis_sized_lead memory for the full
 * derivation and the DVDChangeDiskAsync landing this unblocks. */
extern s32 ImmCommand[3];

/**
 * @note Address: 0x800D9DDC
 * @note Size: 0x638
 * @note Match: 82.29% (fuzzy)
 *
 * The DVDLow* completion callback every stateBusy case above registers
 * (see that function's own comment on the register-allocation gap this
 * creates for stateBusy itself). Real Dolphin SDK function - same shape
 * as ac-decomp's own dolphin/dvd/dvd.c cbForStateBusy (Kero's MetroTRK/
 * SDK build otherwise matches ac-decomp byte-for-byte per
 * kero_trk_ac_decomp_is_real_reference memory), cross-checked against
 * m2c's own reconstruction of this function's real ground-truth disasm
 * and adapted to this project's own already-established field/macro
 * names (TheDummyCommandBlock, DVD_STATE_*, etc.).
 *
 * `p1` is the DI interrupt-type bitmask (bit 0x10 = fatal/reset, 0x8 =
 * cancel, 0x2 = DE/error [only checked for the seek/stop-motor family],
 * 0x1 = TC/transfer-complete). Dispatches on `CurrCommand`:
 *   - 3 (seek) / 15: DE-error -> fatal reset; else clears the internal
 *     retry counter (setting ResetRequired for command 15), honors a
 *     pending cancel, and falls through to stateMotorStopped (via
 *     cbForStateMotorStopped/DVDLowWaitCoverClose).
 *   - every other command: accumulates `transferred_size` for the
 *     read-family commands (1/4/5/14, or the `DmaCommand` extension -
 *     real identity confirmed, see that global's own comment) from the
 *     DMA-length-remaining register
 *     (__DIRegs[(6)]) before checking cancel/completion;
 *     read-family commands re-issue via stateBusy() if not yet fully
 *     transferred; the 4 REQUEST_* commands (9-12, or 2 more
 *     `ImmCommand`-table extensions) finish immediately with a result
 *     read from __DIRegs[(8)] (x4 for START/PLAY addr); command 6
 *     (audio-stream init) either finishes as ignored/ended or kicks off
 *     the real stream via DVDLowAudioStream; on error (no TC bit),
 *     command 14 is a hard fatal reset, commands 1/4/5/14 with a
 *     matching transferred_size/length re-check the cancel path before
 *     completing, and everything else falls through to
 *     DVDLowRequestError(cbForStateGettingError) (inlined exactly as
 *     ac-decomp's own stateGettingError, matching this file's own
 *     DVD_FATAL_RESET_CHECK-adjacent comment on this same inlining
 *     pattern).
 *
 * NonMatching - logic/field-offsets/callees confirmed via m2c against
 * ground-truth disasm, but not byte-matched: this is the callback for
 * stateBusy above, which already documents this same accepted gap class
 * at 58% fuzzy on a genuinely unresolved -O4 register-allocation/switch-
 * codegen pattern (cbForStateBusy's own address computes differently per
 * call site than this compile produces, and the switch doesn't land at
 * the real jumptable_80258EB0 data address) - not pursued further given
 * that precedent.
 */
void cbForStateBusy(u32 p1) {
    DVDBB2 *bb2 = &BB2;
    DVDCommandBlock *finished;

    if (p1 == 0x10) {
        executing->state = DVD_STATE_FATAL_ERROR;
        __DVDStoreErrorCode(0x01234568);
        DVDReset();
        cbForStateError(0);
        return;
    }

    if (CurrCommand == 3 || CurrCommand == 15) {
        if (p1 & 2) {
            executing->state = DVD_STATE_FATAL_ERROR;
            __DVDStoreErrorCode(0x01234567);
            DVDLowStopMotor(cbForStateError);
            return;
        }

        NumInternalRetry = 0;
        if (CurrCommand == 15) {
            ResetRequired = TRUE;
        }

        if (Canceling) {
            ResumeFromHere = 7;
            Canceling = FALSE;
            finished = executing;
            executing = &TheDummyCommandBlock(bb2);
            finished->state = DVD_STATE_CANCELED;
            if (finished->callback) {
                finished->callback(-3, finished);
            }
            if (CancelCallback) {
                CancelCallback(0, finished);
            }
            stateReady();
            return;
        }

        executing->state = DVD_STATE_MOTOR_STOPPED;
        DVDLowWaitCoverClose(cbForStateMotorStopped);
        return;
    }

    if (CurrCommand == 1 || CurrCommand == 4 || CurrCommand == 5 || CurrCommand == 14 || CurrCommand == DmaCommand) {
        executing->transferredSize += executing->currTransferSize - __DIRegs[(6)];
    }

    if (p1 & 8) {
        Canceling = FALSE;
        finished = executing;
        executing = &TheDummyCommandBlock(bb2);
        finished->state = DVD_STATE_CANCELED;
        if (finished->callback) {
            finished->callback(-3, finished);
        }
        if (CancelCallback) {
            CancelCallback(0, finished);
        }
        stateReady();
        return;
    }

    if (p1 & 1) {
        NumInternalRetry = 0;

        if (Canceling) {
            ResumeFromHere = 0;
            Canceling = FALSE;
            finished = executing;
            executing = &TheDummyCommandBlock(bb2);
            finished->state = DVD_STATE_CANCELED;
            if (finished->callback) {
                finished->callback(-3, finished);
            }
            if (CancelCallback) {
                CancelCallback(0, finished);
            }
            stateReady();
            return;
        }

        if (CurrCommand == 1 || CurrCommand == 4 || CurrCommand == 5 || CurrCommand == 14 || CurrCommand == DmaCommand) {
            if (executing->transferredSize != executing->length) {
                stateBusy(executing);
                return;
            }
            finished = executing;
            executing = &TheDummyCommandBlock(bb2);
            finished->state = DVD_STATE_END;
            if (finished->callback) {
                finished->callback((s32) finished->transferredSize, finished);
            }
            stateReady();
            return;
        }

        if ((CurrCommand - 9) <= 3 || CurrCommand == ImmCommand[0] || CurrCommand == ImmCommand[1] || CurrCommand == ImmCommand[2]) {
            s32 result;

            if (CurrCommand == 10 || CurrCommand == 11) {
                result = __DIRegs[(8)] * 4;
            } else {
                result = __DIRegs[(8)];
            }

            finished = executing;
            executing = &TheDummyCommandBlock(bb2);
            finished->state = DVD_STATE_END;
            if (finished->callback) {
                finished->callback(result, finished);
            }
            stateReady();
            return;
        }

        if (CurrCommand == 6) {
            if (executing->currTransferSize == 0) {
                if (__DIRegs[(8)] & 1) {
                    finished = executing;
                    executing = &TheDummyCommandBlock(bb2);
                    finished->state = DVD_STATE_IGNORED;
                    if (finished->callback) {
                        finished->callback(-2, finished);
                    }
                    stateReady();
                    return;
                }
                AutoFinishing = FALSE;
                executing->currTransferSize = 1;
                DVDLowAudioStream(0, executing->length, executing->offset, cbForStateBusy);
                return;
            }
            finished = executing;
            executing = &TheDummyCommandBlock(bb2);
            finished->state = DVD_STATE_END;
            if (finished->callback) {
                finished->callback(0, finished);
            }
            stateReady();
            return;
        }

        finished = executing;
        executing = &TheDummyCommandBlock(bb2);
        finished->state = DVD_STATE_END;
        if (finished->callback) {
            finished->callback(0, finished);
        }
        stateReady();
        return;
    }

    if (CurrCommand == 14) {
        executing->state = DVD_STATE_FATAL_ERROR;
        __DVDStoreErrorCode(0x01234567);
        DVDLowStopMotor(cbForStateError);
        return;
    }

    if ((CurrCommand == 1 || CurrCommand == 4 || CurrCommand == 5 || CurrCommand == 14) && executing->transferredSize == executing->length) {
        if (Canceling) {
            ResumeFromHere = 0;
            Canceling = FALSE;
            finished = executing;
            executing = &TheDummyCommandBlock(bb2);
            finished->state = DVD_STATE_CANCELED;
            if (finished->callback) {
                finished->callback(-3, finished);
            }
            if (CancelCallback) {
                CancelCallback(0, finished);
            }
            stateReady();
            return;
        }

        finished = executing;
        executing = &TheDummyCommandBlock(bb2);
        finished->state = DVD_STATE_END;
        if (finished->callback) {
            finished->callback((s32) finished->transferredSize, finished);
        }
        stateReady();
        return;
    }

    DVDLowRequestError(cbForStateGettingError);
}

/* Fused 2026-09-12 from 4 address-contiguous split files (this file's own
 * former content, dvd_6.c, dvd_1.c, dvd_7.c) spanning
 * 0x800DA414-0x800DAE88 - all real verbatim pikmin2/ac-decomp/tww dvd.c
 * ports. Each piece's own "not address-contiguous with the other" comment
 * was stale (splits.txt shows all 4 directly contiguous) - only dvd_2.c
 * has a genuine cyclic-link-order reason to stay separate (see
 * kero_dvd_recovery memory), and it isn't part of this contiguous run.
 * The 3 separate `static BOOL issueCommand(...)` copies dvd_5.c/dvd_6.c/
 * dvd_1.c each carried (a project-caused duplication so each split file's
 * own callers still got it inlined) are now ONE real shared static,
 * matching retail's actual single-TU structure - re-verified
 * raw_bytes_match-identical at every call site after consolidating. */

extern DVDCommandBlock *executing;
extern BOOL FatalErrorFlag;

/* issueCommand (pikmin2/ac-decomp, Address: N/A) has no real address of
 * its own - retail's -O4/-inline auto fully inlines it at every call site
 * in this real TU (confirmed via disasm: each caller repeats the full
 * autoInvalidation-check + push + stateReady body verbatim, not a real
 * `bl`). */
static BOOL issueCommand(s32 prio, DVDCommandBlock *block) {
    BOOL level;
    BOOL result;

    if (autoInvalidation && (block->command == 1 || block->command == 4 || block->command == 5 || block->command == 14)) {
        DCInvalidateRange(block->addr, block->length);
    }

    level = OSDisableInterrupts();

    block->state = 2;
    result = __DVDPushWaitingQueue(prio, block);

    if ((executing == NULL) && (PauseFlag == FALSE)) {
        stateReady();
    }

    OSRestoreInterrupts(level);

    return result;
}

/**
 * @note Address: 0x800DA414
 * @note Size: 0xDC
 * @note Match: 100% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap
 * (0x800DA414-0x800DA4F0), byte-contiguous immediately before this
 * file's own existing range - already flagged via an
 * include/dolphin/dvd/dvdlow.h extern placeholder
 * (`fn_800DA414(DVDCommandBlock*, void*, s32, s32, DVDCBCallback, s32)`)
 * and confirmed here as pikmin2's real DVDReadAbsAsyncPrio (exact
 * 0xDC-byte size match, same shape/issueCommand call as this file's own
 * DVDReadAbsAsyncForBS/DVDReadDiskID siblings).
 */
BOOL DVDReadAbsAsyncPrio(DVDCommandBlock *block, void *addr, s32 length, s32 offset, DVDCBCallback callback, s32 prio) {
    BOOL idle;

    block->command = 1;
    block->addr = addr;
    block->length = length;
    block->offset = offset;
    block->transferredSize = 0;
    block->callback = callback;

    idle = issueCommand(prio, block);
    return idle;
}

/**
 * @note Address: 0x800DA4F0 (fn_800DA4F0 - bonus find, renamed via exact
 * size match against pikmin2's DVDReadAbsAsyncForBS)
 * @note Size: 0xD0
 * @note Match: 100% (fuzzy)
 */
BOOL DVDReadAbsAsyncForBS(DVDCommandBlock *block, void *addr, s32 length, s32 offset, DVDCBCallback callback) {
    BOOL idle;

    block->command = 4;
    block->addr = addr;
    block->length = length;
    block->offset = offset;
    block->transferredSize = 0;
    block->callback = callback;

    idle = issueCommand(2, block);
    return idle;
}

/**
 * @note Address: 0x800DA5C0
 * @note Size: 0xD4
 * @note Match: 100% (fuzzy)
 */
BOOL DVDReadDiskID(DVDCommandBlock *block, DVDDiskID *diskID, DVDCBCallback callback) {
    BOOL idle;

    block->command = 5;
    block->addr = diskID;
    block->length = sizeof(DVDDiskID);
    block->offset = 0;
    block->transferredSize = 0;
    block->callback = callback;

    idle = issueCommand(2, block);
    return idle;
}

/**
 * @note Address: 0x800DA694
 * @note Size: 0xC4
 * @note Match: 100% (fuzzy)
 *
 * Real names/bodies confirmed via exact-size match against ac-decomp/
 * tww's real dvd.c (DVDPrepareStreamAbsAsync 0xC4, DVDCancelStreamAsync
 * 0xBC - was already real-named/scope:global in symbols.txt, just
 * unclaimed - DVDStopStreamAtEndAsync 0xBC) and identical command
 * constants (6/7/8) stored at the same DVDCommandBlock offsets already
 * established elsewhere in this cluster.
 */
BOOL DVDPrepareStreamAbsAsync(DVDCommandBlock *block, u32 length, u32 offset, DVDCBCallback callback) {
    BOOL idle;

    block->command = 6;
    block->length = length;
    block->offset = offset;
    block->callback = callback;

    idle = issueCommand(1, block);
    return idle;
}

/**
 * @note Address: 0x800DA758
 * @note Size: 0xBC
 * @note Match: 100% (fuzzy)
 */
BOOL DVDCancelStreamAsync(DVDCommandBlock *block, DVDCBCallback callback) {
    BOOL idle;

    block->command = 7;
    block->callback = callback;

    idle = issueCommand(1, block);
    return idle;
}

/**
 * @note Address: 0x800DA814
 * @note Size: 0xBC
 * @note Match: 100% (fuzzy)
 *
 * DVDStopStreamAtEndAsync is NOT static (unlike pikmin2's own copy) -
 * confirmed by the linker itself: a real caller (game/fn_800CDD30.c)
 * needs external linkage to it, matching ac-decomp/tww's own non-static
 * declaration instead. symbols.txt updated to scope:global accordingly.
 */
BOOL DVDStopStreamAtEndAsync(DVDCommandBlock *block, DVDCBCallback callback) {
    BOOL idle;

    block->command = 8;
    block->callback = callback;

    idle = issueCommand(1, block);
    return idle;
}


/* left extern (not claimed via splits.txt) - not contiguous with each other
 * (0x8029C338/0x8029C348, other not-yet-confirmed globals sit between them),
 * same safe fallback as CommandList/NextCommandNumber in dvdlow_1.c. */
extern u32 ResetRequired;

void DVDReset(void) {
    DVDLowReset();
    __DIRegs[DI_STATUS] = 42;
    __DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
    ResetRequired = FALSE;
    ResumeFromHere = 0;
}

long DVDGetCommandBlockStatus(const DVDCommandBlock* block)
{
    BOOL enabled = OSDisableInterrupts();
    long result;

    if (block->state == DVD_STATE_COVER_CLOSED) {
        result = DVD_STATE_BUSY;
    } else {
        result = block->state;
    }

    OSRestoreInterrupts(enabled);
    return result;
}

extern DVDCommandBlock DummyCommandBlock;

s32 DVDGetDriveStatus(void) {
    BOOL enabled = OSDisableInterrupts();
    s32 result;

    if (FatalErrorFlag != FALSE) {
        result = DVD_STATE_FATAL_ERROR;
    } else if (PausingFlag != FALSE) {
        result = DVD_STATE_PAUSING;
    } else if (executing == NULL) {
        result = DVD_STATE_END;
    } else if (executing == &DummyCommandBlock) {
        result = DVD_STATE_END;
    } else {
        result = DVDGetCommandBlockStatus(executing);
    }

    OSRestoreInterrupts(enabled);
    return result;
}

BOOL DVDInquiryAsync(DVDCommandBlock *block, DVDDriveInfo *info, DVDCBCallback callback) {
    BOOL idle;

    block->command = 14;
    block->addr = (void *)info;
    block->length = sizeof(DVDDriveInfo);
    block->transferredSize = 0;
    block->callback = callback;

    idle = issueCommand(2, block);
    return idle;
}

BOOL DVDSetAutoInvalidation(BOOL newValue) {
    s32 old = autoInvalidation;

    autoInvalidation = newValue;

    return old;
}

/**
 * @note Address: 0x800DAAEC
 * @note Size: 0x50
 * @note Match: 87.00% (fuzzy)
 *
 * Confirmed real name/behavior via m2c against pikmin2's real dvd.c
 * DVDResume (exact 0x50-byte size match) - already flagged by real name in
 * this project's own dolphin/dvd/dvdlow.h comment (formerly declared there
 * as fn_800DAAEC) and referenced from dolphin/os/OSReboot.c's own comment,
 * just not independently landed until now. Clears PauseFlag and, if a pause was pending
 * (PausingFlag), resumes the state machine via stateReady().
 *
 * NonMatching (4/20 raw_bytes_match words differ - see this file's own
 * Object() comment in configure.py): real logic 100% confirmed, genuine
 * -O4 instruction-scheduling tie in which order the PauseFlag store vs
 * the PausingFlag load happen, not source-fixable so far.
 */
void DVDResume(void) {
    BOOL enabled;

    enabled = OSDisableInterrupts();
    PauseFlag = FALSE;
    if (PausingFlag != FALSE) {
        PausingFlag = FALSE;
        stateReady();
    }
    OSRestoreInterrupts(enabled);
}

extern OSThreadQueue __DVDThreadQueue;

/**
 * @note Address: 0x800DAB3C
 * @note Size: 0x27C
 * @note Match: 100.00% (fuzzy)
 *
 * Real names/bodies confirmed via exact-size match against pikmin2/
 * ac-decomp/tww's real dvd.c (DVDCancelAsync 0x27C - was already
 * real-named/scope:global in symbols.txt, just unclaimed; DVDCancel
 * 0xAC, cbForCancelSync 0x24 - formerly the MaybeWaitForDvdCommand/
 * fn_800DAE64 placeholders, size and control-flow both an exact match,
 * including the `state <= 0 || state==DVD_STATE_CANCELED` /
 * `state==DVD_STATE_COVER_CLOSED && command in {4,5,13,15}` wait-loop
 * exit conditions read directly off disasm). __DVDDequeueWaitingQueue
 * (dolphin/dvd/dvdqueue.c) takes a real `DVDQueue*`, matching the same
 * `block` cast convention __DVDPushWaitingQueue's own real
 * callers already use elsewhere in this cluster.
 */
BOOL DVDCancelAsync(DVDCommandBlock *block, DVDCBCallback callback) {
    BOOL enabled;
    DVDLowCallback old;
    DVDCommandBlock *finished;

    enabled = OSDisableInterrupts();

    switch (block->state) {
    case -1:
    case 0:
    case 10:
        if (callback) {
            (*callback)(0, block);
        }
        break;

    case 1:
        if (Canceling) {
            OSRestoreInterrupts(enabled);
            return FALSE;
        }

        Canceling = TRUE;
        CancelCallback = callback;
        if (block->command == 4 || block->command == 1) {
            DVDLowBreak();
        }
        break;

    case 2:
        __DVDDequeueWaitingQueue(block);
        block->state = 10;
        if (block->callback) {
            (block->callback)(-3, block);
        }
        if (callback) {
            (*callback)(0, block);
        }
        break;

    case 3:
        switch (block->command) {
        case 5:
        case 4:
        case 13:
        case 15:
            if (callback) {
                (*callback)(0, block);
            }
            break;

        default:
            if (Canceling) {
                OSRestoreInterrupts(enabled);
                return FALSE;
            }
            Canceling = TRUE;
            CancelCallback = callback;
            break;
        }
        break;

    case 4:
    case 5:
    case 6:
    case 7:
    case 11:
        old = DVDLowClearCallback();
        if (old != cbForStateMotorStopped) {
            OSRestoreInterrupts(enabled);
            return FALSE;
        }

        if (block->state == 4) {
            ResumeFromHere = 3;
        }
        if (block->state == 5) {
            ResumeFromHere = 4;
        }
        if (block->state == 6) {
            ResumeFromHere = 1;
        }
        if (block->state == 11) {
            ResumeFromHere = 2;
        }
        if (block->state == 7) {
            ResumeFromHere = 7;
        }

        executing = &DummyCommandBlock;
        block->state = 10;
        if (block->callback) {
            (block->callback)(-3, block);
        }
        if (callback) {
            (callback)(0, block);
        }
        stateReady();
        break;
    }

    OSRestoreInterrupts(enabled);
    return TRUE;
}

static void cbForCancelSync(s32 result, DVDCommandBlock *block);

/**
 * @note Address: 0x800DADB8
 * @note Size: 0xAC
 * @note Match: 100% (fuzzy)
 */
s32 DVDCancel(volatile DVDCommandBlock *block) {
    BOOL result;
    s32 state;
    u32 command;
    BOOL enabled;

    result = DVDCancelAsync((DVDCommandBlock *) block, cbForCancelSync);
    if (result == FALSE) {
        return -1;
    }

    enabled = OSDisableInterrupts();

    for (;;) {
        state = ((volatile DVDCommandBlock *)block)->state;

        if (state == DVD_STATE_END || state == DVD_STATE_FATAL_ERROR || state == DVD_STATE_CANCELED) {
            break;
        }

        if (state == DVD_STATE_COVER_CLOSED) {
            command = ((volatile DVDCommandBlock *)block)->command;

            if (command == 4 || command == 5 || command == 13 || command == 15) {
                break;
            }
        }

        OSSleepThread(&__DVDThreadQueue);
    }

    OSRestoreInterrupts(enabled);
    return 0;
}

/**
 * @note Address: 0x800DAE64
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 */
static void cbForCancelSync(s32 result, DVDCommandBlock *block) {
    OSWakeupThread(&__DVDThreadQueue);
}

extern volatile BOOL PauseFlag;
extern volatile BOOL PausingFlag;
extern OSAlarm ResetAlarm; /* see dolphin/dvd/DvdRuntimeState.c's own real storage definition */

/* Fused 2026-09-12 from 3 address-contiguous split files (this file's own
 * former content, dvd_10.c, DVDTestAlarm.c) spanning 0x800DAE88-0x800DB0DC
 * - all real verbatim pikmin2 dvd.c ports, each landed as an __OSReboot
 * dependency. Each piece's own "own file, not contiguous with any claimed
 * sibling" comment was true only relative to dvd_5.c/dvd_1.c specifically,
 * not to each other - they were always directly address-contiguous. */

/**
 * @note Address: 0x800DAE88
 * @note Size: 0x8
 * @note Match: 100% (fuzzy)
 *
 * Matches pikmin2's real DVDGetCurrentDiskID (`return
 * (DVDDiskID*)OSPhysicalToCached(0);`); the constant 0x80000000 folded
 * in below is that macro's compile-time result.
 */
DVDDiskID* DVDGetCurrentDiskID(void) {
    return (DVDDiskID*)OSPhysicalToCached(0);
}

/**
 * @note Address: 0x800DAE90
 * @note Size: 0xF8
 * @note Match: 85.35% (fuzzy)
 *
 * Real verbatim port of pikmin2's own DVDCheckDisk (exact 0xF8-byte
 * size match, same jump-table dispatch on state+1 and the same
 * __DIRegs[1] cover-register bit tests). Re-examined during this fusion
 * via raw_bytes_match (not just the old "TRUE 100%" claim) - actually
 * NonMatching: our compile is 244 bytes vs retail's 248, diverging from
 * the very first instruction, with a real relocation-position swap on
 * `ResumeFromHere`. Real logic/control-flow/switch-case values all
 * confirmed correct against pikmin2 - a genuine pre-existing gap this
 * cluster's old comment overclaimed, not introduced or worsened by this
 * fusion (carried over byte-identical to the pre-fusion baseline). Not
 * chased further this pass.
 */
BOOL DVDCheckDisk(void) {
    BOOL enabled;
    s32 result;
    s32 state;
    u32 coverReg;

    enabled = OSDisableInterrupts();

    if (FatalErrorFlag) {
        state = -1;
    } else if (PausingFlag) {
        state = 8;
    } else if (executing == NULL) {
        state = 0;
    } else if (executing == &DummyCommandBlock) {
        state = 0;
    } else {
        state = executing->state;
    }

    switch (state) {
    case 1:
    case 9:
    case 10:
    case 2:
        result = TRUE;
        break;

    case -1:
    case 11:
    case 7:
    case 3:
    case 4:
    case 5:
    case 6:
        result = FALSE;
        break;

    case 0:
    case 8:
        coverReg = __DIRegs[1];
        if (((coverReg >> 2) & 1) || (coverReg & 1)) {
            result = FALSE;
        } else if (ResumeFromHere != 0) {
            result = FALSE;
        } else {
            result = TRUE;
        }
    }

    OSRestoreInterrupts(enabled);

    return result;
}

/**
 * @note Address: N/A (pikmin2)
 * @note Size: 0x24
 *
 * Real Dolphin SDK static helper, inlined below into
 * DVDCancelAllAsync's own single call site (no standalone address in
 * pikmin2 either).
 */
static void DVDPause(void) {
    BOOL level;

    level = OSDisableInterrupts();
    PauseFlag = TRUE;
    if (executing == NULL) {
        PausingFlag = TRUE;
    }
    OSRestoreInterrupts(level);
}

/**
 * @note Address: N/A (pikmin2)
 * @note Size: 0x2C
 *
 * Real Dolphin SDK function (dolphin/dvd/dvd.c). Has its own separate,
 * real, non-static address elsewhere (already landed verbatim as
 * DVDResume in dolphin/dvd/dvd_1.c) - but -inline auto ALSO inlines it
 * here at this one call site inside DVDCancelAllAsync (confirmed via
 * disasm cross-check: no `bl DVDResume` appears in
 * __DVDPrepareResetAsync's compiled body, just the same
 * OSDisableInterrupts/PauseFlag/PausingFlag/stateReady/
 * OSRestoreInterrupts sequence as the real DVDResume source). Named
 * distinctly here (not `DVDResume`) to avoid a multiply-defined-symbol
 * link error against the already-landed real global of the same name.
 */
static void DVDResumeHelper(void) {
    BOOL level;

    level = OSDisableInterrupts();
    PauseFlag = FALSE;
    if (PausingFlag) {
        PausingFlag = FALSE;
        stateReady();
    }
    OSRestoreInterrupts(level);
}

/**
 * @note Address: N/A (pikmin2)
 * @note Size: 0x74
 *
 * Real Dolphin SDK static helper, inlined below into
 * __DVDPrepareResetAsync's own single call site (no standalone address
 * in pikmin2 either).
 */
static BOOL DVDCancelAllAsync(DVDCBCallback callback) {
    BOOL enabled;
    DVDCommandBlock* p;
    BOOL retVal;

    enabled = OSDisableInterrupts();
    DVDPause();

    while ((p = (DVDCommandBlock*)__DVDPopWaitingQueue()) != NULL) {
        DVDCancelAsync(p, NULL);
    }

    if (executing) {
        retVal = DVDCancelAsync(executing, callback);
    } else {
        retVal = TRUE;
        if (callback) {
            (*callback)(0, NULL);
        }
    }

    DVDResumeHelper();
    OSRestoreInterrupts(enabled);
    return retVal;
}

/**
 * @note Address: 0x800DAF88
 * @note Size: 0x11C
 * @note Match: 87.03% (fuzzy)
 *
 * Real verbatim port of pikmin2's own __DVDPrepareResetAsync (exact
 * 0x11C-byte size match). RE-EXAMINED (the file's earlier "just a
 * PauseFlag relocation swap" framing undersold this - 12 real word
 * diffs, not 1): (1) prologue order - retail computes `mflr r0` and
 * spills it to `0x4(r1)` BEFORE `stwu r1,-0x20(r1)` moves the stack;
 * this compile does the `stwu` first, `mflr`/spill after (mirrored in
 * the epilogue's restore order too); (2) the inlined
 * `DVDCancelAllAsync`'s `(*callback)(0, NULL)` indirect call compiles
 * via `mtlr r12`/`blrl` in retail vs this compile's `mtctr r12`/`bctrl`
 * - a different indirect-call-instruction selection for the exact same
 * C-level function-pointer call; (3) the inlined `DVDResumeHelper`
 * schedules its `PauseFlag = FALSE` store before vs after saving
 * `OSDisableInterrupts()`'s return value into its saved register. All
 * 3 are MWCC -O4 scheduling/instruction-selection choices across 2
 * inlined `static` helpers, not a logic difference (every branch
 * target and callee already confirmed correct) - not chased further
 * this pass; the prologue-order and blrl-vs-bctrl differences in
 * particular look like genuine compiler heuristics tied to this
 * specific inlining shape, worth a fresh look if this cluster is
 * revisited.
 */
void __DVDPrepareResetAsync(DVDCBCallback callback) {
    BOOL enabled;

    enabled = OSDisableInterrupts();

    __DVDClearWaitingQueue();

    if (Canceling) {
        CancelCallback = callback;
    } else {
        if (executing) {
            executing->callback = NULL;
        }

        DVDCancelAllAsync(callback);
    }

    OSRestoreInterrupts(enabled);
}

/**
 * @note Address: 0x800DB0A4
 * @note Size: 0x38
 * @note Match: 71.29% (fuzzy)
 *
 * Real verbatim port of pikmin2's own dvd.c __DVDTestAlarm (same exact
 * 0x38 size).
 *
 * NonMatching, same compiled size (0x38). Real logic 100% confirmed
 * correct. Retail's own prologue DEFERS its stack-frame allocation:
 * `mflr r0` comes first with no frame at all, the ResetAlarm comparison
 * runs frame-less, and `stwu r1,-8(r1)` only appears right before the
 * `bl __DVDLowTestAlarm` branch (i.e. only the path that actually needs
 * a saved LR pays for a frame) - this compile always allocates the full
 * frame up front. Tried both a ternary and an explicit if/return shape,
 * zero difference either way - a genuine -O4 conditional-frame-
 * allocation tie-break, not chased further by hand.
 */
BOOL __DVDTestAlarm(const OSAlarm *alarm) {
    if (alarm == &ResetAlarm) {
        return TRUE;
    }
    return __DVDLowTestAlarm(alarm);
}
