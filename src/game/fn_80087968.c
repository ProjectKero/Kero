#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/Message.h"

extern u8 lbl_802641D8[0xA8];

/**
 * @note Address: 0x80087968
 * @note Size: 0x58
 *
 * Sibling of game/fn_80087910.c - same `lbl_802641D8`+0x2 mode-byte
 * dispatch shape (a 2-case switch compiling to a branch chain, not a
 * jump table), targeting a different pair of texture-id fields
 * (+0x88/+0x8A vs the sibling's +0x8C/+0x8E). The mode byte's real
 * type is `u8`, not `s8` - a signed switch expression compiles an
 * extra `extsb` retail's disasm doesn't have.
 *
 * TRUE 100% - rawdiff IDENTICAL.
 */
s32 fn_80087968(void) {
    switch (M2C_FIELD(lbl_802641D8, u8 *, 2)) {
    case 1:
        BindTextTexture(M2C_FIELD(lbl_802641D8, u16 *, 0x88));
        break;
    case 0:
        BindTextTexture(M2C_FIELD(lbl_802641D8, u16 *, 0x8A));
        break;
    }
    return 1;
}
