#include <dolphin/types.h>
#include "game/fn_800A62B4.h"

/**
 * @note Address: 0x800A62B4
 * @note Size: 0x38
 * @note Match: 73.57%
 *
 * Sets or clears bit 0x8000 of `a[b*0x60]`'s own `+0x50` word, based on
 * whether `c` is nonzero. `a` (a 0x60-byte-stride table indexed by `b`)
 * is `g_actorManager+0x58` at its only known call site - the same table
 * fn_800A62EC/fn_800A631C (address-contiguous, both still undecompiled)
 * also take as their own first argument.
 *
 * NonMatching: logic/offsets fully confirmed, byte-length identical -
 * retail computes the record address via a separate `add` then a plain
 * immediate-offset `lwz`/`stw`, while this compiles the same arithmetic
 * into a combined-offset `addi` + indexed `lwzx`/`stwx` instead; the
 * same addressing-mode tie-break already documented for fn_800583C0/
 * fn_8008DD40 (tried both a hoisted-once and a per-branch-duplicated
 * address computation, matching retail's real duplicated-per-branch
 * shape - only the duplication itself was fixable from C source, not
 * this remaining addressing-mode choice).
 */
void fn_800A62B4(s32 a, s32 b, s32 c) {
    if (c != 0) {
        *(u32 *) (a + b * 0x60 + 0x50) |= 0x8000;
    } else {
        *(u32 *) (a + b * 0x60 + 0x50) &= ~0x8000;
    }
}
