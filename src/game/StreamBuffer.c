#include <dolphin/types.h>
#include <dolphin/dvd.h>
#include <string.h>

#include "game/GameStates.h"
#include "game/GameSystem.h"
#include "game/StreamBuffer.h"
#include "game/CloseStreamBufferSlot.h"
#include "game/OpenDvdAudioStream.h"
#include "game/SeekStreamBufferSlot.h"
#include "game/macros.h"
#include "doom/z_zone.h"
#include "game/FormatLangSuffixedFilename.h"
#include "game/ServiceLargeStreamBuffer.h"
#include "game/OpenAndReadDvdAudioStream.h"
#include "game/GetStreamBufferLimit.h"

/* Small data, defined last-first: MWCC emits it in reverse order. */
DvdStreamStatusCallback g_dvdStreamStatusCallback;
u8 g_streamBufferMask;

/* A freshly opened slot: writing starts at the beginning and nothing read
 * is cached. */
static inline void RewindStreamBuffer(StreamBuffer *slot) {
    slot->writePos = 0;
    ResetStreamBufferCache(slot);
}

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

/* Opens `filename` in the first free stream slot, or returns NULL if every
 * slot is busy or the open fails. */
static inline StreamBuffer *OpenStreamBufferSlot(char *filename) {
    StreamBuffer *slot;
    s32 slotIndex;

    for (slotIndex = 0; slotIndex < 4; slotIndex++) {
        if (!((1 << slotIndex) & g_streamBufferMask)) {
            break;
        }
    }
    if (slotIndex >= 4) {
        return NULL;
    }

    slot = &g_streamBuffers[slotIndex];
    if (DVDOpen(filename, (DVDFileInfo *) slot)) {
        RewindStreamBuffer(slot);
        g_streamBufferMask |= 1 << slotIndex;
        return slot;
    }
    return NULL;
}

/**
 * @note Address: 0x8012EBD4
 * @note Size: 0xF0
 * @note Match: 100%
 *
 * Opens the file `*path` (with the language suffix filled in) on the first
 * free stream buffer and resets its read state, for reading as it plays
 * (THP movies). Returns the buffer, or NULL if none is free or the open
 * fails. OpenAndReadDvdAudioStream is the read-it-all counterpart.
 */
StreamBuffer *OpenDvdAudioStream(char **path, char *mode) {

    char filename[0x110];
    StreamBuffer *slot;
    s32 slotIndex;

    FormatLangSuffixedFilename(filename, *path);

    /* Inline copy of OpenStreamBufferSlot: calling it changes this function's code. */
    for (slotIndex = 0; slotIndex < 4; slotIndex++) {
        if (!((1 << slotIndex) & g_streamBufferMask)) {
            break;
        }
    }

    if (slotIndex >= 4) {
        return NULL;
    }

    slot = &g_streamBuffers[slotIndex];
    if (DVDOpen(filename, (DVDFileInfo *) slot)) {
        RewindStreamBuffer(slot);
        g_streamBufferMask |= 1 << slotIndex;
        return slot;
    }

    return NULL;
}

/**
 * @note Address: 0x8012EB44
 * @note Size: 0x90
 * @note Match: 100%
 *
 * `fseek`-shaped stream repositioning for one of the StreamBuffer
 * slots: `whence` 0/1/2 match the standard SEEK_SET/SEEK_CUR/SEEK_END
 * meanings (any other value returns -1) - SEEK_CUR's "current
 * position" is `writePos - cachedAvail`. Clamps the result to
 * `[0, slot->limit]`, stores it as the slot's new `writePos`, and
 * resets the cache (`flag`/`cachedAvail` both zeroed - `cachedReadPtr`
 * deliberately left stale, since `cachedAvail == 0` alone gates every
 * read of it elsewhere).
 */
s32 SeekStreamBufferSlot(StreamBuffer *slot, s32 offset, s32 whence) {
    s32 pos;

    switch (whence) {
        case 0:
            pos = offset;
            break;
        case 1:
            pos = offset + slot->writePos;
            if (slot->cachedAvail != 0) {
                pos -= slot->cachedAvail;
            }
            break;
        case 2:
            pos = offset + slot->limit;
            break;
        default:
            return -1;
    }

    if (pos > slot->limit) {
        pos = slot->limit;
    } else if (pos < 0) {
        pos = 0;
    }

    slot->writePos = pos;
    slot->flag = 0;
    slot->cachedAvail = 0;
    return pos;
}

/**
 * @note Address: 0x8012EAE0
 * @note Size: 0x64
 * @note Match: 100%
 *
 * Closes a DVD audio stream slot: calls the real SDK
 * `DVDClose((DVDFileInfo *)slot)`, then clears the slot's own busy bit
 * in `g_streamBufferMask` - the slot index is recovered from the pointer
 * difference against `g_streamBuffers`.
 */
void CloseStreamBufferSlot(StreamBuffer *slot) {

    DVDClose((DVDFileInfo *) slot);
    g_streamBufferMask &= ~(1 << (slot - g_streamBuffers));
}

/**
 * @note Address: 0x8012EAD8
 * @note Size: 0x8
 * @note Match: 100%
 *
 * How many bytes of the file a stream slot's reads may reach: the whole
 * file size, used to size the buffer that holds it.
 */
u32 GetStreamBufferLimit(StreamBuffer *slot) {
    return slot->limit;
}

/**
 * @note Address: 0x8012E88C
 * @note Size: 0x24C
 * @note Match: 100%
 *
 * A bigger-transfer sibling of game/StreamBuffer.c's own ServiceStreamBuffer,
 * over the same kind of stream-buffer struct (extended here with its own real
 * +0x60 backing data buffer - see this file's own struct comment). Serves
 * `count*elemSize` bytes into `dst`: first from whatever's already cached
 * (`stream->cachedReadPtr`/`cachedAvail`, identical shape to
 * ServiceStreamBuffer), then - if that wasn't enough - reads any whole
 * 0x800-byte blocks needed DIRECTLY into `dst` (skipping the cache buffer
 * entirely, since a whole aligned block doesn't need to be staged), then
 * finally, for the sub-block remainder, does one more DVD read into the
 * stream's own internal buffer and memcpy's the needed tail out of it
 * (exactly ServiceStreamBuffer's own single-block behavior) so the leftover
 * stays cached for the next call. On a negative DVD status, returns the raw
 * status code directly rather than `total` (same real bug/behavior as
 * ServiceStreamBuffer).
 *
 * `numBlocks` is `(transferSize - total) / 0x800` (real division, not `>>
 * 11`) - retail's `srawi`+`addze.` is the signed-division-by-power-of-2
 * rounding correction a plain shift never emits. The resulting `numBlocks <<
 * 11` byte count is passed inline as the sync call's length argument (no
 * named local), while the async branch uses a named `chunkSize` local, since
 * the polling loop's DVD_STATE_END case reuses it (`status = chunkSize`)
 * after the value must survive past the call. The tail block's
 * finalChunk/cachedAvail computation round-trips the DVD status through
 * `stream->flag` (retail stores `status` there via `sth`, then re-loads it 3
 * separate times via `lhz`) rather than through a local variable.
 * `stream->flag`'s real purpose here is evidently a transient last-read-size
 * scratch field, distinct from the boolean-looking `self->flag = 0` role it
 * plays in ServiceStreamBuffer; not renamed here since StreamBuffer.h's
 * `flag` name is otherwise 5-copy-consistent across every StreamBuffer-shaped
 * file and a rename would need cross-checking all of them first.
 */
s32 ServiceLargeStreamBuffer(void *dst, u32 elemSize, u32 count, StreamBuffer *stream) {
    s32 transferSize = elemSize * count;
    s32 total = 0;
    s32 numBlocks;
    s32 status;
    s32 remaining;

    if (stream->cachedAvail != 0) {
        total = MIN(stream->cachedAvail, transferSize);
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
                s32 finalChunk = MIN(stream->flag, remaining);
                memcpy(dst, stream->cachedReadPtr, finalChunk);
                stream->cachedReadPtr += finalChunk;
                total += finalChunk;
                stream->cachedAvail = stream->flag - finalChunk;
            }
        }
    }

    return total;
}

/**
 * @note Address: 0x8012E70C
 * @note Size: 0x180
 * @note Match: 100%
 *
 * Reads the whole language-suffixed file named by `*path` into a new heap
 * buffer through a free stream slot, storing its size in `*out`. Returns
 * the buffer, or NULL if no slot was free, the file wouldn't open, or the
 * allocation failed.
 */
void *OpenAndReadDvdAudioStream(char **path, s32 *out) {

    char filename[0x100];
    StreamBuffer *slot;
    void *buf = NULL;

    *out = 0;

    FormatLangSuffixedFilename(filename, *path);

    slot = OpenStreamBufferSlot(filename);
    if (slot != NULL) {
        u32 limit = slot->limit;

        buf = Z_Malloc(limit);
        if (buf != NULL) {
            *out = ServiceLargeStreamBuffer(buf, 1, limit, slot);
        }
        DVDClose((DVDFileInfo *) slot);
        g_streamBufferMask &= ~(1 << (slot - g_streamBuffers));
    }

    return buf;
}

/**
 * @note Address: 0x8012E5A0
 * @note Size: 0x16C
 * @note Match: 100%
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
int ServiceStreamBuffer(StreamBuffer* stream, void* dst, u32 size)
{
    int total = 0;
    int remaining;
    int avail;
    int status;

    if (stream->cachedAvail != 0) {
        total = MIN(stream->cachedAvail, size);
        memcpy(dst, stream->cachedReadPtr, total);
        stream->cachedReadPtr += total;
        dst = (u8*) dst + total;
        stream->cachedAvail -= total;
    }

    if (total < size) {
        remaining = size - total;
        avail = stream->limit - stream->writePos;
        if (remaining > avail) {
            remaining = avail;
        }
        if (remaining > 0) {
            stream->flag = 0;

            {
                u32 offset = stream->writePos;

                if (!g_useAsyncDvdRead) {
                    status = DVDReadPrio((DVDFileInfo *) stream, dst, remaining, offset, 2);
                } else {
                    DVDReadAsyncPrio((DVDFileInfo *) stream, dst, remaining, offset, NULL, 2);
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
                stream->writePos += status;
                total += status;
            }
        }
    }
    return total;
}

/**
 * @note Address: 0x8012E58C
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Drops the bytes cached from the last read, so the next
 * ServiceStreamBuffer reads straight from the disc.
 */
void ResetStreamBufferCache(StreamBuffer *stream) {
    stream->cachedAvail = 0;
    stream->flag = 0;
    stream->cachedReadPtr = NULL;
}

/**
 * @note Address: 0x8012E55C
 * @note Size: 0x30
 * @note Match: 100%
 */
s32 CancelStreamBufferRead(DVDCommandBlock *block) {
    if (block != NULL) {
        return DVDCancel(block);
    }
    return 0;
}
