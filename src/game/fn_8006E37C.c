#include <dolphin/types.h>
#include "game/fn_8006E37C.h"

extern u8 lbl_80263DA8[0x10]; /* same shared blob as game/fn_8006DEA4.c/fn_8006E1CC.c/fn_8006E288.c/fn_8006E2F4.c's own externs */

/**
 * @note Address: 0x8006E37C
 * @note Size: 0x30
 *
 * First-time decompile of a previously fully-unclaimed gap. Real
 * argument (`value`) is dead - confirmed via disasm (r3 is never
 * read). Resets the shared `lbl_80263DA8` blob to `{ active=1,
 * state=4, latched=0, accum=0, snapshot=0, field0xC=0 }`.
 */
void fn_8006E37C(s32 value) {
    lbl_80263DA8[0] = 1;
    lbl_80263DA8[1] = 4;
    lbl_80263DA8[2] = 0;
    *(s32 *) (lbl_80263DA8 + 4) = 0;
    *(s32 *) (lbl_80263DA8 + 8) = 0;
    *(s32 *) (lbl_80263DA8 + 0xC) = 0;
}
