#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/GetSnakeTarget.h"

/**
 * @note Address: 0x8004A698
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Reads a s32 from the actor's own extra-data buffer at +0x24. Reached
 * only through g_keroNatives via KeroNatives_8002C040.
 */  // FIXME: fuse this
/**
 * @note Match: 100%
 */
s32 GetSnakeTarget(Actor *actor) {
    void *extraData = actor->extraData;
    return *(s32 *) ((u8 *) extraData + 0x24);
}
