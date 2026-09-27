#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <string.h>
#include "game/game.h"
#include "game/GameSystem.h"
#include "game/DvdReadMode.h"
#include "game/StreamBuffer.h"

/**
 * @note Address: 0x8012E55C
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 */
s32 CancelStreamBufferRead(DVDCommandBlock *block) {
    if (block != NULL) {
        return DVDCancel(block);
    }
    return 0;
}

/**
 * @note Address: 0x8012E58C
 * @note Size: 0x14
 * @note Match: 100.00% (fuzzy)
 *
 * Drops the bytes cached from the last read, so the next
 * ServiceStreamBuffer reads straight from the disc.
 */
void ResetStreamBufferCache(StreamBuffer *self) {
    self->cachedAvail = 0;
    self->flag = 0;
    self->cachedReadPtr = NULL;
}

/* Selects between ServiceStreamBuffer's sync (DVDReadPrio) and async
 * (DVDReadAsyncPrio) DVD read path: confirmed via direct disasm of all 3
 * real call sites (this file + 2 in game/ServiceLargeStreamBuffer.c) that retail takes
 * the ASYNC path when this flag is NONZERO and the SYNC path when it's
 * zero - hence the name (was g_useSyncDvdRead, backwards from this
 * confirmed polarity, renamed 2026-09-05). RESOLVED: game/DvdReadMode.c's
 * SetSyncDvdRead/SetDvdReadMode (formerly SetAsyncDvdRead/SetDvdReadMode)
 * were cross-checked against this disasm and are consistent, not
 * conflicting - see that file's own extern comment for the full evidence
 * chain (every real caller of SetDvdReadMode(1) wants the async+polling
 * path specifically because the polling loop below services
 * g_dvdStreamStatusCallback, letting a lengthy loading-screen read detect a
 * disc error while it waits; SetSyncDvdRead() restores the plain-sync
 * default afterward). */
extern BOOL g_useAsyncDvdRead;
extern DvdStreamStatusCallback g_dvdStreamStatusCallback;

/* TRUE 100% (raw_bytes_match: IDENTICAL). Landed via 3 stacked real fixes
 * on top of the 2026-09-04 DVDReadAsyncPrio 6th-arg/offset-reuse fix:
 * (1) single-trailing-return restructure - retail funnels every non-error
 * exit through ONE shared tail (`mr r3, r30` + epilogue), not a separate
 * `return total;` at each early-out, so the early-outs became nested
 * `if (total < size) { ... if (remaining > 0) { ... } }` guards instead;
 * (2) a genuine logic gap - on a negative DVD status, retail returns the
 * raw status code directly (`if (status < 0) return status;`), not
 * `total`; the update-and-fold-into-total step only runs for status >= 0;
 * (3) the sync/async branch selects on `!g_useAsyncDvdRead` (see its own
 * extern comment above for the confirmed polarity) - fixed via
 * `if (!g_useAsyncDvdRead)`;
 * (4) the async status-polling loop's DVD_STATE_END check needed an
 * if/else shape (`if (status != DVD_STATE_END) { ...range-check... } else
 * { status = remaining; break; }`, not a leading `if (status ==
 * DVD_STATE_END) { ...; break; }`) to match retail's block layout, and the
 * `status < 0 || status >= 0xC` OR needed splitting into 2 separate `if`s
 * to close the final 2-word branch-polarity diff (register-tiebreak
 * playbook's positive-condition-nesting/OR-split lever). */
/**
 * @note Address: 0x8012E5A0
 * @note Size: 0x16C
 * @note Match: 100.00% (fuzzy)
 *
 * Services a read request against a StreamBuffer: first drains any bytes
 * already cached in the buffer, then, if more are still needed, issues a
 * DVD read for the remainder (sync via DVDReadPrio, or async via
 * DVDReadAsyncPrio plus a polling loop on DVDGetCommandBlockStatus,
 * selected by g_useAsyncDvdRead) up to the buffer's own writePos/limit
 * window. Returns the raw negative DVD status directly on a read error,
 * otherwise the total number of bytes copied into dst. The async polling
 * loop invokes g_dvdStreamStatusCallback once per poll, so a lengthy
 * loading-screen read can detect a mid-load disc error while it waits.
 */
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

    if (total < size) {
        remaining = size - total;
        avail = self->limit - self->writePos;
        if (remaining > avail) {
            remaining = avail;
        }
        if (remaining > 0) {
            self->flag = 0;

            {
                u32 offset = self->writePos;

                if (!g_useAsyncDvdRead) {
                    status = DVDReadPrio((DVDFileInfo *) self, dst, remaining, offset, 2);
                } else {
                    DVDReadAsyncPrio((DVDFileInfo *) self, dst, remaining, offset, NULL, 2);
                    for (;;) {
                        status = DVDGetCommandBlockStatus(&self->block);
                        if (status != DVD_STATE_END) {
                            if (status < 0) {
                                continue;
                            }
                            if (status >= 0xC) {
                                continue;
                            }
                        } else {
                            status = remaining;
                            break;
                        }
                        if (g_dvdStreamStatusCallback) {
                            g_dvdStreamStatusCallback(status);
                        }
                    }
                }
            }

            if (status < 0) {
                return status;
            }
            if (status > 0) {
                self->writePos += status;
                total += status;
            }
        }
    }
    return total;
}
