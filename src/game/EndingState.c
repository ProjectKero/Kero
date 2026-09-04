#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/GameHeap.h"
#include "game/AmbientSoundChannel.h"

/* Exit handler for game state 18 (ending). Real logic confirmed via disasm;
 * init/update not yet ported to real C. */
void MaybeExitEndingState(void) {
    M2C_UNK MaybeResetActorManager(s32);                           /* static */

    extern s32 g_actorManager;

    extern void *lbl_8029C170;

    MaybeSetAmbientSoundChannel(0, 0);

    MaybeResetActorManager(g_actorManager);

    GameHeapFree(lbl_8029C170);

    lbl_8029C170 = 0;

}
