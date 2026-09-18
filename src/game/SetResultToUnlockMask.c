#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/SaveSlotState.h"
#include "game/SetResultToUnlockMask.h"

/**
 * @note Address: 0x80025D9C
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Entry in the g_actorEventOpcodeTable dispatch table (.data:0x80166C58,
 * see game/ActorEventRecord.h). Stores g_currentSaveSlot's own unlockMask
 * field into dest->result, or 0 if g_currentSaveSlot is NULL (no save
 * slot selected/loaded yet).
 */
void SetResultToUnlockMask(ActorEventRecord *dest, void *stack) {
    if (g_currentSaveSlot != NULL) {
        dest->result = ((SaveSlotData *) g_currentSaveSlot)->unlockMask;
    } else {
        dest->result = 0;
    }
}
