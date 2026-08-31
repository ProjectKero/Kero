/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/game.h"

void fn_800A51F0(void) {
    M2C_UNK fn_801324AC(M2C_UNK);                       /* extern */
    
    M2C_UNK fn_8013261C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */

    MaybeSetRenderOption(0x1B, 1);

    MaybeSetSlotOption(0, 1, 2);

    MaybeSetSlotOption(0, 2, 0);

    MaybeSetSlotOption(0, 4, 2);

    MaybeSetSlotOption(0, 5, 0);

    MaybeSetSlotOption(1, 1, 1);

    MaybeSetSlotOption(1, 4, 1);

    fn_8013261C(0, 0xFF, 0xFF, 4);

    fn_801324AC(0);

    fn_8013261C(0, 0, 0, 4);

    fn_801324AC(1);

}

void Thunk_800A52B0(void) {
    MaybeSetRenderOption(0x1B, 1);
}

void Thunk_800A52D8(void) {
    MaybeSetRenderOption(0x1B, 1);
}

