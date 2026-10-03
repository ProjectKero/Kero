/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
/* INVESTIGATED, not graduated (2026-09 address-taken-scan pass): a
 * trivial `return 0` no-op stub, never `bl`-called - found instead via a
 * whole-.text `lis`/`addi` (non-adjacent, MWCC scheduled 2 independent
 * instructions between them) pair scan for this function's own address
 * (see tools/elfutil.py's new find_address_taken_refs). Real reference
 * site 0x80039FAC/0x80039FB0, inside a function that `bl 0x800B19FC`
 * (AllocActor, game/ActorTree.c) allocates an actor with just before -
 * this function's address is stored directly into the new actor's own
 * +0x78 field right after allocation, i.e. it's a default/no-op
 * CALLBACK FIELD INITIALIZER on a freshly-allocated actor (some
 * per-actor function-pointer slot, defaulted to "do nothing" for this
 * particular actor type). The allocating function is now decompiled -
 * see game/SpawnMeshParticleBurstActor.c - but the +0x78 callback's
 * real role (update hook? event hook?) is still unconfirmed, so this
 * stays un-graduated. */
#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/SuppressShapeDraw.h"

BOOL SuppressShapeDraw(Actor *node, void *item) {

    return 0;

}

