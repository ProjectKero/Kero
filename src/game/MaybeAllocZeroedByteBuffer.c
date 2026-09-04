#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"
#include "game/MaybeAllocZeroedByteBuffer.h"

/**
 * @note Address: 0x8013F0A0
 * @note Size: 0x50
 *
 * Allocates a `width*height`-byte buffer via GameHeapAlloc and zeroes
 * it on success. The first argument is completely dead - never read,
 * matching the project's other "unused leading argument" forwarders
 * (e.g. game/MaybeForwardActorInitValue11.c). Real struct/field names
 * and purpose (likely a 2D byte grid, given the height*width product)
 * are unconfirmed; no caller found yet. TRUE 100% via raw_bytes_match.
 */
void *MaybeAllocZeroedByteBuffer(void *unused, s32 width, s32 height) {
    s32 size = height * width;
    void *buf = GameHeapAlloc(size);

    if (buf != NULL) {
        memset(buf, 0, size);
    }
    return buf;
}
