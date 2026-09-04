#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/GameHeap.h"
#include "game/AmbientSoundChannel.h"

/* Exit handler for game state 6 (sound test debug menu, confirmed via
 * "SFX %3d:%s"/"VOX %3d:%s" sprintf format strings). Real logic confirmed
 * via disasm; init/update not yet ported to real C. */
void MaybeExitSoundTestState(void) {
    M2C_UNK MaybeResetActorManager(s32);                           /* extern */

    M2C_UNK Thunk_800CC500();                              /* static */

    extern s32 g_actorManager;

    extern void *lbl_8029C1A8;

    MaybeSetAmbientSoundChannel(0, 0);

    Thunk_800CC500();

    ClearPadSlotFlags(1U);

    MaybeResetActorManager(g_actorManager);

    GameHeapFree(lbl_8029C1A8);

    lbl_8029C1A8 = 0;

}
