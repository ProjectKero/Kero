/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/sweep_80060BAC.h"

void fn_80060BAC(void *arg0, s32 arg1) {
    struct _struct_lbl_8016B398_0x8 {
    
        /* 0x0 */ s16 unk0;                             /* inferred */
    
        /* 0x2 */ char pad2[6];                         /* maybe part of unk0[4]? */
    
    };                                                  /* size = 0x8 */
    
    
    
    M2C_UNK MaybeSetActorExtraDataShortField0x1C(s32, s16, struct _struct_lbl_8016B398_0x8 (*)[], void *); /* extern */
    
    static struct _struct_lbl_8016B398_0x8 lbl_8016B398[2]; /* unable to generate initializer: non-zero padding */

    void *temp_r6;



    temp_r6 = M2C_FIELD(arg0, void **, 0x74);

    M2C_FIELD(temp_r6, u8 *, 0x28) = arg1;

    MaybeSetActorExtraDataShortField0x1C(M2C_FIELD(temp_r6, s32 *, 0x40), lbl_8016B398[M2C_FIELD(temp_r6, u8 *, 0x28)].unk0, (struct _struct_lbl_8016B398_0x8 (*)[]) lbl_8016B398, temp_r6);

}

