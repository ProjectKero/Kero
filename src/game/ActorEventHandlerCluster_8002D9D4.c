#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/fn_800776E8.h"
#include "game/fn_800798E0.h"
#include "game/sweep_800776DC.h"
#include "game/SetActorExtraDataIntField0x74.h"

/* MaybeSetActorExtraDataFlag0x2At0x21's real signature (void *actor) IS
 * safe here (verified: report.json shows 100% before/after) - only its
 * sibling MaybeSetActorExtraDataFields0x22And0x60 (declared in the same
 * real header, SetActorExtraDataFlag0x2At0x21.h) regresses (see below),
 * so that header isn't included wholesale. */
extern void MaybeSetActorExtraDataFlag0x2At0x21(void *actor);

/* MaybeSetActorExtraDataFields0x22And0x60/MaybeSetActorExtraDataByteField0x27's
 * real signatures use void* /s16/s8 params narrower than this file's own
 * original all-s32 shapes - kept local since verified: switching
 * OpForwardParams3_3/OpForwardTwoValues33's call sites to the real
 * header types regresses them from 100% to 81.9%/88.8% fuzzy match
 * (raw_bytes_match confirmed via report.json diff before/after). */
extern void MaybeSetActorExtraDataFields0x22And0x60(s32 a, s32 b, f32 c);
extern void MaybeSetActorExtraDataByteField0x27(s32 a, s32 b);

/* MaybeSetCurrentActorContext's real signature (void *actor) IS safe
 * here (verified: report.json shows 100% before/after) - only its
 * siblings below (also declared in SetCurrentActorContext.h) regress,
 * so that header isn't included wholesale. */
extern void MaybeSetCurrentActorContext(void *actor);

/* MaybeSetCurrentActorExtraDataShortField0x1C/
 * MaybeSetCurrentActorExtraDataField0x1CAndFlag0x26's real signatures
 * (s16 value) / (void *dest, s16 value) are narrower than this file's
 * own original all-s32 shapes - kept local since verified: switching
 * EITHER call site alone in OpDispatchActorExtraDataField0x1C to its
 * real header type regresses that function from 100% to 94.2%/93.8%
 * fuzzy match (each tested independently via report.json diff
 * before/after). */
extern void MaybeSetCurrentActorExtraDataShortField0x1C(s32 a);
extern void MaybeSetCurrentActorExtraDataField0x1CAndFlag0x26(s32 a, s32 b);

extern s32 lbl_80262AD8[];

/**
 * @note Address: 0x8002D9D4
 * @note Size: 0x28
 *
 * Forwards list[-2] and list[-1] reinterpreted directly as a float (no
 * conversion, same idiom as game/ActorEventHandlerCluster_8002DC24.c) to
 * fn_800776DC. No result stored.
 */
void fn_8002D9D4(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    fn_800776DC((void *) args[-2], *(f32 *) &args[-1]);
}

/**
 * @note Address: 0x8002D9FC
 * @note Size: 0x74
 *
 * Looks up 6 consecutive table entries lbl_80262AD8[list[-N]-1] for
 * N=6..1 and forwards all 6 to fn_800776E8. No result stored.
 */
void fn_8002D9FC(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    fn_800776E8(lbl_80262AD8[args[-6] - 1], lbl_80262AD8[args[-5] - 1], lbl_80262AD8[args[-4] - 1],
                lbl_80262AD8[args[-3] - 1], lbl_80262AD8[args[-2] - 1], lbl_80262AD8[args[-1] - 1]);
}

/**
 * @note Address: 0x8002DA70
 * @note Size: 0x24
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_8002D9D4_text.s).
 * Same list-node-back-link convention as MaybeQueueActorSpawnA/B: `owner`
 * (r3) is a real argument at the call site but never read here; forwards
 * `list`'s own field -4 to MaybeSetActorExtraDataFlag0x2At0x21
 * (game/SetActorExtraDataFlag0x2At0x21.c). True 100%.
 */
void OpForwardIndexToHelper(void *owner, void *list) {
    MaybeSetActorExtraDataFlag0x2At0x21((void *) ARG(s32, 1));
}

/**
 * @note Address: 0x8002DA94
 * @note Size: 0x28
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorInitValueHandlers (the 508-entry
 * actor-init dispatch table) - `list` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target is now landed as game/
 * SetActorExtraDataIntField0x74.c's MaybeSetActorExtraDataIntField0x74.
 */
void OpForwardTwoValues14(ActorEventRecord *dest, s32 *list) {
    MaybeSetActorExtraDataIntField0x74((void *) ARG(s32, 2), ARG(s32, 1));
}

/**
 * @note Address: 0x8002DABC
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. Forwards 3 argSlots
 * values (2 int/pointer, 1 float) to MaybeSetActorExtraDataFields0x22And0x60
 * (game/SetActorExtraDataFlag0x2At0x21.c, real 3-arg signature
 * (void *actor, s16 shortValue, f32 floatValue)), no result stored.
 */
void OpForwardParams3_3(ActorEventRecord *dest, s32 *list) {
    MaybeSetActorExtraDataFields0x22And0x60(ARG(s32, 3), ARG(s32, 2), ARG(f32, 1));
}

/**
 * @note Address: 0x8002DAEC
 * @note Size: 0x70
 *
 * Looks up 4 consecutive table entries lbl_80262AD8[list[-N]-1] for
 * N=4..1 and forwards all 4 to fn_800798E0, storing its return into
 * record->result.
 *
 * NOT byte-matched (19 words, all register-allocation/scheduling):
 * retail computes the first call argument into a scratch register and
 * `mr`s it into r3 at the end; this compile's -O4 allocator puts it
 * directly into r3 up front instead - same residual class as
 * game/ActorEventHandlerCluster_8002D488.c.
 */
void fn_8002DAEC(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    record->result = fn_800798E0(lbl_80262AD8[args[-4] - 1], lbl_80262AD8[args[-3] - 1],
                                  lbl_80262AD8[args[-2] - 1], lbl_80262AD8[args[-1] - 1]);
}

/**
 * @note Address: 0x8002DB5C
 * @note Size: 0x28
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorInitValueHandlers (the 508-entry
 * actor-init dispatch table) - `list` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target is now landed as game/
 * SetActorExtraDataByteField0x27.c's MaybeSetActorExtraDataByteField0x27.
 */
void OpForwardTwoValues33(ActorEventRecord *dest, s32 *list) {
    MaybeSetActorExtraDataByteField0x27(ARG(s32, 2), ARG(s32, 1));
}

/**
 * @note Address: 0x8002DB84
 * @note Size: 0x48
 *
 * Tests `list[0]` itself (the forward argSlot right after this call's
 * base, not a `list[-N]` backward index) - 1 forwards list[-1] to the
 * already-named MaybeSetCurrentActorExtraDataShortField0x1C (real 1-arg
 * `(s16 value)` signature - this call site passes it as a full s32
 * without truncating, a historical prototype mismatch of the same kind
 * documented on several sibling files); 2 forwards list[-2],list[-1] to
 * the already-named MaybeSetCurrentActorExtraDataField0x1CAndFlag0x26
 * (game/SetCurrentActorContext.c); any other value is a no-op. No
 * result stored. Written as if/else-if (not switch) to match retail's
 * real compare order (tests ==1 before ==2 - a `switch` here compiles
 * the opposite order). True 100%.
 */
void OpDispatchActorExtraDataField0x1C(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    if (args[0] == 1) {
        MaybeSetCurrentActorExtraDataShortField0x1C(args[-1]);
    } else if (args[0] == 2) {
        MaybeSetCurrentActorExtraDataField0x1CAndFlag0x26(args[-2], args[-1]);
    }
}

/**
 * @note Address: 0x8002DBCC
 * @note Size: 0x38
 *
 * Forwards lbl_80262AD8[list[-1]-1] to the already-named
 * MaybeSetCurrentActorContext (game/SetCurrentActorContext.c, real
 * `(void *actor)` signature). No result stored. True 100%.
 */
void fn_8002DBCC(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    MaybeSetCurrentActorContext((void *) lbl_80262AD8[args[-1] - 1]);
}
