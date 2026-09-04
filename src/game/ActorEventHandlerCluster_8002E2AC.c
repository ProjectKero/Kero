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

/* MaybeSetActorExtraDataByteField0x25/
 * MaybeSetActorExtraDataShortFields0x38And0x3AAndFloatField0x50's real
 * signatures use void* /s8/s16 params narrower than this file's own
 * original all-s32 shapes - kept local since verified: switching
 * OpForwardTwoValues25/OpForwardThreeValuesOneFloat1's call sites to the
 * real header types regresses them from 100% to 88.8%/81.7% fuzzy match
 * (raw_bytes_match confirmed via report.json diff before/after). */
extern void MaybeSetActorExtraDataByteField0x25(s32 a, s32 b);
extern void MaybeSetActorExtraDataShortFields0x38And0x3AAndFloatField0x50(s32 a, s32 b, s32 c, f32 d);

extern s32 lbl_80262AD8[];
extern f32 kOneThirtieth;

/**
 * @note Address: 0x8002E2AC
 * @note Size: 0x28
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorInitValueHandlers (the 508-entry
 * actor-init dispatch table) - `list` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target is now landed as game/
 * SetActorExtraDataByteField0x25.c's MaybeSetActorExtraDataByteField0x25
 * (real signature (void *actor, s8 value) - declared here with 2 s32
 * params matching this call site's own codegen).
 */
void OpForwardTwoValues25(ActorEventRecord *dest, s32 *list) {
    MaybeSetActorExtraDataByteField0x25(ARG(s32, 2), ARG(s32, 1));
}

/**
 * @note Address: 0x8002E2D4
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. Forwards 3 argSlots
 * values (2 int/pointer, 1 float) to MaybeSetActorExtraDataIntField0xA4
 * (game/SetActorExtraDataByteField0x25.c, real 2-arg signature
 * (void *actor, s32 value) - this call site's own 3rd, float argument
 * is set up but never read by the callee, a real historical prototype
 * mismatch), no result stored.
 */
void MaybeForwardParams3_2(ActorEventRecord *dest, s32 *list) {
    extern void MaybeSetActorExtraDataIntField0xA4(s32 a, s32 b, f32 c);

    MaybeSetActorExtraDataIntField0xA4(list[-3], list[-2], *(f32 *) &list[-1]);
}

/**
 * @note Address: 0x8002E304
 * @note Size: 0x9C
 *
 * Forwards lbl_80262AD8[ARG(s32,10)-1] plus 3 Vec3 groups built from
 * ARG(f32,9..7), ARG(f32,6..4), ARG(f32,3..1) to fn_8006312C, storing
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
void OpForwardTableLookupThreeVectors(ActorEventRecord *dest, s32 *list) {
    Vec v1, v3, v2;
    s32 tableVal = lbl_80262AD8[ARG(s32, 10) - 1];

    v3.x = ARG(f32, 3);
    v3.y = ARG(f32, 2);
    v3.z = ARG(f32, 1);
    v2.x = ARG(f32, 6);
    v2.y = ARG(f32, 5);
    v2.z = ARG(f32, 4);
    v1.x = ARG(f32, 9);
    v1.y = ARG(f32, 8);
    v1.z = ARG(f32, 7);

    dest->result = fn_8006312C(tableVal, &v1, &v2, &v3);
}

/**
 * @note Address: 0x8002E3A0
 * @note Size: 0x2C
 *
 * Real logic confirmed via ground-truth disasm. Byte-for-byte identical
 * shape to game/ActorEventHandlerCluster_8002DC24.c, forwarding to fn_8005ADF4
 * instead. Target not independently landed.
 */
void OpForwardFloatTwoValues2(ActorEventRecord *dest, s32 *list) {
    fn_8005ADF4(ARG(f32, 3), ARG(s32, 2), ARG(s32, 1));
}

/**
 * @note Address: 0x8002E3CC
 * @note Size: 0x34
 *
 * Real logic confirmed via ground-truth disasm. Forwards 4 argSlots
 * values (3 int/pointer, 1 trailing float) to a 4-arg target, no
 * result stored. Target now landed as
 * game/SetActorExtraDataShortFields0x38And0x3AAndFloatField0x50.c's
 * MaybeSetActorExtraDataShortFields0x38And0x3AAndFloatField0x50
 * (formerly fn_8005AC10).
 */
void OpForwardThreeValuesOneFloat1(ActorEventRecord *dest, s32 *list) {
    MaybeSetActorExtraDataShortFields0x38And0x3AAndFloatField0x50(ARG(s32, 4), ARG(s32, 3), ARG(s32, 2), ARG(f32, 1));
}

/**
 * @note Address: 0x8002E400
 * @note Size: 0x48
 *
 * Forwards lbl_80262AD8[list[-1]-1] to fn_8005AC24, storing its return
 * into record->result.
 */
void fn_8002E400(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    record->result = fn_8005AC24(lbl_80262AD8[args[-1] - 1]);
}

/**
 * @note Address: 0x8002E448
 * @note Size: 0x60
 *
 * Real logic 100% correct, confirmed via ground-truth disasm.
 * Byte-for-byte identical shape to game/ForwardTableLookupScaledFloat1.c
 * (see that file for the full write-up and the remaining
 * list-scheduling gap), forwarding to fn_8005ACE4 instead.
 */
void MaybeForwardTableLookupScaledFloat5(ActorEventRecord *dest, s32 *list) {
    fn_8005ACE4(lbl_80262AD8[list[-2] - 1], kOneThirtieth * (f32) list[-1]);
}

/**
 * @note Address: 0x8002E4A8
 * @note Size: 0x60
 *
 * Real logic 100% correct, confirmed via ground-truth disasm.
 * Byte-for-byte identical shape to game/ForwardTableLookupScaledFloat1.c
 * (see that file for the full write-up and the remaining
 * list-scheduling gap), forwarding to fn_8005AD1C instead.
 */
void MaybeForwardTableLookupScaledFloat6(ActorEventRecord *dest, s32 *list) {
    fn_8005AD1C(lbl_80262AD8[list[-2] - 1], kOneThirtieth * (f32) list[-1]);
}

/**
 * @note Address: 0x8002E508
 * @note Size: 0x60
 *
 * Real logic 100% correct, confirmed via ground-truth disasm.
 * Byte-for-byte identical shape to game/ForwardTableLookupScaledFloat1.c
 * (see that file for the full write-up and the remaining
 * list-scheduling gap), forwarding to fn_8005AD54 instead.
 */
void MaybeForwardTableLookupScaledFloat7(ActorEventRecord *dest, s32 *list) {
    fn_8005AD54(lbl_80262AD8[list[-2] - 1], kOneThirtieth * (f32) list[-1]);
}

/**
 * @note Address: 0x8002E568
 * @note Size: 0x60
 *
 * Real logic 100% correct, confirmed via ground-truth disasm.
 * Byte-for-byte identical shape to game/ForwardTableLookupScaledFloat1.c
 * (see that file for the full write-up and the remaining
 * list-scheduling gap), forwarding to fn_8005AD8C instead.
 */
void MaybeForwardTableLookupScaledFloat8(ActorEventRecord *dest, s32 *list) {
    fn_8005AD8C(lbl_80262AD8[list[-2] - 1], kOneThirtieth * (f32) list[-1]);
}
