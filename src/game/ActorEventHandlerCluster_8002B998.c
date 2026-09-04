#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void MaybeDecrementActorCounterByte0x1D_4(void *actor);
extern void MaybeIncrementActorCounterByte0x1D_4(void *actor);
extern s32 fn_8004E184(s32 a, s32 b, s32 c);
extern s32 ResolveRelOffsetEntry(s32 base, s32 relOffset);
extern s32 fn_80042F1C(s32 a, s32 b);
extern s32 fn_80043000(s32 a, s32 b, s32 c);
extern void MaybeDecrementActorCounterByte0x1E_1(void *actor);
extern void MaybeIncrementActorCounterByte0x1E_1(void *actor);
extern s32 fn_800438AC(s32 a, s32 b, s32 c, u16 d, u16 e, u16 f);
extern void SetActorSubStateAnglesAt0x44(void *ctx, f32 pitchDeg, f32 value, f32 yawDeg);
extern void MaybeSetProjectileVelocity(void *actor, f32 horizontalSpeed, f32 verticalSpeed);
extern s32 fn_80041B44(s32 a, f32 b);
extern void MaybeDecrementActorCounterByte0x1D_2(void *actor);
extern void MaybeIncrementActorCounterByte0x1D_2(void *actor);
extern s32 fn_80042580(s32 a, s32 b, s32 c);

/**
 * @note Address: 0x8002B998
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to
 * MaybeDecrementActorCounterByte0x1D_4 (game/ActorCounterByte0x1D_4.c,
 * formerly fn_8004E15C) instead. Same per-actor-type dispatch table
 * (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue17(s32 unused, void *ctx) {
    MaybeDecrementActorCounterByte0x1D_4(*(void **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002B9BC
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to
 * MaybeIncrementActorCounterByte0x1D_4 (game/ActorCounterByte0x1D_4.c,
 * formerly fn_8004E170) instead. Same per-actor-type dispatch table
 * (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue18(s32 unused, void *ctx) {
    MaybeIncrementActorCounterByte0x1D_4(*(void **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002B9E0
 * @note Size: 0x40
 *
 * Event-forwarder: forwards 3 argSlots values into fn_8004E184, storing
 * its return in dest->result. Reached only through
 * g_actorInitValueHandlers. True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardThreeValuesResult1(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_8004E184(list[-3], list[-2], list[-1]);
}

/**
 * @note Address: 0x8002BA20
 * @note Size: 0x54
 *
 * Event-forwarder: same shape as game/ActorEventHandlerCluster_8002B998.c
 * (resolves an argSlot-encoded relative offset against dest->ownerPtr
 * via ResolveRelOffsetEntry, adds 4, forwards it plus 1 more argSlot
 * into a callee), calling fn_80042F1C here (2-arg variant). Reached
 * only through g_actorInitValueHandlers. True 100%. Graduated out of
 * the sweep pile.
 */
void MaybeForwardResolvedOffsetCall5(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_80042F1C(list[-2], ResolveRelOffsetEntry((s32) dest->ownerPtr, list[-1]) + 4);
}

/**
 * @note Address: 0x8002BA74
 * @note Size: 0x58
 *
 * Event-forwarder: same shape as game/ActorEventHandlerCluster_8002B998.c
 * (resolves an argSlot-encoded relative offset against dest->ownerPtr
 * via ResolveRelOffsetEntry, adds 4, forwards it plus 2 more argSlots
 * into a callee), calling fn_80043000 here. Reached only through
 * g_actorInitValueHandlers. True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardResolvedOffsetCall4(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_80043000(list[-3], list[-2], ResolveRelOffsetEntry((s32) dest->ownerPtr, list[-1]) + 4);
}

/**
 * @note Address: 0x8002BACC
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to
 * MaybeDecrementActorCounterByte0x1E_1 (game/ActorCounterByte0x1E_1.c,
 * formerly fn_80043884) instead. Same per-actor-type dispatch table
 * (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue19(s32 unused, void *ctx) {
    MaybeDecrementActorCounterByte0x1E_1(*(void **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BAF0
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to
 * MaybeIncrementActorCounterByte0x1E_1 (game/ActorCounterByte0x1E_1.c,
 * formerly fn_80043898) instead. Same per-actor-type dispatch table
 * (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue20(s32 unused, void *ctx) {
    MaybeIncrementActorCounterByte0x1E_1(*(void **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BB14
 * @note Size: 0x58
 *
 * Event-forwarder: unpacks 3 int argSlots plus, for the remaining 3
 * argSlots (each treated as a pointer), each one's own +0x14 u16 field
 * into fn_800438AC, storing its return in dest->result. Reached only
 * through g_actorInitValueHandlers. True 100%. Graduated out of the
 * sweep pile.
 */
void MaybeForwardSpawnParamsWithChannels(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_800438AC(list[-6], list[-5], list[-4],
        *(u16 *) ((u8 *) (void *) list[-3] + 0x14),
        *(u16 *) ((u8 *) (void *) list[-2] + 0x14),
        *(u16 *) ((u8 *) (void *) list[-1] + 0x14));
}

/**
 * @note Address: 0x8002BB6C
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. Byte-for-byte identical
 * shape to game/ForwardIntThreeFloats1.c, forwarding to
 * game/SetActorSubStateAnglesAt0x44.c instead.
 */
void MaybeForwardIntThreeFloats2(ActorEventRecord *dest, s32 *list) {
    SetActorSubStateAnglesAt0x44((void *) list[-4], *(f32 *) &list[-3], *(f32 *) &list[-2], *(f32 *) &list[-1]);
}

/**
 * @note Address: 0x8002BB9C
 * @note Size: 0x2C
 *
 * Real logic confirmed via ground-truth disasm. Forwards 3 argSlots
 * values (1 pointer, 2 float) directly to the already-named
 * MaybeSetProjectileVelocity (game/SetProjectileVelocity.c), no result
 * stored.
 */
void OpForwardIntTwoFloats2(ActorEventRecord *dest, s32 *list) {
    MaybeSetProjectileVelocity((void *) ARG(s32, 3), ARG(f32, 2), ARG(f32, 1));
}

/**
 * @note Address: 0x8002BBC8
 * @note Size: 0x38
 *
 * Event-forwarder: unpacks 1 int argSlot and 1 float argSlot into
 * fn_80041B44, storing its return in dest->result. Reached only through
 * g_actorInitValueHandlers. True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardSoundParams6(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_80041B44(list[-2], *(f32 *) &list[-1]);
}

/**
 * @note Address: 0x8002BC00
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to
 * MaybeDecrementActorCounterByte0x1D_2 (game/ActorCounterByte0x1D_2.c,
 * formerly fn_80042558) instead. Same per-actor-type dispatch table
 * (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue21(s32 unused, void *ctx) {
    MaybeDecrementActorCounterByte0x1D_2(*(void **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BC24
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to
 * MaybeIncrementActorCounterByte0x1D_2 (game/ActorCounterByte0x1D_2.c,
 * formerly fn_8004256C) instead. Same per-actor-type dispatch table
 * (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue22(s32 unused, void *ctx) {
    MaybeIncrementActorCounterByte0x1D_2(*(void **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BC48
 * @note Size: 0x58
 *
 * Event-forwarder: resolves an argSlot-encoded relative offset against
 * dest->ownerPtr via the already-named ResolveRelOffsetEntry, adds 4,
 * and forwards it plus 2 more argSlots into fn_80042580, storing its
 * return in dest->result. Same shape as game/ForwardResolvedOffsetCall2/
 * 3/4/5.c. Reached only through g_actorInitValueHandlers. True 100%.
 * Graduated out of the sweep pile.
 */
void MaybeForwardResolvedOffsetCall1(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_80042580(list[-3], ResolveRelOffsetEntry((s32) dest->ownerPtr, list[-2]) + 4, list[-1]);
}
