#include <dolphin/types.h>
#include "game/ResetConfigState.h"
#include "game/ConfigState.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/DolphinRuntimeState.h"


/**
 * @note Address: 0x80066EA8
 * @note Size: 0x68
 * @note Match: 100% (fuzzy)
 *
 * First arg (`a`) is dead. Resets the shared `g_configState`
 * config-state blob to `{ active=1, threshold=0, baseline=b, flags=0,
 * word10=0 }`, then, only if the active player has no pad assigned
 * (`padSlotIndex == -1`, i.e. a CPU/attract-mode player), overwrites
 * `threshold` with `(b * cpuAccuracy) / 100`.
 */
void ResetConfigState(s32 a, s32 b) {
    ConfigState *cfg = &g_configState;
    LevelData *level;

    cfg->active = 1;
    cfg->threshold = 0;
    cfg->baseline = b;
    cfg->flags = 0;
    cfg->word10 = 0;

    level = g_levelData;
    if (level->playerStates[level->activePlayer].padSlotIndex != -1) {
        return;
    }
    cfg->threshold = (b * level->playerStates[level->activePlayer].cpuAccuracy) / 100;
}
