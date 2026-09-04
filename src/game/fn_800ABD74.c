#include <dolphin/types.h>
#include "m2c_macros.h"

/**
 * @note Address: 0x800ABD74
 * @note Size: 0x60
 *
 * TRUE 100%. Resets a channel matrix (arg2) to identity, clears channel
 * slot 0 via SetChannelMtx, calls fn_80131F4C(1, arg2), then sets 3
 * consecutive f32 fields (+0x30/+0x34/+0x38) to the same constant
 * (kChannelMtxFieldZero, confirmed real value 0.0f via direct retail
 * .sdata2 byte read) before calling fn_80140244(arg2). Retail loads
 * kChannelMtxFieldZero into a register only ONCE, positioned right after the 3
 * separate M2C_FIELD-assignment translation reloads it 3 times instead;
 * a single local `val` assigned in that exact position (after the
 * calls, before the first store) reproduces retail's real codegen
 * exactly. Real struct/field names and arg0/arg1 (both unused - m2c's
 * asm-derived numbering confirms only arg2 is real, since it's the
 * first parameter physically read, in r5) unconfirmed; no caller found
 * yet.
 */
M2C_UNK Mtx44Identity(void *);                      /* extern */
M2C_UNK SetChannelMtx(M2C_UNK, void *);             /* extern */
M2C_UNK fn_80131F4C(M2C_UNK, void *);               /* extern */
M2C_UNK fn_80140244(void *);                        /* extern */
extern const f32 kChannelMtxFieldZero;

void fn_800ABD74(void *arg0, void *arg1, void *arg2) {
    f32 val;

    Mtx44Identity(arg2);
    SetChannelMtx(0, arg2);
    fn_80131F4C(1, arg2);
    val = kChannelMtxFieldZero;
    M2C_FIELD(arg2, f32 *, 0x30) = val;
    M2C_FIELD(arg2, f32 *, 0x34) = val;
    M2C_FIELD(arg2, f32 *, 0x38) = val;
    fn_80140244(arg2);
}
