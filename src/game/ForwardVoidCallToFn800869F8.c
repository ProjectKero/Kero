#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/fn_800869F8.h"

/* real body not yet ported */

/**
 * @note Address: 0x8002D420
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Entry 197 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Transparent
 * void(void) forwarder to still-undecompiled fn_800869F8 - both
 * dispatcher args are dead.
 */
void ForwardVoidCallToFn800869F8(ActorEventRecord *record, void *stack) {
    fn_800869F8();
}
