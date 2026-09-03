#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 MaybeClassifySlotHeight(void *ctx);

/**
 * @note Address: 0x8002D7E8
 * @note Size: 0x34
 *
 * Part of the large batch-mined MaybeForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a 1-arg getter with `list[-1]`,
 * store its return value into dest->result - same "dest+0x10"
 * result-buffer convention as game/GetActorExtraDataField.c. Reached
 * only through g_actorInitValueHandlers, no direct bl callers. This
 * variant's getter is the already-named MaybeClassifySlotHeight. True
 * 100%. Graduated out of the sweep pile.
 */
void MaybeForwardValueToDestField0x10_5(ActorEventRecord *dest, s32 *list) {
    dest->result = MaybeClassifySlotHeight((void *) list[-1]);
}
