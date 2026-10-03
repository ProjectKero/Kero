#include <dolphin/types.h>
#include "game/GetLevelTickDelta.h"
#include <string.h>
#include "game/ClearLevelTickBlob.h"


/**
 * @note Address: 0x8006E3AC
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Zeroes all 0x10 real bytes of g_levelTickState.
 */
void ClearLevelTickBlob(void) {
    memset(&g_levelTickState, 0, sizeof(LevelTickState));
}
