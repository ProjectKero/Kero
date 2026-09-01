/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/GameHeap.h"

void MaybeExitHolePreviewState(void) {
    M2C_UNK fn_800AD6DC(s32);                           /* extern */
    
    extern s32 lbl_8029C074;
    
    extern void *lbl_8029C1A0;

    ClearPadSlotFlags(0x1FU);

    fn_800AD6DC(lbl_8029C074);

    GameHeapFree(lbl_8029C1A0);

    lbl_8029C1A0 = 0;

}

