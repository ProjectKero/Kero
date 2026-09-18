#include <dolphin/types.h>
#include "game/fn_8006E2F4.h"
#include "game/PlayUISound.h"

extern u8 lbl_80263DA8[0x10]; /* same shared blob as game/fn_8006DEA4.c/fn_8006E1CC.c/fn_8006E288.c's own externs */

/**
 * @note Address: 0x8006E2F4
 * @note Size: 0x88
 * @note Match: 100% (fuzzy)
 *
 * First arg (`a`) is dead. Stores `b` into `lbl_80263DA8`'s own +0x1
 * byte (a "state" value); if `b` is 0, also copies the +0x4 accumulator
 * into +0xC. Then plays one of 4 UI sound effects selected by `b`
 * (0=0x13b, 1=0x13a, 2=0x139, 3=0x138); any other value plays nothing.
 */
void fn_8006E2F4(s32 a, s32 b) {
    lbl_80263DA8[1] = (u8) b;
    if ((u8) b == 0) {
        *(s32 *) (lbl_80263DA8 + 0xC) = *(s32 *) (lbl_80263DA8 + 4);
    }

    switch (b) {
    case 3:
        MaybePlayUISound(0x138);
        break;
    case 2:
        MaybePlayUISound(0x139);
        break;
    case 1:
        MaybePlayUISound(0x13A);
        break;
    case 0:
        MaybePlayUISound(0x13B);
        break;
    }
}
