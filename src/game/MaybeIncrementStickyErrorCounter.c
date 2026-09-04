#include <dolphin/types.h>
#include <game/GameState.h>

/**
 * @note Address: 0x8000684C
 * @note Size: 0x3C
 *
 * If g_levelData's own `+4` flags word already has bit 0x800 OR bit
 * 0x20 set, returns immediately (already flagged, nothing to do).
 * Otherwise increments a sticky byte counter at g_levelData+0x85F2, and
 * once it reaches 3, sets flags bit 0x20. Reads as an error/retry
 * counter that becomes "sticky" after 3 occurrences. Real field name
 * beyond the confirmed offset is unconfirmed. True 100%.
 */
void MaybeIncrementStickyErrorCounter(void) {
    u8 *level = (u8 *) g_levelData;
    u32 flags = *(u32 *) (level + 4);
    s32 count;

    if ((flags & 0x820) != 0) {
        return;
    }

    count = *(u8 *) (level + 0x85F2) + 1;
    *(u8 *) (level + 0x85F2) = count;

    if ((u8) count < 3) {
        return;
    }

    *(u32 *) (level + 4) = *(u32 *) (level + 4) | 0x20;
}
