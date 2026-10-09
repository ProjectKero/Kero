#include <dolphin/types.h>
#include "game/TargetExtraData.h"
#include <string.h>
#include "game/ResetSpawnParamRecordCluster.h"
#include "game/Target.h"


/**
 * @note Address: 0x8007487C
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Zeroes the first 0x28 bytes of both g_targetRings (0x2C real bytes)
 * and g_targetBoxes (0x24 real bytes) - a reset for the shared "append
 * b^2"/spawn-param record cluster in game/TargetZoneSets.c.
 */
void ResetSpawnParamRecordCluster(void) {
    memset(g_targetRings.sets, 0, sizeof(g_targetRings.sets));
    memset(g_targetBoxes, 0, 0x28);
}
