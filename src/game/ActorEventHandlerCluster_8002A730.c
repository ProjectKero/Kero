#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void MaybeInitActorSubStateType3(void *ctx, f32 value, s32 arg1, s32 arg2);
extern void Nop_80087868(s32 arg);  /* real body (game/NopActorInitTargetCluster_80087868.c)
                           takes no args and does nothing - this generic wrapper
                           still forwards a value the same way as its
                           unnamed-target siblings */
extern void MaybeSetActorExtraDataByteFlag0x10(s32 value);

/**
 * @note Address: 0x8002A730
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. Forwards 1 int and 1
 * float argSlots value (float in 2nd position) to
 * MaybeInitActorSubStateType3 with 2 hardcoded-zero trailing arguments
 * (same always-zero-arg ABI pattern as game/CheckAndMarkSlotFlag.c).
 */
void OpForwardIntFloatWithZeros1(ActorEventRecord *dest, s32 *list) {
    MaybeInitActorSubStateType3((void *) ARG(s32, 2), ARG(f32, 1), 0, 0);
}

/**
 * @note Address: 0x8002A760
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to Nop_80087868 instead.
 * Same per-actor-type dispatch table (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue35(s32 unused, void *ctx) {
    Nop_80087868(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002A784
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to
 * MaybeSetActorExtraDataByteFlag0x10 (game/
 * NopActorInitTargetCluster_80087868.c) instead. Same per-actor-type
 * dispatch table (g_actorInitValueHandlers (0x80166C58, 508 entries)),
 * no direct `bl` callers found.
 */
void MaybeForwardActorInitValue6(s32 unused, void *ctx) {
    MaybeSetActorExtraDataByteFlag0x10(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002A7A8
 * @note Size: 0x40
 *
 * True 100%. Reached only through g_actorInitValueHandlers. Forwards 1
 * int and 3 float argSlots values to fn_8008787C, storing its return
 * into dest->result - part of the batch-mined MaybeForwardSoundParamsN
 * family (see game/sweep's MaybeForwardSoundParams1-4/6, shared "N
 * ints/floats forwarded to a sound helper" shape). Graduated out of the
 * sweep pile - target fn_8008787C not independently landed.
 */
void MaybeForwardSoundParams5(ActorEventRecord *dest, s32 *list) {
    extern s32 fn_8008787C(s32 a, f32 b, f32 c, f32 d);

    dest->result = fn_8008787C(list[-4], *(f32 *) &list[-3], *(f32 *) &list[-2], *(f32 *) &list[-1]);
}
