#include <dolphin/types.h>

/* Each thunk below genuinely calls its real target with ZERO C-visible
 * arguments, relying on register residency to forward the caller's own
 * original arg0/arg1 straight through untouched - confirmed via disasm,
 * not an m2c artifact (see each thunk's own doc comment). The real
 * targets (2026-09-10: renamed Thunk_800CDxxx, real 2-arg signatures -
 * see include/game/LevelExitSoundCategoryThunks.h) can't be declared via
 * that real header here, since a visible multi-arg prototype would make
 * this file's own deliberate 0-arg calls a hard compile error; these
 * local 0-arg externs are the correct, intentional exception. */
extern void ForwardToMaybeSafeCallFn80108FFCCategory0x5D(void);
extern void ForwardToMaybeSafeCallFn80108FFCCategory0x5B(void);
extern void ForwardToMaybeSafeCallFn801090E0Category0x1(void);
extern void ForwardToMaybeSafeCallFn801090E0Category0x80(void);
extern void ForwardToMaybeSafeCallFn80108FFCCategory0x83(void);
extern void ForwardToMaybeSafeCallFn80108FFCCategory0xA(void);
extern void ForwardToMaybeSafeCallFn80108FFCCategory0x7(void);

/**
 * @note Address: 0x800CB970
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Target of game/ForwardTwoValues13.c's OpForwardTwoValues13: ignores
 * both incoming argSlot values and tail-calls ForwardToMaybeSafeCallFn80108FFCCategory0x5D (not
 * independently decompiled) with no arguments of its own.
 */
void ForwardZeroArgToMaybeSafeCallFn80108FFCCategory0x5D(void) {
    ForwardToMaybeSafeCallFn80108FFCCategory0x5D();
}

/**
 * @note Address: 0x800CB990
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Target of game/ForwardTwoValues12.c's OpForwardTwoValues12: same
 * ignore-args-and-tail-call shape as ForwardZeroArgToMaybeSafeCallFn80108FFCCategory0x5D above, target
 * ForwardToMaybeSafeCallFn80108FFCCategory0x5B.
 */
void ForwardZeroArgToMaybeSafeCallFn80108FFCCategory0x5B(void) {
    ForwardToMaybeSafeCallFn80108FFCCategory0x5B();
}

/**
 * @note Address: 0x800CB9B0
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Target of game/ForwardTwoValues11.c's OpForwardTwoValues11: same
 * shape, target ForwardToMaybeSafeCallFn801090E0Category0x1.
 */
void ForwardZeroArgToMaybeSafeCallFn801090E0Category0x1(void) {
    ForwardToMaybeSafeCallFn801090E0Category0x1();
}

/**
 * @note Address: 0x800CB9D0
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Target of game/ForwardTwoValues10.c's OpForwardTwoValues10: same
 * shape, target ForwardToMaybeSafeCallFn801090E0Category0x80.
 */
void ForwardZeroArgToMaybeSafeCallFn801090E0Category0x80(void) {
    ForwardToMaybeSafeCallFn801090E0Category0x80();
}

/**
 * @note Address: 0x800CB9F0
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Target of game/ForwardTwoValues9.c's OpForwardTwoValues9: same
 * shape, target ForwardToMaybeSafeCallFn80108FFCCategory0x83.
 */
void ForwardZeroArgToMaybeSafeCallFn80108FFCCategory0x83(void) {
    ForwardToMaybeSafeCallFn80108FFCCategory0x83();
}

/**
 * @note Address: 0x800CBA10
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Target of game/ForwardTwoValues8.c's OpForwardTwoValues8: same
 * shape, target ForwardToMaybeSafeCallFn80108FFCCategory0xA.
 */
void ForwardZeroArgToMaybeSafeCallFn80108FFCCategory0xA(void) {
    ForwardToMaybeSafeCallFn80108FFCCategory0xA();
}

/**
 * @note Address: 0x800CBA30
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Target of game/ForwardTwoValues7.c's OpForwardTwoValues7: same
 * shape, target ForwardToMaybeSafeCallFn80108FFCCategory0x7.
 */
void ForwardZeroArgToMaybeSafeCallFn80108FFCCategory0x7(void) {
    ForwardToMaybeSafeCallFn80108FFCCategory0x7();
}

/**
 * @note Address: 0x800CBA50
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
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
