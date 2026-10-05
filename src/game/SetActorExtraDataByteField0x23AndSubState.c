#include <dolphin/types.h>
#include "game/SetActorExtraDataByteField0x23AndSubState.h"
#include "game/Actor.h"
#include "game/MysterySpaceExtraData.h"

/**
 * @note Address: 0x8007D300
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Part of the Mystery Space cluster (between
 * game/GetActorExtraDataFloatField0x2C.c and game/GetActorSubStateFlagByte.c).
 * Stores `value`'s low byte as the MysterySpaceExtraData mode; only when
 * `value == 1` does it ALSO set the actor's draw kind to 13 (0xD) - the
 * same 6-bit field game/InitActorCode40.c's own body sets (to 2 there).
 *
 * The low six bits of +0x1B are the node's draw kind (Actor.drawKind).
 */
void SetActorExtraDataByteField0x23AndSubState(void *actor, s32 value) {
    MysterySpaceExtraData *extraData = ((Actor *) actor)->extraData;

    extraData->mode = (u8) value;
    if (value != 1) {
        return;
    }
    ((Actor *) actor)->drawKind = 0xD;
}
