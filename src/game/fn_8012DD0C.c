#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_8012DD0C.h"

/**
 * @note Address: 0x8012DD0C
 * @note Size: 0x38
 *
 * TRUE 100%. If *arg1 is non-zero, clears arg0+0x150 and forwards to
 * fn_8012DD44(arg0, *arg1) (still undecompiled, 0x8012DD44). Confirmed
 * via ground-truth disasm that fn_8012DD44's real 1st parameter is arg0
 * itself (forwarded through in r3, never touched after entry) and its
 * 2nd parameter is *arg1 (r4) - m2c's naive single-u32-arg guess put
 * *arg1 in r3 instead, a genuine register mismatch (not a display
 * artifact - confirmed by direct disasm of both the retail DOL bytes
 * and this compile's own .o, since objdiff-cli's side-by-side display
 * is not reliably positional/register-accurate here). Real struct/field
 * names unconfirmed. Confirmed caller: game/fn_800ACD78.c, which passes
 * its own `am+0x5C` field (the same stream-buffer pointer forwarded to
 * MaybeClearStreamBuffer) as `arg1`.
 */
M2C_UNK fn_8012DD44(void *, u32);

void fn_8012DD0C(void *arg0, u32 *arg1) {
    if (*arg1 != 0U) {
        M2C_FIELD(arg0, s32 *, 0x150) = 0;
        fn_8012DD44(arg0, *arg1);
    }
}
