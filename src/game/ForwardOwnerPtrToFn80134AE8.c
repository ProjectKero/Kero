#include <dolphin/types.h>
#include "game/ActorEventRecord.h"

extern void fn_80134AE8(void *ownerPtr, s32 flag); /* real body not yet ported; 2-arg signature confirmed via this call site only */

/**
 * @note Address: 0x80029FD4
 * @note Size: 0x28
 *
 * Entry 9 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Forwards
 * record->ownerPtr (+0x28) and a literal 0 to still-undecompiled
 * fn_80134AE8 - `list` is dead. True 100% - graduated out of the sweep
 * pile (was game/sweep/sweep_80029FD4.c).
 */
void Thunk_80029FD4(ActorEventRecord *record, void *list) {
    fn_80134AE8(record->ownerPtr, 0);
}
