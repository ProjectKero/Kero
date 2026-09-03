#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 fn_8006FB68(s32 arg);

/**
 * @note Address: 0x80026F00
 * @note Size: 0x34
 *
 * Part of the large batch-mined MaybeForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a 1-arg getter with `list[-1]`,
 * store its return value into dest->result - same "dest+0x10"
 * result-buffer convention as game/GetActorExtraDataField.c. Reached
 * only through g_actorInitValueHandlers, no direct bl callers. This
 * variant's getter (fn_8006FB68) is still unconfirmed. True 100%.
 * Graduated out of the sweep pile.
 */
void MaybeForwardValueToDestField0x10_17(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_8006FB68(list[-1]);
}
