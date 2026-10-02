#include <dolphin/types.h>
#include "game/ResetConfigState.h"
#include "game/ConfigState.h"
#include "game/GameState.h"
#include "game/DolphinRuntimeState.h"


/**
 * @note Address: 0x80066EA8
 * @note Size: 0x68
 * @note Match: 100% (fuzzy)
 *
 * First arg (`a`) is dead. Resets the shared `lbl_80263D90`
 * config-state blob to `{ active=1, threshold=0, baseline=b, flags=0,
 * word10=0 }`, then, only if the active player (`g_levelData +
 * g_levelData[0xE]*0xA0`) has no real pad assigned (`padSlotIndex ==
 * -1`, i.e. a CPU/attract-mode player), overwrites `threshold` with
 * `(b * player->field0x93) / 100`.
 */
void ResetConfigState(s32 a, s32 b) {
    ConfigState *cfg = &lbl_80263D90;
    PlayerRecord *player;

    cfg->active = 1;
    cfg->threshold = 0;
    cfg->baseline = b;
    cfg->flags = 0;
    cfg->word10 = 0;

    player = (PlayerRecord *) ((u8 *) g_levelData + ((u8 *) g_levelData)[0xE] * 0xA0);
    if (player->padSlotIndex != -1) {
        return;
    }
    cfg->threshold = (b * player->field0x93) / 100;
}
