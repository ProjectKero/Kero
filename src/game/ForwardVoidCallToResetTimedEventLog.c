#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/ResetTimedEventLog.h"

/* real body not yet ported */

/**
 * @note Address: 0x8002D9B4
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Entry 336 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Transparent
 * void(void) forwarder to still-undecompiled ResetTimedEventLog - both
 * dispatcher args are dead.
 */
void ForwardVoidCallToResetTimedEventLog(ActorEventRecord *record, void *stack) {
    ResetTimedEventLog();
}
