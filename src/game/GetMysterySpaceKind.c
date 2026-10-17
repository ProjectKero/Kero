#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/MysterySpaceExtraData.h"
#include "game/MysterySpace.h"
#include "game/GetMysterySpaceKind.h"

/**
 * @note Address: 0x8007D324
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Returns the Mystery Space actor's kind (MysterySpaceExtraData +0x21, signed).
 */
s32 GetMysterySpaceKind(Actor *actor) {
    return ((MysterySpaceExtraData *) actor->extraData)->kind;
}
