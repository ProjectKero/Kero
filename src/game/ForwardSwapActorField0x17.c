#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x800296C8
 * @note Size: 0x20
 *
 * True 100%. Reached only through g_actorInitValueHandlers. If
 * `list[-2]` (an actor pointer) is non-NULL, reads its own +0x17 byte
 * into dest->result (same field game/ForwardActorFields0x16And0x17.c's
 * MaybeForwardActorField0x17 reads) then overwrites it with `list[-1]` -
 * a read-then-swap on that byte. Graduated out of the sweep pile.
 */
void MaybeForwardSwapActorField0x17(ActorEventRecord *dest, s32 *list) {
    void *actor = (void *) list[-2];

    if (actor != NULL) {
        dest->result = *((u8 *) actor + 0x17);
        *((u8 *) actor + 0x17) = (u8) list[-1];
    }
}
