#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <string.h>
#include "game/game.h"
#include "game/StreamBuffer.h"

extern BOOL g_useSyncDvdRead; /* selects sync (DVDReadPrio) vs async (DVDReadAsyncPrio) DVD read path */
extern DvdStreamStatusCallback g_dvdStreamStatusCallback;

/**
 * @note Address: 0x8012E88C
 * @note Size: 0x24C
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
 * Both DVD-read call sites reuse `stream->writePos`, already loaded into
 * r6, as DVDReadAsyncPrio's own `offset` argument too (real retail leaves
 * that load in place across the sync/async branch and simply never
 * overwrites it in the async arm - confirmed via direct disasm of this
 * function's own real bytes at 0x8012e88c, same pattern as
 * game/StreamBuffer.c's ServiceStreamBuffer) - NOT 0 as an earlier pass
 * here assumed; the async call's real 5th argument (callback) is a
 * genuine NULL, confirmed the same way (`li r7, 0`). On a negative DVD
 * status, returns however many bytes were already consumed rather than
 * erroring out (matches every early-return path here breaking straight
 * out without touching `total` further).
 *
 * CORRECTED 2026-09-03: this file previously claimed "TRUE 100%" here -
 * verified FALSE (116/162 raw diffs via elfutil.py against the real
 * retail object). Logic below is NOT confirmed correct, needs
 * re-investigation.
 *
 * UPDATED 2026-09-05: fn_800D84E0/fn_800D85D0 are now landed as the real
 * dolphin/dvd/dvdfs.c DVDReadAsyncPrio/DVDReadPrio (see
 * dolphin/dvd/dvdfs_2.c) - DVDReadAsyncPrio's real signature takes a
 * DVDCallback 5th argument (this file's own is genuinely NULL, not
 * omitted) and both calls' `offset` argument is `stream->writePos`, not
 * 0 - fixed at both call sites below via direct disasm cross-check. The
 * file's own deeper structural issues (116/162 raw diffs) are still not
 * re-investigated.
 */
s32 fn_8012E88C(void *dst, u32 elemSize, u32 count, StreamBuffer *stream) {
    s32 transferSize = elemSize * count;
    s32 total = 0;
    s32 numBlocks;
    s32 chunkSize;
    s32 status;
    s32 remaining;

    if (stream->cachedAvail != 0) {
        total = (stream->cachedAvail < transferSize) ? stream->cachedAvail : transferSize;
        memcpy(dst, stream->cachedReadPtr, total);
        stream->cachedReadPtr += total;
        dst = (u8 *) dst + total;
        stream->cachedAvail -= total;
    }

    if (total >= transferSize) {
        return total;
    }

    numBlocks = (transferSize - total) >> 11;
    if (numBlocks > 0) {
        chunkSize = numBlocks << 11;
        stream->flag = 0;

        if (g_useSyncDvdRead) {
            status = DVDReadPrio((DVDFileInfo *) stream, dst, chunkSize, stream->writePos, 2);
        } else {
            DVDReadAsyncPrio((DVDFileInfo *) stream, dst, chunkSize, stream->writePos, NULL, 2);
            for (;;) {
                status = DVDGetCommandBlockStatus(&stream->block);
                if (status == DVD_STATE_END) {
                    status = chunkSize;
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

        if (status < 0) {
            return total;
        }
        stream->writePos += status;
        dst = (u8 *) dst + status;
        total += status;
    }

    remaining = transferSize - total;
    if (remaining <= 0) {
        return total;
    }

    {
        s32 tailSize = 0x800;
        s32 avail = stream->limit - stream->writePos;
        if (avail <= 0x800) {
            tailSize = (avail + 0x1F) & ~0x1F;
        }

        if (g_useSyncDvdRead) {
            status = DVDReadPrio((DVDFileInfo *) stream, stream->data, tailSize, stream->writePos, 2);
        } else {
            DVDReadAsyncPrio((DVDFileInfo *) stream, stream->data, tailSize, stream->writePos, NULL, 2);
            for (;;) {
                status = DVDGetCommandBlockStatus(&stream->block);
                if (status == DVD_STATE_END) {
                    status = tailSize;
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

        if (status < 0) {
            return total;
        }

        stream->writePos += status;
        stream->cachedReadPtr = stream->data;

        {
            s32 finalChunk = (status < remaining) ? status : remaining;
            memcpy(dst, stream->cachedReadPtr, finalChunk);
            stream->cachedReadPtr += finalChunk;
            total += finalChunk;
            stream->cachedAvail = status - finalChunk;
        }
    }

    return total;
}
