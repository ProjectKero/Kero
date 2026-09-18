#include <dolphin/types.h>

/**
 * @note Address: 0x8012B5C0
 * @note Size: 0x44
 * @note Match: 27.35% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap. No landed
 * caller found project-wide yet - real name/role/struct unconfirmed.
 *
 * Scans `arg0`'s own +0x44 array (0x10-stride entries, `arg0`'s own
 * +0x40 field is the real element count) BACKWARD from the last entry,
 * returning the first (i.e. highest-index) entry whose own +6 u16
 * field is `<= arg1`. Falls back to the array's own base entry (index
 * 0) if no entry satisfies that, including when the count is 0 - a
 * "find the threshold bucket for a value, scanning from the top"
 * lookup.
 *
 * NonMatching: real logic 100% confirmed (control flow/fields match
 * ground-truth disasm). Retail's real prologue lowers the outer loop
 * into a genuine PowerPC counted loop (`mtctr`/`bdnz`) and walks the
 * array via pointer decrement rather than a fresh per-iteration index
 * multiply; tried both a plain `for` loop and a manually-unrolled
 * pointer-decrement version matching m2c's own "duplicate return node"
 * structure, neither reproduced the counted-loop lowering or the
 * pointer-walk shape. 14/17 real words differ (68 vs our 60 bytes).
 * Not chased further.
 */
void *MaybeFindThresholdBucket(void *arg0, u32 arg1) {
    u8 *array = *(void **) ((u8 *) arg0 + 0x44);
    s32 count = *(s32 *) ((u8 *) arg0 + 0x40);
    s32 i;

    for (i = count - 1; i >= 0; i--) {
        u8 *entry = array + i * 0x10;

        if (arg1 >= *(u16 *) (entry + 6)) {
            return entry;
        }
    }
    return array;
}
