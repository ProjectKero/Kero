#include <dolphin/types.h>
#include "game/fn_80066EA8.h"
#include "game/ConfigState.h"
#include "game/GameState.h"

extern ConfigState lbl_80263D90;

/**
 * @note Address: 0x80066EA8
 * @note Size: 0x68
 *
 * First-time decompile of a previously fully-unclaimed gap. Real first
 * arg (`a`) is dead - confirmed via disasm (r3 is overwritten before
 * ever being read). Resets the shared `lbl_80263D90` config-state blob
 * (see game/ConfigState.h) to `{ active=1, threshold=0, baseline=b,
 * flags=0, word10=0 }`, then, only if the ACTIVE player (`g_levelData +
 * g_levelData[0xE]*0xA0`, the same real indexing every sibling in this
 * cluster uses - see game/MaybeUpdateSuddenDeathThrowResult.c) has no
 * real pad assigned (`padSlotIndex == -1`, i.e. a CPU/attract-mode
 * player), overwrites `threshold` with `(b * player->field0x93) / 100`
 * (a real magic-multiply `/100` division, confirmed via disasm - not a
 * shift-based power-of-2 divide).
 *
 * TRUE 100% match (report.json), first pass.
 */
void fn_80066EA8(s32 a, s32 b) {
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
