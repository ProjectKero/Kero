#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <string.h>
#include "game/game.h"
#include "game/StreamBuffer.h"

extern BOOL g_useSyncDvdRead; /* selects sync (DVDReadPrio) vs async (DVDReadAsyncPrio) DVD read path */
extern DvdStreamStatusCallback g_dvdStreamStatusCallback;

/* UPDATED 2026-09-05: fn_800D84E0/fn_800D85D0 are now landed as the real
 * dolphin/dvd/dvdfs.c DVDReadAsyncPrio/DVDReadPrio (see
 * dolphin/dvd/dvdfs_2.c, confirmed via m2c + cross-referenced against
 * pikmin2's own dvdfs.c/dvd.h - exact size match, identical embedded
 * OSErrorLine line numbers/strings, identical DVDFileInfo field offsets).
 * DVDReadAsyncPrio's real signature is 6-arg
 * (fileInfo, addr, length, offset, callback, prio), NOT the 5-arg
 * (block, addr, length, prio)-shaped guess this file used before - the
 * previous "skips r6...likely an unmodeled 4th param" fix correctly found
 * that `offset` is `self->writePos` (loaded unconditionally via
 * `lwz r6, 0x40(self)` right after the g_useSyncDvdRead check, before
 * branching) but missed that retail's async arm reuses that SAME already-
 * loaded r6 as its own real `offset` argument too (not 0) - confirmed via
 * direct disasm of this function's own real bytes at 0x8012e5a0: the async
 * branch only overwrites r7 (`li r7, 0`, the real callback arg, genuinely
 * NULL) and r8 (`li r8, 2`, prio), leaving r6 untouched. Fixed both here.
 * Remaining residuals not yet re-verified against retail after this fix:
 * a DVD_STATE_END branch-merge gap (same class as
 * OpFindNthActorByTypeField0x16's) and a small tail-block placement gap. */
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

    {
        u32 offset = self->writePos;

        if (g_useSyncDvdRead) {
            status = DVDReadPrio((DVDFileInfo *) self, dst, remaining, offset, 2);
        } else {
            DVDReadAsyncPrio((DVDFileInfo *) self, dst, remaining, offset, NULL, 2);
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
    }

    if (status > 0) {
        self->writePos += status;
        total += status;
    }
    return total;
}
