/* Auto-integrated by tools/m2c_sweep.py: byte-exact match confirmed by
 * objdiff against the retail DOL, compiled with the older GC/1.2.5n SDK
 * compiler (m2c's raw output needed real types for its 2 M2C_UNK externs:
 * lbl_80297578 is a real 6-entry s32 array (.bss, confirmed via
 * symbols.txt), g_soundCmdArenaCursor a plain s32). Fills lbl_80297578 with 6
 * fixed-size (0x80 each) bucket offsets from a 0x20-aligned base derived
 * from g_soundCmdArenaCursor - shape/callers not otherwise investigated. Names are
 * m2c's raw guesses, not verified - treat every "fn_"/"lbl_" here as an
 * unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"
#include "dolphin/sweep/fn_80120508.h"
#include "dolphin/sweep/sweep_80120508.h"

extern s32 g_soundCmdArenaCursor;

void fn_80120508(void) {
    s32 base = (g_soundCmdArenaCursor + 0x1F) & 0xFFFFFFE0;
    lbl_80297578[0] = base;
    lbl_80297578[1] = base + 0x80;
    lbl_80297578[2] = base + 0x100;
    lbl_80297578[3] = base + 0x180;
    lbl_80297578[4] = base + 0x200;
    lbl_80297578[5] = base + 0x280;
}
