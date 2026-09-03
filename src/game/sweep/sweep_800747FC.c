/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void fn_800747FC(void *arg0) {
    M2C_UNK MaybeSetActorExtraDataShortField0x1C(s32);                           /* static */

    extern s32 lbl_8029C0EC;

    void *temp_r31;



    temp_r31 = M2C_FIELD(arg0, void **, 0x74);

    MaybeSetActorExtraDataShortField0x1C(lbl_8029C0EC);

    M2C_FIELD(temp_r31, u8 *, 0x26) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x26) | 2);

}

void Thunk_80074838(s32 arg0) {
    M2C_UNK MaybeSetActorExtraDataShortField0x1C(s32, s32);                      /* static */

    extern s32 lbl_8029C0EC;

    MaybeSetActorExtraDataShortField0x1C(lbl_8029C0EC, arg0);

}

void fn_80074860(void *arg0) {
    extern s32 lbl_8029C0E8;
    
    extern void *lbl_8029C0EC;

    lbl_8029C0EC = arg0;

    lbl_8029C0E8 = M2C_FIELD(arg0, s32 *, 0x74);

    M2C_FIELD(arg0, s32 *, 0x10) = (s32) (M2C_FIELD(arg0, s32 *, 0x10) | 0x40);

}

