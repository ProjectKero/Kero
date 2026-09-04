#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <dolphin/vec.h>
#include "game/ResolveRelOffsetEntry.h"
#include "game/ClassifySlotHeight.h"
#include "game/Nop_8007D640.h"
#include "game/GetActorExtraDataFloatField0x2C.h"

/* MaybeGetActorSubStateFlagByte's real signature (void *ctx) is narrower
 * than this file's own original (s32 arg) shape - kept local since
 * verified: switching MaybeForwardValueToDestField0x10_14's call site to
 * the real (void *) header type regresses it from 100% to 91.9% fuzzy
 * match (raw_bytes_match confirmed via report.json diff before/after). */
extern s32 MaybeGetActorSubStateFlagByte(s32 arg);

/* MaybeGetActorExtraDataIntField0x28's real signature (void *actor) IS
 * safe to use here (verified: report.json shows 100% before/after) -
 * only its GetActorExtraDataIntField0x28.h sibling
 * MaybeSetActorExtraDataFields0x34And0x38 is the one that regresses (see
 * below), so this header isn't included wholesale to avoid also pulling
 * in that sibling's real (narrower) prototype. */
extern s32 MaybeGetActorExtraDataIntField0x28(void *arg);

/* MaybeSetActorExtraDataFields0x34And0x38's real signature
 * (void *actor, s16 shortValue, f32 floatValue) is narrower than this
 * file's own original (s32,s32,f32) shape - kept local since verified:
 * switching MaybeForwardParams3_5's call site to the real header types
 * regresses it from 100% to 81.9% fuzzy match (raw_bytes_match
 * confirmed via report.json diff before/after). */
extern void MaybeSetActorExtraDataFields0x34And0x38(s32 a, s32 b, f32 c);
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
#include "game/fn_8007D334.h"
#include "game/fn_8007D358.h"
#include "game/fn_8007D40C.h"
#include "game/fn_8007D4F0.h"
#include "game/fn_8007D5A8.h"
#include "game/fn_8007D644.h"
#include "game/fn_8007D69C.h"
#include "game/fn_80083E58.h"

extern void *g_actorManager;
extern f32 kOneThirtieth;

/**
 * @note Address: 0x8002D488
 * @note Size: 0x3C
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * Forwards g_actorManager's own +0xC field, list[-4], and list[-3..-1]
 * (3 floats) to fn_80083E58 (target not independently landed -
 * signature a working guess from this call site).
 */
void fn_8002D488(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    fn_80083E58(*(s32 *) ((u8 *) g_actorManager + 0xC), args[-4], *(f32 *) &args[-3], *(f32 *) &args[-2],
                *(f32 *) &args[-1]);
}

/**
 * @note Address: 0x8002D4C4
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to fn_8007CABC instead.
 * Same per-actor-type dispatch table (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue32(s32 unused, void *ctx) {
    fn_8007CABC(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002D4E8
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to fn_8007CB70 instead.
 * Same per-actor-type dispatch table (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue33(s32 unused, void *ctx) {
    fn_8007CB70(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002D50C
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to fn_8007CBF0 instead.
 * Same per-actor-type dispatch table (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue34(s32 unused, void *ctx) {
    fn_8007CBF0(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002D530
 * @note Size: 0x40
 *
 * Event-forwarder: calls MaybeGetActorExtraDataFloatField0x2C
 * (game/GetActorExtraDataFloatField0x2C.c) with a single argSlot,
 * truncating its result to s32 in dest->result. Reached only through
 * g_actorInitValueHandlers. True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardFloatResult1(ActorEventRecord *dest, s32 *list) {
    dest->result = (s32) MaybeGetActorExtraDataFloatField0x2C((void *) list[-1]);
}

/**
 * @note Address: 0x8002D570
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. Forwards 3 argSlots
 * values (2 int/pointer, 1 float) to a 3-arg target, no result
 * stored. Target not independently landed.
 */
void MaybeForwardParams3_4(ActorEventRecord *dest, s32 *list) {
    fn_8007D2A0(list[-3], list[-2], *(f32 *) &list[-1]);
}

/**
 * @note Address: 0x8002D5A0
 * @note Size: 0x28
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorInitValueHandlers (the 508-entry
 * actor-init dispatch table) - `list` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues30(ActorEventRecord *dest, s32 *list) {
    fn_8007D300(ARG(s32, 2), ARG(s32, 1));
}

/**
 * @note Address: 0x8002D5C8
 * @note Size: 0x34
 *
 * Part of the large batch-mined MaybeForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a 1-arg getter with `list[-1]`,
 * store its return value into dest->result - same "dest+0x10"
 * result-buffer convention as game/GetActorExtraDataField.c. Reached
 * only through g_actorInitValueHandlers, no direct bl callers. This
 * variant's getter is the already-named MaybeGetActorSubStateFlagByte.
 * True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardValueToDestField0x10_14(ActorEventRecord *dest, s32 *list) {
    dest->result = MaybeGetActorSubStateFlagByte(list[-1]);
}

/**
 * @note Address: 0x8002D5FC
 * @note Size: 0x28
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorInitValueHandlers (the 508-entry
 * actor-init dispatch table) - `list` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues24(ActorEventRecord *dest, s32 *list) {
    fn_8007D334(ARG(s32, 2), ARG(s32, 1));
}

/**
 * @note Address: 0x8002D624
 * @note Size: 0x68
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `dest` unused.
 * Looks up lbl_80262AD8[ARG(s32,2)-1] (a 1-indexed lookup table). If
 * list[0] (not a negative ARG offset - a positive read at the call's
 * own base slot) equals 2, forwards the looked-up value to
 * fn_8007D4F0. Else if list[0] equals 3, looks up a second table entry
 * at lbl_80262AD8[ARG(s32,3)-1] and forwards both values (second,
 * first) to fn_8007D40C. Either target not independently landed -
 * signatures are working guesses from this call site (the trailing
 * float param on both is a genuinely-dead extra argument - retail
 * loads ARG(f32,1) unconditionally but its value is never otherwise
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
void OpForwardTableLookupByCode(ActorEventRecord *dest, s32 *list) {
    extern s32 lbl_80262AD8[640];

    s32 idx1 = ARG(s32, 2);
    f32 dead = ARG(f32, 1);
    s32 v1 = lbl_80262AD8[idx1 - 1];

    if (list[0] == 2) {
        fn_8007D4F0(v1, dead);
    } else if (list[0] == 3) {
        s32 v2 = lbl_80262AD8[ARG(s32, 3) - 1];

        fn_8007D40C(v2, v1, dead);
    }
}

/**
 * @note Address: 0x8002D68C
 * @note Size: 0x20
 *
 * Transparent void(void) forwarder to fn_8007D358 (not independently
 * decompiled). Sandwiched among the g_actorInitValueHandlers-adjacent
 * ForwardXXX wrapper cluster around 0x8002D5xx-0x8002D7xx - its
 * trailing sibling MaybeForwardValueToDestField0x10_12 graduated out
 * to game/ActorEventHandlerCluster_8002D488.c. No confirmed caller found.
 * True 100%. Graduated out of the sweep pile.
 */
void Thunk_8002D68C(void) {
    fn_8007D358();
}

/**
 * @note Address: 0x8002D6AC
 * @note Size: 0x34
 *
 * Part of the large batch-mined MaybeForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a 1-arg getter with `list[-1]`,
 * store its return value into dest->result - same "dest+0x10"
 * result-buffer convention as game/GetActorExtraDataField.c. Reached
 * only through g_actorInitValueHandlers, no direct bl callers. This
 * variant's getter (fn_8007D5A8) is still unconfirmed. True 100%.
 * Graduated out of the sweep pile (sandwiched between two Thunk_
 * stubs that were left behind, split into sweep_8002D68C.c and
 * sweep_8002D6E0.c).
 */
void MaybeForwardValueToDestField0x10_12(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_8007D5A8(list[-1]);
}

/**
 * @note Address: 0x8002D6E0
 * @note Size: 0x20
 *
 * Transparent void(void) forwarder to the confirmed no-op
 * Nop_8007D640 (game/Nop_8007D640.c). Sandwiched among the
 * g_actorInitValueHandlers-adjacent ForwardXXX wrapper cluster around
 * 0x8002D5xx-0x8002D7xx. No confirmed caller found. True 100%.
 * Graduated out of the sweep pile.
 */
void Thunk_8002D6E0(void) {
    Nop_8007D640();
}

/**
 * @note Address: 0x8002D700
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm; target not
 * independently landed. Forwards 3 argSlots values (see
 * game/ActorEventRecord.h) to a 3-arg target.
 */
void MaybeForwardThreeValues2(ActorEventRecord *dest, s32 *list) {
    fn_8007D644(list[-3], list[-2], list[-1]);
}

/**
 * @note Address: 0x8002D730
 * @note Size: 0x20
 *
 * Transparent void(void) forwarder to fn_8007D69C (not independently
 * decompiled). Sandwiched among the g_actorInitValueHandlers-adjacent
 * ForwardXXX wrapper cluster around 0x8002D5xx-0x8002D7xx. No
 * confirmed caller found. True 100%. Graduated out of the sweep pile.
 */
void Thunk_8002D730(void) {
    fn_8007D69C();
}

/**
 * @note Address: 0x8002D750
 * @note Size: 0x28
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorInitValueHandlers (the 508-entry
 * actor-init dispatch table) - `list` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues17(ActorEventRecord *dest, s32 *list) {
    fn_80077EBC(ARG(s32, 2), ARG(s32, 1));
}

/**
 * @note Address: 0x8002D778
 * @note Size: 0x70
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Builds a Vec3 from
 * list[-3]/list[-2]/list[-1], resolves a template via
 * ResolveRelOffsetEntry(record->ownerPtr, list[-4]), and forwards
 * list[-6], list[-5], the resolved template, and the Vec3 to
 * fn_80077F6C (target not independently landed - signature a working
 * guess from this call site), storing the returned value into
 * record->result.
 */
void fn_8002D778(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    Vec pos;

    pos.x = *(f32 *) &args[-3];
    pos.y = *(f32 *) &args[-2];
    pos.z = *(f32 *) &args[-1];

    record->result = fn_80077F6C(args[-6], args[-5],
                                  (void *) ResolveRelOffsetEntry((s32) record->ownerPtr, args[-4]), &pos);
}

/**
 * @note Address: 0x8002D7E8
 * @note Size: 0x34
 *
 * Part of the large batch-mined MaybeForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a 1-arg getter with `list[-1]`,
 * store its return value into dest->result - same "dest+0x10"
 * result-buffer convention as game/GetActorExtraDataField.c. Reached
 * only through g_actorInitValueHandlers, no direct bl callers. This
 * variant's getter is the already-named MaybeClassifySlotHeight. True
 * 100%. Graduated out of the sweep pile.
 */
void MaybeForwardValueToDestField0x10_5(ActorEventRecord *dest, s32 *list) {
    dest->result = MaybeClassifySlotHeight((void *) list[-1]);
}

/**
 * @note Address: 0x8002D81C
 * @note Size: 0x34
 *
 * Part of the large batch-mined MaybeForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a 1-arg getter with `list[-1]`,
 * store its return value into dest->result - same "dest+0x10"
 * result-buffer convention as game/GetActorExtraDataField.c. Reached
 * only through g_actorInitValueHandlers, no direct bl callers. This
 * variant's getter is now landed as game/GetActorExtraDataIntField0x28.c's
 * MaybeGetActorExtraDataIntField0x28. True 100%. Graduated out of the
 * sweep pile.
 */
void MaybeForwardValueToDestField0x10_4(ActorEventRecord *dest, s32 *list) {
    dest->result = MaybeGetActorExtraDataIntField0x28((void *) list[-1]);
}

/**
 * @note Address: 0x8002D850
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. Forwards 3 argSlots
 * values (2 int/pointer, 1 float) to MaybeSetActorExtraDataFields0x34And0x38
 * (game/GetActorExtraDataIntField0x28.c), no result stored.
 */
void MaybeForwardParams3_5(ActorEventRecord *dest, s32 *list) {
    MaybeSetActorExtraDataFields0x34And0x38(list[-3], list[-2], *(f32 *) &list[-1]);
}

/**
 * @note Address: 0x8002D880
 * @note Size: 0x5C
 *
 * Entry 340 of the 508-entry g_actorInitValueHandlers dispatch table.
 * Looks up lbl_80262AD8[list[-2]-1] and lbl_80262AD8[list[-3]-1] (same
 * "-1"-adjusted table indexing as game/ForwardTableLookupScaledFloat1.c)
 * and forwards them plus list[-1] reinterpreted directly as a float
 * (no int->float conversion - a raw bit reinterpret, same idiom as
 * game/ActorEventHandlerCluster_8002DC24.c) to fn_80078628, storing its return
 * into record->result.
 *
 * NOT byte-matched (14 words differ, all register-allocation/scheduling:
 * retail evaluates the list[-3] table lookup into a scratch register
 * before the list[-2] one, feeding table's own base register (r6) from
 * a single `lis`; this compile's -O4 register allocator makes the
 * opposite choice regardless of source statement order - tried explicit
 * temp variables in retail's own evaluation order, no change). Real
 * logic/values are correct; not chased further, same class as other
 * -O4 register-scheduling residuals in this project.
 */
void fn_8002D880(ActorEventRecord *record, void *list) {
    extern s32 lbl_80262AD8[];

    s32 *args = (s32 *) list;

    record->result = fn_80078628(lbl_80262AD8[args[-2] - 1], lbl_80262AD8[args[-3] - 1], *(f32 *) &args[-1]);
}

/**
 * @note Address: 0x8002D8DC
 * @note Size: 0x6C
 *
 * Looks up lbl_80262AD8[list[-3]-1] and lbl_80262AD8[list[-2]-1] and
 * forwards them plus kOneThirtieth * (f32) list[-1] (same frames-to-
 * seconds scale as game/ForwardTableLookupScaledFloat1.c - the int-to-
 * float bit-trick constants MWCC emits for a plain `(f32) list[-1]`
 * cast) to fn_8007764C. No result stored.
 *
 * NOT byte-matched (14 words, all instruction-scheduling): retail
 * loads the 2nd sdata2 constant (kOneThirtieth) right after the 1st,
 * before either table lookup; this compile's -O4 scheduler defers it
 * until just before its first use - same residual class as
 * game/ActorEventHandlerCluster_8002D488.c.
 */
void fn_8002D8DC(ActorEventRecord *record, void *list) {
    extern s32 lbl_80262AD8[];

    s32 *args = (s32 *) list;

    fn_8007764C(lbl_80262AD8[args[-3] - 1], lbl_80262AD8[args[-2] - 1], kOneThirtieth * (f32) args[-1]);
}

/**
 * @note Address: 0x8002D948
 * @note Size: 0x6C
 *
 * Byte-for-byte identical shape to game/ActorEventHandlerCluster_8002D488.c, forwarding to
 * fn_8007767C instead. Same NOT-byte-matched scheduling residual as
 * that file.
 */
void fn_8002D948(ActorEventRecord *record, void *list) {
    extern s32 lbl_80262AD8[];

    s32 *args = (s32 *) list;

    fn_8007767C(lbl_80262AD8[args[-3] - 1], lbl_80262AD8[args[-2] - 1], kOneThirtieth * (f32) args[-1]);
}
