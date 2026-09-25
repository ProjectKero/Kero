#include <dolphin/types.h>
#include "game/fn_80134D70.h"

/**
 * @note Address: 0x80134D70
 * @note Size: 0x100
 *
 * Variant of fn_80134C74 (game/fn_80134C74.c) - finds (or claims) an
 * empty 0x42C-byte slot in the fixed-capacity array at `base+0x530`
 * (count at `base+0x52E`). Unlike fn_80134C74, the slot's own +4 field
 * is populated via a DOUBLE indirection: `b` first indexes a word
 * table at `*(void**)(base+0xC)` to get an intermediate word, which is
 * what actually gets stored at the slot's +4 (as `intermediate+1`, a
 * real, deliberate off-by-one from re-reading and incrementing the
 * just-stored value before the type lookup) - THAT intermediate word
 * (not `b` itself) is what indexes the shared type table at
 * `*(void**)(base+4)` for the s16 type code, only accepting 0x2A (not
 * 0x1F). On a match, appends `c`, `d`, and a literal 2 into the slot's
 * own +0x2C-based array (same running-counter-at-+8 mechanism as
 * fn_80134C74) and returns the claimed slot pointer itself (not 0/-1 -
 * a real, confirmed difference from fn_80134C74's own return
 * convention). Real signature/full body confirmed via ground-truth
 * disasm - the previous reconstruction's arity/field-mapping/return-
 * type were all guesses, matching the same wrong-reconstruction class
 * already found and fixed in fn_80134C74.c.
 *
 * NonMatching: real retail loop is an mtctr/bctr counter-register form
 * with an `lhax` indexed halfword load, neither reproducible from
 * plain C - not chased further, same accepted residual class as
 * fn_80134C74.c.
 */
s32 fn_80134D70(s32 base_, s16 b, void *c, s32 d) {
    void *base = (void *) base_;
    u8 *baseBytes = (u8 *) base;
    u16 count = *(u16 *) (baseBytes + 0x52E);
    u8 *slot = baseBytes + 0x530;

    if (count == 0) {
        return 0;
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

        {
            s32 *tableA = *(s32 **) (baseBytes + 0xC);
            s32 intermediate = tableA[b];

            *(s32 *) (slot + 4) = intermediate;
            *(void **) slot = *(void **) (baseBytes + 4);

            {
                s16 *tableB = *(s16 **) slot;
                s16 typeCode = tableB[intermediate];

                *(s32 *) (slot + 4) = intermediate + 1;

                if (typeCode == 0x2A) {
                    *(s32 *) (slot + 0x1C) = (s32) (baseBytes + 0x14);
                    *(s32 *) (slot + 0x20) = (s32) (baseBytes + 0x414);
                    *(s32 *) (slot + 0x28) = (s32) base;

                    *(void **) (slot + 0x30) = c;
                    *(s32 *) (slot + 0x34) = d;
                    *(s32 *) (slot + 0x38) = 2;
                    *(s32 *) (slot + 8) = 3;

                    return (s32) slot;
                }

                *(s32 *) slot = 0;
                return 0;
            }
        }
    }

    return 0;
}
