#include <dolphin/types.h>

extern void *lbl_8029C188;

/**
 * @note Address: 0x80098A5C
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Returns lbl_8029C188's own +1 byte field if lbl_8029C188 is non-NULL, else
 * 0. Only one direct `bl` caller found (0x80093E80), not yet identified.
 */
u8 MaybeGetLevelStateByte(void) {
    if (lbl_8029C188 != NULL) {
        return *(u8 *) ((u8 *) lbl_8029C188 + 1);
    }
    return 0;
}
