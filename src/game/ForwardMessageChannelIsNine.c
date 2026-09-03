#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern u8 *lbl_8029C0A8;

/**
 * @note Address: 0x80027300
 * @note Size: 0x1C
 *
 * Event-forwarder into dest->result: true if the message-channel state
 * byte at *lbl_8029C0A8 equals 9, matching the same global read/written
 * by game/ActorEventHandlerCluster_80026F00.c's MaybeForwardMessageChannelByte/
 * MaybeShiftMessageChannelHistory siblings. Reached only through
 * g_actorInitValueHandlers. True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardMessageChannelIsNine(ActorEventRecord *dest) {
    dest->result = (*lbl_8029C0A8 == 9);
}
