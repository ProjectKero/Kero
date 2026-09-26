#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/GetActorSubStateFlagByte.h"

/**
 * @note Address: 0x8007D324
 * @note Size: 0x10
 *
 * Returns the signed byte at +0x21 of `actor`'s extraData.
 */
s32 GetActorSubStateFlagByte(Actor *actor) {
    return *(s8 *) ((u8 *) actor->extraData + 0x21);
}
