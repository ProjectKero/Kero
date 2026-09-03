#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void MaybeSetActorExtraDataFlag0x2At0x21(s32 a);
extern void MaybeSetActorExtraDataIntField0x74(s32 a, s32 b);
extern void MaybeSetActorExtraDataFields0x22And0x60(s32 a, s32 b, f32 c);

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
void MaybeForwardIndexToHelper(void *owner, void *list) {
    MaybeSetActorExtraDataFlag0x2At0x21(*(s32 *) ((u8 *) list - 4));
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
void MaybeForwardTwoValues14(ActorEventRecord *dest, s32 *list) {
    MaybeSetActorExtraDataIntField0x74(list[-2], list[-1]);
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
void MaybeForwardParams3_3(ActorEventRecord *dest, s32 *list) {
    MaybeSetActorExtraDataFields0x22And0x60(list[-3], list[-2], *(f32 *) &list[-1]);
}
