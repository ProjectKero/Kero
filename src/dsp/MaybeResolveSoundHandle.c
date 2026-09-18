#include <dolphin/types.h>

/* Same sound-object active/pending list heads as dsp/MaybeAllocateSoundObject.c's
 * own header comment. */
extern void *lbl_8029C5A4;
extern void *lbl_8029C5A0;

/**
 * @note Address: 0x80102C18
 * @note Size: 0x68
 * @note Match: 100% (fuzzy)
 *
 * Resolves a sound handle to its owning slot's flag byte. Walks the
 * active list (lbl_8029C5A4) comparing each node's own +0xC field
 * against `handle` with its own top bit masked off; if exhausted,
 * walks the pending list (lbl_8029C5A0) the same way. The found
 * node's own +0x9 byte is OR'd with `handle`'s original (unmasked) top
 * bit to form the result, or -1 if not found in either list.
 */

static inline s32 PermReadMaskedByte(void *node, s32 offset) {
    return *(u8 *) ((u8 *) node + offset) & ~0x80000000;
}

s32 MaybeResolveSoundHandle(s32 handle) {
    void *node = lbl_8029C5A4;
    s32 key = handle & 0x7FFFFFFF;

    while (node != NULL) {
        if ((u32) *(s32 *) ((u8 *) node + 0xC) == (u32) key) {
            return PermReadMaskedByte(node, 9) | (handle & 0x80000000);
        }
        node = *(void **) node;
    }

    node = lbl_8029C5A0;
    while (node != NULL) {
        if ((u32) *(s32 *) ((u8 *) node + 0xC) == (u32) key) {
            return PermReadMaskedByte(node, 9) | (handle & 0x80000000);
        }
        node = *(void **) node;
    }
    return -1;
}
