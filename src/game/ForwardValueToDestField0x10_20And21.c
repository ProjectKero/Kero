#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x8002A358
 * @note Size: 0x34
 *
 * Part of the large batch-mined MaybeForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a getter, store its return value
 * into dest->result - same "dest+0x10" result-buffer convention as
 * game/GetActorExtraDataField.c. Reached only through
 * g_actorInitValueHandlers, no direct bl callers. This pair
 * (_20 1-arg, _21 0-arg) is retail-contiguous, graduated together as one
 * unit. True 100%.
 */
void MaybeForwardValueToDestField0x10_20(ActorEventRecord *dest, s32 *list) {
    extern s32 fn_80094AD0(s32 arg);

    dest->result = fn_80094AD0(list[-1]);
}

/**
 * @note Address: 0x8002A38C
 * @note Size: 0x30
 *
 * Sibling of MaybeForwardValueToDestField0x10_20 above
 * (retail-contiguous, immediately following it): 0-arg variant, forwards
 * fn_80094BD0's return value instead. True 100%.
 */
void MaybeForwardValueToDestField0x10_21(ActorEventRecord *dest) {
    extern s32 fn_80094BD0(void);

    dest->result = fn_80094BD0();
}
