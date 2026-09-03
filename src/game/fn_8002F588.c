#include <dolphin/types.h>

/**
 * @note Address: 0x8002F588
 * @note Size: 0x38
 *
 * Resets several fields of the actor's own extra-data buffer
 * (`*(void**)((u8*)actor+0x74)`, same buffer game/AllocExtraBuffer.c
 * manages): +5 (u8) = 0, +6 (u16) = 0x2000, +8 (f32) = 0.0f, +0xC
 * (f32) = 1.0f, +0x28 (u16) = 0, +0x25 (u8) = 0, +0x24 (u8) = 0, +0x14
 * (f32) = 0.0f - looks like a per-instance state-reset/init helper.
 * Called from game/fn_80035498.c's still-undecompiled caller. True
 * 100% except 2 accepted anonymous-vs-named pooled-float-constant
 * relocation gaps (0.0f/1.0f, same class as game/Mtx33ToMtx44.c).
 * Real field names unconfirmed.
 */
void fn_8002F588(void *actor) {
    u8 *extraData = *(void **) ((u8 *) actor + 0x74);

    extraData[5] = 0;
    *(f32 *) (extraData + 8) = 0.0f;
    *(f32 *) (extraData + 0xC) = 1.0f;
    *(u16 *) (extraData + 6) = 0x2000;
    *(u16 *) (extraData + 0x28) = 0;
    extraData[0x25] = 0;
    extraData[0x24] = 0;
    *(f32 *) (extraData + 0x14) = 0.0f;
}
