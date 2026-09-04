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
#include "game/fn_80068DA4.h"
#include "game/fn_80068DC0.h"
#include "game/fn_800748C0.h"
#include "game/fn_800748F0.h"
#include "game/fn_80074920.h"
#include "game/fn_800830A8.h"
#include "game/fn_800830CC.h"
/* MaybeResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete's real
 * signature (void *actor) IS safe here (verified: report.json shows
 * 100% before/after) - only its sibling
 * MaybeSetActorExtraDataShortField0x1C (declared in the same real
 * header, CheckAndSetActorExtraDataFields0x1C0x1E0x1F.h) regresses (see
 * below), so that header isn't included wholesale. */
extern void MaybeResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(void *actor);

/* MaybeSetActorExtraDataShortField0x1C/fn_80060BAC's real signatures
 * use void* /u8 params narrower than this file's own original all-s32
 * shapes - kept local since verified: switching
 * OpForwardTwoValues31/OpForwardTwoValues21's call sites to the real
 * header types regresses both from 100% to 88.8% fuzzy match
 * (raw_bytes_match confirmed via report.json diff before/after). */
extern void MaybeSetActorExtraDataShortField0x1C(s32 a, s32 b);
extern void fn_80060BAC(s32 a, s32 b);

/* Same real bitfield struct as game/ActorEventHandlerCluster_8002DC24.c's own
 * OpForwardSetExtraDataFlagBits0x1F (a 7-bit `field` followed by a
 * 1-bit reserved/flag bit sharing one byte) - reproduced locally here
 * per that file's own convention of keeping the struct file-local
 * since the struct/field names are still unconfirmed. */
typedef struct {
    u8 field : 7;
    u8 bit0 : 1;
} FlagByte;

extern s32 lbl_80262AD8[];
extern f32 lbl_8029CFE8;
extern f32 lbl_8029CFEC;
extern f32 kOneThirtieth;

/**
 * @note Address: 0x8002DC24
 * @note Size: 0x34
 *
 * Real logic confirmed via ground-truth disasm; target not
 * independently landed. Forwards 4 argSlots values (2 int, 2 float)
 * to a 4-arg target, no result stored. Part of the same SpawnParams
 * family as game/ForwardSpawnParams1-7.c.
 */
void MaybeForwardSpawnParams8(ActorEventRecord *dest, s32 *list) {
    fn_800748C0(list[-4], list[-3], *(f32 *) &list[-2], *(f32 *) &list[-1]);
}

/**
 * @note Address: 0x8002DC58
 * @note Size: 0x54
 *
 * Switches on list[-3]: case 0 forwards list[-2] and list[-1]-as-float
 * to fn_80074920; case 1 forwards the same pair to fn_800748F0; any
 * other value is a no-op. No result stored.
 */
void fn_8002DC58(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    switch (args[-3]) {
    case 0:
        fn_80074920(args[-2], *(f32 *) &args[-1]);
        break;
    case 1:
        fn_800748F0(args[-2], *(f32 *) &args[-1]);
        break;
    }
}

/**
 * @note Address: 0x8002DCAC
 * @note Size: 0x38
 *
 * Real logic 100% confirmed via ground-truth disasm. Looks up
 * lbl_80262AD8[list[-1] - 1] (same render-slot-handle array
 * game/ForwardTableLookupScaledFloat1.c's own comment documents) and
 * forwards it to MaybeNotifyActorSoundEvent.
 */
void OpForwardActorSoundEventFromSlot(ActorEventRecord *dest, s32 *list) {
    MaybeNotifyActorSoundEvent((void *) lbl_80262AD8[ARG(s32, 1) - 1]);
}

/**
 * @note Address: 0x8002DCE4
 * @note Size: 0x24
 *
 * Same list-node-back-link convention as MaybeQueueActorSpawnA/B: `dest`
 * (r3) is a real argument at the call site but never read here; forwards
 * `list`'s own field -4 to fn_800830A8. True 100%.
 */
void OpForwardIntEvent1(ActorEventRecord *dest, s32 *list) {
    fn_800830A8(ARG(s32, 1));
}

/**
 * @note Address: 0x8002DD08
 * @note Size: 0x24
 *
 * Same shape as OpForwardIntEvent1 above, forwarding to fn_800830CC.
 * True 100%.
 */
void OpForwardIntEvent2(ActorEventRecord *dest, s32 *list) {
    fn_800830CC(ARG(s32, 1));
}

/**
 * @note Address: 0x8002DD2C
 * @note Size: 0x24
 *
 * Same shape as OpForwardIntEvent1 above, but the forwarded field is a
 * float and the target is MaybeSetSharedFloatField0x8. True 100%.
 */
void OpForwardFloatEvent1(ActorEventRecord *dest, s32 *list) {
    MaybeSetSharedFloatField0x8(ARG(f32, 1));
}

/**
 * @note Address: 0x8002DD50
 * @note Size: 0x24
 *
 * Same shape as OpForwardFloatEvent1 above, forwarding to
 * MaybeSetSharedFloatField0x4. True 100%.
 */
void OpForwardFloatEvent2(ActorEventRecord *dest, s32 *list) {
    MaybeSetSharedFloatField0x4(ARG(f32, 1));
}

/**
 * @note Address: 0x8002DD74
 * @note Size: 0x28
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorInitValueHandlers (the 508-entry
 * actor-init dispatch table) - `list` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target now landed as
 * game/CheckAndSetActorExtraDataFields0x1C0x1E0x1F.c's
 * MaybeSetActorExtraDataShortField0x1C (formerly fn_800627B0).
 */
void OpForwardTwoValues31(ActorEventRecord *dest, s32 *list) {
    MaybeSetActorExtraDataShortField0x1C(ARG(s32, 2), ARG(s32, 1));
}

/**
 * @note Address: 0x8002DD9C
 * @note Size: 0x20
 *
 * Batch-mined from g_actorInitValueHandlers. `dest` (K&R dead first
 * param) is never touched. `list[-1]` is an "actor" pointer; ORs
 * 0x10 into its extra-data buffer's (own `+0x74`, same buffer
 * game/GetActorExtraDataField.c reads) `+0x1F` byte's 7-bit `field`
 * sub-field, leaving the top `bit0` bit untouched. No NULL check on
 * the extra-data pointer. TRUE 100%, confirmed via raw_bytes_match.
 */
void OpSetActorExtraDataBitFlag0x1F(ActorEventRecord *dest, s32 *list) {
    FlagByte *extraData = *(void **) ((u8 *) ARG(s32, 1) + 0x74);

    extraData[0x1F].field |= 0x10;
}

/**
 * @note Address: 0x8002DDBC
 * @note Size: 0x24
 *
 * Same list-node-back-link convention as MaybeQueueActorSpawnA/B: `owner`
 * (r3) is a real argument at the call site but never read here; forwards
 * `list`'s own field -4 to
 * game/CheckAndSetActorExtraDataFields0x1C0x1E0x1F.c's
 * MaybeResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete (formerly
 * fn_800627BC). True 100%.
 */
void OpForwardIntEvent3(void *owner, void *list) {
    MaybeResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete((void *) ARG(s32, 1));
}

/**
 * @note Address: 0x8002DDE0
 * @note Size: 0x1C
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
void OpForwardSetExtraDataFlagBits0x1F(void *owner, void *list) {
    void *actor = ARG(void *, 1);
    FlagByte *extraData = *(void **) ((u8 *) actor + 0x74);

    extraData[0x1F].field = 1;
}

/**
 * @note Address: 0x8002DDFC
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
void OpForwardTwoValues18(ActorEventRecord *dest, s32 *list) {
    fn_80067514(ARG(s32, 2), ARG(s32, 1));
}

/**
 * @note Address: 0x8002DE24
 * @note Size: 0x48
 *
 * Forwards lbl_80262AD8[list[-1]-1] to fn_800675CC, storing its return
 * into record->result.
 */
void fn_8002DE24(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    record->result = fn_800675CC(lbl_80262AD8[args[-1] - 1]);
}

/**
 * @note Address: 0x8002DE6C
 * @note Size: 0x4C
 *
 * `record` is unused (dead K&R first param, never referenced). Forwards
 * (lbl_8029CFE8*list[-5])/lbl_8029CFEC, list[-4] raw, (lbl_8029CFE8*
 * list[-3])/lbl_8029CFEC, list[-2] raw, list[-1] raw - all 5 argSlots
 * reinterpreted directly as floats - to fn_80068DA4.
 *
 * NOT byte-matched (11 words): retail loads both sdata2 constants
 * up-front before either list value; this compile's -O4 scheduler
 * loads the 2nd constant only right before its first use regardless of
 * source statement order (tried hoisting both into named locals first,
 * no change) - same scheduling-residual class as game/ActorEventHandlerCluster_8002D488.c.
 */
void fn_8002DE6C(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    fn_80068DA4(lbl_8029CFE8 * *(f32 *) &args[-5] / lbl_8029CFEC, *(f32 *) &args[-4],
                lbl_8029CFE8 * *(f32 *) &args[-3] / lbl_8029CFEC, *(f32 *) &args[-2], *(f32 *) &args[-1]);
}

/**
 * @note Address: 0x8002DEB8
 * @note Size: 0x124
 *
 * Looks up 17 consecutive table entries lbl_80262AD8[list[-N]-1] and
 * forwards all of them to fn_80068DC0. Note the real argument order is
 * NOT a simple descending N=0x11..1 - retail swaps positions 2 and 3
 * (list[-0xF] then list[-0x10], not the other way round) confirmed via
 * ground-truth disasm register assignment (r3=table[list[-0x11]-1],
 * r4=table[list[-0xF]-1], r5=table[list[-0x10]-1], r6..r10 then
 * descending, remaining 9 args passed on the stack). No result stored.
 */
void fn_8002DEB8(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    fn_80068DC0(lbl_80262AD8[args[-0x11] - 1], lbl_80262AD8[args[-0xF] - 1], lbl_80262AD8[args[-0x10] - 1],
                lbl_80262AD8[args[-0xE] - 1], lbl_80262AD8[args[-0xD] - 1], lbl_80262AD8[args[-0xC] - 1],
                lbl_80262AD8[args[-0xB] - 1], lbl_80262AD8[args[-0xA] - 1], lbl_80262AD8[args[-9] - 1],
                lbl_80262AD8[args[-8] - 1], lbl_80262AD8[args[-7] - 1], lbl_80262AD8[args[-6] - 1],
                lbl_80262AD8[args[-5] - 1], lbl_80262AD8[args[-4] - 1], lbl_80262AD8[args[-3] - 1],
                lbl_80262AD8[args[-2] - 1], lbl_80262AD8[args[-1] - 1]);
}

/**
 * @note Address: 0x8002DFDC
 * @note Size: 0x2C
 *
 * Real logic confirmed via ground-truth disasm. Forwards 3 argSlots
 * values (1 float, 2 int/pointer) to a 3-arg target, no result stored.
 * Target not independently landed.
 */
void OpForwardFloatTwoValues1(ActorEventRecord *dest, s32 *list) {
    fn_80060EC8(ARG(f32, 3), ARG(s32, 2), ARG(s32, 1));
}

/**
 * @note Address: 0x8002E008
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
void OpForwardTwoValues21(ActorEventRecord *dest, s32 *list) {
    fn_80060BAC(ARG(s32, 2), ARG(s32, 1));
}

/**
 * @note Address: 0x8002E030
 * @note Size: 0x24
 *
 * Same list-node-back-link convention as MaybeQueueActorSpawnA/B: `owner`
 * (r3) is a real argument at the call site but never read here; forwards
 * `list`'s own field -4 to fn_800603FC. True 100%.
 */
void OpForwardIntEvent4(void *owner, void *list) {
    fn_800603FC(ARG(s32, 1));
}

/**
 * @note Address: 0x8002E054
 * @note Size: 0x38
 *
 * Forwards list[-5], list[-4], list[-3] (raw) and list[-2], list[-1]
 * (reinterpreted as floats) to fn_80060B64. No result stored.
 */
void fn_8002E054(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    fn_80060B64(args[-5], args[-4], args[-3], *(f32 *) &args[-2], *(f32 *) &args[-1]);
}

/**
 * @note Address: 0x8002E08C
 * @note Size: 0x2C
 *
 * Real logic confirmed via ground-truth disasm. Forwards 3 argSlots
 * values (all float) directly to the already-named MaybeSetVec3State0xCC
 * (game/SetVec3State0xCC.c), no result stored.
 */
void OpForwardThreeFloats1(ActorEventRecord *dest, s32 *list) {
    MaybeSetVec3State0xCC(ARG(f32, 3), ARG(f32, 2), ARG(f32, 1));
}

/**
 * @note Address: 0x8002E0B8
 * @note Size: 0x54
 *
 * Forwards lbl_80262AD8[list[-2]-1] and lbl_80262AD8[list[-1]-1] to
 * fn_80060BEC, storing its return into record->result.
 */
void fn_8002E0B8(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    record->result = fn_80060BEC(lbl_80262AD8[args[-2] - 1], lbl_80262AD8[args[-1] - 1]);
}

/**
 * @note Address: 0x8002E10C
 * @note Size: 0x60
 *
 * Real logic 100% correct, confirmed via ground-truth disasm. Looks up
 * lbl_80262AD8[list[-2] - 1] (a real .bss array, 0xA00 bytes = 640
 * s32 elements) and forwards it plus list[-1] converted to float and
 * scaled by kOneThirtieth (~1/30, likely a frames-to-seconds
 * conversion at 30fps) to a 2-arg target. The float conversion
 * compiles to MWCC's standard int-to-double bit-trick (Gekko's FPU
 * has no hardware int-to-float instruction) - confirmed this is
 * exactly what a plain `(f32) list[-1]` cast produces here, not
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
void OpForwardTableLookupScaledFloat1(ActorEventRecord *dest, s32 *list) {
    fn_80060DE8(lbl_80262AD8[ARG(s32, 2) - 1], kOneThirtieth * (f32) ARG(s32, 1));
}

/**
 * @note Address: 0x8002E16C
 * @note Size: 0x60
 *
 * Real logic 100% correct, confirmed via ground-truth disasm.
 * Byte-for-byte identical shape to game/ForwardTableLookupScaledFloat1.c
 * (see that file for the full write-up and the remaining
 * list-scheduling gap), forwarding to fn_80060E20 instead.
 */
void MaybeForwardTableLookupScaledFloat2(ActorEventRecord *dest, s32 *list) {
    fn_80060E20(lbl_80262AD8[list[-2] - 1], kOneThirtieth * (f32) list[-1]);
}

/**
 * @note Address: 0x8002E1CC
 * @note Size: 0x60
 *
 * Real logic 100% correct, confirmed via ground-truth disasm.
 * Byte-for-byte identical shape to game/ForwardTableLookupScaledFloat1.c
 * (see that file for the full write-up and the remaining
 * list-scheduling gap), forwarding to fn_80060E58 instead.
 */
void MaybeForwardTableLookupScaledFloat3(ActorEventRecord *dest, s32 *list) {
    fn_80060E58(lbl_80262AD8[list[-2] - 1], kOneThirtieth * (f32) list[-1]);
}

/**
 * @note Address: 0x8002E22C
 * @note Size: 0x60
 *
 * Real logic 100% correct, confirmed via ground-truth disasm.
 * Byte-for-byte identical shape to game/ForwardTableLookupScaledFloat1.c
 * (see that file for the full write-up and the remaining
 * list-scheduling gap), forwarding to fn_80060E90 instead.
 */
void MaybeForwardTableLookupScaledFloat4(ActorEventRecord *dest, s32 *list) {
    fn_80060E90(lbl_80262AD8[list[-2] - 1], kOneThirtieth * (f32) list[-1]);
}
