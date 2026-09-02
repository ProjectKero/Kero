#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/GameHeap.h"
#include "game/AmbientSoundChannel.h"

/* Exit handler for game state 18 (ending). Real logic confirmed via disasm;
 * init/update not yet ported to real C. */
void MaybeExitEndingState(void) {
    M2C_UNK fn_800AD6DC(s32);                           /* static */

    extern s32 lbl_8029C074;

    extern void *lbl_8029C170;

    MaybeSetAmbientSoundChannel(0, 0);

    fn_800AD6DC(lbl_8029C074);

    GameHeapFree(lbl_8029C170);

    lbl_8029C170 = 0;

}
