#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x8002AC68
 * @note Size: 0x34
 *
 * Part of the large batch-mined MaybeForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a 1-arg getter with `list[-1]`,
 * store its return value into dest->result - same "dest+0x10"
 * result-buffer convention as game/GetActorExtraDataField.c. Reached
 * only through g_actorInitValueHandlers, no direct bl callers. True
 * 100%. Graduated out of the sweep pile - target fn_8006E288 not
 * independently landed.
 */
void MaybeForwardValueToDestField0x10_9(ActorEventRecord *dest, s32 *list) {
    extern s32 fn_8006E288(s32 arg);

    dest->result = fn_8006E288(list[-1]);
}
