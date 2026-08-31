/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void *fn_80141FA0(void *arg0, f32 farg0, f32 farg1) {
    M2C_UNK fn_80140570();                              /* static */
    
    M2C_UNK fn_801408F4(f32 *, f32 *, f32);             /* static */

    f32 sp14;

    f32 sp10;

    f32 spC;

    f32 sp8;



    fn_80140570();

    fn_801408F4(&sp14, &sp10, farg0);

    fn_801408F4(&spC, &sp8, farg1);

    M2C_FIELD(arg0, f32 *, 0) = sp8;

    M2C_FIELD(arg0, f32 *, 8) = (f32) -spC;

    M2C_FIELD(arg0, f32 *, 0x10) = (f32) (sp14 * spC);

    M2C_FIELD(arg0, f32 *, 0x14) = sp10;

    M2C_FIELD(arg0, f32 *, 0x18) = (f32) (sp14 * sp8);

    M2C_FIELD(arg0, f32 *, 0x20) = (f32) (sp10 * spC);

    M2C_FIELD(arg0, f32 *, 0x24) = (f32) -sp14;

    M2C_FIELD(arg0, f32 *, 0x28) = (f32) (sp10 * sp8);

    return arg0;

}

void *fn_80142080(void *arg0, f32 farg0) {
    M2C_UNK fn_80140570();                              /* static */
    
    M2C_UNK fn_801408F4(f32 *, f32 *, f32);             /* static */

    f32 spC;

    f32 sp8;



    fn_80140570();

    fn_801408F4(&spC, &sp8, farg0);

    M2C_FIELD(arg0, f32 *, 0) = sp8;

    M2C_FIELD(arg0, f32 *, 4) = spC;

    M2C_FIELD(arg0, f32 *, 0x10) = (f32) -spC;

    M2C_FIELD(arg0, f32 *, 0x14) = sp8;

    return arg0;

}

void *fn_801420F8(void *arg0, f32 farg0) {
    M2C_UNK fn_80140570();                              /* static */
    
    M2C_UNK fn_801408F4(f32 *, f32 *, f32);             /* static */

    f32 spC;

    f32 sp8;



    fn_80140570();

    fn_801408F4(&spC, &sp8, farg0);

    M2C_FIELD(arg0, f32 *, 0) = sp8;

    M2C_FIELD(arg0, f32 *, 8) = (f32) -spC;

    M2C_FIELD(arg0, f32 *, 0x20) = spC;

    M2C_FIELD(arg0, f32 *, 0x28) = sp8;

    return arg0;

}

void *fn_80142170(void *arg0, f32 farg0) {
    M2C_UNK fn_80140570();                              /* static */
    
    M2C_UNK fn_801408F4(f32 *, f32 *, f32);             /* static */

    f32 spC;

    f32 sp8;



    fn_80140570();

    fn_801408F4(&spC, &sp8, farg0);

    M2C_FIELD(arg0, f32 *, 0x14) = sp8;

    M2C_FIELD(arg0, f32 *, 0x18) = spC;

    M2C_FIELD(arg0, f32 *, 0x24) = (f32) -spC;

    M2C_FIELD(arg0, f32 *, 0x28) = sp8;

    return arg0;

}

