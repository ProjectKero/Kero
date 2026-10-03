#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Message.h"
#include "game/BindStateTexture.h"

/**
 * @note Address: 0x8008EBAC
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Reaches into a nested struct at ctx+0x74 and binds one of 2 texture IDs
 * (s16 fields at +0xA8/+0xAA) depending on a flag byte at +0x28, via
 * BindTextTexture. Always returns 1.
 */
BOOL BindStateTexture(Actor *ctx, void *item) {
    u8 *slot = ctx->extraData;

    if (slot[0x28] == 0) {
        BindTextTexture(*(s16 *) (slot + 0xA8));
    } else {
        BindTextTexture(*(s16 *) (slot + 0xAA));
    }
    return 1;
}
