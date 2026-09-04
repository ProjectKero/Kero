#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 fn_8005517C(s32 a, s32 b);
extern u8 MaybeCheckAndMarkSlotFlag(void *ctx, s32 unused2, s32 unused3);
extern void fn_800511C8(s32 a, s32 b, s32 *c);
extern void SetActorSubStateAnglesAt0x6C(void *ctx, f32 pitchDeg, f32 value, f32 yawDeg);
extern void fn_800512A8(s32 a, s32 unused1, s32 unused2);
extern void MaybeSetActorExtraDataFloatField0x68(void *actor, f32 value);
extern void fn_8005128C(s32 a, f32 b, f32 c);
extern void MaybeDecrementActorCounterByte0x1E_2(void *actor);
extern void MaybeIncrementActorCounterByte0x1E_2(void *actor);
extern s32 fn_80051DF4(s32 a, s32 b, s32 c, void *d, f32 e, f32 f);
extern void *g_actorManager;
extern void MaybeReleasePoolNodeChain(s32 a, void *node);
extern void fn_80052ED0(s32 a, s32 b, f32 c, f32 d);
extern s32 fn_800529E4(s32 a, s32 b, void *c, s32 d, s32 e, s32 f);
extern s32 fn_8004A3CC(s32 a, s32 b, s32 c, void *d, f32 e);
extern f32 kDegToRad;
extern void MaybeSetActorExtraDataFloatFields0x3CAnd0x40(void *actor, f32 a, f32 b);
extern void MaybeDecrementActorCounterByte0x1D_3(void *actor);
extern void MaybeIncrementActorCounterByte0x1D_3(void *actor);
extern s32 fn_8004C2B4(s32 a, s32 b, s32 c, void *d, f32 e, f32 f);

/**
 * @note Address: 0x8002B608
 * @note Size: 0x38
 *
 * Event-forwarder: forwards 2 argSlots values into fn_8005517C, storing
 * its return in dest->result. Reached only through
 * g_actorInitValueHandlers. True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardTwoValuesResult2(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_8005517C(list[-2], list[-1]);
}

/**
 * @note Address: 0x8002B640
 * @note Size: 0x2C
 *
 * True 100%. Forwards 1 argSlots value to MaybeCheckAndMarkSlotFlag,
 * discarding its return value. Retail passes 2 extra always-zero
 * arguments the callee doesn't read - MaybeCheckAndMarkSlotFlag's real
 * signature has 3 params, not the 1 its own file currently declares
 * (that extern needs updating to match). This is the
 * previously-unidentified 0x8002B658 caller mentioned in
 * game/CheckAndMarkSlotFlag.c's doc comment.
 */
void OpForwardOneValue1(ActorEventRecord *dest, s32 *list) {
    MaybeCheckAndMarkSlotFlag((void *) ARG(s32, 1), 0, 0);
}

/**
 * @note Address: 0x8002B66C
 * @note Size: 0x2C
 *
 * Real logic confirmed via ground-truth disasm. Forwards 2 argSlots
 * values plus a pointer to a 3rd argSlots slot (not its value) to a
 * 3-arg target, no result stored. Target not independently landed.
 */
void MaybeForwardTwoValuesAndArrayPtr(ActorEventRecord *dest, s32 *list) {
    fn_800511C8(list[-6], list[-5], &list[-4]);
}

/**
 * @note Address: 0x8002B698
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. Forwards 4 argSlots
 * values (1 int/pointer, 3 float) to game/SetActorSubStateAnglesAt0x6C.c,
 * no result stored.
 */
void OpForwardIntThreeFloats1(ActorEventRecord *dest, s32 *list) {
    SetActorSubStateAnglesAt0x6C((void *) ARG(s32, 4), ARG(f32, 3), ARG(f32, 2), ARG(f32, 1));
}

/**
 * @note Address: 0x8002B6C8
 * @note Size: 0x2C
 *
 * True 100%. Byte-for-byte identical shape to game/ForwardOneValue1.c
 * (including the 2 always-zero unused trailing args - fn_800512A8
 * likely takes the same real 3-param signature as
 * MaybeCheckAndMarkSlotFlag), forwarding to fn_800512A8 instead.
 * Target not independently landed.
 */
void MaybeForwardOneValue2(ActorEventRecord *dest, s32 *list) {
    fn_800512A8(list[-1], 0, 0);
}

/**
 * @note Address: 0x8002B6F4
 * @note Size: 0x28
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * Forwards list[-2] (actor pointer) and list[-1] (float) to
 * MaybeSetActorExtraDataFloatField0x68 (game/SetActorExtraDataFloatField0x68.c) -
 * this is that function's previously-unidentified caller.
 */
void fn_8002B6F4(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    MaybeSetActorExtraDataFloatField0x68((void *) args[-2], *(f32 *) &args[-1]);
}

/**
 * @note Address: 0x8002B71C
 * @note Size: 0x2C
 *
 * Real logic confirmed via ground-truth disasm. Forwards 3 argSlots
 * values (1 int/pointer, 2 float) to a 3-arg target, no result stored.
 * Same shape as game/ForwardIntTwoFloats2.c's call to
 * MaybeSetProjectileVelocity - likely a sibling function, target not
 * independently landed.
 */
void MaybeForwardIntTwoFloats1(ActorEventRecord *dest, s32 *list) {
    fn_8005128C(list[-3], *(f32 *) &list[-2], *(f32 *) &list[-1]);
}

/**
 * @note Address: 0x8002B748
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to
 * MaybeDecrementActorCounterByte0x1E_2 (game/ActorCounterByte0x1E_2.c,
 * formerly fn_80051DCC) instead. Same per-actor-type dispatch table
 * (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue13(s32 unused, void *ctx) {
    MaybeDecrementActorCounterByte0x1E_2(*(void **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002B76C
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to
 * MaybeIncrementActorCounterByte0x1E_2 (game/ActorCounterByte0x1E_2.c,
 * formerly fn_80051DE0) instead. Same per-actor-type dispatch table
 * (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue14(s32 unused, void *ctx) {
    MaybeIncrementActorCounterByte0x1E_2(*(void **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002B790
 * @note Size: 0x48
 *
 * Event-forwarder: unpacks 3 int argSlots, the `list` pointer itself,
 * and 2 float argSlots into fn_80051DF4, storing its return in
 * dest->result. Same "spawn"-shaped argument pattern as the other
 * game/ForwardSpawnParamsN.c siblings. Reached only through
 * g_actorInitValueHandlers. True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardSpawnParams5(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_80051DF4(list[-5], list[-4], list[-3], (void *) list, *(f32 *) &list[-2], *(f32 *) &list[-1]);
}

/**
 * @note Address: 0x8002B7D8
 * @note Size: 0x2C
 *
 * Real logic confirmed via ground-truth disasm. Byte-for-byte identical
 * shape to game/ForwardPoolFieldToReleaseNode.c, forwarding to the
 * already-named-but-unimplemented MaybeReleasePoolNodeChain instead
 * (likely the same 2-param, first-arg-unused ABI as MaybeReleasePoolNode
 * - see game/ReleasePoolNode.c - but not independently confirmed).
 */
void MaybeForwardPoolFieldToReleaseNodeChain(ActorEventRecord *dest, s32 *list) {
    MaybeReleasePoolNodeChain(*(s32 *) ((u8 *) g_actorManager + 0x48), (void *) list[-1]);
}

/**
 * @note Address: 0x8002B804
 * @note Size: 0x34
 *
 * Real logic confirmed via ground-truth disasm; target not
 * independently landed. Forwards 4 argSlots values (2 int, 2 float)
 * to a 4-arg target, no result stored. Part of the same SpawnParams
 * family as game/ForwardSpawnParams1-5.c.
 */
void MaybeForwardSpawnParams6(ActorEventRecord *dest, s32 *list) {
    fn_80052ED0(list[-4], list[-3], *(f32 *) &list[-2], *(f32 *) &list[-1]);
}

/**
 * @note Address: 0x8002B838
 * @note Size: 0x4C
 *
 * Event-forwarder: forwards 2 int argSlots, a NULL pointer literal, and
 * 3 more int argSlots into fn_800529E4, storing its return in
 * dest->result. Same "spawn"-shaped argument pattern as the other
 * game/ForwardSpawnParamsN.c siblings. Reached only through
 * g_actorInitValueHandlers. True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardSpawnParams3(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_800529E4(list[-5], list[-4], 0, list[-3], list[-2], list[-1]);
}

/**
 * @note Address: 0x8002B884
 * @note Size: 0x44
 *
 * Event-forwarder: forwards 3 int argSlots, the `list` pointer itself,
 * and 1 float argSlot into fn_8004A3CC, storing its return in
 * dest->result. Same "spawn"-shaped argument pattern as the other
 * game/ForwardSpawnParamsN.c siblings. Reached only through
 * g_actorInitValueHandlers. True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardSpawnParams2(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_8004A3CC(list[-4], list[-3], list[-2], (void *) list, *(f32 *) &list[-1]);
}

/**
 * @note Address: 0x8002B8C8
 * @note Size: 0x34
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
void OpForwardScaledAngleParams1(ActorEventRecord *dest, s32 *list) {
    MaybeSetActorExtraDataFloatFields0x3CAnd0x40((void *) ARG(s32, 3), ARG(f32, 2), kDegToRad * ARG(f32, 1));
}

/**
 * @note Address: 0x8002B8FC
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to
 * MaybeDecrementActorCounterByte0x1D_3 (game/ActorCounterByte0x1D_3.c,
 * formerly fn_8004C28C) instead. Same per-actor-type dispatch table
 * (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue15(s32 unused, void *ctx) {
    MaybeDecrementActorCounterByte0x1D_3(*(void **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002B920
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to
 * MaybeIncrementActorCounterByte0x1D_3 (game/ActorCounterByte0x1D_3.c,
 * formerly fn_8004C2A0) instead. Same per-actor-type dispatch table
 * (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue16(s32 unused, void *ctx) {
    MaybeIncrementActorCounterByte0x1D_3(*(void **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002B944
 * @note Size: 0x48
 *
 * Event-forwarder: forwards 3 int argSlots, the `list` pointer itself,
 * and 2 float argSlots into fn_8004C2B4, storing its return in
 * dest->result. Same "spawn"-shaped argument pattern as the other
 * game/ForwardSpawnParamsN.c siblings. Reached only through
 * g_actorInitValueHandlers. True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardSpawnParams1(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_8004C2B4(list[-5], list[-4], list[-3], (void *) list, *(f32 *) &list[-2], *(f32 *) &list[-1]);
}
