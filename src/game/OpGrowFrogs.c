#include <dolphin/types.h>
#include "game/KeroVM.h"
#include "game/SaveSlotState.h"
#include "game/KeroNatives_80025B9C.h"
#include "game/OpGrowFrogs.h"
#include "game/OpSetFrogGrowth.h"


/**
 * @note Address: 0x8002A850
 * @note Size: 0x134
 * @note Match: 100.00% (fuzzy)
 *
 * Entry 457 of the 508-entry g_keroNatives dispatch table
 * (.data:0x80166C58, see game/KeroVM.h) - confirmed via
 * ground-truth disasm. `record`/`stack` are dead. Counts the save slot's
 * party frogs, then grows each of its 15 frogs a stage (1 becomes 2,
 * 2 becomes 3) and counts the fully grown ones. Twelve or more unlocks
 * bottle cap 0x2D. The 15-frog loop is unrolled by three by MWCC.
 */
void OpGrowFrogs(KeroFiber *record, void *stack) {
    s32 i;
    s32 count = 0;
    SaveSlotData *slot = g_currentSaveSlot;

    if (slot->partyFrogs[0] != 0) {
        count++;
    }
    if (slot->partyFrogs[1] != 0) {
        count++;
    }
    if (slot->partyFrogs[2] != 0) {
        count++;
    }

    for (i = 0; i < 15; i++) {
        switch (slot->frogGrowth[i]) {
        case 1:
            slot->frogGrowth[i] = 2;
            break;
        case 2:
            slot->frogGrowth[i] = 3;
            break;
        }
        if (slot->frogGrowth[i] > 2) {
            count++;
        }
    }

    if (count >= 12) {
        UnlockBottleCap(0x2d);
    }
}
