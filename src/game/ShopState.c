#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/GameHeap.h"

/* Exit handler for game state 5 (shop). Real logic confirmed via disasm;
 * init/update not yet ported to real C. */
void MaybeExitShopState(void) {
    extern void MaybeSetAmbientSoundChannel(s32, s32);

    M2C_UNK MaybeReleaseObjectPoolNodes(s32, s32);                      /* static */

    M2C_UNK fn_800AD6DC(s32);                           /* static */

    extern s32 lbl_8029C074;

    extern void *lbl_8029C0D0;

    MaybeSetAmbientSoundChannel(0, 0);

    ClearPadSlotFlags(1U);

    MaybeReleaseObjectPoolNodes(lbl_8029C074, (s32) ((u8*) lbl_8029C0D0 + 0x334));

    fn_800AD6DC(lbl_8029C074);

    GameHeapFree(lbl_8029C0D0);

    lbl_8029C0D0 = 0;

}
