/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
/* INVESTIGATED, not graduated (2026-09 address-taken-scan pass): sets 2
 * global flags, never `bl`-called - found via a whole-.text `lis`/`addi`
 * pair scan for this function's own address (see tools/elfutil.py's
 * find_address_taken_refs; the pair here is non-adjacent, split by 2
 * unrelated instructions). Real reference site 0x8011EF54/0x8011EF78:
 * this function's address is one of SEVERAL pointer-ish values
 * (alongside what look like 2 more code addresses and at least one
 * data/string address) written into consecutive fields (+0xC through
 * +0x20+) of a struct at r10 - i.e. this is itself an entry being
 * populated into a per-index descriptor/phase table, structurally
 * similar to the 13-entry callback table investigated in
 * sweep_8009AA3C.c's own comment (a distinct table/address range
 * though - not confirmed as the same one). Not graduated: the
 * surrounding table-building function and every other field being
 * written alongside this one are still undecompiled. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void fn_8011EDB4(void) {
    extern s32 lbl_8029C718;
    
    extern s32 lbl_8029C728;

    lbl_8029C728 = 1;

    lbl_8029C718 = 1;

}

