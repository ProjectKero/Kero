#include <dolphin/types.h>
#include "game/GameSystem.h"
#include "game/fn_8012ED64.h"

/**
 * @note Address: 0x8012ED64
 * @note Size: 0xC0
 *
 * Enables/configures the button-repeat state machine (PadSlot's own
 * repeatEnabled/repeatMask/repeatDelay/repeatInterval/repeatFlags/
 * repeatActive fields - see include/game/GameSystem.h) on each of
 * PadSlotTable's 4 slots selected by bitmask `slotMask` (bit N ->
 * PadSlotTable[N]), all with the same repeatMask/repeatDelay/
 * repeatInterval, and resets that slot's own repeatFlags/repeatActive
 * countdown state to 0. Every confirmed call site passes slotMask=1
 * (slot 0 only) with a variety of repeatMask/delay/interval values -
 * see game/GameBoot.c, game/OptionsLanguageSetting.c,
 * game/PicwickState.c, game/ShopState.c,
 * game/ActorEventHandlerCluster_80029A40.c. Confirmed via m2c +
 * ground-truth disasm (build/GKREB2/asm/auto_01_8012ED64_text.s); real
 * 4-arg signature. True 100%.
 */
void fn_8012ED64(s32 slotMask, s32 repeatMask, s32 repeatDelay, s32 repeatInterval) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (slotMask & (1 << i)) {
            PadSlotTable[i].repeatEnabled = 1;
            PadSlotTable[i].repeatMask = repeatMask;
            PadSlotTable[i].repeatDelay = repeatDelay;
            PadSlotTable[i].repeatInterval = repeatInterval;
            PadSlotTable[i].repeatFlags = 0;
            PadSlotTable[i].repeatActive = 0;
        }
    }
}
