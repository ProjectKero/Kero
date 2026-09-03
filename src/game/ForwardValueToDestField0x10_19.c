#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 fn_8008A7D0(s32 arg);

/**
 * @note Address: 0x8002CE48
 * @note Size: 0x34
 *
 * Part of the large batch-mined MaybeForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a 1-arg getter with `list[-1]`,
 * store its return value into dest->result - same "dest+0x10"
 * result-buffer convention as game/GetActorExtraDataField.c. Reached
 * only through g_actorInitValueHandlers, no direct bl callers. This
 * variant's getter (fn_8008A7D0) is still unconfirmed. True 100%.
 * Graduated out of the sweep pile.
 */
void MaybeForwardValueToDestField0x10_19(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_8008A7D0(list[-1]);
}
