#include <dolphin/types.h>
#include "game/MaybeGetConfigField0x30.h"
#include "game/CardWorkerJobs.h"

extern u8 g_saveDataBuffer[0x418];

/**
 * @note Address: 0x8009D238
 * @note Size: 0xFC
 *
 * First-time init of a state block (arg0+0x2 guard byte) - byte-for-byte
 * the same shape as the already-landed game/InitConfigDependentState.c
 * (same guard byte, same +0x68/+0x69/+0x6A/+0x6B/+0x6E/+0x70 flag resets,
 * same "if +0x6C set, call MaybeSubmitCardUnmountJob(0)" arm), but clears a different
 * bitmask of +0x4 (0xFFF0FFC0 here vs InitConfigDependentState's
 * 0xFFF0FFFF), zeros a s32 +0x78 field instead of a s16 +0x72 field, and
 * additionally zeros a s16 +0x18 field inside each of g_saveDataBuffer's
 * 4 save-slot records (+0x18/+0x118/+0x218/+0x318). Afterward, if +0x6C
 * is still set, reads MaybeGetConfigField0x30() and either clears +0x6C
 * (result in [-1,1)) or calls MaybeSubmitCardUnmountJob(0) again (result outside that
 * range, or == -3) - result == -1 does neither; same shared logic as
 * InitConfigDependentState.c. Returns -1 if +0x6C is set, else 1 (2 in
 * InitConfigDependentState.c - the only other behavioral difference).
 * Real struct/field names and function name unconfirmed; no caller
 * found yet.
 *
 * TRUE 100% - reused InitConfigDependentState.c's own already-confirmed
 * fix for m2c's `result < -1` branch (m2c's naive `!= -3 goto`
 * translation compiles to the wrong sense; `== -3 goto block_10; goto
 * block_11;` reproduces retail's real branch).
 */
s32 fn_8009D238(void *arg0) {
    s32 temp_r3;
    s32 var_r3;

    if (*(u8 *) ((u8 *) arg0 + 2) == 0) {
        *(s32 *) ((u8 *) arg0 + 4) &= 0xFFF0FFC0;
        *(s8 *) ((u8 *) arg0 + 0x6B) = 0;
        *(s8 *) ((u8 *) arg0 + 0x69) = 0;
        *(s8 *) ((u8 *) arg0 + 0x68) = 0;
        *(s16 *) (g_saveDataBuffer + 0x318) = 0;
        *(s16 *) (g_saveDataBuffer + 0x218) = 0;
        *(s16 *) (g_saveDataBuffer + 0x118) = 0;
        *(s16 *) (g_saveDataBuffer + 0x18) = 0;
        *(s8 *) ((u8 *) arg0 + 3) = 0;
        *(s8 *) ((u8 *) arg0 + 0x6A) = 1;
        *(s8 *) ((u8 *) arg0 + 0x6E) = 1;
        *(s8 *) ((u8 *) arg0 + 0x70) = 0;
        *(s32 *) ((u8 *) arg0 + 0x78) = 0;
        if (*(u8 *) ((u8 *) arg0 + 0x6C) != 0) {
            MaybeSubmitCardUnmountJob(0);
        }
        *(u8 *) ((u8 *) arg0 + 2) = 1;
    }
    if (*(u8 *) ((u8 *) arg0 + 0x6C) != 0) {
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
                *(u8 *) ((u8 *) arg0 + 0x6C) = 0;
            } else {
block_11:
                MaybeSubmitCardUnmountJob(0);
            }
        }
    }
    var_r3 = 1;
    if (*(u8 *) ((u8 *) arg0 + 0x6C) != 0) {
        var_r3 = -1;
    }
    return var_r3;
}
