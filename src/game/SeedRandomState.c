#include <dolphin/types.h>
#include "game/fn_801375E4.h"
#include "game/MTRandom.h"

/**
 * @note Address: 0x801375C0
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Real signature fix (was a K&R-style `void fn_801375C0(void)` that
 * silently dropped its own real argument, papered over only because
 * MWCC's register liveness happened to carry `seed` through in r3
 * untouched to the first call - the exact class of bug this project's
 * standing no-K&R rule exists to catch). Called once from MainLoop.c with
 * a hardcoded literal seed (0x12B9B0A1) to seed the game's real MT19937
 * PRNG (see game/MTRandom.c) - `fn_801375E4` is a separate, unrelated
 * subsystem init not yet investigated. True 100%. Graduated out of the
 * sweep pile.
 */
void SeedRandomState(u32 seed) {

    MTSeed(seed);

    fn_801375E4();
}
