#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/LevelTransitionParams.h"
#include "game/SaveSlotState.h"
#include "game/CopyPlayerCustomization.h"

/**
 * @note Address: 0x8006D49C
 * @note Size: 0xE0
 * @note Match: 100% (fuzzy)
 *
 * When a level is left for reason 0, 1, 3 or 7, copies the customization
 * bytes (+0x71..+0x75) of the first of the four player records (0xA0 bytes
 * each, from g_levelData+0x14) whose byte +3 is clear into the current save
 * slot's `look`. `ctx` is not read; callers pass their record at +0x808.
 */
void CopyPlayerCustomization(void *ctx) {
    u8 *found = NULL;
    u8 *rec = (u8 *) g_levelData + 0x14;
    SaveSlotData *slot = g_currentSaveSlot;
    s32 i;

    for (i = 0; i < 4; i++, rec += 0xA0) {
        if (found == NULL && rec[3] == 0) {
            found = rec;
        }
    }
    switch (g_levelTransitionParams.exitReason) {
    case 0:
    case 1:
    case 3:
    case 7:
        if (found != NULL) {
            slot->look[0] = found[0x71];
            slot->look[1] = found[0x72];
            slot->look[2] = found[0x73];
            slot->look[3] = found[0x74];
            slot->look[4] = found[0x75];
        }
        break;
    }
}
