#include <dolphin/types.h>

/**
 * @note Address: 0x800CB970
 * @note Size: 0x20
 *
 * Target of game/ForwardTwoValues13.c's MaybeForwardTwoValues13:
 * ignores both incoming argSlot values and tail-calls fn_800CD3F8 (not
 * independently decompiled) with no arguments of its own. True 100%.
 * Graduated out of the sweep pile.
 */
void Thunk_800CB970(void) {
    extern void fn_800CD3F8(void);
    fn_800CD3F8();
}

/**
 * @note Address: 0x800CB990
 * @note Size: 0x20
 *
 * Target of game/ForwardTwoValues12.c's MaybeForwardTwoValues12: same
 * ignore-args-and-tail-call shape as Thunk_800CB970 above, target
 * fn_800CD424. True 100%.
 */
void Thunk_800CB990(void) {
    extern void fn_800CD424(void);
    fn_800CD424();
}

/**
 * @note Address: 0x800CB9B0
 * @note Size: 0x20
 *
 * Target of game/ForwardTwoValues11.c's MaybeForwardTwoValues11: same
 * shape, target fn_800CD450. True 100%.
 */
void Thunk_800CB9B0(void) {
    extern void fn_800CD450(void);
    fn_800CD450();
}

/**
 * @note Address: 0x800CB9D0
 * @note Size: 0x20
 *
 * Target of game/ForwardTwoValues10.c's MaybeForwardTwoValues10: same
 * shape, target fn_800CD47C. True 100%.
 */
void Thunk_800CB9D0(void) {
    extern void fn_800CD47C(void);
    fn_800CD47C();
}

/**
 * @note Address: 0x800CB9F0
 * @note Size: 0x20
 *
 * Target of game/ForwardTwoValues9.c's MaybeForwardTwoValues9: same
 * shape, target fn_800CD4A8. True 100%.
 */
void Thunk_800CB9F0(void) {
    extern void fn_800CD4A8(void);
    fn_800CD4A8();
}

/**
 * @note Address: 0x800CBA10
 * @note Size: 0x20
 *
 * Target of game/ForwardTwoValues8.c's MaybeForwardTwoValues8: same
 * shape, target fn_800CD4D4. True 100%.
 */
void Thunk_800CBA10(void) {
    extern void fn_800CD4D4(void);
    fn_800CD4D4();
}

/**
 * @note Address: 0x800CBA30
 * @note Size: 0x20
 *
 * Target of game/ForwardTwoValues7.c's MaybeForwardTwoValues7: same
 * shape, target fn_800CD500. True 100%.
 */
void Thunk_800CBA30(void) {
    extern void fn_800CD500(void);
    fn_800CD500();
}

/**
 * @note Address: 0x800CBA50
 * @note Size: 0x20
 *
 * Real no-op stub - immediately follows the 7 ignore-args-tail-call
 * thunks above (retail-contiguous), no independent callers found here.
 * A DIFFERENT confirmed caller cluster exists too: game/
 * ForwardSoundParams3.c, game/ForwardSoundParams4.c, and game/
 * SpawnActorWithColor.c all call this exact symbol as their own
 * intentional no-op tail (see those files' own doc comments). True
 * 100%. Graduated out of the sweep pile.
 */
void Nop_800CBA50(void) {
}
