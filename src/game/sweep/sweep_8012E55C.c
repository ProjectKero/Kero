#include <dolphin/types.h>
#include <dolphin/dvd.h>

/* Auto-integrated by tools/m2c_sweep.py: byte-exact match confirmed by
 * objdiff against the retail DOL. Real name/caller still unconfirmed -
 * treat "fn_" as a placeholder. Retyped `arg0` from the original m2c
 * guess (`u32 arg0`) to `DVDCommandBlock *block` once DVDCancel's real
 * signature was confirmed (see dolphin/dvd/dvd_7.c) - the `arg0 != 0`
 * check is a real NULL-pointer guard, and a bare 32-bit value vs a
 * pointer compile identically here (both are one register, no
 * conversion), so this doesn't change the byte-exact match. */

s32 fn_8012E55C(DVDCommandBlock *block) {
    if (block != NULL) {
        return DVDCancel(block);
    }
    return 0;
}
