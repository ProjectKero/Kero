#include <dolphin/types.h>

/**
 * @note Address: 0x80035474
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Reads the actor's own extra-data +0x1C byte and returns 1 if it is
 * >= 7, else 0. Real field meaning unconfirmed.
 */
s32 fn_80035474(void *actor) {
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    u8 state = *((u8 *) extraData + 0x1C);
    return state >= 7;
}
