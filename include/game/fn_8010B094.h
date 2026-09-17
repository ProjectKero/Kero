#ifndef GAME_FN_8010B094
#define GAME_FN_8010B094

#include <dolphin/types.h>

/* Still unclaimed (no .c definition yet). Real signature ground-truth-
 * confirmed via game/SlotPriorityListCluster_80112898.c's own fn_80112F14,
 * its sole confirmed call site: r3 is freshly copied from fn_80112F14's
 * own `index` argument immediately before the `bl`, with no narrowing
 * instruction on either side. */
void fn_8010B094(u32 index);

#endif
