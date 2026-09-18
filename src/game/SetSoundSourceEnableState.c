#include <dolphin/types.h>

extern const f32 kSoundSourceTimerZero;

/**
 * @note Address: 0x8008AE90
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * TRUE 100% - named the pooled float constant (kSoundSourceTimerZero)
 * instead of a bare 0.0f literal, closing the old anonymous-vs-named
 * relocation gap. Sets a sound source handle's +0x20 = enable (the raw
 * argument, not clamped to 0/1), clears +0x2E and +0x2C (s16 counters),
 * resets +0x28 (f32 timer) to 0.0f, and in +0 clears bit 0x2 and sets bit
 * 0x1 (a flags word). Called from both game/ConfigureSoundSource.c's
 * ConfigureSoundSource and
 * game/ForwardActorResultFromGameStateSaveScreen.c's MaybeInitSaveScreenSoundSource,
 * immediately before their own MaybeSetSoundSourceParams call, both of
 * which already name this parameter "enable" - real struct/field names
 * still otherwise unconfirmed.
 */
void SetSoundSourceEnableState(s32 handle, u32 enable) {
    void *ctx = (void *) handle;

    *(u32 *) ((u8 *) ctx + 0x20) = enable;
    *(s16 *) ((u8 *) ctx + 0x2E) = 0;
    *(s16 *) ((u8 *) ctx + 0x2C) = 0;
    *(f32 *) ((u8 *) ctx + 0x28) = kSoundSourceTimerZero;
    *(s32 *) ctx = (*(s32 *) ctx & 0xFFFFFFFD) | 1;
}
