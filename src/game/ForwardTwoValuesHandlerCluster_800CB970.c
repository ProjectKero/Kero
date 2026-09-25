#include <dolphin/types.h>
#include "game/ForwardTwoValuesHandlerCluster_800CB970.h"
#include "game/LevelExitSoundCategoryThunks.h"

/* Each thunk below genuinely forwards its own 2 real arguments straight
 * through to its own real target (see include/game/
 * LevelExitSoundCategoryThunks.h) - real caller confirmed in
 * game/ActorEventHandlerCluster_8002AE94.c. */

/**
 * @note Address: 0x800CB970
 * @note Size: 0x20
 * @note Match: 100.00% (fuzzy)
 *
 * Target of game/ForwardTwoValues13.c's OpForwardTwoValues13: forwards
 * both incoming argSlot values straight through to
 * ForwardToMaybeSafeCallFn80108FFCCategory0x5D's own real 2-arg signature.
 */
void ForwardTwoArgsToMaybeSafeCallFn80108FFCCategory0x5D(s32 a, u8 b) {
    ForwardToMaybeSafeCallFn80108FFCCategory0x5D(a, b);
}

/**
 * @note Address: 0x800CB990
 * @note Size: 0x20
 * @note Match: 100.00% (fuzzy)
 *
 * Target of game/ForwardTwoValues12.c's OpForwardTwoValues12: same
 * forward-both-args shape as ForwardTwoArgsToMaybeSafeCallFn80108FFCCategory0x5D above, target
 * ForwardToMaybeSafeCallFn80108FFCCategory0x5B.
 */
void ForwardTwoArgsToMaybeSafeCallFn80108FFCCategory0x5B(s32 a, u8 b) {
    ForwardToMaybeSafeCallFn80108FFCCategory0x5B(a, b);
}

/**
 * @note Address: 0x800CB9B0
 * @note Size: 0x20
 * @note Match: 100.00% (fuzzy)
 *
 * Target of game/ForwardTwoValues11.c's OpForwardTwoValues11: same
 * shape, target ForwardToMaybeSafeCallFn801090E0Category0x1.
 */
void ForwardTwoArgsToMaybeSafeCallFn801090E0Category0x1(s32 a, u16 b) {
    ForwardToMaybeSafeCallFn801090E0Category0x1(a, b);
}

/**
 * @note Address: 0x800CB9D0
 * @note Size: 0x20
 * @note Match: 100.00% (fuzzy)
 *
 * Target of game/ForwardTwoValues10.c's OpForwardTwoValues10: same
 * shape, target ForwardToMaybeSafeCallFn801090E0Category0x80.
 */
void ForwardTwoArgsToMaybeSafeCallFn801090E0Category0x80(s32 a, u16 b) {
    ForwardToMaybeSafeCallFn801090E0Category0x80(a, b);
}

/**
 * @note Address: 0x800CB9F0
 * @note Size: 0x20
 * @note Match: 100.00% (fuzzy)
 *
 * Target of game/ForwardTwoValues9.c's OpForwardTwoValues9: same
 * shape, target ForwardToMaybeSafeCallFn80108FFCCategory0x83.
 */
void ForwardTwoArgsToMaybeSafeCallFn80108FFCCategory0x83(s32 a, u8 b) {
    ForwardToMaybeSafeCallFn80108FFCCategory0x83(a, b);
}

/**
 * @note Address: 0x800CBA10
 * @note Size: 0x20
 * @note Match: 100.00% (fuzzy)
 *
 * Target of game/ForwardTwoValues8.c's OpForwardTwoValues8: same
 * shape, target ForwardToMaybeSafeCallFn80108FFCCategory0xA.
 */
void ForwardTwoArgsToMaybeSafeCallFn80108FFCCategory0xA(s32 a, u8 b) {
    ForwardToMaybeSafeCallFn80108FFCCategory0xA(a, b);
}

/**
 * @note Address: 0x800CBA30
 * @note Size: 0x20
 * @note Match: 100.00% (fuzzy)
 *
 * Target of game/ForwardTwoValues7.c's OpForwardTwoValues7: same
 * shape, target ForwardToMaybeSafeCallFn80108FFCCategory0x7.
 */
void ForwardTwoArgsToMaybeSafeCallFn80108FFCCategory0x7(s32 a, u8 b) {
    ForwardToMaybeSafeCallFn80108FFCCategory0x7(a, b);
}

/**
 * @note Address: 0x800CBA50
 * @note Size: 0x20
 * @note Match: 100.00% (fuzzy)
 *
 * Real no-op stub - immediately follows the 7 ignore-args-tail-call
 * thunks above (retail-contiguous), no independent callers found here.
 * A DIFFERENT confirmed caller cluster exists too: game/
 * ForwardSoundParams3.c, game/ForwardSoundParams4.c, and game/
 * SpawnActorWithColor.c all call this exact symbol as their own
 * intentional no-op tail (see those files' own doc comments). True
 * 100%. Graduated out of the sweep pile.
 */
void Nop_800CBA50(void *a, f32 b) {
}
