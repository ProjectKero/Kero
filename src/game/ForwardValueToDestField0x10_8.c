#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x8002ADA8
 * @note Size: 0x34
 *
 * Part of the large batch-mined MaybeForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a 1-arg getter with `list[-1]`,
 * store its return value into dest->result - same "dest+0x10"
 * result-buffer convention as game/GetActorExtraDataField.c. Reached
 * only through g_actorInitValueHandlers, no direct bl callers. This
 * variant's getter is the already-named MaybeGetConfigStateWord. True
 * 100%. Graduated out of the sweep pile.
 */
void MaybeForwardValueToDestField0x10_8(ActorEventRecord *dest, s32 *list) {
    extern s32 MaybeGetConfigStateWord(s32 arg);

    dest->result = MaybeGetConfigStateWord(list[-1]);
}
