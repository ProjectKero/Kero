#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/AmbientSoundChannel.h"

/**
 * @note Address: 0x8002A290
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. Forwards a hardcoded 0
 * plus 2 argSlots values (real pan/volume inputs, forwarded 2 calls
 * deep to MaybeSetSoundChannelVolume - see game/AmbientSoundChannel.c)
 * to the already-named MaybeGetAmbientSoundChannel, discarding its
 * return value.
 */
void OpForwardZeroTwoValues1(ActorEventRecord *dest, s32 *list) {
    MaybeGetAmbientSoundChannel(0, ARG(s32, 2), ARG(s32, 1));
}
