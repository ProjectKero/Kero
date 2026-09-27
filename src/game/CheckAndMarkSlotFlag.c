#include <dolphin/types.h>
#include "game/GameState.h"

/**
 * @note Address: 0x8004AD78
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Returns 0 if g_levelData's own +0x294 sub-struct pointer is NULL, or if
 * that sub-struct's own +0x74 sub-struct has a state byte (+0x7A) other than
 * 6; otherwise sets ctx's own +0x74 sub-struct's byte at +0x1F to 1 and
 * returns it (always 1). Takes fn_8003E43C's handler shape (target, mover,
 * moverPos) and reads only the target.
 */
s32 MaybeCheckAndMarkSlotFlag(void *ctx, void *mover, void *moverPos) {
    void *level = *(void **) ((u8 *) g_levelData + 0x294);

    if (level == NULL) {
        return 0;
    }
    if (*(u8 *) (*(u8 **) ((u8 *) level + 0x74) + 0x7A) != 6) {
        return 0;
    }

    {
        u8 *slot = *(u8 **) ((u8 *) ctx + 0x74);
        slot[0x1F] = 1;
        return slot[0x1F];
    }
}
