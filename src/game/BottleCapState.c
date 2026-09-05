#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/GameHeap.h"
#include "game/AmbientSoundChannel.h"

/* Exit handler for game state 15 (bocap). Real logic confirmed via disasm;
 * init/update not yet ported to real C. */
void MaybeExitBottleCapState(void) {
    M2C_UNK MaybeResetActorManager(s32);                           /* static */

    extern s32 g_actorManager;

    extern void *lbl_8029C138;

    MaybeSetAmbientSoundChannel(0, 0);

    ClearPadSlotFlags(1U);

    MaybeResetActorManager(g_actorManager);

    GameHeapFree(lbl_8029C138);

    lbl_8029C138 = 0;

}
