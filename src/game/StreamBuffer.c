#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <string.h>
#include "game/game.h"
#include "game/GameStates.h"
#include "game/main.h"
#include "game/GameSystem.h"
#include "game/DvdReadMode.h"
#include "game/StreamBuffer.h"
#include "game/CloseStreamBufferSlot.h"
#include "game/OpenDvdAudioStream.h"
#include "game/SeekStreamBufferSlot.h"
#include "game/macros.h"

/* Small data, defined last-first: MWCC emits it in reverse order. */
DvdStreamStatusCallback g_dvdStreamStatusCallback;
u8 g_streamBufferMask;

/* Every non-error exit funnels through one shared tail (`mr r3, r30` +
 * epilogue) rather than a `return total;` at each early-out, so the
 * early-outs are nested `if (total < size) { ... if (remaining > 0) { ... } }`
 * guards. On a negative DVD status the raw status code is returned directly
 * (`if (status < 0) return status;`); the update-and-fold-into-total step only
 * runs for status >= 0. The sync/async branch selects on
 * `!g_useAsyncDvdRead`. The async status-polling loop checks
 * `status != DVD_STATE_END` as an if/else (`{ ...range-check... } else {
 * status = remaining; break; }`), and `status < 0 || status >= 0xC` is split
 * into 2 separate `if`s. */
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
        total = MIN(self->cachedAvail, size);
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
