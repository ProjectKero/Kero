#include <dolphin/types.h>
#include "game/GameSystem.h"
#include "game/GameSystem_2.h"
#include "game/ConfigurePadRepeatState.h"

/**
 * @note Address: 0x8012ED64
 * @note Size: 0xC0
 * @note Match: 100% (fuzzy)
 *
 * Enables/configures the button-repeat state machine (PadSlot's own
 * repeatEnabled/repeatMask/repeatDelay/repeatInterval/repeatFlags/
 * repeatActive fields - see include/game/GameSystem.h) on each of
 * PadSlotTable's 4 slots selected by bitmask `slotMask` (bit N ->
 * PadSlotTable[N]), all with the same repeatMask/repeatDelay/
 * repeatInterval, and resets that slot's own repeatFlags/repeatActive
 * countdown state to 0. Every confirmed call site passes slotMask=1
 * (slot 0 only) with a variety of repeatMask/delay/interval values.
 */
void ConfigurePadRepeatState(s32 slotMask, s32 repeatMask, s32 repeatDelay, s32 repeatInterval) {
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
