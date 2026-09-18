#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <dolphin/vec.h>
#include "game/ResolveRelOffsetEntry.h"
#include "game/ClassifySlotHeight.h"
#include "game/Nop_8007D640.h"
#include "game/GetActorExtraDataFloatField0x2C.h"

/* GetActorSubStateFlagByte's param type CAN safely be the header's
 * real `void *ctx` here (verified: doesn't affect this function's own
 * match - pointer vs s32 is the same 32-bit register value either way).
 * Only the RETURN type is a genuine, unfixable dual-prototype
 * mismatch: pinned down precisely this pass (previously just blamed on
 * "the (void*) header type" broadly) - switching to the header's real
 * `s8` return here forces MWCC to insert an extra sign-extend at this
 * call site (91.9% fuzzy, matching the old documented number exactly),
 * while the callee's OWN body (game/GetActorSubStateFlagByte.c)
 * independently regresses to 97.5% if ITS OWN declared return type is
 * widened to s32 instead. Two real, separately-compiled retail
 * translation units each need a different return-type belief for this
 * one function - not reconcilable onto a single header without
 * diverging from retail on one side or the other. */
extern s32 GetActorSubStateFlagByte(void *ctx);

#include "game/GetActorExtraDataIntField0x28.h"
#include "game/fn_8007764C.h"
#include "game/fn_8007767C.h"
#include "game/fn_80077EBC.h"
#include "game/fn_80077F6C.h"
#include "game/fn_80078628.h"
#include "game/fn_8007CABC.h"
#include "game/fn_8007CB70.h"
#include "game/fn_8007CBF0.h"
#include "game/fn_8007D2A0.h"
#include "game/fn_8007D300.h"
#include "game/LookupAndStoreFieldPair.h"
#include "game/fn_8007D358.h"
#include "game/fn_8007D40C.h"
#include "game/fn_8007D4F0.h"
#include "game/fn_8007D5A8.h"
#include "game/fn_8007D644.h"
#include "game/fn_8007D69C.h"
#include "game/fn_80083E58.h"
#include "game/ActorManager.h"
#include "game/OpForwardActorInitValue32.h"
#include "game/OpForwardActorInitValue33.h"
#include "game/OpForwardActorInitValue34.h"
#include "game/OpForwardFloatResult1.h"
#include "game/OpForwardParams3_4.h"
#include "game/OpForwardParams3_5.h"
#include "game/OpForwardTableLookupByCode.h"
#include "game/OpForwardThreeValues2.h"
#include "game/OpForwardTwoValues17.h"
#include "game/OpForwardTwoValues24.h"
#include "game/OpForwardTwoValues30.h"
#include "game/OpForwardValueToDestField0x10_12.h"
#include "game/OpForwardValueToDestField0x10_14.h"
#include "game/OpForwardValueToDestField0x10_4.h"
#include "game/OpForwardValueToDestField0x10_5.h"
#include "game/ForwardToFn8007D358.h"
#include "game/ForwardToNop8007D640.h"
#include "game/ForwardToFn8007D69C.h"

extern f32 kOneThirtieth;

/**
 * @note Address: 0x8002D488
 * @note Size: 0x3C
 * @note Match: 100%
 *
 * Reached only through g_actorEventOpcodeTable, entry 363 of the
 * dispatch table (.data:0x80166C58, see game/ActorEventRecord.h) - no
 * direct `bl` callers found anywhere else in the project. `record`
 * unused. Forwards g_actorManager's own +0xC field, stack[-4], and
 * stack[-3..-1] (3 floats) to fn_80083E58 (target not independently
 * landed - signature a working guess from this call site).
 */
void OpForwardActorManagerFieldValueAndVec3_1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    fn_80083E58((s32) g_actorManager->primaryWidget, argStack[-4], *(f32 *) &argStack[-3], *(f32 *) &argStack[-2],
                *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002D4C4
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Forwards to fn_8007CABC (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpForwardActorInitValue32(ActorEventRecord *unused, void *ctx) {
    fn_8007CABC(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002D4E8
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Forwards to fn_8007CB70 (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpForwardActorInitValue33(ActorEventRecord *unused, void *ctx) {
    fn_8007CB70(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002D50C
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Forwards to fn_8007CBF0 (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpForwardActorInitValue34(ActorEventRecord *unused, void *ctx) {
    fn_8007CBF0(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002D530
 * @note Size: 0x40
 * @note Match: 100%
 *
 * Event-forwarder: calls MaybeGetActorExtraDataFloatField0x2C
 * (game/GetActorExtraDataFloatField0x2C.c) with a single argSlot,
 * truncating its result to s32 in dest->result. Reached only through
 * g_actorEventOpcodeTable.
 */
void OpForwardFloatResult1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) MaybeGetActorExtraDataFloatField0x2C((Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002D570
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm. Forwards 3 argSlots
 * values (2 int/pointer, 1 float) to a 3-arg target, no result
 * stored. Target not independently landed. Reached only through
 * g_actorEventOpcodeTable, entry 356 (no direct `bl` callers found
 * anywhere else in the project).
 */
void OpForwardParams3_4(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_8007D2A0(stack[-3], stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002D5A0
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
void OpForwardTwoValues30(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_8007D300(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002D5C8
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Calls GetActorSubStateFlagByte(stack[-1]) and stores the result
 * into dest->result (same "dest+0x10" result-buffer convention as
 * game/GetActorExtraDataField.c). Reached only through
 * g_actorEventOpcodeTable.
 */
void OpForwardValueToDestField0x10_14(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = GetActorSubStateFlagByte((void *) stack[-1]);
}

/**
 * @note Address: 0x8002D5FC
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
void OpForwardTwoValues24(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    LookupAndStoreFieldPair(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002D624
 * @note Size: 0x68
 * @note Match: 100%
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `dest` unused.
 * Looks up g_renderSlotHandleTable[stack[-2]-1] (a 1-indexed lookup table). If
 * list[0] (not a negative ARG offset - a positive read at the call's
 * own base slot) equals 2, forwards the looked-up value to
 * fn_8007D4F0. Else if list[0] equals 3, looks up a second table entry
 * at g_renderSlotHandleTable[stack[-3]-1] and forwards both values (second,
 * first) to fn_8007D40C. Either target not independently landed -
 * signatures are working guesses from this call site (the trailing
 * float param on both is a genuinely-dead extra argument - retail
 * loads *(f32 *) &stack[-1] unconditionally but its value is never otherwise
 * used).
 *
 * TRUE 100% (raw_bytes_match 26/26). The old register-allocation
 * tie-break (retail keeps the table-minus-4 base pointer in r6 and
 * `code` in r5, this compile picked the opposite) was fixed by NOT
 * caching `list[0]` into a named `code` local at all - reading it
 * inline at both comparisons instead. Permuter-found: the winning
 * variant simply deleted the `code` variable entirely, keeping
 * `args[0]` used directly.
 */
void OpForwardTableLookupByCode(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    extern s32 g_renderSlotHandleTable[640];

    s32 idx1 = stack[-2];
    f32 dead = *(f32 *) &stack[-1];
    s32 v1 = g_renderSlotHandleTable[idx1 - 1];

    if (stack[0] == 2) {
        fn_8007D4F0(v1, dead);
    } else if (stack[0] == 3) {
        s32 v2 = g_renderSlotHandleTable[stack[-3] - 1];

        fn_8007D40C(v2, v1, dead);
    }
}

/**
 * @note Address: 0x8002D68C
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Transparent void(void) forwarder to fn_8007D358 (not independently
 * decompiled).
 */
void ForwardToFn8007D358(ActorEventRecord *record, void *stack) {
    fn_8007D358();
}

/**
 * @note Address: 0x8002D6AC
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Part of the large batch-mined MaybeForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a 1-arg getter with `stack[-1]`,
 * store its return value into dest->result - same "dest+0x10"
 * result-buffer convention as game/GetActorExtraDataField.c. Reached
 * only through g_actorEventOpcodeTable, no direct bl callers. This
 * variant's getter (fn_8007D5A8) is still unconfirmed. True 100%.
 * Graduated out of the sweep pile (sandwiched between two Thunk_
 * stubs that were left behind, split into sweep_8002D68C.c and
 * sweep_8002D6E0.c).
 */
void OpForwardValueToDestField0x10_12(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = fn_8007D5A8(stack[-1]);
}

/**
 * @note Address: 0x8002D6E0
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Transparent void(void) forwarder to the no-op Nop_8007D640
 * (game/Nop_8007D640.c).
 */
void ForwardToNop8007D640(ActorEventRecord *record, void *stack) {
    Nop_8007D640();
}

/**
 * @note Address: 0x8002D700
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm; target not
 * independently landed. Forwards 3 argSlots values (see
 * game/ActorEventRecord.h) to a 3-arg target. Reached only through
 * g_actorEventOpcodeTable, entry 347 (no direct `bl` callers found
 * anywhere else in the project).
 */
void OpForwardThreeValues2(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_8007D644(stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002D730
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Transparent void(void) forwarder to fn_8007D69C (game/fn_8007D69C.c
 * - clears the first 0x232 bytes of the shared lbl_80263F10 record
 * array).
 */
void ForwardToFn8007D69C(ActorEventRecord *record, void *stack) {
    fn_8007D69C();
}

/**
 * @note Address: 0x8002D750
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
void OpForwardTwoValues17(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_80077EBC(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002D778
 * @note Size: 0x70
 * @note Match: 100%
 *
 * Reached only through g_actorEventOpcodeTable, entry 78 (see
 * game/ActorEventRecord.h; no direct `bl` callers found anywhere else
 * in the project). Builds a Vec3 from stack[-3]/stack[-2]/stack[-1],
 * resolves a template via ResolveRelOffsetEntry(record->ownerPtr,
 * stack[-4]), and forwards stack[-6], stack[-5], the resolved
 * template, and the Vec3 to fn_80077F6C (target not independently
 * landed - signature a working guess from this call site), storing
 * the returned value into record->result.
 */
void OpForwardTwoValuesOffsetAndVec3WithResult1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Vec pos;

    pos.x = *(f32 *) &argStack[-3];
    pos.y = *(f32 *) &argStack[-2];
    pos.z = *(f32 *) &argStack[-1];

    record->result = fn_80077F6C(argStack[-6], argStack[-5],
                                  (void *) ResolveRelOffsetEntry((s32) record->ownerPtr, argStack[-4]), &pos);
}

/**
 * @note Address: 0x8002D7E8
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Part of the large batch-mined MaybeForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a 1-arg getter with `stack[-1]`,
 * store its return value into dest->result - same "dest+0x10"
 * result-buffer convention as game/GetActorExtraDataField.c. Reached
 * only through g_actorEventOpcodeTable, no direct bl callers. This
 * variant's getter is the already-named MaybeClassifySlotHeight.
 */
void OpForwardValueToDestField0x10_5(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = MaybeClassifySlotHeight((Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002D81C
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Part of the large batch-mined MaybeForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a 1-arg getter with `stack[-1]`,
 * store its return value into dest->result - same "dest+0x10"
 * result-buffer convention as game/GetActorExtraDataField.c. Reached
 * only through g_actorEventOpcodeTable, no direct bl callers. This
 * variant's getter is now landed as game/GetActorExtraDataIntField0x28.c's
 * MaybeGetActorExtraDataIntField0x28.
 */
void OpForwardValueToDestField0x10_4(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = MaybeGetActorExtraDataIntField0x28((Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002D850
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm. Forwards 3 argSlots
 * values (2 int/pointer, 1 float) to MaybeSetActorExtraDataFields0x34And0x38
 * (game/ClassifySlotHeight.c), no result stored. Reached only through
 * g_actorEventOpcodeTable, entry 361 (no direct `bl` callers found
 * anywhere else in the project).
 */
void OpForwardParams3_5(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeSetActorExtraDataFields0x34And0x38((Actor *) stack[-3], stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002D880
 * @note Size: 0x5C
 * @note Match: 87.96%
 *
 * Entry 340 of the 508-entry g_actorEventOpcodeTable dispatch table.
 * Looks up g_renderSlotHandleTable[stack[-2]-1] and g_renderSlotHandleTable[stack[-3]-1] (same
 * "-1"-adjusted table indexing as game/ForwardTableLookupScaledFloat1.c)
 * and forwards them plus stack[-1] reinterpreted directly as a float
 * (no int->float conversion - a raw bit reinterpret, same idiom as
 * game/ActorEventHandlerCluster_8002DC24.c) to fn_80078628, storing its return
 * into record->result.
 *
 * NOT byte-matched (14 words differ, all register-allocation/scheduling:
 * retail evaluates the stack[-3] table lookup into a scratch register
 * before the stack[-2] one, feeding table's own base register (r6) from
 * a single `lis`; this compile's -O4 register allocator makes the
 * opposite choice regardless of source statement order - tried explicit
 * temp variables in retail's own evaluation order, no change). Real
 * logic/values are correct; not chased further, same class as other
 * -O4 register-scheduling residuals in this project.
 */
void OpForwardTwoLookupsScaledFloatWithResult1(ActorEventRecord *record, void *stack) {
    extern s32 g_renderSlotHandleTable[];

    s32 *argStack = (s32 *) stack;

    record->result = fn_80078628(g_renderSlotHandleTable[argStack[-2] - 1], g_renderSlotHandleTable[argStack[-3] - 1], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002D8DC
 * @note Size: 0x6C
 * @note Match: 38.30%
 *
 * Looks up g_renderSlotHandleTable[stack[-3]-1] and g_renderSlotHandleTable[stack[-2]-1] and
 * forwards them plus kOneThirtieth * (f32) stack[-1] (same frames-to-
 * seconds scale as game/ForwardTableLookupScaledFloat1.c - the int-to-
 * float bit-trick constants MWCC emits for a plain `(f32) stack[-1]`
 * cast) to fn_8007764C. No result stored.
 *
 * NOT byte-matched (14 words, all instruction-scheduling): retail
 * loads the 2nd sdata2 constant (kOneThirtieth) right after the 1st,
 * before either table lookup; this compile's -O4 scheduler defers it
 * until just before its first use - same residual class as
 * game/ActorEventHandlerCluster_8002D488.c.
 */
void OpForwardTwoLookupsScaledFloat2(ActorEventRecord *record, void *stack) {
    extern s32 g_renderSlotHandleTable[];

    s32 *argStack = (s32 *) stack;

    fn_8007764C(g_renderSlotHandleTable[argStack[-3] - 1], g_renderSlotHandleTable[argStack[-2] - 1], kOneThirtieth * (f32) argStack[-1]);
}

/**
 * @note Address: 0x8002D948
 * @note Size: 0x6C
 * @note Match: 38.30%
 *
 * Byte-for-byte identical shape to game/ActorEventHandlerCluster_8002D488.c, forwarding to
 * fn_8007767C instead. Same NOT-byte-matched scheduling residual as
 * that file.
 */
void OpForwardTwoLookupsScaledFloat1(ActorEventRecord *record, void *stack) {
    extern s32 g_renderSlotHandleTable[];

    s32 *argStack = (s32 *) stack;

    fn_8007767C(g_renderSlotHandleTable[argStack[-3] - 1], g_renderSlotHandleTable[argStack[-2] - 1], kOneThirtieth * (f32) argStack[-1]);
}
