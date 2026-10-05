#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/MysterySpaceExtraData.h"
#include "game/GetActorSubStateFlagByte.h"

/**
 * @note Address: 0x8007D324
 * @note Size: 0x10
 *
 * Returns the Mystery Space actor's kind (MysterySpaceExtraData +0x21, signed).
 */
s32 GetActorSubStateFlagByte(Actor *actor) {
    return ((MysterySpaceExtraData *) actor->extraData)->kind;
}
