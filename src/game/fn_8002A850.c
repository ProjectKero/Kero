#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x8002A850
 * @note Size: 0x134
 *
 * Entry 457 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via a raw
 * table-bytes scan of the retail DOL. Scaffolding placeholder only: real
 * signature per ActorEventRecord.h's calling convention, empty body,
 * real logic not yet reversed.
 */
void fn_8002A850(ActorEventRecord *record, void *list) {
}
