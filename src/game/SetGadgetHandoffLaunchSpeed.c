#include <dolphin/types.h>
#include "game/GadgetHandoffContext.h"
#include "game/SetGadgetHandoffLaunchSpeed.h"

/**
 * @note Address: 0x800776DC
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Sets the launch speed of the handoff gadget `gadget` (LinkMirroredActorPair
 * starts it at 2.0).
 */
void SetGadgetHandoffLaunchSpeed(Actor *gadget, f32 speed) {
    ((GadgetHandoffContext *) gadget->extraData)->launchSpeed = speed;
}
