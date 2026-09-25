/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/sweep_800B7C14.h"

/* INVESTIGATED, not graduated (2026-09 sweep-depth pass): a genuine
 * "min/max box corner from center+asymmetric-radii+uniform-margin"
 * computation - arg0[14]/[15]/[16] act as a shared 3-float "center"
 * used in BOTH output triples, arg0[8]/[9]/[10] as one offset triple
 * (subtracted, with farg0 subtracted again - the "min" corner) and
 * arg0[11]/[12]/[13] as a second offset triple (added, with farg0 added
 * - the "max" corner): arg1[0..2] = center - offsetA - farg0, arg1[3..5]
 * = center + offsetB + farg0. This is NOT game/BuildAabbCorners.c (that
 * one takes an already-split minVec/maxVec pair and writes all 8 box
 * corners; this one derives just ONE (min,max) pair from a
 * center+asymmetric-radii encoding, with farg0 reading as a uniform
 * margin/inflation term). Only 1 real bl caller found (0x800140E0,
 * inside UpdateGroundProbeMovementState, a large 0xAE4-byte still-undecompiled function),
 * not enough on its own to name the source struct's real fields.
 * Possibly related to sibling fn_800B7B3C (sweep_800B7B3C.c, a bit-29
 * flag test) given the close address proximity (both 0x800B7xxx) and
 * arg0 shape (word-array in both), but their sole callers
 * (UpdateGroundProbeMovementState/QueryCollisionTreeRange) are different functions - not confirmed
 * as the same struct.
 *
 * CONFIRMED 2026-09 (follow-up pass, via disasm of the real call site
 * 0x800140E0 inside UpdateGroundProbeMovementState): `farg0` (the "uniform margin" arg) is
 * NOT computed per-call - it's loaded straight from a fixed global
 * float constant, lbl_8029CAE4 (`lfs f1, lbl_8029CAE4@sda21(r0)`),
 * itself read from a nested struct 2 pointer-hops off g_actorManager
 * (`g_actorManager->+0x2C->+0x8`, both null-checked before the call).
 * `arg0` = r29 at the call site (some per-actor/collision struct kept
 * live across a large chunk of UpdateGroundProbeMovementState, not yet identified), `arg1`
 * = a plain stack scratch buffer (`r1+0x78`, 6 floats). Reinforces the
 * "uniform margin/inflation constant" reading over any per-object
 * radius - this really is a fixed-size AABB-inflate operation, not a
 * per-shape margin. */
void fn_800B7C14(f32 *arg0, f32 *arg1, f32 farg0) {

    arg1[0] = (f32) ((arg0[14] + arg0[8]) - farg0);

    arg1[1] = (f32) ((arg0[15] + arg0[9]) - farg0);

    arg1[2] = (f32) ((arg0[16] + arg0[10]) - farg0);

    arg1[3] = (f32) (farg0 + (arg0[14] + arg0[11]));

    arg1[4] = (f32) (farg0 + (arg0[15] + arg0[12]));

    arg1[5] = (f32) (farg0 + (arg0[16] + arg0[13]));

}

