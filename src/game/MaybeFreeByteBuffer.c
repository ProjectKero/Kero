#include <dolphin/types.h>
#include "game/GameHeap.h"

/**
 * @note Address: 0x8013F06C
 * @note Size: 0x34
 *
 * First-time decompile of a previously fully-unclaimed gap. Real
 * zlib default deallocator (`zcfree`'s own `free(ptr)` one-liner,
 * confirmed via src/zlib/inflate.c's own top comment: materialized as
 * `z->zfree`'s fallback value alongside the already-landed
 * MaybeAllocZeroedByteBuffer as `z->zalloc`'s own fallback). The
 * `opaque` argument (zlib's own per-stream user-data pointer) is never
 * read - just forwards `ptr` to GameHeapFree.
 *
 * NonMatching: real logic 100% confirmed (the sole real call matches
 * exactly). Retail keeps `opaque` alive across the `GameHeapFree` call
 * (saved to r31 beforehand) and compares it against 0 afterward, but
 * never branches or otherwise acts on the result - a real, inert
 * leftover check (tried an empty `if (opaque)` block and a bare
 * discarded `opaque != 0;` expression statement; MWCC eliminates both
 * completely regardless of phrasing, unlike this project's other
 * confirmed load-bearing inert-perturbation cases). 8/13 real word
 * diffs, not chased further.
 */
void MaybeFreeByteBuffer(void *opaque, void *ptr) {
    GameHeapFree(ptr);
}
