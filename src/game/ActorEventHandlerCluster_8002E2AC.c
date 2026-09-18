#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <dolphin/vec.h>
#include "game/fn_8005AC24.h"
#include "game/fn_8005ACE4.h"
#include "game/fn_8005AD1C.h"
#include "game/fn_8005AD54.h"
#include "game/fn_8005AD8C.h"
#include "game/fn_8005ADF4.h"
#include "game/fn_8006312C.h"
#include "game/SetActorExtraDataByteField0x25.h"
#include "game/SetActorExtraDataShortFields0x38And0x3AAndFloatField0x50.h"
#include "game/MaybeForwardTableLookupScaledFloat5.h"
#include "game/MaybeForwardTableLookupScaledFloat6.h"
#include "game/MaybeForwardTableLookupScaledFloat7.h"
#include "game/MaybeForwardTableLookupScaledFloat8.h"
#include "game/OpForwardFloatTwoValues2.h"
#include "game/OpForwardParams3_2.h"
#include "game/OpForwardTableLookupThreeVectors.h"
#include "game/OpForwardThreeValuesOneFloat1.h"
#include "game/OpForwardTwoValues25.h"

extern s32 g_renderSlotHandleTable[];
extern f32 kOneThirtieth;

/**
 * @note Address: 0x8002E2AC
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target is now landed as game/
 * SetActorExtraDataByteField0x25.c's MaybeSetActorExtraDataByteField0x25.
 */
void OpForwardTwoValues25(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeSetActorExtraDataByteField0x25((Actor *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002E2D4
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm. Forwards 3 argSlots
 * values (2 int/pointer, 1 float) to MaybeSetActorExtraDataIntField0xA4
 * (game/SetActorExtraDataByteField0x25.c, real 2-arg signature
 * (void *actor, s32 value) - this call site's own 3rd, float argument
 * is set up but never read by the callee, a real historical prototype
 * mismatch), no result stored. Reached only through
 * g_actorEventOpcodeTable, entry 253 (no direct `bl` callers found
 * anywhere else in the project).
 */
void OpForwardParams3_2(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    extern void MaybeSetActorExtraDataIntField0xA4(s32 a, s32 b, f32 c);

    MaybeSetActorExtraDataIntField0xA4(stack[-3], stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002E304
 * @note Size: 0x9C
 * @note Match: 100%
 *
 * Forwards g_renderSlotHandleTable[stack[-10]-1] plus 3 Vec3 groups built from
 * stack[-9..-7], stack[-6..-4], stack[-3..-1] to fn_8006312C, storing
 * its return into dest->result.
 *
 * TRUE 100% (raw_bytes_match 39/39). The 8-word residual this function
 * used to sit at was a Vec-local stack-slot mismatch, not a fill-order
 * one: v1's slot already matched retail, but v2 and v3 were swapped.
 * Fixed by declaring the locals in the order retail's frame layout
 * actually uses (v1, v3, v2) AND filling v3's fields before v2's -
 * matching both the declaration order AND the real fill order was
 * required; either alone left a residual.
 */
void OpForwardTableLookupThreeVectors(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    Vec v1, v3, v2;
    s32 tableVal = g_renderSlotHandleTable[stack[-10] - 1];

    v3.x = *(f32 *) &stack[-3];
    v3.y = *(f32 *) &stack[-2];
    v3.z = *(f32 *) &stack[-1];
    v2.x = *(f32 *) &stack[-6];
    v2.y = *(f32 *) &stack[-5];
    v2.z = *(f32 *) &stack[-4];
    v1.x = *(f32 *) &stack[-9];
    v1.y = *(f32 *) &stack[-8];
    v1.z = *(f32 *) &stack[-7];

    dest->result = fn_8006312C(tableVal, &v1, &v2, &v3);
}

/**
 * @note Address: 0x8002E3A0
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Forwards to fn_8005ADF4 (same shape as
 * game/ActorEventHandlerCluster_8002DC24.c).
 */
void OpForwardFloatTwoValues2(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_8005ADF4(*(f32 *) &stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002E3CC
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm. Forwards 4 argSlots
 * values (3 int/pointer, 1 trailing float) to a 4-arg target, no
 * result stored. Target now landed as
 * game/SetActorExtraDataShortFields0x38And0x3AAndFloatField0x50.c's
 * MaybeSetActorExtraDataShortFields0x38And0x3AAndFloatField0x50
 * (formerly fn_8005AC10).
 */
void OpForwardThreeValuesOneFloat1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeSetActorExtraDataShortFields0x38And0x3AAndFloatField0x50((void *) stack[-4], stack[-3], stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002E400
 * @note Size: 0x48
 * @note Match: 100%
 *
 * Forwards g_renderSlotHandleTable[stack[-1]-1] to fn_8005AC24, storing its return
 * into record->result. Reached only through g_actorEventOpcodeTable,
 * entry 249 (no direct `bl` callers found anywhere else in the
 * project).
 */
void OpForwardTableLookupWithResult1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    record->result = fn_8005AC24(g_renderSlotHandleTable[argStack[-1] - 1]);
}

/**
 * @note Address: 0x8002E448
 * @note Size: 0x60
 * @note Match: 91.67%
 *
 * Real logic 100% correct, confirmed via ground-truth disasm.
 * Byte-for-byte identical shape to game/ForwardTableLookupScaledFloat1.c
 * (see that file for the full write-up and the remaining
 * list-scheduling gap), forwarding to fn_8005ACE4 instead.
 */
void MaybeForwardTableLookupScaledFloat5(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_8005ACE4(g_renderSlotHandleTable[stack[-2] - 1], kOneThirtieth * (f32) stack[-1]);
}

/**
 * @note Address: 0x8002E4A8
 * @note Size: 0x60
 * @note Match: 91.67%
 *
 * Real logic 100% correct, confirmed via ground-truth disasm.
 * Byte-for-byte identical shape to game/ForwardTableLookupScaledFloat1.c
 * (see that file for the full write-up and the remaining
 * list-scheduling gap), forwarding to fn_8005AD1C instead.
 */
void MaybeForwardTableLookupScaledFloat6(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_8005AD1C(g_renderSlotHandleTable[stack[-2] - 1], kOneThirtieth * (f32) stack[-1]);
}

/**
 * @note Address: 0x8002E508
 * @note Size: 0x60
 * @note Match: 91.67%
 *
 * Real logic 100% correct, confirmed via ground-truth disasm.
 * Byte-for-byte identical shape to game/ForwardTableLookupScaledFloat1.c
 * (see that file for the full write-up and the remaining
 * list-scheduling gap), forwarding to fn_8005AD54 instead.
 */
void MaybeForwardTableLookupScaledFloat7(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_8005AD54(g_renderSlotHandleTable[stack[-2] - 1], kOneThirtieth * (f32) stack[-1]);
}

/**
 * @note Address: 0x8002E568
 * @note Size: 0x60
 * @note Match: 91.67%
 *
 * Real logic 100% correct, confirmed via ground-truth disasm.
 * Byte-for-byte identical shape to game/ForwardTableLookupScaledFloat1.c
 * (see that file for the full write-up and the remaining
 * list-scheduling gap), forwarding to fn_8005AD8C instead.
 */
void MaybeForwardTableLookupScaledFloat8(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_8005AD8C(g_renderSlotHandleTable[stack[-2] - 1], kOneThirtieth * (f32) stack[-1]);
}
