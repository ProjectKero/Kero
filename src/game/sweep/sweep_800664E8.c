/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/GameHeap.h"

void MaybeExitShopState(void) {
    M2C_UNK fn_800CBB78(M2C_UNK, M2C_UNK);              /* extern */
    
    M2C_UNK MaybeReleaseObjectPoolNodes(s32, s32);                      /* static */
    
    M2C_UNK fn_800AD6DC(s32);                           /* static */
    
    extern s32 lbl_8029C074;
    
    extern void *lbl_8029C0D0;

    fn_800CBB78(0, 0);

    ClearPadSlotFlags(1U);

    MaybeReleaseObjectPoolNodes(lbl_8029C074, (s32) ((u8*) lbl_8029C0D0 + 0x334));

    fn_800AD6DC(lbl_8029C074);

    GameHeapFree(lbl_8029C0D0);

    lbl_8029C0D0 = 0;

}

