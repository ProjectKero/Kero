#include <dolphin/types.h>
#include "game/ActorCode2AExtraData.h"
#include <string.h>
#include "game/ResetSpawnParamRecordCluster.h"


/**
 * @note Address: 0x8007487C
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Zeroes the first 0x28 bytes of both g_actorCode2ARings (0x2C real bytes)
 * and g_actorCode2ABoxes (0x24 real bytes) - a reset for the shared "append
 * b^2"/spawn-param record cluster in game/AppendSquaredValueCluster_800748C0.c.
 */
void ResetSpawnParamRecordCluster(void) {
    memset(g_actorCode2ARings.sets, 0, sizeof(g_actorCode2ARings.sets));
    memset(g_actorCode2ABoxes, 0, 0x28);
}
