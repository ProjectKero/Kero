#ifndef GAME_MAYBETEARDOWNSLOTRECORD
#define GAME_MAYBETEARDOWNSLOTRECORD

#include <dolphin/types.h>

/* Real 1-arg signature ground-truth-confirmed via game/
 * ActorEventFieldOpCluster_8010FAB4.c's own local extern (`MaybeTeardownSlotRecord(i)`,
 * a loop index) and by this function's own prologue (r3 read directly as
 * a plain 0x404-stride slot-record array index, no narrowing). */
void MaybeTeardownSlotRecord(u32 index);

#endif
