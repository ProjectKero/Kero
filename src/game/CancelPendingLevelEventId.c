#include <dolphin/types.h>
#include "game/GameState.h"

/**
 * @note Address: 0x80006A7C
 * @note Size: 0x28
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * If g_levelData's pending-event-id field (+0x29C) equals `id`, clears
 * it to -1 (the "none pending" sentinel) and returns 1; otherwise leaves
 * it alone and returns 0. Only one direct `bl` caller found (0x80022228,
 * called with the literal id 9), itself not yet identified. Real
 * field/struct name unconfirmed.
 */
s32 MaybeCancelPendingLevelEventId(s32 id) {
    if (*(s32 *) ((u8 *) g_levelData + 0x29C) == id) {
        *(s32 *) ((u8 *) g_levelData + 0x29C) = -1;
        return 1;
    }
    return 0;
}
