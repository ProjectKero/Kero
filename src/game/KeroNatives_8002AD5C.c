#include <dolphin/types.h>
#include <game/KeroVM.h>
#include "game/ResetConfigThreshold.h"
#include "game/ResetConfigState.h"
#include "game/SetConfigStateWord.h"
#include "game/GetConfigStateWord0x4.h"
#include "game/OpResetConfigThreshold.h"
#include "game/OpResetConfigStateByte.h"
#include "game/OpResetConfigState.h"
#include "game/OpSetConfigStateWord.h"
#include "game/OpGetConfigStateWord0x4.h"
#include "game/OpGetConfigStateWord.h"

/**
 * @note Address: 0x8002AD5C
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Forwards to ResetConfigThreshold (same shape as OpAssignResultsPlaceScaleRecords,
 * game/ForwardActorInitValue.c). Reached through the
 * g_keroNatives dispatch table (0x80166C58, 508 entries).
 */
void OpResetConfigThreshold(KeroFiber *unused, void *ctx) {
    ResetConfigThreshold(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002AD80
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 stack values to a 2-arg
 * target. Reached only through g_keroNatives (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/KeroVM.h) to be a pointer into the
 * dispatching KeroFiber's own stack[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpSetConfigStateWord(KeroFiber *dest, void *stackRaw) {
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
 * only through g_keroNatives, no direct bl callers. This
 * variant's getter is the already-named GetConfigStateWord. True
 * 100%. Graduated out of the sweep pile.
 */
void OpGetConfigStateWord(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = GetConfigStateWord(stack[-1]);
}

/**
 * @note Address: 0x8002ADDC
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Byte-for-byte identical shape to OpAssignResultsPlaceScaleRecords
 * (game/ForwardActorInitValue.c), forwarding to
 * ResetConfigStateByte instead - which takes no real argument,
 * so this just discards its own forwarded value.
 */
void OpResetConfigStateByte(KeroFiber *unused, void *ctx) {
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
 * g_keroNatives.
 */
void OpGetConfigStateWord0x4(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = GetConfigStateWord0x4(stack[-1]);
}

/**
 * @note Address: 0x8002AE34
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 stack values to a 2-arg
 * target. Reached only through g_keroNatives (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/KeroVM.h) to be a pointer into the
 * dispatching KeroFiber's own stack[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpResetConfigState(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ResetConfigState(stack[-2], stack[-1]);
}
