#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/GameHeap.h"
#include "game/AmbientSoundChannel.h"

/* Exit handler for game state 9 (scorecard). Real logic confirmed via
 * disasm; init/update not yet ported to real C. */
void MaybeExitScorecardState(void) {
    M2C_UNK MaybeResetActorManager(s32);                           /* static */

    extern s32 g_actorManager;

    extern void *lbl_8029C0F0;

    MaybeSetAmbientSoundChannel(0, 0);

    MaybeResetActorManager(g_actorManager);

    GameHeapFree(lbl_8029C0F0);

    lbl_8029C0F0 = 0;

}
