#include <dolphin/types.h>
#include "game/fn_80134C74.h"

/**
 * @note Address: 0x80134C74
 * @note Size: 0xFC
 *
 * Finds (or claims) an empty 0x42C-byte slot in the fixed-capacity
 * array at `base+0x530` (count at `base+0x52E`), storing `b` at the new
 * slot's own +4 field and a copy of `*(void**)(base+4)` (a shared type
 * table) at its own +0. Looks up `((s16*)table)[b]` and only commits
 * the slot if that type code is 0x2A or 0x1F: fills +0x1C/+0x20/+0x28
 * from `base`'s own +0x14/+0x414/self fields, then appends `c`, `d`,
 * and a literal 2 (in that order) via a running counter at +8 into a
 * variable-length array based at +0x2C, ending with the counter at 3.
 * Returns 0 on a successful claim, -1 if no empty slot was found or the
 * looked-up type didn't match.
 *
 * Real signature (4-arg, not the previous reconstruction's mismatched
 * 5-arg guess) and full body confirmed via ground-truth disasm - the
 * previous version incorrectly stored `c`'s value at the slot's own +4
 * field (real disasm: `stw r4,4(r7)`, i.e. `b`, not a 3rd/4th-named
 * param) and read the type code from the slot itself instead of the
 * shared `base+4` table. NonMatching: real retail loop is an
 * mtctr/bctr counter-register form with an `lhax` indexed halfword
 * load, neither reproducible from plain C - not chased further, see
 * kero_ps_math_asm_blocks-adjacent precedent for accepted asm-only
 * residual classes.
 */
s32 fn_80134C74(void *base, s32 b, void *c, void *d) {
    u8 *baseBytes = (u8 *) base;
    u16 count = *(u16 *) (baseBytes + 0x52E);
    u8 *slot = baseBytes + 0x530;

    if (count == 0) {
        return -1;
    }

    for (; count > 0; count--) {
        if (*(s32 *) slot != 0) {
            slot += 0x42C;
            continue;
        }

        *(s32 *) (slot + 0x10) = 0;
        *(s32 *) (slot + 0xC) = 0;
        *(s32 *) (slot + 8) = 0;
        *(u16 *) (slot + 0x16) = 0;
        *(u16 *) (slot + 0x14) = 0;
        *(s32 *) (slot + 4) = b;
        *(void **) slot = *(void **) (baseBytes + 4);

        {
            s16 *table = *(s16 **) slot;
            s16 typeCode = table[b];

            if (typeCode == 0x2A || typeCode == 0x1F) {
                *(s32 *) (slot + 0x1C) = (s32) (baseBytes + 0x14);
                *(s32 *) (slot + 0x20) = (s32) (baseBytes + 0x414);
                *(s32 *) (slot + 0x28) = (s32) base;

                *(void **) (slot + 0x30) = c;
                *(void **) (slot + 0x34) = d;
                *(s32 *) (slot + 0x38) = 2;
                *(s32 *) (slot + 8) = 3;

                return 0;
            }

            *(s32 *) slot = 0;
            return -1;
        }
    }

    return -1;
}
