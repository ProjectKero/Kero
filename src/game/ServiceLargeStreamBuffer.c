#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <string.h>
#include "game/game.h"
#include "game/StreamBuffer.h"

/* See game/StreamBuffer.c's own extern comment for the full resolved
 * evidence chain - confirmed at both this file's own real call sites too:
 * retail takes the ASYNC path when nonzero, SYNC when zero. */
extern BOOL g_useAsyncDvdRead;
extern DvdStreamStatusCallback g_dvdStreamStatusCallback;

/**
 * @note Address: 0x8012E88C
 * @note Size: 0x24C
 * @note Match: 100%
 *
 * TRUE 100% (raw_bytes_match: IDENTICAL).
 *
 * A bigger-transfer sibling of game/StreamBuffer.c's own
 * ServiceStreamBuffer, over the same kind of stream-buffer struct
 * (extended here with its own real +0x60 backing data buffer - see this
 * file's own struct comment). Serves `count*elemSize` bytes into `dst`:
 * first from whatever's already cached (`stream->cachedReadPtr`/
 * `cachedAvail`, identical shape to ServiceStreamBuffer), then - if that
 * wasn't enough - reads any whole 0x800-byte blocks needed DIRECTLY into
 * `dst` (skipping the cache buffer entirely, since a whole aligned block
 * doesn't need to be staged), then finally, for the sub-block remainder,
 * does one more DVD read into the stream's own internal buffer and
 * memcpy's the needed tail out of it (exactly ServiceStreamBuffer's own
 * single-block behavior) so the leftover stays cached for the next call.
 * On a negative DVD status, returns the raw status code directly rather
 * than `total` (same real bug/behavior as ServiceStreamBuffer).
 *
 * Landed via the same fix family as ServiceStreamBuffer applied at both
 * read call sites (single-trailing-return restructure, the negative-
 * status-returns-raw-status fix, the `!g_useAsyncDvdRead` sync/async branch
 * selection, the DVD_STATE_END if/else shape + OR-split for the polling
 * loop, and a
 * `u32 offset = stream->writePos;` local reused for both branches' offset
 * arg), plus 2 fixes specific to this file:
 * - `numBlocks` is `(transferSize - total) / 0x800` (real division, not
 *   `>> 11`) - retail's `srawi`+`addze.` is the signed-division-by-
 *   power-of-2 rounding correction a plain shift never emits. The
 *   resulting `numBlocks << 11` byte count is passed inline as the sync
 *   call's length argument (no named local - that branch never needs the
 *   value again), while the async branch DOES need a named `chunkSize`
 *   local, since the polling loop's DVD_STATE_END case reuses it
 *   (`status = chunkSize`) after the value must survive past the call.
 * - The tail block's finalChunk/cachedAvail computation genuinely
 *   round-trips the DVD status through `stream->flag` (retail `sth`-
 *   stores `status` there, then re-`lhz`-loads it 3 separate times)
 *   rather than through a local variable - confirmed via direct disasm,
 *   not a stylistic choice. `stream->flag`'s real purpose here is
 *   evidently a transient last-read-size scratch field, distinct from the
 *   boolean-looking `self->flag = 0` role it plays in ServiceStreamBuffer;
 *   not renamed here since StreamBuffer.h's `flag` name is otherwise
 *   5-copy-consistent across every StreamBuffer-shaped file and a rename
 *   would need cross-checking all of them first.
 */
s32 ServiceLargeStreamBuffer(void *dst, u32 elemSize, u32 count, StreamBuffer *stream) {
    s32 transferSize = elemSize * count;
    s32 total = 0;
    s32 numBlocks;
    s32 status;
    s32 remaining;

    if (stream->cachedAvail != 0) {
        total = (stream->cachedAvail < transferSize) ? stream->cachedAvail : transferSize;
        memcpy(dst, stream->cachedReadPtr, total);
        stream->cachedReadPtr += total;
        dst = (u8 *) dst + total;
        stream->cachedAvail -= total;
    }

    if (total < transferSize) {
        numBlocks = (transferSize - total) / 0x800;
        if (numBlocks > 0) {
            stream->flag = 0;

            {
                u32 offset = stream->writePos;

                if (!g_useAsyncDvdRead) {
                    status = DVDReadPrio((DVDFileInfo *) stream, dst, numBlocks << 11, offset, 2);
                } else {
                    s32 chunkSize = numBlocks << 11;
                    DVDReadAsyncPrio((DVDFileInfo *) stream, dst, chunkSize, offset, NULL, 2);
                    for (;;) {
                        status = DVDGetCommandBlockStatus(&stream->block);
                        if (status != DVD_STATE_END) {
                            if (status < 0) {
                                continue;
                            }
                            if (status >= 0xC) {
                                continue;
                            }
                        } else {
                            status = chunkSize;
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
            total += status;
            dst = (u8 *) dst + status;
            stream->writePos += status;
        }

        remaining = transferSize - total;
        if (remaining > 0) {
            s32 tailSize = 0x800;
            u32 offset = stream->writePos;
            s32 avail = stream->limit - offset;
            if (avail <= 0x800) {
                tailSize = (avail + 0x1F) & ~0x1F;
            }

            if (!g_useAsyncDvdRead) {
                status = DVDReadPrio((DVDFileInfo *) stream, stream->data, tailSize, offset, 2);
            } else {
                DVDReadAsyncPrio((DVDFileInfo *) stream, stream->data, tailSize, offset, NULL, 2);
                for (;;) {
                    status = DVDGetCommandBlockStatus(&stream->block);
                    if (status != DVD_STATE_END) {
                        if (status < 0) {
                            continue;
                        }
                        if (status >= 0xC) {
                            continue;
                        }
                    } else {
                        status = tailSize;
                        break;
                    }
                    if (g_dvdStreamStatusCallback) {
                        g_dvdStreamStatusCallback(status);
                    }
                }
            }

            if (status < 0) {
                return status;
            }

            stream->flag = status;
            stream->writePos += stream->flag;
            stream->cachedReadPtr = stream->data;

            {
                s32 finalChunk = (stream->flag < remaining) ? stream->flag : remaining;
                memcpy(dst, stream->cachedReadPtr, finalChunk);
                stream->cachedReadPtr += finalChunk;
                total += finalChunk;
                stream->cachedAvail = stream->flag - finalChunk;
            }
        }
    }

    return total;
}
