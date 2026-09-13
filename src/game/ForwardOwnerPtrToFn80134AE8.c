#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/fn_80134AE8.h"

/* real body not yet ported; 2-arg signature confirmed via this call site only */

/**
 * @note Address: 0x80029FD4
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Entry 9 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Forwards
 * record->ownerPtr (+0x28) and a literal 0 to still-undecompiled
 * fn_80134AE8 - `stack` is dead.
 */
void Thunk_80029FD4(ActorEventRecord *record, void *stack) {
    fn_80134AE8(record->ownerPtr, 0);
}
