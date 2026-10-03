#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/SaveSlotState.h"
#include "game/UnlockBottleCap.h"
#include "game/FrogGrowth.h"


/**
 * @note Address: 0x8002A850
 * @note Size: 0x134
 * @note Match: 75.00% (fuzzy)
 *
 * Entry 457 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record`/`stack` are dead. Counts the save slot's
 * party frogs, then grows each of its 15 frogs a stage (1 becomes 2,
 * 2 becomes 3) and counts the fully grown ones. Twelve or more unlocks
 * bottle cap 0x2D.
 *
 * Retail writes the three byte updates of each group out by hand (a
 * `switch` on the byte, as an int) inside a loop of 5 groups.
 *
 * NonMatching: retail keeps the constants 2 and 3 in registers, addresses
 * the bytes by index register (lbzx/stbx) where this compile uses
 * displacements, and numbers the count and state registers differently.
 */
void OpGrowFrogs(ActorEventRecord *record, void *stack) {
    s32 count = 0;
    SaveSlotData *slot = g_currentSaveSlot;
    s32 i;
    s32 k;

    if (slot->partyFrogs[0] != 0) {
        count++;
    }
    if (slot->partyFrogs[1] != 0) {
        count++;
    }
    if (slot->partyFrogs[2] != 0) {
        count++;
    }

    for (i = 0, k = 0; i < 5; i++, k += 3) {
            switch (slot->frogGrowth[k]) {
            case 1:
                slot->frogGrowth[k] = 2;
                break;
            case 2:
                slot->frogGrowth[k] = 3;
                break;
            }
            if (slot->frogGrowth[k] > 2) {
                count++;
            }
            switch (slot->frogGrowth[k + 1]) {
            case 1:
                slot->frogGrowth[k + 1] = 2;
                break;
            case 2:
                slot->frogGrowth[k + 1] = 3;
                break;
            }
            if (slot->frogGrowth[k + 1] > 2) {
                count++;
            }
            switch (slot->frogGrowth[k + 2]) {
            case 1:
                slot->frogGrowth[k + 2] = 2;
                break;
            case 2:
                slot->frogGrowth[k + 2] = 3;
                break;
            }
            if (slot->frogGrowth[k + 2] > 2) {
                count++;
            }
    }

    if (count >= 12) {
        UnlockBottleCap(0x2d);
    }
}
