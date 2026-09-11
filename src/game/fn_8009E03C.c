#include <dolphin/types.h>

extern s32 fn_8009D334(void *a, s32 b);

/**
 * @note Address: 0x8009E03C
 * @note Size: 0x88
 *
 * If `arg1`'s own +0x8 flags word has either of bits 0x200/0x100 set,
 * clears `arg0`'s +0x72 s16 field, sets its +0x71 byte to 2, and returns 0
 * early. Otherwise calls fn_8009D334(arg0, 0); if the result differs from
 * `arg0`'s cached +0x68 byte and is one of 1/2/3, sets +0x72 to 1 and
 * returns 1 (does NOT update the +0x68 cache, unlike the similarly-shaped
 * game/fn_8009ED88.c). Returns -1 otherwise. Real struct/field names
 * unconfirmed. Referenced only as a bare function-pointer value (cast to
 * void*) by game/sweep_data/sweep_data_8016F3C0.c's still-opaque table;
 * no C caller found yet. TRUE 100% via raw_bytes_match - the 1/2/3 range
 * check needed to be written as a `switch` (matching retail's real
 * 3-compare-then-explicit-branch shape) rather than a logically
 * equivalent if-chain, which MWCC instead collapsed into a shorter
 * 2-compare form.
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
