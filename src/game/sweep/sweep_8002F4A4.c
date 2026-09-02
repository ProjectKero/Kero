/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void Thunk_8002F4A4(s32 arg0) {
    /* MaybeReleasePoolNode's confirmed minimal real signature
     * (game/ReleasePoolNode.c) is (s32 unused, void *node) - only
     * param 2 is ever read. This call site's own compiled bytes set
     * up all 3 registers (verified byte-exact by objdiff at
     * integration time) with `arg0` landing in r4 - the real `node`
     * argument - while param 1 and param 3 (g_actorManager itself) are
     * as dead here as they are inside the callee. Real historical
     * prototype mismatch, not a bug - see ReleaseActorPoolNode.c for
     * the same pattern with full detail. */
    M2C_UNK MaybeReleasePoolNode(s32, s32, void *);              /* extern */

    extern void *g_actorManager;

    MaybeReleasePoolNode(M2C_FIELD(g_actorManager, s32 *, 0x48), arg0, g_actorManager);

}

