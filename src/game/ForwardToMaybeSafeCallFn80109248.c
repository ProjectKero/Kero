#include <dolphin/types.h>

/* Real function is game/SoundCriticalSectionWrapperTriple.c's
 * MaybeSafeCallFn80109248 (formerly fn_8010A114, graduated from sweep) -
 * real signature `s32 MaybeSafeCallFn80109248(s32 arg0)`, confirmed via
 * disasm. This call site passes zero explicit arguments (a real,
 * historical arg-count mismatch - same class as this project's
 * MaybeTestFlagBit1 precedent, see
 * game/ForwardActorResultFromGameStateResults.c's own comment): r3 is
 * simply forwarded through untouched from this function's own entry,
 * so whatever ForwardToMaybeSafeCallFn80109248's real caller left in r3 becomes the
 * callee's arg0. Not fixable without changing this file's own
 * already-confirmed codegen, so the extern below deliberately keeps the
 * mismatched void(void) shape. */
extern void MaybeSafeCallFn80109248(void);

/**
 * @note Address: 0x800CD3A8
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Transparent void(void) forwarder to MaybeSafeCallFn80109248 (see its
 * own comment in game/SoundCriticalSectionWrapperTriple.c). Confirmed
 * caller is game/LevelExitDebugFlagAndSoundThunks.c's
 * AlsoForwardToMaybeSafeCallFn80109248.
 */
void ForwardToMaybeSafeCallFn80109248(void) {
    MaybeSafeCallFn80109248();
}
