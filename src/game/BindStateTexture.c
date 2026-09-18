#include <dolphin/types.h>
#include "game/Message.h"

/**
 * @note Address: 0x8008EBAC
 * @note Size: 0x44
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Reaches into a nested struct at ctx+0x74 and binds one of 2 texture
 * IDs (s16 fields at +0xA8/+0xAA) depending on a flag byte at +0x28,
 * via BindTextTexture. Always returns 1. No direct `bl` callers found
 * - likely referenced only through a function-pointer table. Real
 * struct/field names unconfirmed.
 */
s32 MaybeBindStateTexture(void *ctx) {
    u8 *slot = *(u8 **) ((u8 *) ctx + 0x74);

    if (slot[0x28] == 0) {
        BindTextTexture(*(s16 *) (slot + 0xA8));
    } else {
        BindTextTexture(*(s16 *) (slot + 0xAA));
    }
    return 1;
}
