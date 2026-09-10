#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <dolphin/dvd/dvdlow.h>
#include <dolphin/dvd/dvdqueue.h>
#include "dolphin/dvd/dvdstate.h"

#define DI_STATUS 0
#define DI_COVER_STATUS 1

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
extern DVDCommandBlock *executing;
extern BOOL PausingFlag;
extern BOOL FatalErrorFlag;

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

extern BOOL autoInvalidation;
extern BOOL PauseFlag;

/* issueCommand (pikmin2, Address: N/A) has no real address of its own -
 * retail's -O4/-inline auto fully inlines it at each call site, confirmed
 * via disasm before writing. Kept as its own static function (matching
 * pikmin2 exactly) so -inline auto folds it, same pattern as InitMetroTRK/
 * TRKInitializeEndian elsewhere in this project. */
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

BOOL DVDInquiryAsync(DVDCommandBlock *block, DVDDriveInfo *info, DVDCBCallback callback) {
    BOOL idle;

    block->command = 14;
    block->buffer = (void *)info;
    block->length = sizeof(DVDDriveInfo);
    block->transferred_size = 0;
    block->callback = callback;

    idle = issueCommand(2, block);
    return idle;
}

s32 DVDSetAutoInvalidation(s32 newValue) {
    s32 old = autoInvalidation;

    autoInvalidation = newValue;

    return old;
}

/**
 * @note Address: 0x800DAAEC
 * @note Size: 0x50
 *
 * Confirmed real name/behavior via m2c against pikmin2's real dvd.c
 * DVDResume (exact 0x50-byte size match) - already flagged by real name in
 * this project's own dolphin/dvd/dvdlow.h comment (formerly declared there
 * as fn_800DAAEC) and referenced from dolphin/os/OSReboot.c's own comment,
 * just not independently landed until now. Clears PauseFlag and, if a pause was pending
 * (PausingFlag), resumes the state machine via stateReady(). Address-
 * contiguous with this file's own range immediately after (DVDResume ends
 * exactly where DVDCancelAsync begins, 0x800DAAEC+0x50 == 0x800DAB3C) -
 * appended here rather than a new sibling.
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
