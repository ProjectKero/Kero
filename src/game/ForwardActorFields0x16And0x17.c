#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x800295B8
 * @note Size: 0x10
 *
 * True 100%. Reached only through g_actorInitValueHandlers. Forwards
 * `list[-1]`'s own +0x17 byte into dest->result - the same field
 * game/sweep's MaybeForwardSwapActorField0x17 (0x800296C8) both reads and
 * writes. Sibling of MaybeForwardActorField0x16 below (retail-contiguous,
 * immediately following it in this file, offset +0x16 instead).
 * Graduated out of the sweep pile as one unit.
 */
void MaybeForwardActorField0x17(ActorEventRecord *dest, s32 *list) {
    void *actor = (void *) list[-1];
    dest->result = *((u8 *) actor + 0x17);
}

/**
 * @note Address: 0x800295C8
 * @note Size: 0x10
 *
 * Sibling of MaybeForwardActorField0x17 above (retail-contiguous,
 * immediately following it): byte-identical shape, offset +0x16 instead
 * of +0x17 - the same actor-adjacent state byte tested by
 * game/ActorEventHandlerCluster_80026E2C.c's MaybeForwardConditionalExtraDataField0x78. True 100%.
 */
void MaybeForwardActorField0x16(ActorEventRecord *dest, s32 *list) {
    void *actor = (void *) list[-1];
    dest->result = *((u8 *) actor + 0x16);
}
