#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/GameHeap.h"
#include "game/AmbientSoundChannel.h"

/* Exit handler for game state 5 (shop). Real logic confirmed via disasm;
 * init/update not yet ported to real C. */
void MaybeExitShopState(void) {
    M2C_UNK MaybeReleaseObjectPoolNodes(s32, s32);                      /* static */

    M2C_UNK MaybeResetActorManager(s32);                           /* static */

    extern s32 g_actorManager;

    extern void *lbl_8029C0D0;

    MaybeSetAmbientSoundChannel(0, 0);

    ClearPadSlotFlags(1U);

    MaybeReleaseObjectPoolNodes(g_actorManager, (s32) ((u8*) lbl_8029C0D0 + 0x334));

    MaybeResetActorManager(g_actorManager);

    GameHeapFree(lbl_8029C0D0);

    lbl_8029C0D0 = 0;

}
