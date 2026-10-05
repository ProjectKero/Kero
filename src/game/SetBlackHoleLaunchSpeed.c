#include <dolphin/types.h>
#include "game/BlackHoleExtraData.h"
#include "game/SetBlackHoleLaunchSpeed.h"

/**
 * @note Address: 0x800776DC
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Sets the launch speed of the handoff gadget `gadget` (InitBlackHolePair
 * starts it at 2.0).
 */
void SetBlackHoleLaunchSpeed(Actor *gadget, f32 speed) {
    ((BlackHoleExtraData *) gadget->extraData)->launchSpeed = speed;
}
