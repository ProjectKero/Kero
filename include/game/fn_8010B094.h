#ifndef GAME_FN_8010B094
#define GAME_FN_8010B094

#include <dolphin/types.h>

/* Still unclaimed (no .c definition yet). Real signature ground-truth-
 * confirmed via game/SlotPriorityListCluster_80112898.c's own MaybeTeardownSlotRecord,
 * its sole confirmed call site: r3 is freshly copied from MaybeTeardownSlotRecord's
 * own `index` argument immediately before the `bl`, with no narrowing
 * instruction on either side. */
void fn_8010B094(u32 index);

#endif
