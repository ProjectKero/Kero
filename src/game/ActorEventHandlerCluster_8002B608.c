#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/ActorCounterByte0x1D_3.h"
#include "game/ActorCounterByte0x1E_2.h"
#include "game/CheckAndMarkSlotFlag.h"
#include "game/MaybeReleasePoolNodeChain.h"
#include "game/SetActorExtraDataFloatField0x68.h"
#include "game/SetActorSubStateAnglesAt0x6C.h"
#include "game/fn_8004A3CC.h"
#include "game/fn_8004C2B4.h"
#include "game/fn_800511C8.h"
#include "game/fn_8005128C.h"
#include "game/SetLevelSlotStateByteAndFlag.h"
#include "game/fn_80051DF4.h"
#include "game/fn_800529E4.h"
#include "game/fn_80052ED0.h"
#include "game/fn_8005517C.h"
#include "game/ActorManager.h"
#include "game/OpForwardActorInitValue13.h"
#include "game/OpForwardActorInitValue14.h"
#include "game/OpForwardActorInitValue15.h"
#include "game/OpForwardActorInitValue16.h"
#include "game/OpForwardIntThreeFloats1.h"
#include "game/OpForwardIntTwoFloats1.h"
#include "game/OpForwardOneValue1.h"
#include "game/OpForwardOneValue2.h"
#include "game/OpForwardPoolFieldToReleaseNodeChain.h"
#include "game/OpForwardScaledAngleParams1.h"
#include "game/OpForwardSpawnParams1.h"
#include "game/OpForwardSpawnParams2.h"
#include "game/OpForwardSpawnParams3.h"
#include "game/OpForwardSpawnParams5.h"
#include "game/OpForwardSpawnParams6.h"
#include "game/OpForwardTwoValuesAndArrayPtr.h"
#include "game/OpForwardTwoValuesResult2.h"

extern f32 kDegToRad;

/**
 * @note Address: 0x8002B608
 * @note Size: 0x38
 * @note Match: 100%
 *
 * Event-forwarder: forwards 2 argSlots values into fn_8005517C, storing
 * its return in dest->result. Reached only through
 * g_actorEventOpcodeTable.
 */
void OpForwardTwoValuesResult2(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = fn_8005517C(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B640
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Forwards 1 argSlots value to MaybeCheckAndMarkSlotFlag, discarding
 * its return value. Retail passes 2 extra always-zero arguments the
 * callee doesn't read - MaybeCheckAndMarkSlotFlag's real signature
 * has 3 params, not the 1 its own file currently declares (that
 * extern needs updating to match).
 */
void OpForwardOneValue1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeCheckAndMarkSlotFlag((void *) stack[-1], 0, 0);
}

/**
 * @note Address: 0x8002B66C
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm. Forwards 2 argSlots
 * values plus a pointer to a 3rd argSlots slot (not its value) to a
 * 3-arg target, no result stored. Target not independently landed.
 * Reached only through g_actorEventOpcodeTable, entry 339 (no direct
 * `bl` callers found anywhere else in the project).
 */
void OpForwardTwoValuesAndArrayPtr(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_800511C8(stack[-6], stack[-5], &stack[-4]);
}

/**
 * @note Address: 0x8002B698
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm. Forwards 4 argSlots
 * values (1 int/pointer, 3 float) to game/SetActorSubStateAnglesAt0x6C.c,
 * no result stored.
 */
void OpForwardIntThreeFloats1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetActorSubStateAnglesAt0x6C((Actor *) stack[-4], *(f32 *) &stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002B6C8
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Byte-for-byte identical shape to game/ForwardOneValue1.c (including
 * the 2 always-zero unused trailing args), forwarding to SetLevelSlotStateByteAndFlag
 * instead.
 */
void OpForwardOneValue2(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetLevelSlotStateByteAndFlag((void *) stack[-1], 0, 0);
}

/**
 * @note Address: 0x8002B6F4
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * Forwards stack[-2] (actor pointer) and stack[-1] (float) to
 * SetActorExtraDataFloatField0x68 (game/SetActorExtraDataFloatField0x68.c) -
 * this is that function's previously-unidentified caller.
 */
void OpForwardActorExtraDataFloatField0x68(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    SetActorExtraDataFloatField0x68((Actor *) argStack[-2], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002B71C
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm. Forwards 3 argSlots
 * values (1 int/pointer, 2 float) to a 3-arg target, no result stored.
 * Same shape as game/ForwardIntTwoFloats2.c's call to
 * SetProjectileVelocity - likely a sibling function, target not
 * independently landed. Reached only through g_actorEventOpcodeTable,
 * entry 265 (no direct `bl` callers found anywhere else in the
 * project).
 */
void OpForwardIntTwoFloats1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_8005128C((void *) stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002B748
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Forwards to MaybeDecrementActorCounterByte0x1E_2 (game/ActorCounterByte0x1E_2.c, formerly fn_80051DCC) (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpForwardActorInitValue13(ActorEventRecord *unused, void *ctx) {
    MaybeDecrementActorCounterByte0x1E_2(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002B76C
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Forwards to MaybeIncrementActorCounterByte0x1E_2 (game/ActorCounterByte0x1E_2.c, formerly fn_80051DE0) (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpForwardActorInitValue14(ActorEventRecord *unused, void *ctx) {
    MaybeIncrementActorCounterByte0x1E_2(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002B790
 * @note Size: 0x48
 * @note Match: 100%
 *
 * Event-forwarder: unpacks 3 int argSlots, the `stack` pointer itself,
 * and 2 float argSlots into fn_80051DF4, storing its return in
 * dest->result. Same "spawn"-shaped argument pattern as the other
 * game/ForwardSpawnParamsN.c siblings. Reached only through
 * g_actorEventOpcodeTable.
 */
void OpForwardSpawnParams5(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = fn_80051DF4(stack[-5], stack[-4], stack[-3], (void *) stack, *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002B7D8
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Byte-for-byte identical shape to game/ForwardPoolFieldToReleaseNode.c,
 * forwarding to MaybeReleasePoolNodeChain
 * (game/MaybeReleasePoolNodeChain.c) instead. Reached only through
 * g_actorEventOpcodeTable, entry 142 (no direct `bl` callers found
 * anywhere else in the project).
 */
void OpForwardPoolFieldToReleaseNodeChain(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeReleasePoolNodeChain((s32) g_actorManager->actorPool, (void *) stack[-1]);
}

/**
 * @note Address: 0x8002B804
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm; target not
 * independently landed. Forwards 4 argSlots values (2 int, 2 float)
 * to a 4-arg target, no result stored. Part of the same SpawnParams
 * family as game/ForwardSpawnParams1-5.c. Reached only through
 * g_actorEventOpcodeTable, entry 194 (no direct `bl` callers found
 * anywhere else in the project).
 */
void OpForwardSpawnParams6(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_80052ED0(stack[-4], stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002B838
 * @note Size: 0x4C
 * @note Match: 100%
 *
 * Event-forwarder: forwards 2 int argSlots, a NULL pointer literal,
 * and 3 more int argSlots into fn_800529E4, storing its return in
 * dest->result. Same "spawn"-shaped argument pattern as the other
 * game/ForwardSpawnParamsN.c siblings. Reached only through
 * g_actorEventOpcodeTable.
 */
void OpForwardSpawnParams3(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = fn_800529E4(stack[-5], stack[-4], 0, stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B884
 * @note Size: 0x44
 * @note Match: 100%
 *
 * Event-forwarder: forwards 3 int argSlots, the `stack` pointer
 * itself, and 1 float argSlot into fn_8004A3CC, storing its return in
 * dest->result. Same "spawn"-shaped argument pattern as the other
 * game/ForwardSpawnParamsN.c siblings. Reached only through
 * g_actorEventOpcodeTable.
 */
void OpForwardSpawnParams2(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = fn_8004A3CC(stack[-4], stack[-3], stack[-2], (void *) stack, *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002B8C8
 * @note Size: 0x34
 * @note Match: 80.00%
 *
 * Real logic 100% correct (confirmed via ground-truth disasm). Forwards
 * 1 argSlots value plus 2 float argSlots values to a 3-arg target - the
 * last float is converted from degrees to radians first (multiplied by
 * kDegToRad, matching include/dolphin/mtx.h's MTXDegToRad constant).
 * `kDegToRad * x` (not `x * kDegToRad`) gets the fmuls operand order
 * right, but 2 bytes still differ: the prologue's LR-save `stw` and the
 * kDegToRad constant load swap order versus retail. Confirmed resistant
 * to source-level fixes: ~20 manual rewrites (hoisted/volatile/register
 * locals, a helper-function extraction MWCC fully inlined back to the
 * same bytes, argument/declaration reordering, pointer-alias access,
 * function-local extern) plus 2 decomp-permuter runs (~30k+ combined
 * iterations, base score 60, zero improvement, no candidate ever beat
 * baseline) all reproduce the identical 2-instruction swap - a genuine
 * MWCC prologue-scheduling tie with no earlier statement to reorder
 * against, not the same class of gap the permuter has closed elsewhere
 * in this project. Target now landed as game/ActorCounterByte0x1D_3.c's
 * MaybeSetActorExtraDataFloatFields0x3CAnd0x40 (formerly fn_8004C27C).
 */
void OpForwardScaledAngleParams1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeSetActorExtraDataFloatFields0x3CAnd0x40((Actor *) stack[-3], *(f32 *) &stack[-2], kDegToRad * *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002B8FC
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Forwards to MaybeDecrementActorCounterByte0x1D_3 (game/ActorCounterByte0x1D_3.c, formerly fn_8004C28C) (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpForwardActorInitValue15(ActorEventRecord *unused, void *ctx) {
    MaybeDecrementActorCounterByte0x1D_3(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002B920
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Forwards to MaybeIncrementActorCounterByte0x1D_3 (game/ActorCounterByte0x1D_3.c, formerly fn_8004C2A0) (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpForwardActorInitValue16(ActorEventRecord *unused, void *ctx) {
    MaybeIncrementActorCounterByte0x1D_3(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002B944
 * @note Size: 0x48
 * @note Match: 100%
 *
 * Event-forwarder: forwards 3 int argSlots, the `stack` pointer
 * itself, and 2 float argSlots into fn_8004C2B4, storing its return
 * in dest->result. Same "spawn"-shaped argument pattern as the other
 * game/ForwardSpawnParamsN.c siblings. Reached only through
 * g_actorEventOpcodeTable.
 */
void OpForwardSpawnParams1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = fn_8004C2B4(stack[-5], stack[-4], stack[-3], (void *) stack, *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}
