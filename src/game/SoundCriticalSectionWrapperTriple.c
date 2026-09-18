#include <dolphin/types.h>
#include "game/SoundCriticalSection.h"


/**
 * @note Address: 0x8010A054
 * @note Size: 0x60
 * @note Match: 100% (fuzzy)
 *
 * Same critical-section-guarded forwarding-wrapper shape as
 * game/SoundObjectSafeWrappers.c's own 5-function cluster (enter the
 * sound critical section, forward all arguments unchanged to an inner
 * function, exit the critical section). Unlike that cluster's inner
 * functions, `fn_80108FFC` here is NOT independently named/confirmed
 * (still a bare `fn_` at 0x80108FFC, no landed peer gives it a real
 * name yet), so this wrapper keeps the inner function's raw address in
 * its own name rather than guessing a domain-specific "...Safe" name -
 * same convention game/ForwardToMaybeSafeCallFn80109248.c already uses
 * for its own address-named target below. Callers:
 * game/LevelExitSoundCategoryThunks.c's
 * ForwardToMaybeSafeCallFn80108FFCCategory0x5D,
 * ForwardToMaybeSafeCallFn80108FFCCategory0x5B,
 * ForwardToMaybeSafeCallFn80108FFCCategory0x83,
 * ForwardToMaybeSafeCallFn80108FFCCategory0xA, and
 * ForwardToMaybeSafeCallFn80108FFCCategory0x7 - each forwards a
 * different hardcoded category id (0x5D/0x5B/0x83/0xA/0x7) as arg1,
 * itself right next to the already-landed
 * game/ForwardToMaybeSafeCallFn80109248.c's
 * ForwardToMaybeSafeCallFn80109248 - i.e. part of the SAME level-exit
 * sound-cleanup thunk cluster documented in
 * game/LevelExitDebugFlagAndSoundThunks.c.
 */
s32 MaybeSafeCallFn80108FFC(s32 arg0, s32 arg1, s32 arg2) {
    s32 fn_80108FFC(s32, s32, s32); /* still undecompiled */
    s32 result;

    EnterSoundCriticalSection();
    result = fn_80108FFC(arg0, arg1, arg2);
    ExitSoundCriticalSection();
    return result;
}

/**
 * @note Address: 0x8010A0B4
 * @note Size: 0x60
 * @note Match: 100% (fuzzy)
 *
 * Sibling of MaybeSafeCallFn80108FFC above - identical shape, wraps
 * `fn_801090E0` (also still undecompiled/unnamed) instead. Confirmed
 * callers: game/LevelExitSoundCategoryThunks.c's ForwardToMaybeSafeCallFn801090E0Category0x1 and
 * ForwardToMaybeSafeCallFn801090E0Category0x80 (hardcoded category ids 0x1 and 0x80, both with a
 * 16-bit rather than 8-bit masked 2nd argument).
 */
s32 MaybeSafeCallFn801090E0(s32 arg0, s32 arg1, s32 arg2) {
    s32 fn_801090E0(s32, s32, s32); /* still undecompiled */
    s32 result;

    EnterSoundCriticalSection();
    result = fn_801090E0(arg0, arg1, arg2);
    ExitSoundCriticalSection();
    return result;
}

/**
 * @note Address: 0x8010A114
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Sibling of MaybeSafeCallFn80108FFC above - identical shape but 1 arg,
 * wraps `fn_80109248` (also still undecompiled/unnamed). Confirmed sole
 * caller: game/ForwardToMaybeSafeCallFn80109248.c's ForwardToMaybeSafeCallFn80109248 (itself
 * called from game/LevelExitDebugFlagAndSoundThunks.c's AlsoForwardToMaybeSafeCallFn80109248)
 * - i.e. this really is a level-exit sound-cleanup step, alongside its 2
 * siblings above. Confirmed by game/LevelExitSoundCategoryThunks.c: the
 * siblings really are called by 7 parallel "stop this sound category"
 * thunks, each hardcoding a different category id.
 *
 * Real signature confirmed via disasm to take 1 arg and return s32 -
 * game/ForwardToMaybeSafeCallFn80109248.c's own `extern void fn_8010A114(void)`
 * is a real, historical arg-count mismatch (same class as this project's
 * MaybeTestFlagBit1 precedent - see game/ForwardActorResultFromGameStateResults.c's
 * comment): ForwardToMaybeSafeCallFn80109248 calls this with zero explicit arguments, so
 * r3 is forwarded through untouched from ITS OWN entry, meaning
 * whatever ForwardToMaybeSafeCallFn80109248's own (unconfirmed) real caller-supplied r3
 * value is becomes this function's arg0. Not fixable without changing
 * that file's own already-locked-in codegen, so left as-is there; this
 * function's own extern is renamed to match below.
 */
s32 MaybeSafeCallFn80109248(s32 arg0) {
    s32 fn_80109248(s32); /* still undecompiled */
    s32 result;

    EnterSoundCriticalSection();
    result = fn_80109248(arg0);
    ExitSoundCriticalSection();
    return result;
}
