#include <dolphin/types.h>
#include "game/LevelExitSoundCategoryThunks.h"
#include "game/MaybeSafeCallFn80108FFC.h"
#include "game/MaybeSafeCallFn801090E0.h"

/* Real functions are game/SoundCriticalSectionWrapperTriple.c's
 * MaybeSafeCallFn80108FFC/MaybeSafeCallFn801090E0 - critical-section-guarded
 * forwarders to still-undecompiled fn_80108FFC/fn_801090E0. Both of those
 * doc comments already name this exact cluster of thin per-category
 * wrappers as their (formerly still-undecompiled) sole call sites. */

/**
 * @note Address: 0x800CD3C8
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Retail-contiguous with game/ForwardVoidCallToFn8010A114.c's
 * Thunk_800CD3A8 (ends exactly where this starts) - same level-exit
 * sound-cleanup thunk cluster. Masks its args and forwards to
 * `InvokeSoundFnWithCriticalSection` with a hardcoded 4th argument of 0; InvokeSoundFnWithCriticalSection is not
 * independently confirmed yet (still a bare `fn_` at 0x8010A154 - own
 * m2c_sweep candidate, currently a NonMatching near-miss), so it's kept
 * as a local extern rather than a real header include, same convention as
 * MaybeSafeCallFn80108FFC's own still-undecompiled `fn_80108FFC`. Sole
 * confirmed caller: Thunk_800CC540 below. True 100%.
 */
s32 Thunk_800CD3C8(s32 arg0, s32 arg1, s32 arg2) {
    s32 InvokeSoundFnWithCriticalSection(u16, u8, u8, s32); /* still undecompiled */
    return InvokeSoundFnWithCriticalSection(arg0, arg1, arg2, 0);
}

/**
 * @note Address: 0x800CD3F8
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Forwards to MaybeSafeCallFn80108FFC with a hardcoded category id of
 * 0x5D.
 */
s32 Thunk_800CD3F8(s32 arg0, u8 arg1) {
    return MaybeSafeCallFn80108FFC(arg0, 0x5D, arg1);
}

/**
 * @note Address: 0x800CD424
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Forwards to MaybeSafeCallFn80108FFC with a hardcoded category id of
 * 0x5B.
 */
s32 Thunk_800CD424(s32 arg0, u8 arg1) {
    return MaybeSafeCallFn80108FFC(arg0, 0x5B, arg1);
}

/**
 * @note Address: 0x800CD450
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Forwards to MaybeSafeCallFn801090E0 with a hardcoded category id of
 * 0x1 and a 16-bit masked 2nd argument.
 */
s32 Thunk_800CD450(s32 arg0, u16 arg1) {
    return MaybeSafeCallFn801090E0(arg0, 0x1, arg1);
}

/**
 * @note Address: 0x800CD47C
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Forwards to MaybeSafeCallFn801090E0 with a hardcoded category id of
 * 0x80 and a 16-bit masked 2nd argument.
 */
s32 Thunk_800CD47C(s32 arg0, u16 arg1) {
    return MaybeSafeCallFn801090E0(arg0, 0x80, arg1);
}

/**
 * @note Address: 0x800CD4A8
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Forwards to MaybeSafeCallFn80108FFC with a hardcoded category id of
 * 0x83 and an 8-bit masked 2nd argument.
 */
s32 Thunk_800CD4A8(s32 arg0, u8 arg1) {
    return MaybeSafeCallFn80108FFC(arg0, 0x83, arg1);
}

/**
 * @note Address: 0x800CD4D4
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Forwards to MaybeSafeCallFn80108FFC with a hardcoded category id of
 * 0xA and an 8-bit masked 2nd argument.
 */
s32 Thunk_800CD4D4(s32 arg0, u8 arg1) {
    return MaybeSafeCallFn80108FFC(arg0, 0xA, arg1);
}

/**
 * @note Address: 0x800CD500
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Forwards to MaybeSafeCallFn80108FFC with a hardcoded category id of
 * 0x7 and an 8-bit masked 2nd argument.
 */
s32 Thunk_800CD500(s32 arg0, u8 arg1) {
    return MaybeSafeCallFn80108FFC(arg0, 0x7, arg1);
}
