#include <dolphin/types.h>
#include "game/LoadDvdAssetEntry.h"
#include "game/GameHeap.h"
#include "game/OpenAndReadDvdAudioStream.h"
#include "game/InflateBuffer.h"

/**
 * @note Address: 0x800A1044
 * @note Size: 0xE8
 * @note Match: 95.34%
 *
 * First-time decompile (was a bare `extern` in every caller, no Object()
 * of its own - a real, previously-unexamined gap: the generic "load a DVD
 * asset-table entry and decompress it" step used throughout the project's
 * top-level game-state `init` routines, e.g. game/LevelState.c,
 * game/HubTransitionEntry.c, game/AllocRenderSlotFromKey.c).
 *
 * Loads the raw file via `OpenAndReadDvdAudioStream(tableEntry, sizeOut)` (the shared
 * "open a DVD stream into one of 4 fixed slots and read it entirely into
 * a fresh heap buffer" helper - `tableEntry` is forwarded straight
 * through as its `desc` argument and never itself dereferenced here, a
 * genuine dead-as-far-as-THIS-function's-own-body first argument,
 * confirmed via direct disasm, not an m2c artifact). If that load
 * succeeds, checks the raw buffer's own first 2 bytes for the "LZ" magic
 * (0x4C 0x5A) - if present, decodes a little-endian u32 decompressed size
 * from bytes 2-5 (NOT big-endian, unlike virtually everything else in
 * this project - confirmed via the raw per-byte shift-and-add sequence in
 * the disasm: byte[2] | byte[3]<<8 | byte[4]<<16 | byte[5]<<24), allocates
 * a buffer of that size via GameHeapAlloc, and decompresses the payload
 * (everything past the 6-byte header) into it via `InflateBuffer` - a
 * single-shot zlib 1.1.3 `inflate` wrapper (see game/InflateBuffer.c/
 * game/zlib.h for the confirmed evidence this is real zlib, not a bespoke
 * LZ codec: the compressed payload right after this function's own 6-byte
 * "LZ"+size header is a real raw zlib/deflate stream). The raw compressed
 * buffer is freed either way (whether
 * or not the "LZ" magic matched, whether or not decompression succeeded);
 * if the magic DIDN'T match, the function returns NULL outright - it does
 * not pass through non-LZ-tagged assets uncompressed, so every asset
 * loaded through this path is assumed to always be LZ-compressed on disc.
 * `*sizeOut` is unconditionally overwritten with the final decompressed
 * size whenever the allocation succeeded (even if the decompress call
 * itself then failed) - matches retail's own real, slightly redundant
 * `sizeOut != NULL` guard on that final write, kept faithfully rather than
 * simplified away.
 *
 * UPDATED 2026-09-10: 84.59% -> 95.34% fuzzy (45 -> 16/59 instruction
 * mismatches, correct 232-byte size). The `|`-chained byte combine
 * compiled to `rlwimi` bit-merge instructions instead of retail's real
 * `slwi`+`add` sequence - rewriting the same expression with `+` instead
 * of `|` (bitwise-OR and add are equivalent here since the shifted bytes
 * never overlap) reproduced retail's exact instruction shape. Sole
 * remaining residual: `raw`/`sizeOut` land in the opposite pair of
 * callee-saved registers (r30/r31 swapped) - a plain register-role tie,
 * not chased further.
 */
void *LoadDvdAssetEntry(void *tableEntry, s32 *sizeOut) {
    u8 *raw = (u8 *) OpenAndReadDvdAudioStream(tableEntry, sizeOut);

    if (raw != NULL) {
        void *decompressed = NULL;
        s32 rawSize = *sizeOut;

        if (raw[0] == 'L' && raw[1] == 'Z') {
            s32 size = raw[2] + (raw[3] << 8) + (raw[4] << 16) + (raw[5] << 24);

            decompressed = GameHeapAlloc(size);
            if (decompressed != NULL) {
                if (InflateBuffer(decompressed, &size, raw + 6, rawSize - 6) != 0) {
                    GameHeapFree(decompressed);
                    decompressed = NULL;
                }
                if (sizeOut != NULL) {
                    *sizeOut = size;
                }
            }
        }

        GameHeapFree(raw);
        raw = (u8 *) decompressed;
    }

    return raw;
}
