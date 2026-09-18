#include <dolphin/types.h>
#include "game/CheckRenderSlotState.h"

/**
 * @note Address: 0x800B09FC
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * If `*list` is non-NULL and its own state byte (+0x16) is 2 or 9,
 * sets flag bit 0x01000000 on its +0x10 field.
 */
void CheckRenderSlotState(void **list) {
    u8 *node = (u8 *) *list;

    if (node != NULL) {
        s32 state = node[0x16];
        if (state == 2 || state == 9) {
            *(s32 *) (node + 0x10) |= 0x01000000;
        }
    }
}
