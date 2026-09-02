#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"

/**
 * @note Address: 0x800A6378
 * @note Size: 0x64
 *
 * Allocates a `count*0x60+0xC`-byte buffer via GameHeapAlloc, zeroes
 * the whole thing, and (on success) stores `count` at offset 0 -
 * looks like a generic "counted array of 0x60-byte elements, 0xC-byte
 * header" allocator (a 0x60-byte element stride shows up elsewhere in
 * this project's render-slot/actor clusters, but not independently
 * confirmed here). Confirmed via ground-truth disasm
 * (build/GKREB2/asm/auto_01_800A6378_text.s): logic/field-offsets 100%
 * correct, raw_bytes_match 6/25 - a pure register-choice tie-break
 * (retail keeps `size` in r30/`buf` in r31, this compile picks the
 * opposite pairing; tried swapping declaration order and `register`
 * hints on both locals, neither changed MWCC's choice) - same
 * not-per-function-closable -O4 class documented elsewhere in this
 * project, not chased further. Sole caller (fn_800AD8F8, itself
 * unnamed) not investigated - real purpose/element type not
 * confirmed, hence the Maybe prefix.
 */
void *MaybeAllocCountedArray(s32 count) {
    s32 size = count * 0x60 + 0xC;
    void *buf = GameHeapAlloc(size);

    if (buf != NULL) {
        memset(buf, 0, size);
        *(s32 *) buf = count;
    }

    return buf;
}
