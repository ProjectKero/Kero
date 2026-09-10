/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

/* INVESTIGATED, not graduated (2026-09 sweep-depth pass): reads element
 * field +0x84 (arg0[33]) of the same 2-element, 0x110-stride array as
 * sibling fn_800E500C (sweep_800E500C.c, field +0x88) and the already-
 * landed game/GetArrayField0xB8.c (field +0xB8) - all 3 index the same
 * lbl_8026B000 array via the same real "acquire" function __CARDGetControlBlock.
 * By far the widest-used of this cluster (14 real bl callers, all
 * within 0x800E38xx-0x800E91xx). See sweep_800E500C.c's own comment
 * (and dolphin/card/CARDBios_800E3704.c, the now-landed real acquire
 * function) for the full writeup. */
s32 fn_800E5410(s32 *arg0) {

    return arg0[33];

}

