#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 fn_80035474(s32 arg);
extern void fn_80035574(s32 value);
extern void fn_80035498(s32 value);
extern void MaybeDecrementActorCounterByte0x1D_1(void *actor);
extern void MaybeIncrementActorCounterByte0x1D_1(void *actor);
extern s32 ResolveRelOffsetEntry(s32 base, s32 relOffset);
extern s32 fn_80036EC0(s32 a, s32 b, s32 c);
extern s32 fn_80037138(s32 arg);
extern void SetActorSubStateAnglesAt0x58(void *ctx, f32 pitchDeg, f32 value, f32 yawDeg);

/**
 * @note Address: 0x8002BE8C
 * @note Size: 0x34
 *
 * Part of the large batch-mined MaybeForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a 1-arg getter with `list[-1]`,
 * store its return value into dest->result - same "dest+0x10"
 * result-buffer convention as game/GetActorExtraDataField.c. Reached
 * only through g_actorInitValueHandlers, no direct bl callers. This
 * variant's getter (fn_80035474) is still unconfirmed. True 100%.
 * Graduated out of the sweep pile.
 */
void MaybeForwardValueToDestField0x10_13(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_80035474(list[-1]);
}

/**
 * @note Address: 0x8002BEC0
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to fn_80035574 instead.
 * Same per-actor-type dispatch table (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue25(s32 unused, void *ctx) {
    fn_80035574(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BEE4
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to fn_80035498 instead.
 * Same per-actor-type dispatch table (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue26(s32 unused, void *ctx) {
    fn_80035498(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BF08
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to
 * MaybeDecrementActorCounterByte0x1D_1 (game/ActorCounterByte0x1D_1.c,
 * formerly fn_80036E98) instead. Same per-actor-type dispatch table
 * (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue27(s32 unused, void *ctx) {
    MaybeDecrementActorCounterByte0x1D_1(*(void **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BF2C
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to
 * MaybeIncrementActorCounterByte0x1D_1 (game/ActorCounterByte0x1D_1.c,
 * formerly fn_80036EAC) instead. Same per-actor-type dispatch table
 * (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue28(s32 unused, void *ctx) {
    MaybeIncrementActorCounterByte0x1D_1(*(void **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BF50
 * @note Size: 0x58
 *
 * Event-forwarder: same shape as game/ActorEventHandlerCluster_8002B998.c
 * (resolves an argSlot-encoded relative offset against dest->ownerPtr
 * via ResolveRelOffsetEntry, adds 4, forwards it plus 2 more argSlots
 * into a callee), calling fn_80036EC0 here. Reached only through
 * g_actorInitValueHandlers. True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardResolvedOffsetCall2(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_80036EC0(list[-3], ResolveRelOffsetEntry((s32) dest->ownerPtr, list[-2]) + 4, list[-1]);
}

/**
 * @note Address: 0x8002BFA8
 * @note Size: 0x34
 *
 * Part of the large batch-mined MaybeForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a 1-arg getter with `list[-1]`,
 * store its return value into dest->result - same "dest+0x10"
 * result-buffer convention as game/GetActorExtraDataField.c. Reached
 * only through g_actorInitValueHandlers, no direct bl callers. This
 * variant's getter (fn_80037138) is still unconfirmed. True 100%.
 * Graduated out of the sweep pile.
 */
void MaybeForwardValueToDestField0x10_18(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_80037138(list[-1]);
}

/**
 * @note Address: 0x8002BFDC
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. Byte-for-byte identical
 * shape to game/ForwardIntThreeFloats1.c, forwarding to
 * game/SetActorSubStateAnglesAt0x58.c instead.
 */
void MaybeForwardIntThreeFloats4(ActorEventRecord *dest, s32 *list) {
    SetActorSubStateAnglesAt0x58((void *) list[-4], *(f32 *) &list[-3], *(f32 *) &list[-2], *(f32 *) &list[-1]);
}
