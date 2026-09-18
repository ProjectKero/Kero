/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

/* Extern-sweep note (ground-truth disasm at 0x8010A6E8/0x8011DE88/
 * 0x80118284): real args are (u8 index, void *param) - matches the caller's
 * own local extern in dsp/fn_8011A770.c exactly. The wrapper itself does no
 * register setup (transparent forward to fn_8011DE88), which in turn only
 * reads r3 (index, used for a table-stride lookup) and forwards r4 (param)
 * unread into fn_80118284, whose own body is pure integer/BOOL logic
 * (`li r3,0`/`li r3,1`, no float instructions at all) - so the REAL return
 * type is s32/BOOL, not f32 as currently declared both here and at the
 * caller. Left as-is for now: at all 3 real call sites in fn_8011A770.c the
 * return value is provably dead (retail never reads r3 or f1 after the
 * `bl`), so the f32-vs-s32 mismatch costs zero bytes today - fixing it
 * properly means also decompiling fn_8011DE88/fn_8011DEBC/fn_80118284/
 * fn_8011832C (still unclaimed auto-blob, same cluster) and reworking
 * fn_8011A770.c's var_f1 bit-reinterpret pattern, out of scope for a
 * signature-only pass. */
void ForwardToFn8011DE88(void) {
    M2C_UNK fn_8011DE88();                              /* static */

    fn_8011DE88();

}

void ForwardToFn8011DEBC(void) {
    M2C_UNK fn_8011DEBC();                              /* static */

    fn_8011DEBC();

}

