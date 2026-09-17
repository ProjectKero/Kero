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
 * `bl qsort` - a generic array-sort helper taking a comparator,
 * NOT the already-landed game/BinarySearch.c (a different function at
 * 0x8011D228). fn_800FBF40 is the real MSL runtime qsort() (a heapsort,
 * see src/MSL/qsort.c - true 100%), confirming this function's exact
 * signature: `s32(*)(s32,s32)` taking two raw element addresses. Same
 * qsort() helper also confirmed called by sibling comparator
 * CompareLevelTransitionParamRecords (sweep_800850D0.c). */
#include <dolphin/types.h>
#include "m2c_macros.h"

s32 fn_8003F12C(s32 *arg0, s32 *arg1) {

    return *arg0 - *arg1;

}

