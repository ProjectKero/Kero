#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <string.h>
#include "game/game.h"

/* Same struct game/StreamBuffer.c's own ServiceStreamBuffer wraps (block/
 * limit/writePos/cachedReadPtr/cachedAvail/flag, identical offsets), but
 * this cluster's own instances (see game/fn_8012E70C.c) additionally
 * reserve a real backing data buffer right after the header, at +0x60 -
 * confirmed via this function's own direct DVD-read destination address.
 * Kept as a separate local definition (not a shared header - game/
 * StreamBuffer.c's own struct isn't exported) since the 2 files were
 * landed independently; same field roles either way. */
typedef struct StreamBuffer {
    DVDCommandBlock block; /* 0x00 */
    u8 unk_30[4];
    u32 limit;         /* 0x34 */
    u8 unk_38[8];
    u32 writePos;       /* 0x40 */
    u8 *cachedReadPtr;   /* 0x44 */
    u16 cachedAvail;      /* 0x48 */
    u16 flag;              /* 0x4A */
    u8 unk_4C[0x14];
    u8 data[0x800];         /* 0x60 */
} StreamBuffer; /* size 0x860 */

extern int fn_800D84E0(DVDCommandBlock *block, void *addr, u32 length, int offset, int prio);
extern int fn_800D85D0(DVDCommandBlock *block, void *addr, u32 length, int prio);
extern BOOL g_useSyncDvdRead; /* selects sync (fn_800D85D0) vs async (fn_800D84E0) DVD read path; role understood, exact SDK name unconfirmed - see game/StreamBuffer.c */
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
 * Both DVD-read call sites reproduce the exact same real "skips r6"
 * calling-convention quirk ServiceStreamBuffer's own already-landed
 * calls to fn_800D84E0/fn_800D85D0 have (see that file's own comment) -
 * not independently resolved here either. On a negative DVD status,
 * returns however many bytes were already consumed rather than erroring
 * out (matches every early-return path here breaking straight out
 * without touching `total` further).
 *
 * TRUE 100% (elfutil.py rawdiff: IDENTICAL, verified against a real
 * retail relocatable object recovered by temporarily un-claiming this
 * range's splits.txt entry and re-splitting). Despite superficially
 * looking like it should inherit ServiceStreamBuffer's own unresolved
 * "skips r6" DVD-read-argument residual (see game/StreamBuffer.c's
 * comment) for its own 2 analogous call sites, it doesn't - whatever
 * causes that residual there isn't triggered here. No confirmed caller
 * yet.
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
            status = fn_800D85D0(&stream->block, dst, chunkSize, 2);
        } else {
            fn_800D84E0(&stream->block, dst, chunkSize, 0, 2);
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
            status = fn_800D85D0(&stream->block, stream->data, tailSize, 2);
        } else {
            fn_800D84E0(&stream->block, stream->data, tailSize, 0, 2);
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
