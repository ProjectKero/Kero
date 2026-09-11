#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <dolphin/dvd/dvdqueue.h>
#include "dolphin/dvd/dvdstate.h"

/* Own file rather than combined with dvd_5.c/dvd_1.c - not address-
 * contiguous with either (0x800DA694 sits after dvd_5.c's end and before
 * DVDInquiryAsync's start in dvd_1.c, but dvd_5.c/dvd_1.c are themselves
 * not mutually contiguous with each other either). Real names/bodies
 * confirmed via exact-size match against ac-decomp/tww's real dvd.c
 * (DVDPrepareStreamAbsAsync 0xC4, DVDCancelStreamAsync 0xBC - was already
 * real-named/scope:global in symbols.txt, just unclaimed - DVDStopStreamAtEndAsync
 * 0xBC) and identical command constants (6/7/8) stored at the same
 * DVDCommandBlock offsets already established elsewhere in this cluster.
 * DVDStopStreamAtEndAsync is NOT static (unlike pikmin2's own copy) -
 * confirmed by the linker itself: a real caller (fn_800CDD30, still an
 * unclaimed auto blob) needs external linkage to it, matching ac-decomp/
 * tww's own non-static declaration instead. symbols.txt updated to
 * scope:global accordingly. */
extern volatile BOOL autoInvalidation;
extern volatile BOOL PauseFlag;

/* issueCommand (pikmin2/ac-decomp, Address: N/A) has no real address of
 * its own - retail's -O4/-inline auto fully inlines it at each of this
 * file's 3 call sites (confirmed via disasm: each caller repeats the full
 * autoInvalidation-check + push + stateReady body verbatim, not a real
 * `bl`), same pattern as dvd_1.c/dvd_5.c's own per-TU copies. */
static BOOL issueCommand(s32 prio, DVDCommandBlock *block) {
    BOOL level;
    BOOL result;

    if (autoInvalidation && (block->command == 1 || block->command == 4 || block->command == 5 || block->command == 14)) {
        DCInvalidateRange(block->buffer, block->length);
    }

    level = OSDisableInterrupts();

    block->state = 2;
    result = __DVDPushWaitingQueue(prio, (DVDQueue *)block);

    if ((executing == NULL) && (PauseFlag == FALSE)) {
        stateReady();
    }

    OSRestoreInterrupts(level);

    return result;
}

/**
 * @note Address: 0x800DA694
 * @note Size: 0xC4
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
 */
BOOL DVDStopStreamAtEndAsync(DVDCommandBlock *block, DVDCBCallback callback) {
    BOOL idle;

    block->command = 8;
    block->callback = callback;

    idle = issueCommand(1, block);
    return idle;
}
