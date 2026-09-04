#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/GameHeap.h"

/* Exit handler for game state 19 (hole preview). Real logic confirmed via
 * disasm; init/update not yet ported to real C. */
void MaybeExitHolePreviewState(void) {
    M2C_UNK MaybeResetActorManager(s32);                           /* extern */

    extern s32 g_actorManager;

    extern void *lbl_8029C1A0;

    ClearPadSlotFlags(0x1FU);

    MaybeResetActorManager(g_actorManager);

    GameHeapFree(lbl_8029C1A0);

    lbl_8029C1A0 = 0;

}
