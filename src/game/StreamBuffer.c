#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <string.h>
#include "game/game.h"
#include "game/fn_800D84E0.h"
#include "game/fn_800D85D0.h"
#include "game/StreamBuffer.h"

extern BOOL g_useSyncDvdRead; /* selects sync (fn_800D85D0) vs async (fn_800D84E0) DVD read path; role understood, exact SDK name unconfirmed */
extern DvdStreamStatusCallback g_dvdStreamStatusCallback;

int ServiceStreamBuffer(StreamBuffer* self, void* dst, u32 size)
{
    int total = 0;
    int remaining;
    int avail;
    int status;

    if (self->cachedAvail != 0) {
        total = (self->cachedAvail < size) ? self->cachedAvail : size;
        memcpy(dst, self->cachedReadPtr, total);
        self->cachedReadPtr += total;
        dst = (u8*) dst + total;
        self->cachedAvail -= total;
    }

    if (total >= size) {
        return total;
    }

    remaining = size - total;
    avail = self->limit - self->writePos;
    if (remaining > avail) {
        remaining = avail;
    }
    if (remaining <= 0) {
        return total;
    }

    self->flag = 0;

    if (g_useSyncDvdRead) {
        status = fn_800D85D0(&self->block, dst, remaining, 2);
    } else {
        fn_800D84E0(&self->block, dst, remaining, 0, 2);
        for (;;) {
            status = DVDGetCommandBlockStatus(&self->block);
            if (status == DVD_STATE_END) {
                status = remaining;
                break;
            }
            if (status < 0 || status >= 0xC) {
                continue;
            }
            if (g_dvdStreamStatusCallback) {
                g_dvdStreamStatusCallback(status);
            }
        }
    }

    if (status > 0) {
        self->writePos += status;
        total += status;
    }
    return total;
}
