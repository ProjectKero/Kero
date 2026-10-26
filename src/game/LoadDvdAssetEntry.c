#include <dolphin/types.h>
#include <stddef.h>

#include "game/LoadDvdAssetEntry.h"
#include "doom/z_zone.h"
#include "game/OpenAndReadDvdAudioStream.h"
#include "game/InflateBuffer.h"

/**
 * @note Address: 0x800A112C
 * @note Size: 0xD4
 * @note Match: 100%
 *
 * If `src` is an "LZ" block (a 32-bit little-endian size after the tag,
 * then a zlib stream), inflates it into a new heap buffer, storing the
 * decompressed size to `sizeOut` if given. Returns NULL if it isn't
 * compressed or the allocation or inflate fails.
 */
void *DecompressLzBuffer(void *src, s32 srcSize, s32 *sizeOut) {
    u8 *bytes = src;
    void *decompressed = NULL;

    if (bytes[0] == 'L' && bytes[1] == 'Z') {
        s32 size = bytes[2] + (bytes[3] << 8) + (bytes[4] << 16) + (bytes[5] << 24);

        decompressed = Z_Malloc(size);
        if (decompressed != NULL) {
            if (InflateBuffer(decompressed, &size, bytes + 6, srcSize - 6) != 0) {
                FREE(decompressed);
            }
            if (sizeOut != NULL) {
                *sizeOut = size;
            }
        }
    }
    return decompressed;
}

/**
 * @note Address: 0x800A1044
 * @note Size: 0xE8
 * @note Match: 100%
 *
 * The generic "load a DVD asset-table entry and decompress it" step used
 * throughout the top-level game-state `init` routines, e.g. LevelState,
 * FrontEndEntry, AllocActorFromKey.
 *
 * Reads the whole file at `path` into a fresh heap buffer
 * (OpenAndReadDvdAudioStream, which reads through one of 4 fixed DVD
 * stream slots), then inflates it with DecompressLzBuffer: the file is an
 * "LZ" tag, a little-endian u32 decompressed size (unlike nearly
 * everything else, which is big-endian) and a raw zlib 1.1.3 stream (see
 * game/InflateBuffer.c and game/zlib.h). The raw buffer is freed either
 * way. A file without the "LZ" tag is not passed through: the result is
 * NULL, so every asset loaded this way is compressed on disc. `*sizeOut`
 * gets the decompressed size whenever the output buffer was allocated,
 * even if the inflate then failed.
 */
void *LoadDvdAssetEntry(char **path, s32 *sizeOut) {
    u8 *raw = (u8 *) OpenAndReadDvdAudioStream(path, sizeOut);

    if (raw != NULL) {
        void *decompressed = DecompressLzBuffer(raw, *sizeOut, sizeOut);

        Z_Free(raw);
        raw = (u8 *) decompressed;
    }

    return raw;
}
