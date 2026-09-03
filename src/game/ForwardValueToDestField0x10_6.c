#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 MaybeGetActorExtraDataShortField0x20(s32 arg);

/**
 * @note Address: 0x8002F250
 * @note Size: 0x34
 *
 * Part of the large batch-mined MaybeForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a 1-arg getter with `list[-1]`,
 * store its return value into dest->result - same "dest+0x10"
 * result-buffer convention as game/GetActorExtraDataField.c. Reached
 * only through g_actorInitValueHandlers, no direct bl callers. This
 * variant's getter is now landed as
 * game/GetActorExtraDataShortField0x20.c's
 * MaybeGetActorExtraDataShortField0x20 (formerly fn_8004D99C) - kept
 * declared here as returning s32 (matching the real function's actual
 * r3 register content) to avoid perturbing this already-matching
 * caller's own codegen with an extra zero-extend. True 100%. Graduated
 * out of the sweep pile.
 */
void MaybeForwardValueToDestField0x10_6(ActorEventRecord *dest, s32 *list) {
    dest->result = MaybeGetActorExtraDataShortField0x20(list[-1]);
}
