#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/fn_8007487C.h"

/* real body not yet ported */

/**
 * @note Address: 0x8002DC04
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Entry 324 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Transparent
 * void(void) forwarder to still-undecompiled fn_8007487C - both
 * dispatcher args are dead.
 */
void Thunk_8002DC04(ActorEventRecord *record, void *stack) {
    fn_8007487C();
}
