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
 * @note Match: 100% (fuzzy)
 *
 * Retail-contiguous with game/ForwardToMaybeSafeCallFn80109248.c's
 * ForwardToMaybeSafeCallFn80109248 (ends exactly where this starts) -
 * same level-exit sound-cleanup thunk cluster. Masks its args and
 * forwards to `InvokeSoundFnWithCriticalSection`
 * (game/InvokeSoundFnWithCriticalSection.c, now landed) with a
 * hardcoded 4th argument of 0. Kept on a local narrower (u16, u8, u8,
 * s32) extern rather than the real header's plain s32 signature -
 * switching to the shared header regresses this call site to 7 real
 * diffs (a real `clrlwi`-style narrowing this call site's own register
 * widths don't need), same convention as
 * game/ForwardToInvokeSoundFnWithCriticalSectionCategory0x40.c's own
 * documented reasoning for the sibling
 * ForwardToInvokeSoundFnWithCriticalSection call there. Sole confirmed
 * caller: ForwardSwappedToInvokeSoundFnWithCriticalSection below.
 */
s32 ForwardToInvokeSoundFnWithCriticalSection(s32 arg0, s32 arg1, s32 arg2) {
    s32 InvokeSoundFnWithCriticalSection(u16, u8, u8, s32);
    return InvokeSoundFnWithCriticalSection(arg0, arg1, arg2, 0);
}

/**
 * @note Address: 0x800CD3F8
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Forwards to MaybeSafeCallFn80108FFC with a hardcoded category id of
 * 0x5D.
 */
s32 ForwardToMaybeSafeCallFn80108FFCCategory0x5D(s32 arg0, u8 arg1) {
    return MaybeSafeCallFn80108FFC(arg0, 0x5D, arg1);
}

/**
 * @note Address: 0x800CD424
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Forwards to MaybeSafeCallFn80108FFC with a hardcoded category id of
 * 0x5B.
 */
s32 ForwardToMaybeSafeCallFn80108FFCCategory0x5B(s32 arg0, u8 arg1) {
    return MaybeSafeCallFn80108FFC(arg0, 0x5B, arg1);
}

/**
 * @note Address: 0x800CD450
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Forwards to MaybeSafeCallFn801090E0 with a hardcoded category id of
 * 0x1 and a 16-bit masked 2nd argument.
 */
s32 ForwardToMaybeSafeCallFn801090E0Category0x1(s32 arg0, u16 arg1) {
    return MaybeSafeCallFn801090E0(arg0, 0x1, arg1);
}

/**
 * @note Address: 0x800CD47C
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Forwards to MaybeSafeCallFn801090E0 with a hardcoded category id of
 * 0x80 and a 16-bit masked 2nd argument.
 */
s32 ForwardToMaybeSafeCallFn801090E0Category0x80(s32 arg0, u16 arg1) {
    return MaybeSafeCallFn801090E0(arg0, 0x80, arg1);
}

/**
 * @note Address: 0x800CD4A8
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Forwards to MaybeSafeCallFn80108FFC with a hardcoded category id of
 * 0x83 and an 8-bit masked 2nd argument.
 */
s32 ForwardToMaybeSafeCallFn80108FFCCategory0x83(s32 arg0, u8 arg1) {
    return MaybeSafeCallFn80108FFC(arg0, 0x83, arg1);
}

/**
 * @note Address: 0x800CD4D4
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Forwards to MaybeSafeCallFn80108FFC with a hardcoded category id of
 * 0xA and an 8-bit masked 2nd argument.
 */
s32 ForwardToMaybeSafeCallFn80108FFCCategory0xA(s32 arg0, u8 arg1) {
    return MaybeSafeCallFn80108FFC(arg0, 0xA, arg1);
}

/**
 * @note Address: 0x800CD500
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Forwards to MaybeSafeCallFn80108FFC with a hardcoded category id of
 * 0x7 and an 8-bit masked 2nd argument.
 */
s32 ForwardToMaybeSafeCallFn80108FFCCategory0x7(s32 arg0, u8 arg1) {
    return MaybeSafeCallFn80108FFC(arg0, 0x7, arg1);
}
