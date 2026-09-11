#include <dolphin/types.h>
#include "m2c_macros.h"

/**
 * @note Address: 0x80041C40
 * @note Size: 0x48
 *
 * Address-contiguous with the already-landed game/fn_80041C88.c, same
 * arg0+0x8 nested-pointer chain (also shared with fn_8008F994/
 * fn_8008F9CC) - reads the same 2 sibling fields (+0x68/+0x6C) off it,
 * but sums each one's own +0x38 s32 field instead of setting a flag
 * bit. Returns 1 if arg0+0x8 is NULL or the summed total is 0, else 0.
 * Real struct/field names unconfirmed, no caller found yet.
 *
 * TRUE 100% via raw_bytes_match - `return !total;` reproduces retail's
 * real `cntlzw`+`srwi` "is zero" idiom; `return total == 0;` instead
 * compiles to a different (also correct) `neg`+`cntlzw` idiom.
 */
s32 fn_80041C40(void *arg0) {
    void *ptr;
    void *a;
    void *b;
    s32 total;

    ptr = *(void **) ((u8 *) arg0 + 8);
    total = 0;
    if (ptr == NULL) {
        return 1;
    }
    a = *(void **) ((u8 *) ptr + 0x68);
    if (a != NULL) {
        total = *(s32 *) ((u8 *) a + 0x38);
    }
    b = *(void **) ((u8 *) ptr + 0x6C);
    if (b != NULL) {
        total += *(s32 *) ((u8 *) b + 0x38);
    }
    return !total;
}
