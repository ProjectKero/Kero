/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

/* Real signature fix (was a K&R-style `void fn_801375C0(void)` that
 * silently dropped its own real argument, papered over only because
 * MWCC's register liveness happened to carry `seed` through in r3
 * untouched to the first call - the exact class of bug this project's
 * standing no-K&R rule exists to catch). Called once from MainLoop.c with
 * a hardcoded literal seed (0x12B9B0A1) to seed the game's real MT19937
 * PRNG (see game/MTRandom.c) - `fn_801375E4` is a separate, unrelated
 * subsystem init not yet investigated. */
void MaybeSeedRandomState(u32 seed) {
    extern void MTSeed(u32 seed);
    extern void fn_801375E4(void);

    MTSeed(seed);

    fn_801375E4();
}

