/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_80115710.h"

/* fn_801155C0 (0x801155C0, size 0x150) is still undecompiled but reads
 * its own incoming r3 argument immediately (`clrlwi r0,r3,0x18`, a byte
 * mask) - the same "channelIdx" shape as fn_80115710 below. Both thunks
 * in this file forward their own real argument through unchanged; m2c's
 * own 0-arg rendering (unable to see across the `bl`) dropped it, the
 * same class of bug already fixed project-wide for this kind of thunk. */
extern void fn_801155C0(s32 channelIdx);

void ForwardToFn801155C0(s32 channelIdx) {
    fn_801155C0(channelIdx);
}

void ForwardToFn80115710(s32 channelIdx) {
    fn_80115710(channelIdx);
}

