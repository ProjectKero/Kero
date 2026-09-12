#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <dolphin/dvd/dvdqueue.h>
#include "dolphin/dvd/dvdstate.h"

/* Own file rather than combined with dvd_2.c's cbForStateMotorStopped/
 * stateReady/stateBusy - one Object() spanning both real address ranges
 * created a cyclic link-order dependency with the auto blob between them
 * (dtk error: "Cyclic dependency encountered while resolving link order"),
 * same class of issue as dvd.c/dvd_2.c's own split (see kero_dvd_recovery
 * memory). */
extern DVDCommandBlock *executing;
extern volatile BOOL PauseFlag;

extern volatile BOOL autoInvalidation;

/* issueCommand (pikmin2, Address: N/A) has no real address of its own -
 * retail's -O4/-inline auto fully inlines it at each call site, confirmed
 * via disasm before writing. Kept as its own static function (matching
 * pikmin2 exactly) so -inline auto folds it, same pattern as dvd_1.c's own
 * copy (each TU that needs it gets its own inlined instance). */
static BOOL issueCommand(s32 prio, DVDCommandBlock *block) {
    BOOL level;
    BOOL result;

    if (autoInvalidation && (block->command == 1 || block->command == 4 || block->command == 5 || block->command == 14)) {
        DCInvalidateRange(block->buffer, block->length);
    }

    level = OSDisableInterrupts();

    block->state = 2;
    result = __DVDPushWaitingQueue(prio, (DVDQueue*)block);

    if ((executing == NULL) && (PauseFlag == FALSE)) {
        stateReady();
    }

    OSRestoreInterrupts(level);

    return result;
}

/**
 * @note Address: 0x800DA414
 * @note Size: 0xDC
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
    block->buffer = addr;
    block->length = length;
    block->offset = offset;
    block->transferred_size = 0;
    block->callback = callback;

    idle = issueCommand(prio, block);
    return idle;
}

/**
 * @note Address: 0x800DA4F0 (fn_800DA4F0 - bonus find, renamed via exact
 * size match against pikmin2's DVDReadAbsAsyncForBS)
 * @note Size: 0xD0
 */
BOOL DVDReadAbsAsyncForBS(DVDCommandBlock *block, void *addr, s32 length, s32 offset, DVDCBCallback callback) {
    BOOL idle;

    block->command = 4;
    block->buffer = addr;
    block->length = length;
    block->offset = offset;
    block->transferred_size = 0;
    block->callback = callback;

    idle = issueCommand(2, block);
    return idle;
}

/**
 * @note Address: 0x800DA5C0
 * @note Size: 0xD4
 */
BOOL DVDReadDiskID(DVDCommandBlock *block, DVDDiskID *diskID, DVDCBCallback callback) {
    BOOL idle;

    block->command = 5;
    block->buffer = diskID;
    block->length = sizeof(DVDDiskID);
    block->offset = 0;
    block->transferred_size = 0;
    block->callback = callback;

    idle = issueCommand(2, block);
    return idle;
}
