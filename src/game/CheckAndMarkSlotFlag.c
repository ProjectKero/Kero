#include <dolphin/types.h>
#include "game/GameState.h"

/**
 * @note Address: 0x8004AD78
 * @note Size: 0x44
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Returns 0 if g_levelData's own +0x294 sub-struct pointer is NULL, or
 * if that sub-struct's own +0x74 sub-struct has a state byte (+0x7A)
 * other than 6; otherwise sets ctx's own +0x74 sub-struct's byte at
 * +0x1F to 1 and returns it (always 1). Real signature confirmed to
 * take 3 params (unused2/unused3 never read) via game/ForwardOneValue1.c's
 * caller codegen - a 1-param declaration compiles 8 bytes shorter than
 * retail. 2 direct `bl` callers found (0x8002B658, now identified as
 * OpForwardOneValue1; 0x8003E4A4, not yet identified). Real
 * struct/field names unconfirmed.
 */
u8 MaybeCheckAndMarkSlotFlag(void *ctx, s32 unused2, s32 unused3) {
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
