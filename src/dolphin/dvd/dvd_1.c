#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <dolphin/dvd/dvdlow.h>
#include <dolphin/dvd/dvdqueue.h>

#define DI_STATUS 0
#define DI_COVER_STATUS 1

/* left extern (not claimed via splits.txt) - not contiguous with each other
 * (0x8029C338/0x8029C348, other not-yet-confirmed globals sit between them),
 * same safe fallback as CommandList/NextCommandNumber in dvdlow_1.c. */
extern u32 ResetRequired;
extern u32 ResumeFromHere;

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
extern void stateReady(void);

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
