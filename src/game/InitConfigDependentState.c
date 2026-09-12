#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/MaybeGetConfigField0x30.h"
#include "game/CardWorkerJobs.h"

/**
 * @note Address: 0x8009EE6C
 * @note Size: 0xDC
 *
 * TRUE 100%. First-time init of a state block (arg0+0x2 guard byte):
 * resets several flag/counter bytes and clears bits 16..19 of arg0+0x4,
 * then (if arg0+0x6C is set) calls MaybeSubmitCardUnmountJob(0). Afterward, if
 * arg0+0x6C is still set, reads MaybeGetConfigField0x30() and either
 * clears arg0+0x6C (result in [-1,1)) or calls MaybeSubmitCardUnmountJob(0) again
 * (result outside that range, or == -3) - result == -1 does neither.
 * Returns -1 if arg0+0x6C is set, else 2.
 *
 * m2c's own `if (temp_r3 != -3) goto block_11; goto block_10;`
 * translation of the `result < -1` branch compiled to the WRONG
 * comparison sense (a real, not cosmetic, difference - confirmed via
 * raw_bytes_match) versus retail; swapping to the logically-equivalent
 * `if (temp_r3 == -3) goto block_10; goto block_11;` (test the case
 * that actually falls through, not the one that jumps) reproduces
 * retail's real branch exactly. Real struct/field names and the real
 * meaning of MaybeGetConfigField0x30's return-value bands unconfirmed;
 * no caller found yet.
 */
s32 InitConfigDependentState(void *arg0) {
    s32 temp_r3;
    s32 var_r3;

    if ((u8) M2C_FIELD(arg0, u8 *, 2) == 0) {
        M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) & 0xFFF0FFFF);
        M2C_FIELD(arg0, s8 *, 0x6B) = 0;
        M2C_FIELD(arg0, s8 *, 0x69) = 0;
        M2C_FIELD(arg0, s8 *, 0x68) = 0;
        M2C_FIELD(arg0, s8 *, 3) = 0;
        M2C_FIELD(arg0, s8 *, 0x6A) = 1;
        M2C_FIELD(arg0, s8 *, 0x6E) = 1;
        M2C_FIELD(arg0, s8 *, 0x70) = 0;
        M2C_FIELD(arg0, s16 *, 0x72) = 0;
        if ((u8) M2C_FIELD(arg0, u8 *, 0x6C) != 0) {
            MaybeSubmitCardUnmountJob(0);
        }
        M2C_FIELD(arg0, u8 *, 2) = 1U;
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 0x6C) != 0) {
        temp_r3 = MaybeGetConfigField0x30();
        if (temp_r3 != -1) {
            if (temp_r3 < -1) {
                if (temp_r3 == -3) {
                    goto block_10;
                }
                goto block_11;
            }
            if (temp_r3 < 1) {
block_10:
                M2C_FIELD(arg0, u8 *, 0x6C) = 0U;
            } else {
block_11:
                MaybeSubmitCardUnmountJob(0);
            }
        }
    }
    var_r3 = 2;
    if ((u8) M2C_FIELD(arg0, u8 *, 0x6C) != 0) {
        var_r3 = -1;
    }
    return var_r3;
}
