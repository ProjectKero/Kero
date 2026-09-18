#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/SaveSlotState.h"

/**
 * @note Address: 0x80025D9C
 * @note Size: 0x24
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Copies g_currentSaveSlot's own +0x7C field into ctx+0x10, or 0 if
 * g_currentSaveSlot is NULL (no save slot selected/loaded yet). No direct
 * `bl` callers found - likely referenced only through a function-
 * pointer table. Real struct/field names unconfirmed.
 */
void MaybeGetSoundEngineField(ActorEventRecord *ctx, void *stack) {
    if (g_currentSaveSlot != NULL) {
        *(s32 *) ((u8 *) ctx + 0x10) = ((SaveSlotData *) g_currentSaveSlot)->unlockMask;
    } else {
        *(s32 *) ((u8 *) ctx + 0x10) = 0;
    }
}
