#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/ResetConfigThreshold.h"
#include "game/ResetConfigState.h"
#include "game/SetConfigStateWord.h"
#include "game/GetConfigStateWord0x4.h"
#include "game/OpForwardActorInitValue10.h"
#include "game/OpResetConfigStateByte.h"
#include "game/OpForwardTwoValues19.h"
#include "game/OpSetConfigStateWord.h"
#include "game/OpForwardValueToDestField0x10_7.h"
#include "game/OpForwardValueToDestField0x10_8.h"

/**
 * @note Address: 0x8002AD5C
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Forwards to ResetConfigThreshold (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpForwardActorInitValue10(ActorEventRecord *unused, void *ctx) {
    ResetConfigThreshold(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002AD80
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpSetConfigStateWord(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetConfigStateWord(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002ADA8
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Part of the large batch-mined ForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a 1-arg getter with `stack[-1]`,
 * store its return value into dest->result - same "dest+0x10"
 * result-buffer convention as game/GetActorExtraDataField.c. Reached
 * only through g_actorEventOpcodeTable, no direct bl callers. This
 * variant's getter is the already-named GetConfigStateWord. True
 * 100%. Graduated out of the sweep pile.
 */
void OpForwardValueToDestField0x10_8(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = GetConfigStateWord(stack[-1]);
}

/**
 * @note Address: 0x8002ADDC
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Byte-for-byte identical shape to OpForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to
 * ResetConfigStateByte instead - which takes no real argument,
 * so this just discards its own forwarded value.
 */
void OpResetConfigStateByte(ActorEventRecord *unused, void *ctx) {
    ResetConfigStateByte(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002AE00
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Calls GetConfigStateWord0x4(stack[-1]) and stores the result
 * into dest->result (same "dest+0x10" result-buffer convention as
 * game/GetActorExtraDataField.c). Reached only through
 * g_actorEventOpcodeTable.
 */
void OpForwardValueToDestField0x10_7(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = GetConfigStateWord0x4(stack[-1]);
}

/**
 * @note Address: 0x8002AE34
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues19(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ResetConfigState(stack[-2], stack[-1]);
}
