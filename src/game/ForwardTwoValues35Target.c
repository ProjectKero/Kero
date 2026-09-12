#include <dolphin/types.h>
#include "game/MaybeSetMusicStreamVolumeRamp.h"


/**
 * @note Address: 0x800CBC24
 * @note Size: 0x20
 *
 * Target of game/ForwardTwoValues35.c's OpForwardTwoValues35 - forwards
 * both incoming argSlot values unchanged into MaybeSetMusicStreamVolumeRamp (a real
 * (targetVolume, durationMs) pair, confirmed once MaybeSetMusicStreamVolumeRamp itself
 * was independently decompiled - an earlier pass had mischaracterized
 * this as forwarding 2 dead/ignored values with a 0-arg tail-call,
 * see game/ActorEventHandlerCluster_8002ABA8.c's own since-corrected
 * local extern comment). True 100%.
 */
void Thunk_800CBC24(s32 a, s32 b) {
    MaybeSetMusicStreamVolumeRamp(a, b);
}
