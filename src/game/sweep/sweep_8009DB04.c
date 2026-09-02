/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

s32 Thunk_8009DB04(void) {
    s32 fn_8008ADFC(s32);                               /* static */

    extern void *lbl_8029C168;

    return fn_8008ADFC(M2C_FIELD(lbl_8029C168, s32 *, 0x1C));

}

void fn_8009DB2C(s32 arg0) {
    M2C_UNK fn_8008AE08(s32, f32);                      /* static */
    
    M2C_UNK fn_8008AE10(s32, f32);                      /* static */
    
    M2C_UNK fn_8008AE18(s32, M2C_UNK);                  /* static */
    
    M2C_UNK fn_8008AE20(s32, M2C_UNK);                  /* static */
    
    M2C_UNK fn_8008AE28(s32, M2C_UNK);                  /* static */
    
    M2C_UNK MaybeSetSoundSourceParams(s32, f32, f32);   /* static */
    
    M2C_UNK fn_8008AE90(s32, s32);                      /* static */
    
    extern void *lbl_8029C168;
    
    extern f32 lbl_8029EB28;
    
    extern f32 lbl_8029EB2C;
    
    extern f32 lbl_8029EB30;
    
    extern f32 lbl_8029EB34;

    void *temp_r31;



    temp_r31 = lbl_8029C168;

    fn_8008AE90(M2C_FIELD(temp_r31, s32 *, 0x1C), arg0);

    MaybeSetSoundSourceParams(M2C_FIELD(temp_r31, s32 *, 0x1C), lbl_8029EB28, lbl_8029EB2C);

    fn_8008AE28(M2C_FIELD(temp_r31, s32 *, 0x1C), 0);

    fn_8008AE20(M2C_FIELD(temp_r31, s32 *, 0x1C), 0xA);

    fn_8008AE18(M2C_FIELD(temp_r31, s32 *, 0x1C), 0xC800);

    fn_8008AE10(M2C_FIELD(temp_r31, s32 *, 0x1C), lbl_8029EB30);

    fn_8008AE08(M2C_FIELD(temp_r31, s32 *, 0x1C), lbl_8029EB34);

}

