#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/Message.h"

extern u8 lbl_802641D8[0xA8];

/**
 * @note Address: 0x80087968
 * @note Size: 0x58
 * @note Match: 100% (fuzzy)
 *
 * A 2-case switch on `lbl_802641D8`'s own +0x2 mode byte (`u8`, not
 * `s8`), binding a texture via BindTextTexture from either its own
 * +0x88 (mode 1) or +0x8A (mode 0) u16 field.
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
