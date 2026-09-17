/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

/* INVESTIGATED, not graduated (2026-09 sweep-depth pass): tests bit
 * 0x1D (value 0x20000000) of arg0[4] and returns the INVERTED result
 * (i.e. "is that flag bit clear"). Sole real bl caller: 0x800B79E4,
 * inside QueryCollisionTreeRange (0x32C bytes, still undecompiled). Possibly
 * related to sibling fn_800B7C14 (sweep_800B7C14.c, a box-corner
 * computation) given the close address proximity, but their sole
 * callers differ (QueryCollisionTreeRange vs UpdateGroundProbeMovementState) - not confirmed as the
 * same struct. */
BOOL fn_800B7B3C(u32 *arg0) {
    return (((u32) arg0[4] >> 0x1DU) & 1) ^ 1;
}

