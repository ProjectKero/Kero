/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/Message.h"

void MaybeSetMessageWindowBuffer(s32 *arg0, s32 arg1) {
    *arg0 = (s32) MaybeSetMessageBuffer(arg1);
}

/* real body calls GameHeapFree (0x80128134) twice with NO argument set up -
 * unlike GameHeapFree's other 8 real call sites (all "GameHeapFree(ptr);
 * ptr=0;"), so this can't use the real header prototype without inventing
 * an argument; kept as a local unprototyped extern matching retail's own
 * K&R-style call exactly. */
void Thunk_800CEC28(void) {
    M2C_UNK GameHeapFree();                             /* extern */

    GameHeapFree();

}

