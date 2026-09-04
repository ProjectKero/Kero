#include <dolphin/types.h>
#include "m2c_macros.h"

/**
 * @note Address: 0x8007C0A4
 * @note Size: 0x50
 *
 * TRUE 100% - confirmed via raw_bytes_match (objdiff-cli's side-by-side
 * display shows 3 branch-offset "mismatches" that are display artifacts
 * only, since this .o isn't linked yet). If arg0+0x68 is non-zero AND
 * arg0+0x6C (a flag byte) is 0, clears arg0+0x68 and calls
 * CloseStreamBufferSlot(arg0+0) (still undecompiled), returning 1; otherwise
 * returns 0 without side effects. Real struct/field names unconfirmed,
 * no caller found yet.
 */
M2C_UNK CloseStreamBufferSlot(s32);                           /* extern */

s32 fn_8007C0A4(void *arg0) {
    if (((s32) M2C_FIELD(arg0, s32 *, 0x68) != 0) && ((u8) M2C_FIELD(arg0, u8 *, 0x6C) == 0)) {
        M2C_FIELD(arg0, s32 *, 0x68) = 0;
        CloseStreamBufferSlot(M2C_FIELD(arg0, s32 *, 0));
        return 1;
    }
    return 0;
}
