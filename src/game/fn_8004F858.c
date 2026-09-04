#include <dolphin/types.h>

extern void *g_levelData;

/**
 * @note Address: 0x8004F858
 * @note Size: 0x2C
 *
 * Same shape as game/fn_8004F678.c but reads the sub-pointer from
 * +0x70 instead of +0x74 (same +0x70 field game/fn_8004F884.c checks):
 * if `g_levelData->0x2A0` is non-NULL, sets bit 0x4 of that pointer's
 * own +0x70's +0x18 field, unless it is already set. Real struct/field
 * names unconfirmed.
 */
void fn_8004F858(void) {
    void *temp = *(void **) ((u8 *) g_levelData + 0x2A0);

    if (temp != NULL) {
        u8 *inner = *(void **) ((u8 *) temp + 0x70);
        u16 flags = *(u16 *) (inner + 0x18);

        if (!(flags & 4)) {
            *(u16 *) (inner + 0x18) = flags | 4;
        }
    }
}
