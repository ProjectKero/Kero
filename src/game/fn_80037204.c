#include <dolphin/types.h>

/**
 * @note Address: 0x80037204
 * @note Size: 0x3C
 *
 * If `a->0x74`'s own +0x33 byte is already set, returns 0 (no-op
 * guard). Otherwise sets it to 1, clears its own +0x34 byte, sets
 * `b->0x74`'s own +0x7a byte to 7, and returns the (now 1) +0x33
 * byte fresh-read. Real struct/field names unconfirmed; no caller
 * found yet. TRUE 100% via raw_bytes_match.
 */
s32 fn_80037204(void *a, void *b) {
    u8 *sub1 = *(u8 **) ((u8 *) a + 0x74);
    u8 *sub2 = *(u8 **) ((u8 *) b + 0x74);

    if (sub1[0x33] != 0) {
        return 0;
    }
    sub1[0x33] = 1;
    sub1[0x34] = 0;
    sub2[0x7a] = 7;
    return sub1[0x33];
}
