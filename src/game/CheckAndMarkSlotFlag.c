#include <dolphin/types.h>
#include "game/GameState.h"

/**
 * @note Address: 0x8004AD78
 * @note Size: 0x44
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Returns 0 if g_levelData's own +0x294 sub-struct pointer is NULL, or
 * if that sub-struct's own +0x74 sub-struct has a state byte (+0x7A)
 * other than 6; otherwise sets ctx's own +0x74 sub-struct's byte at
 * +0x1F to 1 and returns it (always 1). 2 direct `bl` callers found
 * (0x8002B658, 0x8003E4A4), neither yet identified. Real struct/field
 * names unconfirmed.
 */
u8 MaybeCheckAndMarkSlotFlag(void *ctx) {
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
