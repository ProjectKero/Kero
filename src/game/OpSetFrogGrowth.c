#include <dolphin/types.h>
#include "game/KeroVM.h"
#include "game/OpGrowFrogs.h"
#include "game/OpSetFrogGrowth.h"
#include "game/SaveSlotState.h"


/**
 * @note Address: 0x8002A984
 * @note Size: 0x18
 * @note Match: 100% (fuzzy)
 *
 * Event op: gives frog `stack[-1]` at growth stage 3.
 */
void OpSetFrogGrowth3(KeroFiber *record, void *stack) {
    g_currentSaveSlot->frogGrowth[((s32 *) stack)[-1]] = 3;
}

/**
 * @note Address: 0x8002A99C
 * @note Size: 0x18
 * @note Match: 100% (fuzzy)
 *
 * Event op: gives frog `stack[-1]` at growth stage 1.
 */
void OpSetFrogGrowth1(KeroFiber *record, void *stack) {
    g_currentSaveSlot->frogGrowth[((s32 *) stack)[-1]] = 1;
}
