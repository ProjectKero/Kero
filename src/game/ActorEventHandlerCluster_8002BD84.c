#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void MaybeDecrementActorCounterByte0x1D_5(void *actor);
extern void MaybeIncrementActorCounterByte0x1D_5(void *actor);
extern s32 ResolveRelOffsetEntry(s32 base, s32 relOffset);
extern s32 fn_80059090(s32 a, s32 b, s32 c);
extern void MaybeSetActorExtraDataFloatField0x78(void *actor, f32 value);

/**
 * @note Address: 0x8002BD84
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to
 * MaybeDecrementActorCounterByte0x1D_5 (game/ActorCounterByte0x1D_5.c,
 * formerly fn_80059068) instead. Same per-actor-type dispatch table
 * (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue23(s32 unused, void *ctx) {
    MaybeDecrementActorCounterByte0x1D_5(*(void **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BDA8
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to
 * MaybeIncrementActorCounterByte0x1D_5 (game/ActorCounterByte0x1D_5.c,
 * formerly fn_8005907C) instead. Same per-actor-type dispatch table
 * (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue24(s32 unused, void *ctx) {
    MaybeIncrementActorCounterByte0x1D_5(*(void **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BDCC
 * @note Size: 0x58
 *
 * Event-forwarder: same shape as game/ActorEventHandlerCluster_8002B998.c
 * (resolves an argSlot-encoded relative offset against dest->ownerPtr
 * via ResolveRelOffsetEntry, adds 4, forwards it plus 2 more argSlots
 * into a callee), calling fn_80059090 here. Reached only through
 * g_actorInitValueHandlers. True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardResolvedOffsetCall3(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_80059090(list[-3], ResolveRelOffsetEntry((s32) dest->ownerPtr, list[-2]) + 4, list[-1]);
}

/**
 * @note Address: 0x8002BE24
 * @note Size: 0x28
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * Forwards list[-2] (actor pointer) and list[-1] (float) to
 * MaybeSetActorExtraDataFloatField0x78 (game/SetActorExtraDataFloatField0x78.c) -
 * this is that function's previously-unidentified caller.
 */
void fn_8002BE24(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    MaybeSetActorExtraDataFloatField0x78((void *) args[-2], *(f32 *) &args[-1]);
}
