#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/ResetSpawnParamRecordCluster.h"

/**
 * @note Address: 0x8002DC04
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Entry 324 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Transparent
 * void(void) forwarder to ResetSpawnParamRecordCluster - both dispatcher args are dead.
 */
void ForwardVoidCallToResetSpawnParamRecordCluster(ActorEventRecord *record, void *stack) {
    ResetSpawnParamRecordCluster();
}
