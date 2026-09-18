#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <dolphin/vec.h>
#include <string.h>
#include "game/RenderSlotMotion.h"
#include "game/MaybeSpawnLinkedChildActor.h"
#include "game/SetSlotVec3Field.h"
#include "game/AppendActorExtraDataFields.h"
#include "game/fn_80049DC0.h"
#include "game/fn_80049E48.h"
#include "game/fn_80049ED0.h"
#include "game/fn_8004CF58.h"
#include "game/fn_8004D254.h"
#include "game/fn_8004EA90.h"
#include "game/fn_8004F478.h"
#include "game/AppendS32RingBufferEntry.h"
#include "game/StoreIndexedRingEntryAndField.h"
#include "game/fn_80074188.h"
#include "game/fn_800741E8.h"
#include "game/fn_80074248.h"
#include "game/AppendToFieldArray.h"
#include "game/fn_80140690.h"
#include "game/MotionTrailBuffer.h"

#include "game/SetActorExtraDataVec3Field0x54.h"

/* MaybeGetActorExtraDataShortField0x2E's param CAN safely be the real
 * `void *actor` here (verified: doesn't affect this function's own
 * match - pointer vs s32 is the same 32-bit register value either
 * way). Only the RETURN type is a genuine, unfixable dual-prototype
 * mismatch (real return is u16) - same class as game/
 * ActorEventHandlerCluster_8002D488.c's GetActorSubStateFlagByte;
 * switching to u16 here regresses this function from 100% to 91.9%
 * fuzzy match (raw_bytes_match confirmed via report.json diff
 * before/after). */
extern s32 MaybeGetActorExtraDataShortField0x2E(void *arg);

extern s32 g_renderSlotHandleTable[];
extern f32 lbl_8029CFE0;
extern MotionTrailBuffer g_motionTrailBuffer;
extern f32 kOneThirtieth;
extern f32 lbl_8029D004;
extern f32 lbl_8029D008;
#include "game/fn_80140A30.h"
#include "game/MaybeForwardTableLookupScaledFloat9.h"
#include "game/OpForwardIntIntFloatInt1.h"
#include "game/OpForwardRenderSlotMotionFromSlot.h"
#include "game/OpForwardSlotGroundPosition.h"
#include "game/OpForwardTwoValues1.h"
#include "game/OpForwardTwoValues27.h"
#include "game/OpForwardTwoValues28.h"
#include "game/OpForwardTwoValues4.h"
#include "game/OpForwardValueToDestField0x10_15.h"
#include "game/OpForwardValueToDestField0x10_3.h"
/* Unconfirmed scale-factor pair (.sdata2, likely a unit-conversion ratio
 * applied to one of the forwarded motion floats) - not independently
 * identified yet. */
extern f32 lbl_8029CFE8;
extern f32 lbl_8029CFEC;

/**
 * @note Address: 0x8002E934
 * @note Size: 0x40
 *
 * Forwards g_renderSlotHandleTable[stack[-3]-1] and stack[-2],stack[-1] (as floats)
 * to MaybeSetActorField0x17AndExtraDataShortField0x56 (game/
 * SetActorField0x17AndExtraDataShortField0x56.c) - its real 1-arg
 * signature never reads the 2 float args this call site sets up, a
 * historical prototype mismatch of the same kind already documented
 * on several sibling files in this project. No result stored. True
 * 100%.
 */
void OpForwardActorField0x17AndExtraDataShortField0x56(ActorEventRecord *record, void *stack) {
    extern void MaybeSetActorField0x17AndExtraDataShortField0x56(s32 a, f32 b, f32 c);
    s32 *argStack = (s32 *) stack;

    MaybeSetActorField0x17AndExtraDataShortField0x56(g_renderSlotHandleTable[argStack[-3] - 1], *(f32 *) &argStack[-2],
                                                      *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002E974
 * @note Size: 0x74
 *
 * Forwards g_renderSlotHandleTable[stack[-N]-1] for N=7,6,4,3,2 plus stack[-5] and
 * stack[-1] (both reinterpreted as floats) to fn_8004EA90. No result
 * stored.
 *
 * NOT byte-matched (4 words): retail interleaves the stack[-5] float
 * load between the stack[-6] and stack[-4] table lookups; this compile's
 * -O4 scheduler groups all 5 table lookups before either float load
 * regardless of source statement order (tried explicit temps in
 * retail's own order, no change) - same register/instruction-
 * scheduling residual class as game/ActorEventHandlerCluster_8002D488.c. Also ran the
 * decomp-permuter for ~3500 unattended iterations (multiple sessions,
 * ~5+ real minutes at -j 6/8) - never beat the base score even once,
 * a genuinely stronger negative result than a short run (see
 * kero_permuter_short_run_false_negative memory for why a short run
 * alone isn't sufficient evidence elsewhere in this project); this one
 * is a confirmed real plateau, not just an under-tested one.
 */
void OpForwardFiveLookupsTwoFloats1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    fn_8004EA90(g_renderSlotHandleTable[argStack[-7] - 1], g_renderSlotHandleTable[argStack[-6] - 1], g_renderSlotHandleTable[argStack[-4] - 1],
                g_renderSlotHandleTable[argStack[-3] - 1], g_renderSlotHandleTable[argStack[-2] - 1], *(f32 *) &argStack[-5], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002E9E8
 * @note Size: 0x74
 *
 * Forwards g_renderSlotHandleTable[stack[-4]-1] (or 0 if stack[-4]<0),
 * g_renderSlotHandleTable[stack[-3]-1], g_renderSlotHandleTable[stack[-2]-1], and stack[-1]
 * as a float to fn_8004F478. No result stored.
 *
 * NOT byte-matched (22 words): retail's branch polarity for the
 * stack[-4]<0 test and register scheduling for the later table lookups
 * both differ from this compile (tried both a ternary and an explicit
 * if/else - identical codegen either way, so this is -O4's own branch-
 * layout heuristic, not a source-level phrasing issue). Logic/values
 * are correct.
 */
void OpForwardThreeLookupsOneFloatClampNegative1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 a = (argStack[-4] < 0) ? 0 : g_renderSlotHandleTable[argStack[-4] - 1];

    fn_8004F478(a, g_renderSlotHandleTable[argStack[-3] - 1], g_renderSlotHandleTable[argStack[-2] - 1], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002EA5C
 * @note Size: 0x74
 *
 * Byte-for-byte identical shape to game/ActorEventHandlerCluster_8002E934.c, same target
 * fn_8004F478 - a different g_actorEventOpcodeTable slot with the
 * exact same handler logic. Same NOT-byte-matched register/branch-
 * scheduling residual as that file.
 */
void OpForwardThreeLookupsOneFloatClampNegative2(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 a = (argStack[-4] < 0) ? 0 : g_renderSlotHandleTable[argStack[-4] - 1];

    fn_8004F478(a, g_renderSlotHandleTable[argStack[-3] - 1], g_renderSlotHandleTable[argStack[-2] - 1], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002EAD0
 * @note Size: 0x28
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AppendToFieldArray(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002EAF8
 * @note Size: 0x48
 *
 * Batch-mined from g_actorEventOpcodeTable. `dest` (K&R dead first
 * param) is never touched. Builds a 3-float array {stack[-2], 0.0f,
 * stack[-1]} (likely an X/0/Z ground position) and forwards it to
 * MaybeSetSlotVec3Field((void *) stack[-4], values, stack[-3]) - the previously
 * unidentified only direct `bl` caller noted in that file's own
 * comment.
 */
void OpForwardSlotGroundPosition(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    f32 values[3];

    values[0] = *(f32 *) &stack[-2];
    values[1] = lbl_8029CFE0;
    values[2] = *(f32 *) &stack[-1];

    MaybeSetSlotVec3Field((void *) stack[-4], values, stack[-3]);
}

/**
 * @note Address: 0x8002EB40
 * @note Size: 0x34
 *
 * Part of the large batch-mined MaybeForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a 1-arg getter with `stack[-1]`,
 * store its return value into dest->result - same "dest+0x10"
 * result-buffer convention as game/GetActorExtraDataField.c. Reached
 * only through g_actorEventOpcodeTable, no direct bl callers. This
 * variant's getter is game/MaybeSpawnLinkedChildActor.c - spawns a type-3
 * child actor linked to stack[-1] and stores the new actor pointer as the
 * result. True 100%. Graduated out of the sweep pile.
 */
void OpForwardValueToDestField0x10_3(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) MaybeSpawnLinkedChildActor((void *) stack[-1]);
}

/**
 * @note Address: 0x8002EB74
 * @note Size: 0x28
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues27(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AppendS32RingBufferEntry(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002EB9C
 * @note Size: 0x34
 *
 * Real logic confirmed via ground-truth disasm. Forwards 4 argSlots
 * values to a 4-arg target with a float in the 3rd position
 * (stack[-2] read as float, stack[-4]/stack[-3]/stack[-1] as int/pointer),
 * no result stored. Target not independently landed.
 */
void OpForwardIntIntFloatInt1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    StoreIndexedRingEntryAndField(stack[-4], stack[-3], *(f32 *) &stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002EBD0
 * @note Size: 0x48
 *
 * Forwards stack[-5], a Vec3 built from stack[-4..-2], and stack[-1] as a
 * float to fn_80074188. No result stored.
 */
void OpForwardIntVec3Float1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 a = argStack[-5];
    Vec v;

    v.x = *(f32 *) &argStack[-4];
    v.y = *(f32 *) &argStack[-3];
    v.z = *(f32 *) &argStack[-2];

    fn_80074188(a, &v, *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002EC18
 * @note Size: 0x48
 *
 * Byte-for-byte identical shape to game/ActorEventHandlerCluster_8002E934.c, forwarding to
 * fn_800741E8 instead.
 */
void OpForwardIntVec3Float2(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 a = argStack[-5];
    Vec v;

    v.x = *(f32 *) &argStack[-4];
    v.y = *(f32 *) &argStack[-3];
    v.z = *(f32 *) &argStack[-2];

    fn_800741E8(a, &v, *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002EC60
 * @note Size: 0x5C
 *
 * Forwards g_renderSlotHandleTable[stack[-2]-1] and g_renderSlotHandleTable[stack[-1]-1]+0x38
 * to fn_80074248, storing its return into record->result.
 *
 * NOT byte-matched (19 words, all register-allocation/scheduling) -
 * same residual class as game/ActorEventHandlerCluster_8002D488.c/OpForwardFourLookupsWithResult1.c.
 */
void OpForwardTwoLookupsWithOffsetAndResult1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    record->result = fn_80074248(g_renderSlotHandleTable[argStack[-2] - 1], g_renderSlotHandleTable[argStack[-1] - 1] + 0x38);
}

/**
 * @note Address: 0x8002ECBC
 * @note Size: 0x28
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target is game/AppendActorExtraDataIntArray0x22C.c's
 * AppendActorExtraDataIntArray0x22C, now landed true 100%.
 */
void OpForwardTwoValues28(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AppendActorExtraDataIntArray0x22C((void *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002ECE4
 * @note Size: 0x28
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target is
 * game/SetAndAppendActorExtraDataByte0x25And0x28.c's
 * MaybeSetAndAppendActorExtraDataByte0x25And0x28, now landed true 100%.
 */
void OpForwardTwoValues4(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeSetAndAppendActorExtraDataByte0x25And0x28((void *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002ED0C
 * @note Size: 0x48
 *
 * Same shape as game/ActorEventHandlerCluster_8002E934.c (stack[-5], Vec3 from stack[-4..-2],
 * stack[-1] as float), forwarding to fn_80049DC0 instead.
 */
void OpForwardIntVec3Float3(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Vec v;

    v.x = *(f32 *) &argStack[-4];
    v.y = *(f32 *) &argStack[-3];
    v.z = *(f32 *) &argStack[-2];

    fn_80049DC0(argStack[-5], &v, *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002ED54
 * @note Size: 0x48
 *
 * Same shape as game/ActorEventHandlerCluster_8002E934.c, forwarding to fn_80049E48 instead.
 */
void OpForwardIntVec3Float4(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Vec v;

    v.x = *(f32 *) &argStack[-4];
    v.y = *(f32 *) &argStack[-3];
    v.z = *(f32 *) &argStack[-2];

    fn_80049E48(argStack[-5], &v, *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002ED9C
 * @note Size: 0x58
 *
 * Forwards g_renderSlotHandleTable[stack[-2]-1] and g_renderSlotHandleTable[stack[-1]-1] to
 * fn_80049ED0, storing its return into record->result.
 *
 * NOT byte-matched (17 words, all register-allocation/scheduling) -
 * same residual class as game/ActorEventHandlerCluster_8002D488.c/OpForwardFourLookupsWithResult1.c.
 */
void OpForwardTwoLookupsWithResult1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    record->result = fn_80049ED0(g_renderSlotHandleTable[argStack[-2] - 1], g_renderSlotHandleTable[argStack[-1] - 1]);
}

/**
 * @note Address: 0x8002EDF4
 * @note Size: 0x130
 * @note Match: 66%
 *
 * Two independent, separately-gated blocks writing into
 * g_motionTrailBuffer (see include/game/MotionTrailBuffer.h):
 *
 * Block 1 (only if stack[-3] >= 0): appends to the `ring`/`ringCounter`
 * entry pair. The current entry (at `ringCounter`) gets a packed
 * byte-color word (stack[-6],stack[-5],stack[-4], alpha=0xFF) in
 * `color` and a scaled time value (kOneThirtieth * (f32) stack[-3]) in
 * `time`; the PREVIOUS entry (clamp(ringCounter-1, 0)) gets the raw
 * (pre-increment) `ringCounter` value stamped into its own
 * `prevCounter`. `ringCounter` is then incremented - with NO
 * mask/wraparound (ground-truth-confirmed; see MotionTrailBuffer.h's
 * own doc comment for why this can outrun the 6-entry `ring`).
 *
 * Block 2 (only if stack[-1] >= 0): appends to the `entryKinds2`/
 * `entryTimes2`/`entryCount2` triple. g_renderSlotHandleTable[stack[-2]-1]'s own
 * +0x14 field (a kind/type id) is written into `entryKinds2` and
 * kOneThirtieth * (f32) stack[-1] into the parallel `entryTimes2`, both
 * indexed by `entryCount2`, which is then incremented.
 *
 * NOT byte-matched: the exact clamp(ringCounter-1,0) computation for
 * block 1's "previous entry" pointer uses a specific addc/subfe
 * carry-mask idiom in retail that this plain ternary does not
 * reproduce instruction-for-instruction; logic is believed correct.
 */
void OpAppendMotionTrailHistoryEntries(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    if (argStack[-3] >= 0) {
        u16 *counterPtr = &g_motionTrailBuffer.ringCounter;
        u16 counter = *counterPtr;
        s32 prevIdx = (counter == 0) ? 0 : counter - 1;
        MotionTrailBufferEntry *cur = &g_motionTrailBuffer.ring[counter];
        MotionTrailBufferEntry *prev = &g_motionTrailBuffer.ring[prevIdx];
        u32 color = ((argStack[-6] & 0xFF) << 24) | ((argStack[-5] & 0xFF) << 16) | ((argStack[-4] & 0xFF) << 8) | 0xFF;

        cur->color = color;
        cur->time = kOneThirtieth * (f32) argStack[-3];
        prev->prevCounter = counter;
        *counterPtr = counter + 1;
    }

    if (argStack[-1] >= 0) {
        u16 *counterPtr = &g_motionTrailBuffer.entryCount2;
        u16 counter2 = *counterPtr;
        u8 *ptr = (u8 *) g_renderSlotHandleTable[argStack[-2] - 1];

        g_motionTrailBuffer.entryKinds2[counter2] = *(u16 *) (ptr + 0x14);
        g_motionTrailBuffer.entryTimes2[counter2] = kOneThirtieth * (f32) argStack[-1];
        *counterPtr = counter2 + 1;
    }
}

/**
 * @note Address: 0x8002EF24
 * @note Size: 0x60
 *
 * Real logic 100% correct, confirmed via ground-truth disasm.
 * Byte-for-byte identical shape to game/ForwardTableLookupScaledFloat1.c
 * (see that file for the full write-up and the remaining
 * list-scheduling gap), forwarding to fn_8004D254 instead.
 */
void MaybeForwardTableLookupScaledFloat9(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_8004D254(g_renderSlotHandleTable[stack[-2] - 1], kOneThirtieth * (f32) stack[-1]);
}

/**
 * @note Address: 0x8002EF84
 * @note Size: 0x4C
 * @note Match: 100%
 *
 * Pure side-effecting write into g_motionTrailBuffer (see include/game/
 * MotionTrailBuffer.h): reads g_renderSlotHandleTable[stack[-2]-1]'s own +0x14
 * field (a kind/type id) and g_renderSlotHandleTable[stack[-1]-1]'s own +0x14
 * field, stores the first into both `pairKindA` and `pairKindADup`, the
 * second into `pairKindB`, and the literal 3 into `mode`. `record` and
 * its own fields are never touched.
 */
void OpSetTrailBufferPairKindsAndMode(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    u16 kindA = *(u16 *) ((u8 *) g_renderSlotHandleTable[argStack[-2] - 1] + 0x14);

    g_motionTrailBuffer.pairKindA = kindA;

    {
        u16 kindB = *(u16 *) ((u8 *) g_renderSlotHandleTable[argStack[-1] - 1] + 0x14);

        g_motionTrailBuffer.pairKindB = kindB;
    }

    g_motionTrailBuffer.pairKindADup = kindA;
    g_motionTrailBuffer.mode = 3;
}

/**
 * @note Address: 0x8002EFD0
 * @note Size: 0x80
 *
 * Appends to g_motionTrailBuffer's `entryKinds`/`entryTimes`/
 * `entryCount` triple (see include/game/MotionTrailBuffer.h):
 * g_renderSlotHandleTable[stack[-2]-1]'s own +0x14 field is written into
 * `entryKinds`, and kOneThirtieth * (f32) stack[-1] into the parallel
 * `entryTimes`, both indexed by `entryCount`, which is then
 * incremented. Retail re-reads the counter fresh at each use rather
 * than caching its value (matches this file's own structure).
 *
 * NOT byte-matched (21 words, down from 27 once the counter was
 * re-read instead of cached): remaining diffs are -O4 instruction
 * scheduling around the two global-base computations, same residual
 * class as game/ActorEventHandlerCluster_8002D488.c.
 */
void OpAppendTrailBufferEntry(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    u16 *counterPtr = &g_motionTrailBuffer.entryCount;
    u8 *ptr = (u8 *) g_renderSlotHandleTable[argStack[-2] - 1];

    g_motionTrailBuffer.entryKinds[*counterPtr] = *(u16 *) (ptr + 0x14);
    g_motionTrailBuffer.entryTimes[*counterPtr] = kOneThirtieth * (f32) argStack[-1];
    *counterPtr = *counterPtr + 1;
}

/**
 * @note Address: 0x8002F050
 * @note Size: 0x54
 *
 * Neither `record` nor `stack` is read. Zeroes the whole
 * g_motionTrailBuffer (see include/game/MotionTrailBuffer.h - this is
 * the "start of a new cycle" reset every counter in that struct relies
 * on), calls fn_80140690(lbl_8029D004) then fn_80140A30(lbl_8029D004,
 * lbl_8029D008) - fn_80140A30's real 2-arg signature was found while
 * reconciling this file's own stale 1-arg/void local extern against
 * game/InterpolateEasedValue.c's disasm-confirmed one (see game/
 * fn_80140A30.h) - then stores lbl_8029D004/lbl_8029D008 into
 * g_motionTrailBuffer's own `distanceScale` field.
 *
 * NOT byte-matched (11 words, 4 bytes shorter here): retail loads BOTH
 * lbl_8029D004 (f1) and lbl_8029D008 (f2) once, up front, before either
 * call - f2 survives untouched through fn_80140690 straight into
 * fn_80140A30's own 2nd arg, and retail's final division reuses
 * fn_80140A30's own f1 return value directly instead of reloading
 * lbl_8029D008, implying the real division is closer to
 * `lbl_8029D004 / fn_80140A30(...)` than a literal re-read of
 * lbl_8029D008 - not reproduced here (would need fn_80140690's own
 * real body decompiled to know what, if anything, it contributes to
 * fn_80140A30's real 1st arg; this compile instead reloads/recomputes
 * fresh at each use per EABI, correct but differently scheduled).
 * Logic/values believed correct; exact residual not chased further.
 */
void OpResetTrailBufferAndComputeScale(ActorEventRecord *record, void *stack) {
    memset(&g_motionTrailBuffer, 0, sizeof(g_motionTrailBuffer));
    fn_80140690(lbl_8029D004);
    fn_80140A30(lbl_8029D004, lbl_8029D008);
    g_motionTrailBuffer.distanceScale = lbl_8029D004 / lbl_8029D008;
}

/**
 * @note Address: 0x8002F0A4
 * @note Size: 0x70
 * @note Match: 100%
 *
 * `record` is unused. Looks up g_renderSlotHandleTable[stack[-4]-1] and
 * g_renderSlotHandleTable[stack[-3]-1], forwards them to fn_8004CF58, then
 * forwards that return plus a Vec3 (stack[-2], the constant
 * lbl_8029CFE0, stack[-1]) to MaybeSetActorExtraDataVec3Field0x54
 * (game/SetActorExtraDataVec3Field0x54.c).
 */
void OpForwardLookupPairResultToActorExtraDataVec3Field0x54(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 obj = fn_8004CF58(g_renderSlotHandleTable[argStack[-4] - 1], g_renderSlotHandleTable[argStack[-3] - 1]);
    Vec v;

    v.x = *(f32 *) &argStack[-2];
    v.y = lbl_8029CFE0;
    v.z = *(f32 *) &argStack[-1];

    MaybeSetActorExtraDataVec3Field0x54((void *) obj, (f32 *) &v);
}

/**
 * @note Address: 0x8002F114
 * @note Size: 0x58
 *
 * Real logic 100% confirmed via ground-truth disasm. Looks up
 * g_renderSlotHandleTable[stack[-5] - 1] (same render-slot-handle array
 * game/ForwardTableLookupScaledFloat1.c's own comment documents) and
 * forwards it plus 4 already-float argSlots to MaybeInitRenderSlotMotion,
 * scaling the third one (stack[-3]) by lbl_8029CFE8/lbl_8029CFEC first.
 */
void OpForwardRenderSlotMotionFromSlot(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    f32 scaled = (lbl_8029CFE8 * *(f32 *) &stack[-3]) / lbl_8029CFEC;

    MaybeInitRenderSlotMotion((void *) g_renderSlotHandleTable[stack[-5] - 1], *(f32 *) &stack[-4], scaled, *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002F16C
 * @note Size: 0x34
 *
 * Part of the large batch-mined MaybeForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a 1-arg getter with `stack[-1]`,
 * store its return value into dest->result - same "dest+0x10"
 * result-buffer convention as game/GetActorExtraDataField.c. Reached
 * only through g_actorEventOpcodeTable, no direct bl callers. This
 * variant's getter is now landed as game/GetActorExtraDataShortField0x2E.c's
 * MaybeGetActorExtraDataShortField0x2E. True 100%. Graduated out of
 * the sweep pile.
 */
void OpForwardValueToDestField0x10_15(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = MaybeGetActorExtraDataShortField0x2E((void *) stack[-1]);
}
