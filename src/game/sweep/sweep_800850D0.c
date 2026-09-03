/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
/* INVESTIGATED, not graduated (2026-09 address-taken-scan pass): a
 * generic comparator (subtract the s32 field at index 3 / offset +0xC),
 * never `bl`-called - found via a whole-.text `lis`/`addi` pair scan
 * (see tools/elfutil.py's find_address_taken_refs). Real reference site
 * 0x80085060-0x8008506C: this function's address (r6), an array base
 * (r3 = another table's own +4 field), a per-element field byte (r4),
 * and a size of 0x24 (r5) are all passed to `bl fn_800FBF40` (same
 * still-undecompiled sort/search helper sibling comparator fn_8003F12C
 * (sweep_8003F12C.c) also feeds - see that file's own comment for the
 * full writeup and next-step suggestion). */
#include <dolphin/types.h>
#include "m2c_macros.h"

s32 fn_800850D0(s32 *arg0, s32 *arg1) {

    return arg0[3] - arg1[3];

}

