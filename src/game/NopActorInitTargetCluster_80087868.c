#include <dolphin/types.h>

/**
 * @note Address: 0x80087868
 * @note Size: 0x4
 *
 * Real no-op stub. Confirmed sole caller is MaybeForwardActorInitValue35
 * (game/MaybeForwardActorInitValue35.c), one of the per-actor-type
 * dispatch table's forwarding wrappers. True 100%. Graduated out of
 * the sweep pile.
 */
void Nop_80087868(void) {
}

/**
 * @note Address: 0x8008786C
 * @note Size: 0x14
 *
 * Sets a byte at the actor's own extra-data buffer
 * (*(void**)((u8*)actor+0x74)) +0x10 to 1 - retail-contiguous with
 * Nop_80087868 above but otherwise unrelated to it. Confirmed sole
 * caller is MaybeForwardActorInitValue6 (game/
 * MaybeForwardActorInitValue6.c), one of the per-actor-type dispatch
 * table's forwarding wrappers. True 100%.
 */
void MaybeSetActorExtraDataByteFlag0x10(void *actor) {
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    *(s8 *) ((u8 *) extraData + 0x10) = 1;
}
