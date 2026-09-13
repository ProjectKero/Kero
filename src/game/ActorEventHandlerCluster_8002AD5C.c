#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/fn_80066E18.h"
#include "game/fn_80066EA8.h"
#include "game/SetConfigStateWord.h"
#include "game/GetConfigStateWord0x4.h"

/**
 * @note Address: 0x8002AD5C
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Forwards to fn_80066E18 (same shape as MaybeForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void MaybeForwardActorInitValue10(s32 unused, void *ctx) {
    fn_80066E18(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002AD80
 * @note Size: 0x28
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues20(ActorEventRecord *dest, s32 *stack) {
    MaybeSetConfigStateWord(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002ADA8
 * @note Size: 0x34
 *
 * Part of the large batch-mined MaybeForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a 1-arg getter with `stack[-1]`,
 * store its return value into dest->result - same "dest+0x10"
 * result-buffer convention as game/GetActorExtraDataField.c. Reached
 * only through g_actorEventOpcodeTable, no direct bl callers. This
 * variant's getter is the already-named MaybeGetConfigStateWord. True
 * 100%. Graduated out of the sweep pile.
 */
void MaybeForwardValueToDestField0x10_8(ActorEventRecord *dest, s32 *stack) {
    dest->result = MaybeGetConfigStateWord(stack[-1]);
}

/**
 * @note Address: 0x8002ADDC
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to
 * MaybeResetConfigStateByte instead - which takes no real argument,
 * so this just discards its own forwarded value.
 */
void MaybeForwardActorInitValue11(s32 unused, void *ctx) {
    MaybeResetConfigStateByte(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002AE00
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Calls MaybeGetConfigStateWord0x4(stack[-1]) and stores the result
 * into dest->result (same "dest+0x10" result-buffer convention as
 * game/GetActorExtraDataField.c). Reached only through
 * g_actorEventOpcodeTable.
 */
void MaybeForwardValueToDestField0x10_7(ActorEventRecord *dest, s32 *stack) {
    dest->result = MaybeGetConfigStateWord0x4(stack[-1]);
}

/**
 * @note Address: 0x8002AE34
 * @note Size: 0x28
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues19(ActorEventRecord *dest, s32 *stack) {
    fn_80066EA8(stack[-2], stack[-1]);
}
