#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/NotifyActorSoundEvent.h"
#include "game/SetSharedFloatField0x4.h"
#include "game/SetSharedFloatField0x8.h"
#include "game/SetVec3State0xCC.h"
#include "game/fn_800603FC.h"
#include "game/fn_80060B64.h"
#include "game/fn_80060BEC.h"
#include "game/fn_80060DE8.h"
#include "game/fn_80060E20.h"
#include "game/fn_80060E58.h"
#include "game/fn_80060E90.h"
#include "game/fn_80060EC8.h"
#include "game/fn_80067514.h"
#include "game/fn_800675CC.h"
#include "game/SetFiveFloatGlobalFields.h"
#include "game/fn_80068DC0.h"
#include "game/fn_800748C0.h"
#include "game/fn_800748F0.h"
#include "game/fn_80074920.h"
#include "game/SetSharedBlobFieldTriple.h"
#include "game/fn_800830CC.h"
#include "game/CheckAndSetActorExtraDataFields0x1C0x1E0x1F.h"
#include "game/sweep_80060BAC.h"
#include "game/MaybeForwardTableLookupScaledFloat2.h"
#include "game/MaybeForwardTableLookupScaledFloat3.h"
#include "game/MaybeForwardTableLookupScaledFloat4.h"
#include "game/OpForwardActorSoundEventFromSlot.h"
#include "game/OpForwardFloatEvent1.h"
#include "game/OpForwardFloatEvent2.h"
#include "game/OpForwardFloatTwoValues1.h"
#include "game/OpForwardIntEvent1.h"
#include "game/OpForwardIntEvent2.h"
#include "game/OpForwardIntEvent3.h"
#include "game/OpForwardIntEvent4.h"
#include "game/OpForwardSetExtraDataFlagBits0x1F.h"
#include "game/OpForwardSpawnParams8.h"
#include "game/OpForwardTableLookupScaledFloat1.h"
#include "game/OpForwardThreeFloats1.h"
#include "game/OpForwardTwoValues18.h"
#include "game/OpForwardTwoValues21.h"
#include "game/OpForwardTwoValues31.h"
#include "game/OpSetActorExtraDataBitFlag0x1F.h"

/* Same real bitfield struct as game/ActorEventHandlerCluster_8002DC24.c's own
 * OpForwardSetExtraDataFlagBits0x1F (a 7-bit `field` followed by a
 * 1-bit reserved/flag bit sharing one byte) - reproduced locally here
 * per that file's own convention of keeping the struct file-local
 * since the struct/field names are still unconfirmed. */
typedef struct {
    u8 field : 7;
    u8 bit0 : 1;
} FlagByte;

extern s32 g_renderSlotHandleTable[];
extern f32 lbl_8029CFE8;
extern f32 lbl_8029CFEC;
extern f32 kOneThirtieth;

/**
 * @note Address: 0x8002DC24
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm; target not
 * independently landed. Forwards 4 argSlots values (2 int, 2 float)
 * to a 4-arg target, no result stored. Part of the same SpawnParams
 * family as game/ForwardSpawnParams1-7.c. Reached only through
 * g_actorEventOpcodeTable, entry 419 (no direct `bl` callers found
 * anywhere else in the project).
 */
void OpForwardSpawnParams8(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_800748C0(stack[-4], stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002DC58
 * @note Size: 0x54
 * @note Match: 100%
 *
 * Switches on stack[-3]: case 0 forwards stack[-2] and stack[-1]-as-float
 * to fn_80074920; case 1 forwards the same pair to fn_800748F0; any
 * other value is a no-op. No result stored.
 */
void OpForwardTwoValuesSwitch1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    switch (argStack[-3]) {
    case 0:
        fn_80074920(argStack[-2], *(f32 *) &argStack[-1]);
        break;
    case 1:
        fn_800748F0(argStack[-2], *(f32 *) &argStack[-1]);
        break;
    }
}

/**
 * @note Address: 0x8002DCAC
 * @note Size: 0x38
 * @note Match: 100%
 *
 * Real logic 100% confirmed via ground-truth disasm. Looks up
 * g_renderSlotHandleTable[stack[-1] - 1] (same render-slot-handle array
 * game/ForwardTableLookupScaledFloat1.c's own comment documents) and
 * forwards it to MaybeNotifyActorSoundEvent.
 */
void OpForwardActorSoundEventFromSlot(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeNotifyActorSoundEvent((Actor *) g_renderSlotHandleTable[stack[-1] - 1]);
}

/**
 * @note Address: 0x8002DCE4
 * @note Size: 0x24
 * @note Match: 100%
 *
 * `dest` is a real argument at the call site but never read here;
 * forwards `stack`'s own field -4 to SetSharedBlobFieldTriple.
 */
void OpForwardIntEvent1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetSharedBlobFieldTriple(stack[-1]);
}

/**
 * @note Address: 0x8002DD08
 * @note Size: 0x24
 * @note Match: 100%
 *
 * `dest` is a real argument at the call site but never read here;
 * forwards `stack`'s own field -4 to fn_800830CC.
 */
void OpForwardIntEvent2(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_800830CC(stack[-1]);
}

/**
 * @note Address: 0x8002DD2C
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Same shape as OpForwardIntEvent1 above, but the forwarded field is a
 * float and the target is MaybeSetSharedFloatField0x8.
 */
void OpForwardFloatEvent1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeSetSharedFloatField0x8(*(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002DD50
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Same shape as OpForwardFloatEvent1 above, forwarding to
 * MaybeSetSharedFloatField0x4.
 */
void OpForwardFloatEvent2(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeSetSharedFloatField0x4(*(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002DD74
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target now landed as
 * game/CheckAndSetActorExtraDataFields0x1C0x1E0x1F.c's
 * MaybeSetActorExtraDataShortField0x1C (formerly fn_800627B0).
 */
void OpForwardTwoValues31(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeSetActorExtraDataShortField0x1C((Actor *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002DD9C
 * @note Size: 0x20
 * @note Match: 100%
 *
 * `dest` (K&R dead first param) is never touched. `stack[-1]` is an
 * "actor" pointer; ORs 0x10 into its extra-data buffer's (own
 * `+0x74`, same buffer game/GetActorExtraDataField.c reads) `+0x1F`
 * byte's 7-bit `field` sub-field, leaving the top `bit0` bit
 * untouched. No NULL check on the extra-data pointer.
 */
void OpSetActorExtraDataBitFlag0x1F(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    FlagByte *extraData = *(void **) ((u8 *) stack[-1] + 0x74);

    extraData[0x1F].field |= 0x10;
}

/**
 * @note Address: 0x8002DDBC
 * @note Size: 0x24
 * @note Match: 100%
 *
 * `owner` is a real argument at the call site but never read here;
 * forwards `stack`'s own field -4 to
 * MaybeResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete
 * (game/CheckAndSetActorExtraDataFields0x1C0x1E0x1F.c).
 */
void OpForwardIntEvent3(ActorEventRecord *owner, void *stack) {
    MaybeResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(((Actor **) stack)[-1]);
}

/**
 * @note Address: 0x8002DDE0
 * @note Size: 0x1C
 * @note Match: 100%
 *
 * true 100% - byte-exact match required reproducing retail's own real
 * bitfield struct layout (a 7-bit `field` followed by a 1-bit
 * reserved/flag bit sharing the same byte), confirming retail's own
 * source really did declare +0x1F this way rather than using raw
 * pointer/mask arithmetic (same class of evidence as
 * kero_indexed_load_store_plateau's struct-array-subscript fix, but
 * for bitfields instead of array strides). Event-forwarder shape
 * (owner, list) - only uses list-4 (the actor), the event's own value
 * is never read (a hardcoded constant is inserted instead). Sets
 * actor's extra-data buffer (+0x74)'s own +0x1F byte's 7-bit `field`
 * sub-field to 1. Struct/field name still unconfirmed.
 */
void OpForwardSetExtraDataFlagBits0x1F(ActorEventRecord *owner, void *stack) {
    void *actor = ((void **) stack)[-1];
    FlagByte *extraData = *(void **) ((u8 *) actor + 0x74);

    extraData[0x1F].field = 1;
}

/**
 * @note Address: 0x8002DDFC
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues18(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_80067514(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002DE24
 * @note Size: 0x48
 * @note Match: 100%
 *
 * Forwards g_renderSlotHandleTable[stack[-1]-1] to fn_800675CC, storing its return
 * into record->result.
 */
void OpForwardOneLookupWithResult1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    record->result = fn_800675CC(g_renderSlotHandleTable[argStack[-1] - 1]);
}

/**
 * @note Address: 0x8002DE6C
 * @note Size: 0x4C
 * @note Match: 85.74%
 *
 * `record` is unused (dead K&R first param, never referenced). Forwards
 * (lbl_8029CFE8*stack[-5])/lbl_8029CFEC, stack[-4] raw, (lbl_8029CFE8*
 * stack[-3])/lbl_8029CFEC, stack[-2] raw, stack[-1] raw - all 5 argSlots
 * reinterpreted directly as floats - to SetFiveFloatGlobalFields.
 *
 * NOT byte-matched (11 words): retail loads both sdata2 constants
 * up-front before either list value; this compile's -O4 scheduler
 * loads the 2nd constant only right before its first use regardless of
 * source statement order (tried hoisting both into named locals first,
 * no change) - same scheduling-residual class as game/ActorEventHandlerCluster_8002D488.c.
 */
void OpForwardFiveFloatsWithScaledPair1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    SetFiveFloatGlobalFields(lbl_8029CFE8 * *(f32 *) &argStack[-5] / lbl_8029CFEC, *(f32 *) &argStack[-4],
                lbl_8029CFE8 * *(f32 *) &argStack[-3] / lbl_8029CFEC, *(f32 *) &argStack[-2], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002DEB8
 * @note Size: 0x124
 * @note Match: 89.90%
 *
 * Looks up 17 consecutive table entries g_renderSlotHandleTable[stack[-N]-1] and
 * forwards all of them to fn_80068DC0. Note the real argument order is
 * NOT a simple descending N=0x11..1 - retail swaps positions 2 and 3
 * (stack[-0xF] then stack[-0x10], not the other way round) confirmed via
 * ground-truth disasm register assignment (r3=table[stack[-0x11]-1],
 * r4=table[stack[-0xF]-1], r5=table[stack[-0x10]-1], r6..r10 then
 * descending, remaining 9 args passed on the stack). No result stored.
 */
void OpForwardSeventeenTableLookups1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    fn_80068DC0(g_renderSlotHandleTable[argStack[-0x11] - 1], g_renderSlotHandleTable[argStack[-0xF] - 1], g_renderSlotHandleTable[argStack[-0x10] - 1],
                g_renderSlotHandleTable[argStack[-0xE] - 1], g_renderSlotHandleTable[argStack[-0xD] - 1], g_renderSlotHandleTable[argStack[-0xC] - 1],
                g_renderSlotHandleTable[argStack[-0xB] - 1], g_renderSlotHandleTable[argStack[-0xA] - 1], g_renderSlotHandleTable[argStack[-9] - 1],
                g_renderSlotHandleTable[argStack[-8] - 1], g_renderSlotHandleTable[argStack[-7] - 1], g_renderSlotHandleTable[argStack[-6] - 1],
                g_renderSlotHandleTable[argStack[-5] - 1], g_renderSlotHandleTable[argStack[-4] - 1], g_renderSlotHandleTable[argStack[-3] - 1],
                g_renderSlotHandleTable[argStack[-2] - 1], g_renderSlotHandleTable[argStack[-1] - 1]);
}

/**
 * @note Address: 0x8002DFDC
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm. Forwards 3 argSlots
 * values (1 float, 2 int/pointer) to a 3-arg target, no result stored.
 * Target not independently landed.
 */
void OpForwardFloatTwoValues1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_80060EC8(*(f32 *) &stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002E008
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues21(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_80060BAC((void *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002E030
 * @note Size: 0x24
 * @note Match: 100%
 *
 * `owner` is a real argument at the call site but never read here;
 * forwards `stack`'s own field -4 to fn_800603FC.
 */
void OpForwardIntEvent4(ActorEventRecord *owner, void *stack) {
    fn_800603FC(((s32 *) stack)[-1]);
}

/**
 * @note Address: 0x8002E054
 * @note Size: 0x38
 * @note Match: 100%
 *
 * Forwards stack[-5], stack[-4], stack[-3] (raw) and stack[-2], stack[-1]
 * (reinterpreted as floats) to fn_80060B64. No result stored.
 */
void OpForwardThreeValuesTwoFloats1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    fn_80060B64(argStack[-5], argStack[-4], argStack[-3], *(f32 *) &argStack[-2], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002E08C
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm. Forwards 3 argSlots
 * values (all float) directly to the already-named MaybeSetVec3State0xCC
 * (game/SetVec3State0xCC.c), no result stored.
 */
void OpForwardThreeFloats1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeSetVec3State0xCC(*(f32 *) &stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002E0B8
 * @note Size: 0x54
 * @note Match: 100%
 *
 * Forwards g_renderSlotHandleTable[stack[-2]-1] and g_renderSlotHandleTable[stack[-1]-1] to
 * fn_80060BEC, storing its return into record->result.
 */
void OpForwardTwoLookupsWithResult2(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    record->result = fn_80060BEC(g_renderSlotHandleTable[argStack[-2] - 1], g_renderSlotHandleTable[argStack[-1] - 1]);
}

/**
 * @note Address: 0x8002E10C
 * @note Size: 0x60
 * @note Match: 91.67%
 *
 * Real logic 100% correct, confirmed via ground-truth disasm. Looks up
 * g_renderSlotHandleTable[stack[-2] - 1] (a real .bss array, 0xA00 bytes = 640
 * s32 elements) and forwards it plus stack[-1] converted to float and
 * scaled by kOneThirtieth (~1/30, likely a frames-to-seconds
 * conversion at 30fps) to a 2-arg target. The float conversion
 * compiles to MWCC's standard int-to-double bit-trick (Gekko's FPU
 * has no hardware int-to-float instruction) - confirmed this is
 * exactly what a plain `(f32) stack[-1]` cast produces here, not
 * something written out by hand in the original source; register
 * ASSIGNMENT matches retail exactly (needed `kOneThirtieth * x`, not
 * `x * kOneThirtieth`, to get the fmuls operand order right - same
 * finding as game/ForwardScaledAngleParams1.c). Remaining gap has 2
 * independent parts: (1) the int-to-double magic constant resolves to
 * this TU's own anonymous pooled double instead of retail's real named
 * global (lbl_8029CFF8, .sdata2) - the exact same class of gap as
 * game/FloatSplitUtil.c's documented one; re-tried that file's own
 * union-based `hi=0x43300000/lo=x^0x80000000/result=u.d-lbl_8029CFF8`
 * fix here too and it regressed just as badly (9->21 raw diffs, 96->100
 * bytes) for the same reason documented there (MWCC's fp_contract
 * fusion of the double-subtract-then-narrow into one `fsubs` is
 * sensitive to source shape in a way not reverse-engineered), so
 * reverted; (2) retail schedules the array-base `addi` and the scale
 * constant's `lfs` earlier (right after the array base's `lis`) than
 * this compile does (both deferred until closer to their first real
 * use) - a pure list-scheduling tie, same class as the `__GXData`-load-
 * scheduling gap elsewhere in this project. Neither chased further here.
 * Target not independently landed.
 */
void OpForwardTableLookupScaledFloat1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_80060DE8(g_renderSlotHandleTable[stack[-2] - 1], kOneThirtieth * (f32) stack[-1]);
}

/**
 * @note Address: 0x8002E16C
 * @note Size: 0x60
 * @note Match: 91.67%
 *
 * Real logic 100% correct, confirmed via ground-truth disasm.
 * Byte-for-byte identical shape to game/ForwardTableLookupScaledFloat1.c
 * (see that file for the full write-up and the remaining
 * list-scheduling gap), forwarding to fn_80060E20 instead.
 */
void MaybeForwardTableLookupScaledFloat2(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_80060E20(g_renderSlotHandleTable[stack[-2] - 1], kOneThirtieth * (f32) stack[-1]);
}

/**
 * @note Address: 0x8002E1CC
 * @note Size: 0x60
 * @note Match: 91.67%
 *
 * Real logic 100% correct, confirmed via ground-truth disasm.
 * Byte-for-byte identical shape to game/ForwardTableLookupScaledFloat1.c
 * (see that file for the full write-up and the remaining
 * list-scheduling gap), forwarding to fn_80060E58 instead.
 */
void MaybeForwardTableLookupScaledFloat3(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_80060E58(g_renderSlotHandleTable[stack[-2] - 1], kOneThirtieth * (f32) stack[-1]);
}

/**
 * @note Address: 0x8002E22C
 * @note Size: 0x60
 * @note Match: 91.67%
 *
 * Real logic 100% correct, confirmed via ground-truth disasm.
 * Byte-for-byte identical shape to game/ForwardTableLookupScaledFloat1.c
 * (see that file for the full write-up and the remaining
 * list-scheduling gap), forwarding to fn_80060E90 instead.
 */
void MaybeForwardTableLookupScaledFloat4(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_80060E90(g_renderSlotHandleTable[stack[-2] - 1], kOneThirtieth * (f32) stack[-1]);
}
