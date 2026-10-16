#include <dolphin/types.h>
#include "game/TargetExtraData.h"
#include <string.h>
#include "game/ResetTargetZoneSets.h"
#include "game/Target.h"


/**
 * @note Address: 0x8007487C
 * @note Size: 0x44
 * @note Match: 100%
 *
 * Empties the target zone sets: the ring sets (g_targetRings) and the box
 * sets (g_targetBoxes) of game/TargetZoneSets.c.
 */
void ResetTargetZoneSets(void) {
    memset(g_targetRings.sets, 0, sizeof(g_targetRings.sets));
    memset(g_targetBoxes, 0, 0x28);
}
