#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>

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
