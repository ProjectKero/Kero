#include <dolphin/types.h>
#include "m2c_macros.h"

/**
 * @note Address: 0x8006F5A4
 * @note Size: 0xAC
 * @note Match: 95.12% (fuzzy)
 *
 * NonMatching: fixed 2 real bugs from m2c's naive translation, one
 * residual instruction-count gap remains (accepted).
 *
 * Fix 1 (addressing): lbl_8016C4D8 declared with its real symbols.txt
 * array size (0x130) instead of m2c's scalar M2C_UNK guess - like
 * game/fn_8006E8FC.c, this makes MWCC choose the correct far (lis/addi)
 * addressing retail actually uses, instead of sda21.
 * Fix 2 (scaling): `&lbl_8016C4D8 + 0x50` in m2c's own output is
 * pointer arithmetic on a `M2C_UNK*` (s32*), which scales the offset by
 * sizeof(s32)=4, giving 0x140 instead of retail's real 0x50-byte
 * offset. Declaring it as a `u8[]` array instead makes the same syntax
 * add a plain BYTE offset, matching retail exactly.
 * Both fixes together make every instruction from the DrawQuad call
 * onward byte-identical to retail.
 *
 * Residual: retail's `arg1 == 3` dispatch is 3 branch instructions
 * (`beq` work, `bge` end, unconditional `b` end for the implicit
 * arg1<3 case) - i.e. real source distinguishes arg1>3 from arg1<3 even
 * though both do nothing. Every C shape tried (a bare `if`, an empty
 * `else if`, an empty `else if`+`else`, separate `return 0` per empty
 * arm) either collapses back to a single `bne` (MWCC's dead-code
 * elimination removing the genuinely-empty branches) or, when forced
 * artificially distinct, produces 3 whole separate epilogues instead of
 * one shared one - worse, not better. Whatever the empty arms really do
 * in retail is invisible from this function's own observable behavior;
 * left as an honest, accepted gap rather than guessing further.
 */
M2C_UNK BindTextTexture(s32);                       /* extern */
M2C_UNK DrawQuad(void *, M2C_UNK);                  /* extern */
M2C_UNK MaybeFlushChannelState();                   /* extern */
M2C_UNK MaybeResetTevStage(M2C_UNK);                /* extern */
M2C_UNK SetRenderOption(M2C_UNK, M2C_UNK);     /* extern */
M2C_UNK MaybeSetTevStageParam(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
extern u8 lbl_8016C4D8[0x130];
extern void *lbl_8029C0D8;

s32 fn_8006F5A4(void *arg0, s32 arg1) {
    if (arg1 == 3) {
        M2C_FIELD(arg0, u16 *, 0x20) = (u16) (M2C_FIELD(arg0, u16 *, 0x20) | 0x800);
        BindTextTexture(M2C_FIELD(lbl_8029C0D8, s32 *, 0x88));
        SetRenderOption(0x18, 1);
        MaybeResetTevStage(0);
        MaybeSetTevStageParam(0, 9, 1, 1, 3, 0);
        MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
        MaybeFlushChannelState();
        DrawQuad(lbl_8016C4D8 + 0x50, 1);
    } else if (arg1 > 3) {
    }
    return 0;
}
