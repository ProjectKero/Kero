#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *MaybeConfigureRenderSlot(void *ctx, s32 value);

/**
 * @note Address: 0x8002C4B0
 * @note Size: 0x38
 *
 * Event-forwarder: forwards 2 argSlots (a pointer and a value) into the
 * already-named MaybeConfigureRenderSlot, storing its return in
 * dest->result. Reached only through g_actorInitValueHandlers. True
 * 100%. Graduated out of the sweep pile.
 */
void MaybeForwardConfigureRenderSlot(ActorEventRecord *dest, s32 *list) {
    dest->result = (s32) MaybeConfigureRenderSlot((void *) list[-2], list[-1]);
}
