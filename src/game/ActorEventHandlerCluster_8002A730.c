#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/MaybeInitActorSubStateType3.h"
#include "game/NopActorInitTargetCluster_80087868.h"
#include "game/fn_8008787C.h"
#include "game/OpForwardActorInitValue35.h"
#include "game/OpForwardActorInitValue6.h"
#include "game/OpForwardIntFloatWithZeros1.h"
#include "game/OpForwardSoundParams5.h"

/**
 * @note Address: 0x8002A730
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm. Forwards 1 int and 1
 * float argSlots value (float in 2nd position) to
 * MaybeInitActorSubStateType3 with 2 hardcoded-zero trailing arguments
 * (same always-zero-arg ABI pattern as game/CheckAndMarkSlotFlag.c).
 */
void OpForwardIntFloatWithZeros1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeInitActorSubStateType3((void *) stack[-2], *(f32 *) &stack[-1], 0, 0);
}

/**
 * @note Address: 0x8002A760
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Byte-for-byte identical shape to OpForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to Nop_80087868 instead
 * (a real forwarded argument, not a signature mismatch).
 */
void OpForwardActorInitValue35(ActorEventRecord *unused, void *ctx) {
    Nop_80087868(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002A784
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Forwards to MaybeSetActorExtraDataByteFlag0x10 (same shape as
 * OpForwardActorInitValue, game/ForwardActorInitValue.c). Reached
 * through the g_actorEventOpcodeTable dispatch table (0x80166C58, 508
 * entries).
 */
void OpForwardActorInitValue6(ActorEventRecord *unused, void *ctx) {
    MaybeSetActorExtraDataByteFlag0x10((void *) *(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002A7A8
 * @note Size: 0x40
 * @note Match: 100%
 *
 * Reached only through g_actorEventOpcodeTable. Forwards 1 int and 3
 * float argSlots values to fn_8008787C, storing its return into
 * dest->result - part of the MaybeForwardSoundParamsN family (shared
 * "N ints/floats forwarded to a sound helper" shape).
 */
void OpForwardSoundParams5(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    dest->result = (s32) fn_8008787C(stack[-4], *(f32 *) &stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}
