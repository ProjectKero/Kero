#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/SetActorExtraDataAngle0x14FromDegrees.h"
#include "game/fn_8004D9A8.h"

/* MaybeGetActorExtraDataShortField0x20's real signature (void *actor) is
 * narrower than this file's own original (s32 arg) shape - kept local
 * since verified: switching OpForwardValueToDestField0x10_6's call
 * site to the real header type regresses it from 100% to 91.9% fuzzy
 * match (raw_bytes_match confirmed via report.json diff before/after). */
/* MaybeGetActorExtraDataShortField0x20's param CAN safely be the real
 * `void *actor` here (verified: doesn't affect this function's own
 * match - pointer vs s32 is the same 32-bit register value either
 * way). Only the RETURN type is a genuine, unfixable dual-prototype
 * mismatch: the real function returns `u16` (game/
 * GetActorExtraDataShortField0x20.h), but this call site's own
 * compiled bytes treat the result as a full, already-clean s32 (no
 * zero-extend) - switching to `u16` here regresses this function from
 * 100% to 91.9% fuzzy match (raw_bytes_match confirmed via report.json
 * diff before/after), same as this project's other narrow-return
 * cases (see game/ActorEventHandlerCluster_8002D488.c's own comment on
 * GetActorSubStateFlagByte for the same class, precisely
 * isolated to return type there too). */
extern s32 MaybeGetActorExtraDataShortField0x20(Actor *arg);
#include "game/fn_8008647C.h"
#include "game/MaybeInitActorCollisionShapeAndLevelExitCallback.h"
#include "game/OpForwardTwoValues29.h"
#include "game/OpForwardValueToDestField0x10_6.h"

extern s32 g_renderSlotHandleTable[];

/**
 * @note Address: 0x8002F1E8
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
void OpForwardTwoValues29(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_8008647C(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002F210
 * @note Size: 0x40
 * @note Match: 100%
 *
 * Entry 75 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Forwards
 * g_renderSlotHandleTable[stack[-3]-1] (a render slot handle, see
 * OpGetRenderSlotHandle in game/ActorEventHandlerCluster_80029A40.c)
 * and stack[-2]/stack[-1] (as floats) to MaybeInitActorCollisionShapeAndLevelExitCallback - whose real
 * (actor, f32, f32) signature is independently confirmed via
 * game/SetActorField0x17AndExtraDataShortField0x56.c's own disasm. No
 * result stored.
 */
void OpForwardRenderSlotAndTwoFloats1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    MaybeInitActorCollisionShapeAndLevelExitCallback((void *) g_renderSlotHandleTable[argStack[-3] - 1], *(f32 *) &argStack[-2], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002F250
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Part of the large batch-mined MaybeForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a 1-arg getter with `stack[-1]`,
 * store its return value into dest->result - same "dest+0x10"
 * result-buffer convention as game/GetActorExtraDataField.c. Reached
 * only through g_actorEventOpcodeTable, no direct bl callers. This
 * variant's getter is now landed as
 * game/GetActorExtraDataShortField0x20.c's
 * MaybeGetActorExtraDataShortField0x20 (formerly fn_8004D99C) - kept
 * declared here as returning s32 (matching the real function's actual
 * r3 register content) to avoid perturbing this already-matching
 * caller's own codegen with an extra zero-extend.
 */
void OpForwardValueToDestField0x10_6(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = MaybeGetActorExtraDataShortField0x20((Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002F284
 * @note Size: 0x44
 * @note Match: 100%
 *
 * Entry 73 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Forwards
 * g_renderSlotHandleTable[stack[-3]-1] (a render slot handle, see
 * OpGetRenderSlotHandle in game/ActorEventHandlerCluster_80029A40.c),
 * stack[-2], stack[-1] (all raw ints) to fn_8004D9A8 (target not
 * independently landed). No result stored.
 */
void OpForwardRenderSlotAndTwoValues1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    fn_8004D9A8(g_renderSlotHandleTable[argStack[-3] - 1], argStack[-2], argStack[-1]);
}

/**
 * @note Address: 0x8002F2C8
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Reached only through g_actorEventOpcodeTable, entry 123 of the
 * 508-entry dispatch table (.data:0x80166C58, see
 * game/ActorEventRecord.h) - no direct `bl` callers found anywhere
 * else in the project. Forwards stack[-2] and stack[-1]-as-float to
 * game/SetActorExtraDataAngle0x14FromDegrees.c's
 * MaybeSetActorExtraDataAngle0x14FromDegrees, now landed. No result
 * stored.
 */
void OpForwardActorExtraDataAngle0x14FromDegrees(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    MaybeSetActorExtraDataAngle0x14FromDegrees((Actor *) argStack[-2], *(f32 *) &argStack[-1]);
}
