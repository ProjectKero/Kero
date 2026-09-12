#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <dolphin/dvd/dvdlow.h>
#include "dolphin/dvd/dvdstate.h"

extern DVDCommandBlock *executing;
extern DVDCommandBlock DummyCommandBlock;
extern BOOL FatalErrorFlag;
extern vu32 Canceling;
extern DVDCBCallback CancelCallback;
extern OSBootInfo *bootInfo;
extern DVDBB2 BB2;

/**
 * @note Address: 0x800D88F8
 * @note Size: 0x94
 *
 * First-time decompile of a previously fully-unclaimed gap, already
 * referenced (as `fn_800D88F8`) from dolphin/dvd/dvd.c's own
 * cbForStateCheckID2 - confirmed here as pikmin2's real static
 * stateReadingFST (exact 0x94-byte size match, embedded OSPanic string
 * "dvd.c"/"DVDChangeDisk(): FST in the new disc is too big.   " matches
 * dvd.c's own doc comment on cbForStateCheckID2). Takes a genuinely-
 * dead `cmdBlock` parameter - same `DVDStateFunc`-compatible-signature
 * convention already confirmed on this file's own sibling stateCheckID3
 * (see that function's own comment in dolphin/dvd/dvd.c).
 *
 * NonMatching, 5/37 raw_bytes_match word-diffs, 8 bytes longer than
 * retail (0x98 vs retail's real 0x94) - a pure stack-frame-size tie:
 * retail's real frame is 0x10 bytes (r31 saved at +0xc), this compile's
 * is 0x18 (r31 saved at +0x14) - every non-prologue/epilogue
 * instruction is byte-identical. Tried `register`-qualifying the dead
 * `cmdBlock` parameter - no effect. Not chased further.
 */
void stateReadingFST(DVDCommandBlock *cmdBlock) {
    DVDLastState = stateReadingFST;

    if (bootInfo->fst_max_length < BB2.fst_length) {
        OSPanic("dvd.c", 650, "DVDChangeDisk(): FST in the new disc is too big.   ");
    }

    fn_800D75CC(bootInfo->fst_location, (BB2.fst_length + 0x1F) & ~0x1F, BB2.fst_position, cbForStateReadingFST);
}

/**
 * @note Address: 0x800D898C
 * @note Size: 0x8C
 *
 * Direct port of pikmin2's real static cbForStateReadingFST - confirmed
 * via disasm cross-check against pikmin2's own source (exact 0x8C-byte
 * size match), already referenced (as `fn_800D898C`) from dolphin/dvd/dvd.c's
 * own cbForStateCheckID2.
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

void stateTimeout(void) {
    __DVDStoreErrorCode(0x1234568);
    DVDReset();
    cbForStateError(0);
}

/**
 * @note Address: 0x800D8AF8
 * @note Size: 0x28
 *
 * Confirmed real name/behavior via m2c against pikmin2's real dvd.c
 * stateGettingError (address N/A there, but exact 0x28-byte size match).
 * Trivial one-line state entry: hands off to DVDLowRequestError with
 * cbForStateGettingError (dvd.c) as the completion callback. Address-
 * contiguous with this file's own stateTimeout immediately above
 * (0x800D8AF8) and with dvd.c's own range immediately after
 * (0x800D8AF8+0x28 == 0x800D8B20), so folded into this file rather than a
 * new sibling - same pattern as dvdlow.c's own contiguous-function
 * grouping.
 */
void stateGettingError(void) {
    DVDLowRequestError(cbForStateGettingError);
}
