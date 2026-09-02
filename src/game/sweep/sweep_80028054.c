/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"
#include <game/ActorEventRecord.h>

void fn_80028054(void *arg0, void *arg1) {

    M2C_FIELD(arg0, s32 *, 0x34) = (s32) M2C_FIELD(arg1, s32 *, 4);

    M2C_FIELD(arg0, f32 *, 0x54) = (f32) M2C_FIELD(arg1, f32 *, 8);

    M2C_FIELD(arg0, f32 *, 0x58) = (f32) M2C_FIELD(arg1, f32 *, 0xC);

    M2C_FIELD(arg0, f32 *, 0x50) = (f32) M2C_FIELD(arg1, f32 *, 0x10);

    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) M2C_FIELD(arg1, f32 *, 0x14);

    M2C_FIELD(arg0, f32 *, 0x5C) = (f32) M2C_FIELD(arg1, f32 *, 0x18);

    M2C_FIELD(arg0, f32 *, 0x64) = (f32) M2C_FIELD(arg1, f32 *, 0x1C);

    M2C_FIELD(arg0, f32 *, 0x68) = (f32) M2C_FIELD(arg1, f32 *, 0x20);

    M2C_FIELD(arg0, f32 *, 0x70) = (f32) M2C_FIELD(arg1, f32 *, 0x24);

    M2C_FIELD(arg0, f32 *, 0xE0) = (f32) M2C_FIELD(arg1, f32 *, 0x28);

    M2C_FIELD(arg0, f32 *, 0xE4) = (f32) M2C_FIELD(arg1, f32 *, 0x2C);

    M2C_FIELD(arg0, f32 *, 0xE8) = (f32) M2C_FIELD(arg1, f32 *, 0x30);

    M2C_FIELD(arg0, f32 *, 0xEC) = (f32) M2C_FIELD(arg1, f32 *, 0x34);

    M2C_FIELD(arg0, f32 *, 0x100) = (f32) M2C_FIELD(arg1, f32 *, 0x38);

    M2C_FIELD(arg0, f32 *, 0x104) = (f32) M2C_FIELD(arg1, f32 *, 0x3C);

    M2C_FIELD(arg0, f32 *, 0x108) = (f32) M2C_FIELD(arg1, f32 *, 0x40);

    M2C_FIELD(arg0, f32 *, 0x10C) = (f32) M2C_FIELD(arg1, f32 *, 0x44);

    M2C_FIELD(arg0, s16 *, 0xA) = (s16) M2C_FIELD(arg1, s32 *, 0x48);

}

void MaybeForwardFloatToIntCast(ActorEventRecord *dest, s32 *list) {
    dest->result = (s32) *(f32 *) &list[-1];
}

