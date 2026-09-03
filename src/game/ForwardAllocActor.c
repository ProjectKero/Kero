#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/AllocActor.h>

/**
 * @note Address: 0x800299D0
 * @note Size: 0x40
 *
 * True 100%. Reached only through g_actorInitValueHandlers. Forwards 3
 * argSlots values directly to the already-named AllocActor (see
 * game/AllocActor.c), storing the new actor pointer into dest->result.
 * Graduated out of the sweep pile.
 */
void MaybeForwardAllocActor(ActorEventRecord *dest, s32 *list) {
    dest->result = (s32) AllocActor(list[-3], list[-2], list[-1]);
}
