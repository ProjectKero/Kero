#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>

/**
 * @note Address: 0x800275D0
 * @note Size: 0x50
 *
 * Batch-mined from g_actorInitValueHandlers. `dest` (K&R dead first
 * param) is never touched. Indexes g_levelData's per-player record
 * array (its own `+0xE` byte selects the player, `+0x14` sub-offset)
 * and stores `list[-1]` into that player's own `+0x70` byte - unless
 * g_levelData's "mode" (its own `+0x29C` field, or -1 if bit
 * 0x08000000 of its `+4` flags is set) is 0xF AND the existing value
 * is already >= list[-1] (a min-tracking guard specific to that one
 * mode).
 */
void MaybeSetSlotByteField0x70(ActorEventRecord *dest, s32 *list) {
    PlayerRecord *records = (PlayerRecord *) g_levelData;
    u8 idx = *(u8 *) ((u8 *) g_levelData + 0xE);
    u32 flags = *(u32 *) ((u8 *) g_levelData + 4);
    u8 *slot = (u8 *) &records[idx] + 0x14;
    s32 mode;

    if (flags & 0x08000000) {
        mode = -1;
    } else {
        mode = *(s32 *) ((u8 *) g_levelData + 0x29C);
    }

    if (mode == 0xF) {
        if (*(u8 *) (slot + 0x70) < list[-1]) {
            return;
        }
    }
    *(u8 *) (slot + 0x70) = (u8) list[-1];
}
