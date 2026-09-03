#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/MTRandom.h"

/**
 * @note Address: 0x80135278
 * @note Size: 0x30
 *
 * Event-forwarder: same "dest+0x10" result-buffer convention as the
 * MaybeForwardValueToDestField0x10_N cluster, storing MTRandomSmall()'s
 * return directly into dest->result. Reached only through
 * g_actorInitValueHandlers. True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardRandomToDestField0x10(ActorEventRecord *dest) {
    dest->result = MTRandomSmall();
}
