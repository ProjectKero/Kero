#include <dolphin/types.h>
#include "game/SoundRandom.h"

/**
 * @note Address: 0x8011D180
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * A small multiplicative-congruential pseudo-random generator, private to
 * the sound engine and entirely separate from the game's main MTRandom
 * generator (see game/MTRandom.c) - different state variable, different
 * algorithm (a classic multiply-only LCG here vs a bundled MT19937 there),
 * no code sharing between the two at all.
 *
 * Confirmed via disasm of its 5 real bl callers (all still-undecompiled
 * sound-engine functions in the 0x8010C000-0x80111000 SlotRecord/Ramp
 * range - fn_8010CFB8, fn_8010D378, fn_8010E720 (twice), fn_801101C0):
 * every call site immediately does `(u32) SoundRandom() % range` (a
 * divwu/mullw/sub modulo sequence right after the `bl`), i.e. this is used
 * exactly like a library `rand() % n` call - strong, direct confirmation
 * this is a PRNG rather than some other kind of accumulator, independent
 * of naming the exact field it randomizes.
 *
 * The state global (formerly lbl_8029BF68) lives in .sdata with an initial
 * value of 1 (not .sbss/zero-initialized) and is never written anywhere
 * else in the project (no separate seed-setter was found via project-wide
 * SDA-ref scan) - the sound engine's random sequence is always the same
 * fixed sequence starting from seed 1, unlike MTRandom which does get
 * explicitly reseeded (see game/MainLoop.c's MTSeed call).
 *
 * The state global itself is left as an extern to its original lbl_ name
 * (rather than redefined as a local static) since this project's .sdata
 * is a retail-address passthrough - redefining it as a fresh local would
 * risk the compiler placing it at a different small-data offset than the
 * r13-relative addressing baked into this function's own byte-exact
 * instructions expects.
 */
u16 SoundRandom(void) {
    extern u32 lbl_8029BF68;

    lbl_8029BF68 *= 0xA8351D63;
    return (u16) (lbl_8029BF68 >> 6U);
}
