#include <dolphin/types.h>

/* Real function is game/SoundCriticalSectionWrapperTriple.c's
 * sndFXKeyOff (formerly fn_8010A114, graduated from sweep) -
 * real signature `s32 sndFXKeyOff(s32 arg0)`, confirmed via
 * disasm. This call site passes zero explicit arguments (a real,
 * historical arg-count mismatch - same class as this project's
 * MaybeTestFlagBit1 precedent, see
 * game/ForwardActorResultFromGameStateResults.c's own comment): r3 is
 * simply forwarded through untouched from this function's own entry,
 * so whatever ForwardToMaybeSafeCallFn80109248's real caller left in r3 becomes the
 * callee's arg0. Not fixable without changing this file's own
 * already-confirmed codegen, so the extern below deliberately keeps the
 * mismatched void(void) shape. */
extern void sndFXKeyOff(void); // FIXME: use a #include

/**
 * @note Address: 0x800CD3A8
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Transparent void(void) forwarder to sndFXKeyOff (see its
 * own comment in game/SoundCriticalSectionWrapperTriple.c). Confirmed
 * caller is game/LevelExitDebugFlagAndSoundThunks.c's
 * AlsoForwardToMaybeSafeCallFn80109248.
 */
void ForwardToMaybeSafeCallFn80109248(void) { // FIXME: name is out of date with known dest
    sndFXKeyOff();
}
