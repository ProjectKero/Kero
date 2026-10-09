#include <dolphin/types.h>
#include "game/KeroVM.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/OpSetPlayerPendingItem.h"

/**
 * @note Address: 0x8002AB8C
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Sibling of OpSetCpuAiScript - same (owner, list)
 * event-forwarder shape and g_levelData per-player records, but sets
 * that player record's own +0x94 byte field instead. Reached only
 * through g_keroNatives, entry 333 (no direct `bl` callers
 * found anywhere else in the project).
 */
void OpSetPlayerPendingItem(KeroFiber *owner, void *stack) {
    s32 index = *(s32 *) ((u8 *) stack - 8);
    s32 value = *(s32 *) ((u8 *) stack - 4);
    g_levelData->playerStates[index].pendingItem = (u8) value;
}
