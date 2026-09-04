#include <dolphin/types.h>
#include "game/MaybeWaitForDvdCommand.h"

/* Auto-integrated by tools/m2c_sweep.py: byte-exact match confirmed by
 * objdiff against the retail DOL. Real name/args unconfirmed - treat
 * "fn_"/arg0 as placeholders. MaybeWaitForDvdCommand's own real
 * signature is also still unconfirmed (a guess, not yet independently
 * landed). */

s32 fn_8012E55C(u32 arg0) {
    if (arg0 != 0) {
        return MaybeWaitForDvdCommand();
    }
    return 0;
}
