#include <dolphin/types.h>

extern const f32 kSubStateInitZero;

/**
 * @note Address: 0x80087844
 * @note Size: 0x24
 * @note Match: 100%
 *
 * TRUE 100% - named the pooled float constant (kSubStateInitZero) instead
 * of a bare 0.0f literal, closing the old anonymous-vs-named relocation
 * gap. Writes into ctx->0x74 (the established actor sub-state sub-struct,
 * see e.g. game/SetActorSubStateWord0x0.c): +0x10 = 3 (a type/state
 * marker byte), +0x14 = 0.0f, +0x18 = value, +0x1C = arg1, +0x20 = arg2.
 * Called from game/ForwardIntFloatWithZeros1.c's
 * OpForwardIntFloatWithZeros1 (part of g_actorEventOpcodeTable) as
 * fn_80087844(list[-2], *(f32*)&list[-1], 0, 0) - confirms the (ctx,
 * value, arg1, arg2) parameter order via the EABI's separate GPR/FPR
 * argument counting (list[-2] to ctx/r3, the float to f1, the two
 * hardcoded zeros to r4/r5). Real struct/field names unconfirmed.
 */
void MaybeInitActorSubStateType3(void *ctx, f32 value, s32 arg1, s32 arg2) {
    void *sub = *(void **) ((u8 *) ctx + 0x74);

    *(s8 *) ((u8 *) sub + 0x10) = 3;
    *(f32 *) ((u8 *) sub + 0x14) = kSubStateInitZero;
    *(f32 *) ((u8 *) sub + 0x18) = value;
    *(s32 *) ((u8 *) sub + 0x1C) = arg1;
    *(s32 *) ((u8 *) sub + 0x20) = arg2;
}

/**
 * @note Address: 0x80087868
 * @note Size: 0x4
 * @note Match: 100%
 *
 * Real no-op stub - but NOT confirmed void(void). An empty function body
 * compiles to identical bytes regardless of declared parameter count
 * (nothing ever reads a parameter register), so the callee's own
 * disassembly gives ZERO evidence either way - a prior pass wrongly
 * treated "empty body" as proof of "no parameters." The only real
 * evidence is the sole caller, OpForwardActorInitValue35
 * (game/ActorEventHandlerCluster_8002A730.c), whose OWN disasm genuinely
 * sets up an argument in r3 before this call - real, confirmed retail
 * behavior. That's evidence FOR a real 1-arg signature, not against one:
 * same "dead-but-real parameter" pattern already established elsewhere
 * in this project (MaybeReleasePoolNode, MaybeSpawnMarkerDecalSlot) where a real
 * function genuinely takes an argument it never reads. Modeled as such
 * here - no more caller-side signature override needed. True 100%.
 * Graduated out of the sweep pile.
 */
void Nop_80087868(s32 arg) {
}

/**
 * @note Address: 0x8008786C
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Sets a byte at the actor's own extra-data buffer
 * (*(void**)((u8*)actor+0x74)) +0x10 to 1 - retail-contiguous with
 * Nop_80087868 above but otherwise unrelated to it. Confirmed sole
 * caller is OpForwardActorInitValue6
 * (game/ActorEventHandlerCluster_8002A730.c), one of the
 * per-actor-type dispatch table's forwarding wrappers.
 */
void MaybeSetActorExtraDataByteFlag0x10(void *actor) {
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    *(s8 *) ((u8 *) extraData + 0x10) = 1;
}
