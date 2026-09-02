#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <string.h>
#include "game/game.h"

/* wraps a DVDCommandBlock with ring-buffer bookkeeping; field roles are
 * understood from disasm (limit/writePos gate how much of the buffer has
 * been DVD-read in, cachedReadPtr/cachedAvail serve already-fetched bytes
 * out to callers), exact original field names unconfirmed */
typedef struct StreamBuffer {
    DVDCommandBlock block; /* 0x00 */
    u8 unk_30[4];
    u32 limit;   /* 0x34 */
    u8 unk_38[8];
    u32 writePos;     /* 0x40 */
    u8* cachedReadPtr; /* 0x44 */
    u16 cachedAvail;   /* 0x48 */
    u16 flag;          /* 0x4A */
} StreamBuffer;

extern int fn_800D84E0(DVDCommandBlock* block, void* addr, u32 length, int offset, int prio);
extern int fn_800D85D0(DVDCommandBlock* block, void* addr, u32 length, int prio);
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
