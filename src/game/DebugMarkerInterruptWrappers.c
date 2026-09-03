#include <dolphin/types.h>
#include <dolphin/os.h>

/**
 * @note Address: 0x8011F158
 * @note Size: 0x20
 *
 * Transparent OSDisableInterrupts() wrapper. Called (with no args, its
 * own return value discarded) throughout MaybeRunDebugMarkerCallback
 * (game/DebugMarker.c) to bracket each stage. True 100%. Graduated out
 * of the sweep pile.
 */
void Thunk_8011F158(void) {
    OSDisableInterrupts();
}

/**
 * @note Address: 0x8011F178
 * @note Size: 0x20
 *
 * Sibling of Thunk_8011F158 above (retail-contiguous, immediately
 * following it): transparent OSEnableInterrupts() wrapper, used to
 * close each bracketed stage in MaybeRunDebugMarkerCallback
 * (game/DebugMarker.c). True 100%.
 */
void Thunk_8011F178(void) {
    OSEnableInterrupts();
}

/**
 * @note Address: 0x8011F198
 * @note Size: 0x28
 *
 * Sibling of Thunk_8011F178 above (retail-contiguous, immediately
 * following it): calls the function pointer stored at lbl_8029C6E4
 * with no arguments. Possibly related to game/CacheTwoWordsFromCtx.c
 * (writes lbl_8029C6E4/lbl_8029C6E8) and game/InvokeDspTaskCallback.c
 * (calls the callback at `lbl_8029C6E4+4`, treating lbl_8029C6E4 itself
 * as a plain u32, not a function pointer) - this call site instead
 * treats lbl_8029C6E4 itself as directly callable, which doesn't
 * obviously reconcile with that model; real relationship unconfirmed.
 * No confirmed caller found. True 100%.
 */
void Thunk_8011F198(void) {
    extern void (*lbl_8029C6E4)(void);
    lbl_8029C6E4();
}
