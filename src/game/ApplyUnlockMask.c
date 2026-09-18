#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/MaybeSetUnlockFlag.h"

#include "game/SaveSlotState.h"
#include "game/OpApplyUnlockMask.h"

/**
 * @note Address: 0x80025DC0
 * @note Size: 0x84
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * If g_currentSaveSlot is non-NULL, ORs a mask (the s32 at `end`-4, a
 * stack-relative request block field like OpForwardSpawnEffectParams'
 * own trailing-field pattern) into its +0x7C field and copies the
 * result into ctx->0x10, then calls MaybeSetUnlockFlag(8)/(7) for mask
 * bits 0x10/0x20 respectively. If g_currentSaveSlot is NULL, just zeroes
 * ctx->0x10. Retail re-reads `end`-4 fresh for each of its 3 uses
 * rather than caching it in a local - reproduced here to match (see
 * the project's "don't cache pointer fields" precedent). Real
 * struct/field names unconfirmed. Reached only through
 * g_actorEventOpcodeTable, entry 488 (no direct `bl` callers found
 * anywhere else in the project).
 */
void OpApplyUnlockMask(ActorEventRecord *ctx, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    if (g_currentSaveSlot != NULL) {
        ((SaveSlotData *) g_currentSaveSlot)->unlockMask |= *(s32 *) (end - 4);
        *(s32 *) ((u8 *) ctx + 0x10) = ((SaveSlotData *) g_currentSaveSlot)->unlockMask;
        if (*(s32 *) (end - 4) & 0x10) {
            MaybeSetUnlockFlag(8);
        }
        if (*(s32 *) (end - 4) & 0x20) {
            MaybeSetUnlockFlag(7);
        }
    } else {
        *(s32 *) ((u8 *) ctx + 0x10) = 0;
    }
}
