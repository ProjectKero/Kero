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

/* 2026-09-04: the old "skips r6...likely an unmodeled 4th param" comment
 * was right - fn_800D85D0's real signature is 5-arg
 * (block, addr, length, offset, prio), matching fn_800D84E0's own shape,
 * not the 4-arg (block, addr, length, prio) it was declared with. The
 * missing 4th arg is `self->writePos` - confirmed via retail loading it
 * (lwz r6, 0x40(self)) UNCONDITIONALLY right after the g_useSyncDvdRead
 * check, before branching, even though only the fn_800D85D0 arm reads
 * it - reproduced by hoisting it into a named `offset` local declared
 * outside the if/else. This closed the missing-argument bug (confirmed
 * via all 3 real call sites, 2 more in game/fn_8012E88C.c) and got the
 * block order right (fn_800D85D0 first/inline, matching retail's own
 * placement), but real residuals remain: retail keeps `offset`'s
 * register (r6) reserved through the async arm too (which never reads
 * it) forcing its own offset=0/prio=2 literals into r7/r8 instead of
 * reusing r6, our compile reuses r6 there since it correctly sees
 * `offset` is dead in that branch; plus a DVD_STATE_END branch-merge gap
 * (same class as OpFindNthActorByTypeField0x16's, not yet re-applied
 * here) and a small tail-block placement gap. raw_bytes_match 61/91
 * words (was un-fixable-by-construction before, since the call itself
 * was missing a real argument). Not chased further this pass. */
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
            status = fn_800D85D0(&self->block, dst, remaining, offset, 2);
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
    }

    if (status > 0) {
        self->writePos += status;
        total += status;
    }
    return total;
}
