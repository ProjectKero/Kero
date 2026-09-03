#include <dolphin/types.h>

/**
 * @note Address: 0x80127C90
 * @note Size: 0x90
 *
 * Nibble-stream reader. `ctx` is a small reader state: +0x0 = cursor
 * (u8*), +0x4 = a bit-position counter, +0x8/+0x9 = a small per-byte
 * cache (a 3-bit field from bits 4-6 of the current byte, and the low
 * nibble). Every 8 counter steps (counter&0xF==0) it re-primes the
 * cache from *cursor and advances cursor/counter by 1/2. Then, if the
 * counter is odd, reads a WHOLE new byte and sign-extends its low
 * nibble (advancing cursor); otherwise extracts the current byte's
 * high nibble, sign-extended, without advancing cursor. Always
 * advances the counter by 1 and returns the signed nibble. Real
 * struct/field names unconfirmed; 3 direct `bl` callers found, none
 * yet identified.
 *
 * NonMatching, 5/37 raw diffs, all confined to the odd-counter branch:
 * logic is fully correct (confirmed via full instruction diff - same
 * `lwz`/`lbz`/`addi`/`stw`/`slwi`/`srawi` instructions), just a 3-way
 * register rotation tie-break (retail keeps the old cursor in its own
 * register separate from the advanced one; every local-variable
 * ordering tried here instead reuses one register for both) - the
 * same accepted class of gap as game/UnlinkTaskFromChannelList.c's own
 * documented register-rotation residual.
 */
s32 ReadSignedNibbleFromStream(void *ctx) {
    u8 *base = (u8 *) ctx;
    s32 result;

    if (!(*(s32 *) (base + 4) & 0xf)) {
        *(s8 *) (base + 8) = (s8) ((**(u8 **) base >> 4) & 7);
        *(s8 *) (base + 9) = (s8) (**(u8 **) base & 0xf);
        *(u8 **) base = *(u8 **) base + 1;
        *(s32 *) (base + 4) = *(s32 *) (base + 4) + 2;
    }
    if (*(s32 *) (base + 4) & 1) {
        u8 *p = *(u8 **) base;
        u8 byteVal = *p;
        u8 *next = p + 1;

        *(u8 **) base = next;
        result = (s32) (byteVal << 0x1c) >> 0x1c;
    } else {
        result = (s32) ((**(u8 **) base << 0x18) & 0xf0000000) >> 0x1c;
    }
    *(s32 *) (base + 4) = *(s32 *) (base + 4) + 1;
    return result;
}
