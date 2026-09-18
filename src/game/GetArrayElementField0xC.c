#include <dolphin/types.h>

typedef struct {
    u8 pad[4];
    s32 field4;
} Elem;

/**
 * @note Address: 0x8012A4F8
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Returns the s32 at `(base + index * 8)`'s own +0xC field - an
 * accessor into an array of 8-byte-stride elements.
 */
s32 GetArrayElementField0xC(u8 *base, s32 index) {
    Elem *elems = (Elem *) base;
    return elems[index + 1].field4;
}
