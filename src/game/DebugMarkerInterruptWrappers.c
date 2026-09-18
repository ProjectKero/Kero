#include <dolphin/types.h>
#include <dolphin/os.h>
#include "game/InvokeAllocatorCallback.h"

/**
 * @note Address: 0x8011F158
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Transparent OSDisableInterrupts() wrapper. Called (with no args, its
 * own return value discarded) throughout MaybeRunDebugMarkerCallback
 * (game/DebugMarker.c) to bracket each stage.
 */
void ForwardToOSDisableInterrupts(void) {
    OSDisableInterrupts();
}

/**
 * @note Address: 0x8011F178
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Sibling of ForwardToOSDisableInterrupts above (retail-contiguous, immediately
 * following it): transparent OSEnableInterrupts() wrapper, used to
 * close each bracketed stage in MaybeRunDebugMarkerCallback
 * (game/DebugMarker.c).
 */
void ForwardToOSEnableInterrupts(void) {
    OSEnableInterrupts();
}

/**
 * @note Address: 0x8011F198
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Sibling of ForwardToOSEnableInterrupts above (retail-contiguous, immediately
 * following it): a transparent forwarding wrapper for the function
 * pointer stored at lbl_8029C6E4 - never sets/reads r3 itself, so its
 * argument and return value both pass straight through to whatever
 * lbl_8029C6E4 currently points at. CONFIRMED via game/SoundResample.c's
 * InitSoundResampleEngine, which calls `InvokeAllocatorCallback(0x1680)` and uses the result
 * as an allocated buffer's base pointer - lbl_8029C6E4 is therefore a
 * memory allocator (real signature `void *(*)(s32 size)`), not the plain
 * `void(void)` this file previously guessed. Possibly related to
 * game/CacheTwoWordsFromCtx.c (writes lbl_8029C6E4/lbl_8029C6E8) and
 * game/InvokeDspTaskCallback.c (calls the DIFFERENT callback stored at
 * `lbl_8029C6E4+4`, treating lbl_8029C6E4 itself as a plain u32 base
 * rather than directly callable) - exact relationship between the two
 * still unconfirmed.
 */
void *InvokeAllocatorCallback(s32 size) {
    extern void *(*lbl_8029C6E4)(s32);
    return lbl_8029C6E4(size);
}
