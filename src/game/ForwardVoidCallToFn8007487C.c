#include <dolphin/types.h>
#include "game/ActorEventRecord.h"

extern void fn_8007487C(void); /* real body not yet ported */

/**
 * @note Address: 0x8002DC04
 * @note Size: 0x20
 *
 * Entry 324 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Transparent void(void)
 * forwarder to still-undecompiled fn_8007487C - both dispatcher args are
 * dead. True 100% - graduated out of the sweep pile (was
 * game/sweep/sweep_8002DC04.c).
 */
void Thunk_8002DC04(ActorEventRecord *record, void *list) {
    fn_8007487C();
}
