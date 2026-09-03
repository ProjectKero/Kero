/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

/* INVESTIGATED, not graduated (2026-09 sweep-depth pass): initializes a
 * small (>=0xA-byte) cursor struct from a byte stream `arg1` - stores
 * the stream pointer at +0, a constant 2 at +4, then reads ONE byte
 * from the stream and splits it into 2 nibbles: high nibble (masked to
 * 3 bits, `>>4 & 7`) into +8, low nibble (`& 0xF`) into +9, and
 * advances the stream pointer by 1. This is a classic "nibble-packed
 * stream reader init" shape (e.g. a compressed-animation/VQ/ADPCM-style
 * decoder cursor), but I could not confirm the domain:
 *  - All 3 bl callers are inside ONE still-undecompiled function,
 *    fn_8012782C (0x8012782C, size 0x464) - no independently-landed
 *    caller to borrow field names/context from.
 *  - No other named function exists anywhere near this address range
 *    (0x80125000-0x80129000) except game/GameHeapAlloc.c's cluster,
 *    which is unrelated (heap allocator, not a stream format).
 *  - The `& 7` mask on the high nibble (discarding its own top bit) is
 *    a real, distinctive detail worth preserving for the next
 *    investigator - most "read a nibble" helpers don't discard a bit
 *    like this, suggesting the high nibble's true range is 0-7 (a
 *    3-bit field), not a generic 4-bit nibble.
 * Next step if revisited: decompile fn_8012782C itself (moderate size,
 * 0x464 bytes, 3 call sites to this cursor-init) to learn what kind of
 * data it's iterating over - that would very likely pin this down
 * immediately. */
void fn_80127D20(void *arg0, u8 *arg1) {

    M2C_FIELD(arg0, u8 **, 0) = arg1;

    M2C_FIELD(arg0, s32 *, 4) = 2;

    M2C_FIELD(arg0, s8 *, 8) = (s8) (((u8) *M2C_FIELD(arg0, u8 **, 0) >> 4U) & 7);

    M2C_FIELD(arg0, s8 *, 9) = (s8) (*M2C_FIELD(arg0, u8 **, 0) & 0xF);

    M2C_FIELD(arg0, u8 **, 0) = (u8 *) (M2C_FIELD(arg0, u8 **, 0) + 1);

}

