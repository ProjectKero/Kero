/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

/* INVESTIGATED, not graduated (2026-09 sweep-depth pass): fn_800BC158
 * sets indices [0,1,2] and fn_800BC148 sets indices [3,4,5] of the SAME
 * s16[6] struct - together they populate two adjacent s16-triples
 * (offsets 0x0/0x2/0x4 and 0x6/0x8/0xA) in one 0xC-byte region. This is
 * an EXTREMELY widely-used pair: 13 bl callers each, scattered from
 * very early boot code (0x80008C5C) through totally unrelated
 * subsystems (0x80029D6C, 0x80043A74, 0x800451D4, 0x80082840,
 * 0x80084370, sound-engine code) - every single caller is itself
 * still undecompiled, so no independently-landed name to borrow.
 * Checked 2 actual call sites via disasm for a semantic hint:
 *  - 0x80008ce8/0x80008cfc (boot code): fn_800BC158(dest, 0xe0, 0xc4, 1)
 *    then fn_800BC148(dest, 0xde, 0xc4, 1) - i.e. (224,196,1) then
 *    (222,196,1): 2 near-identical points differing only by 2 units on
 *    the first axis, consistent with e.g. a 2px drop-shadow offset for
 *    on-screen text/icon rendering, OR 2 corners of a tiny box.
 *  - 0x80029e1c/0x80029e30 (unrelated subsystem): BOTH calls pass the
 *    IDENTICAL 3-tuple (192, a computed "(480 - width*count)/2"
 *    horizontal-centering value, 1) - i.e. here the 2 halves of the
 *    struct end up EQUAL, more consistent with "position" being
 *    initialized to match a "target"/"anchor" (a common "no pending
 *    movement yet" init pattern) than with 2 independent geometric
 *    corners.
 * These 2 data points don't agree on a single semantic role (adjacent-
 * but-different vs deliberately-identical), so this remains a generic,
 * reusable "set 2 adjacent s16 triples" utility on some small struct
 * embedded at varying offsets inside many different parent objects (the
 * base pointer `arg0` is freshly loaded from a different field per
 * caller - e.g. +0x24 in one case, +0x708 in another - confirming the
 * struct itself is reused broadly, not owned by one subsystem). Not
 * confidently nameable without decompiling at least one caller in full;
 * flagging for the next investigator rather than forcing a name. */
void fn_800BC148(s16 *arg0, s16 arg1, s16 arg2, s16 arg3) {

    arg0[3] = arg1;

    arg0[4] = arg2;

    arg0[5] = arg3;

}

void fn_800BC158(s16 *arg0, s16 arg1, s16 arg2, s16 arg3) {

    arg0[0] = arg1;

    arg0[1] = arg2;

    arg0[2] = arg3;

}

