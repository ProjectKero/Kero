#include <dolphin/types.h>
#include "game/ActorEventRecord.h"

extern void fn_800776AC(void); /* real body not yet ported */

/**
 * @note Address: 0x8002D9B4
 * @note Size: 0x20
 *
 * Entry 336 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Transparent void(void)
 * forwarder to still-undecompiled fn_800776AC - both dispatcher args are
 * dead. True 100% - graduated out of the sweep pile (was
 * game/sweep/sweep_8002D9B4.c).
 */
void Thunk_8002D9B4(ActorEventRecord *record, void *list) {
    fn_800776AC();
}
