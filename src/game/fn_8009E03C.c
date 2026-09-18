#include <dolphin/types.h>
#include "game/fn_8009D334.h"


/**
 * @note Address: 0x8009E03C
 * @note Size: 0x88
 * @note Match: 100% (fuzzy)
 *
 * If `arg1`'s own +0x8 flags word has either of bits 0x200/0x100 set,
 * clears `arg0`'s +0x72 s16 field, sets its +0x71 byte to 2, and
 * returns 0 early. Otherwise calls fn_8009D334(arg0, 0); if the result
 * differs from `arg0`'s cached +0x68 byte and is one of 1/2/3, sets
 * +0x72 to 1 and returns 1 (does NOT update the +0x68 cache). Returns
 * -1 otherwise. Real struct/field names unconfirmed; no caller found
 * yet. The 1/2/3 range check needs to be written as a `switch`
 * (matching retail's real 3-compare-then-explicit-branch shape) rather
 * than a logically equivalent if-chain, which MWCC instead collapses
 * into a shorter 2-compare form.
 */
s32 fn_8009E03C(void *arg0, void *arg1) {
    u8 *a = (u8 *) arg0;
    u8 *b = (u8 *) arg1;
    s32 newState;

    if (*(s32 *) (b + 8) & 0x300) {
        *(s16 *) (a + 0x72) = 0;
        a[0x71] = 2;
        return 0;
    }
    newState = fn_8009D334(a, 0);
    if (a[0x68] != newState) {
        switch (newState) {
        case 1:
        case 2:
        case 3:
            *(s16 *) (a + 0x72) = 1;
            return 1;
        }
    }
    return -1;
}
