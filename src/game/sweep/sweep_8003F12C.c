/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
/* INVESTIGATED, not graduated (2026-09 address-taken-scan pass): a
 * generic 2-element comparator (subtract first s32 field), never
 * `bl`-called - found via a whole-.text `lis`/`addi` pair scan for this
 * function's own address (see tools/elfutil.py's new
 * find_address_taken_refs; the pair here is non-adjacent, split by an
 * unrelated `li r5,0x14` scheduled between them). Real reference site
 * 0x8003F100-0x8003F108: this function's address (r6), an array base
 * `arg28+0x98` (r3), and a count/size of 0x14 (r5) are all passed to
 * `bl fn_800FBF40` (.text:0x800FBF40, size 0x170, still undecompiled) -
 * a generic array-sort-or-search helper taking a comparator, NOT the
 * already-landed game/BinarySearch.c (a different function at
 * 0x8011D228). Same fn_800FBF40 helper also confirmed called by sibling
 * comparator fn_800850D0 (sweep_800850D0.c) - see that file's own
 * comment. Worth a focused future pass: decompiling fn_800FBF40 would
 * likely name this whole small comparator family. */
#include <dolphin/types.h>
#include "m2c_macros.h"

s32 fn_8003F12C(s32 *arg0, s32 *arg1) {

    return *arg0 - *arg1;

}

