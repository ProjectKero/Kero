#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/GameHeap.h"
#include "game/SoundEngineState.h"

/* Exit handler for game state 4, a 3-tab FROGS/ITEMS/OPTIONS management
 * screen shown by the hub-world companion character "Basket-kun"
 * (English localization: Picwick, whose avatar appears in the screen's
 * own corner) - CORRECTED, was misidentified as a "basketball minigame"
 * from the basket%s.db asset filename alone; confirmed via a real
 * screenshot of the menu. Real logic confirmed via disasm; init not
 * yet ported to real C. */
void MaybeExitInventoryState(void) {
    M2C_UNK fn_8013FC14(s32, s32);                      /* extern */

    M2C_UNK MaybeResetActorManager(s32);                /* static */

    extern s32 lbl_8029C068;

    extern s32 g_actorManager;

    extern void *lbl_8029C0C0;

    M2C_FIELD(g_soundEngineState, s8 *, 4) = (s8) (M2C_FIELD(g_soundEngineState, u8 *, 6) - 1);

    ClearPadSlotFlags(1U);

    MaybeResetActorManager(g_actorManager);

    fn_8013FC14(lbl_8029C068, ((u16) M2C_FIELD(g_soundEngineState, u16 *, 0x3E) >> 2U) & 1);

    GameHeapFree(lbl_8029C0C0);

    lbl_8029C0C0 = 0;

}
