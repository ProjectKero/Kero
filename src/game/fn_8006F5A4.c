#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_8006F550.h"
#include "game/WidgetRecord.h"

extern void *lbl_8029C0D8; /* results-screen context blob, see game/
                             * FreeRecordHeapBuffers.c's own extern comment -
                             * this function reads the WidgetRecord* stored
                             * at its own +0xc field. */

/* Still fully unclaimed - real signature inferred from this file's own
 * call site (2 args, 2nd forwarded unchanged from this function's own
 * 3rd param). */
extern void fn_800BA818(WidgetRecord *record, s32 c);

/**
 * @note Address: 0x8006F550
 * @note Size: 0x54
 * @note Match: 86.43% (fuzzy)
 *
 * If the WidgetRecord* stored at lbl_8029C0D8+0xc exists, stores `a`
 * at its own +0x12 byte, `b` at its own +0x13 byte, clears bit 0x200
 * of its own +0x20 flags word (a newly-confirmed bit beyond this
 * struct's own already-documented 0x20/0x1000/0x2000/0x3000/0x4000
 * set), then calls fn_800BA818(record, c). Was previously unclaimed,
 * address-contiguous right before this file's own fn_8006F5A4;
 * confirmed 1 real caller (game/ActorEventHandlerCluster_80026A30.c's
 * OpForwardActorInitValueWithResolvedOffset). Real field/parameter
 * purposes unconfirmed beyond the struct offsets.
 */
void fn_8006F550(s32 a, s32 b, s32 c) {
    WidgetRecord *record = *(WidgetRecord **) ((u8 *) lbl_8029C0D8 + 0xc);

    if (record != NULL) {
        *((u8 *) record + 0x12) = (u8) a;
        *((u8 *) record + 0x13) = (u8) b;
        record->flags &= ~0x200;
        fn_800BA818(record, c);
    }
}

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
