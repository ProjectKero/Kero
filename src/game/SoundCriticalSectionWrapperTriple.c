#include <dolphin/types.h>

extern void MaybeEnterSoundCriticalSection(void);
extern void MaybeExitSoundCriticalSection(void);

/**
 * @note Address: 0x8010A054
 * @note Size: 0x60
 *
 * Same critical-section-guarded forwarding-wrapper shape as
 * game/SoundObjectSafeWrappers.c's own 5-function cluster (enter the
 * sound critical section, forward all arguments unchanged to an inner
 * function, exit the critical section) - true 100%. Unlike that
 * cluster's inner functions, `fn_80108FFC` here is NOT independently
 * named/confirmed (still a bare `fn_` at 0x80108FFC, no landed peer
 * gives it a real name yet), so this wrapper keeps the inner function's
 * raw address in its own name rather than guessing a domain-specific
 * "...Safe" name - same convention game/ForwardVoidCallToFn8010A114.c
 * already uses for its own address-named target below. Sole callers:
 * fn_800CD3F8 (0x800CD3F8, still undecompiled, itself right next to the
 * already-landed game/ForwardVoidCallToFn8010A114.c's Thunk_800CD3A8 -
 * i.e. part of the SAME level-exit sound-cleanup thunk cluster
 * documented in game/LevelExitDebugFlagAndSoundThunks.c).
 */
s32 MaybeSafeCallFn80108FFC(s32 arg0, s32 arg1, s32 arg2) {
    s32 fn_80108FFC(s32, s32, s32); /* still undecompiled */
    s32 result;

    MaybeEnterSoundCriticalSection();
    result = fn_80108FFC(arg0, arg1, arg2);
    MaybeExitSoundCriticalSection();
    return result;
}

/**
 * @note Address: 0x8010A0B4
 * @note Size: 0x60
 *
 * Sibling of MaybeSafeCallFn80108FFC above - identical shape, wraps
 * `fn_801090E0` (also still undecompiled/unnamed) instead. Sole callers:
 * fn_800CD500 (0x800CD500, still undecompiled, same level-exit cluster
 * as fn_800CD3F8 above).
 */
s32 MaybeSafeCallFn801090E0(s32 arg0, s32 arg1, s32 arg2) {
    s32 fn_801090E0(s32, s32, s32); /* still undecompiled */
    s32 result;

    MaybeEnterSoundCriticalSection();
    result = fn_801090E0(arg0, arg1, arg2);
    MaybeExitSoundCriticalSection();
    return result;
}

/**
 * @note Address: 0x8010A114
 * @note Size: 0x40
 *
 * Sibling of MaybeSafeCallFn80108FFC above - identical shape but 1 arg,
 * wraps `fn_80109248` (also still undecompiled/unnamed). Confirmed sole
 * caller: game/ForwardVoidCallToFn8010A114.c's Thunk_800CD3A8 (itself
 * called from game/LevelExitDebugFlagAndSoundThunks.c's Thunk_800CC520)
 * - i.e. this really is a level-exit sound-cleanup step, alongside its 2
 * siblings above (same cluster, different still-unidentified inner
 * calls - plausibly 3 parallel "stop this sound category" calls, one
 * per category, but not confirmed).
 *
 * Real signature confirmed via disasm to take 1 arg and return s32 -
 * game/ForwardVoidCallToFn8010A114.c's own `extern void fn_8010A114(void)`
 * is a real, historical arg-count mismatch (same class as this project's
 * MaybeTestFlagBit1 precedent - see game/ForwardActorResultFromGameStateResults.c's
 * comment): Thunk_800CD3A8 calls this with zero explicit arguments, so
 * r3 is forwarded through untouched from ITS OWN entry, meaning
 * whatever Thunk_800CD3A8's own (unconfirmed) real caller-supplied r3
 * value is becomes this function's arg0. Not fixable without changing
 * that file's own already-locked-in codegen, so left as-is there; this
 * function's own extern is renamed to match below.
 */
s32 MaybeSafeCallFn80109248(s32 arg0) {
    s32 fn_80109248(s32); /* still undecompiled */
    s32 result;

    MaybeEnterSoundCriticalSection();
    result = fn_80109248(arg0);
    MaybeExitSoundCriticalSection();
    return result;
}
