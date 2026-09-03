#include <dolphin/types.h>

extern void *g_levelData;

/**
 * @note Address: 0x8004F678
 * @note Size: 0x2C
 *
 * If `g_levelData->0x2A0` (a "maybe absent" pointer, same idiom as
 * game/fn_8004F884.c) is non-NULL, sets bit 0x4 of that pointer's own
 * +0x74's +0x18 field, unless it is already set. Real struct/field
 * names unconfirmed.
 */
void fn_8004F678(void) {
    void *temp = *(void **) ((u8 *) g_levelData + 0x2A0);

    if (temp != NULL) {
        u8 *inner = *(void **) ((u8 *) temp + 0x74);
        u16 flags = *(u16 *) (inner + 0x18);

        if (!(flags & 4)) {
            *(u16 *) (inner + 0x18) = flags | 4;
        }
    }
}
