#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 lbl_80262AD8[];
extern void MaybeNotifyActorSoundEvent(void *ctx);

/**
 * @note Address: 0x8002DCAC
 * @note Size: 0x38
 *
 * Real logic 100% confirmed via ground-truth disasm. Looks up
 * lbl_80262AD8[list[-1] - 1] (same render-slot-handle array
 * game/ForwardTableLookupScaledFloat1.c's own comment documents) and
 * forwards it to MaybeNotifyActorSoundEvent.
 */
void OpForwardActorSoundEventFromSlot(ActorEventRecord *dest, s32 *list) {
    MaybeNotifyActorSoundEvent((void *) lbl_80262AD8[ARG(s32, 1) - 1]);
}
