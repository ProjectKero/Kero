#ifndef GAME_LOOKUPSLOTRECORDFREELISTNODE
#define GAME_LOOKUPSLOTRECORDFREELISTNODE

#include <dolphin/types.h>

/* Real 1-arg signature confirmed via this function's own disasm (reads
 * its incoming r3 immediately: `arg0+0x10000` sentinel test) - disagreed
 * with BOTH pre-existing guesses at this address: game/
 * ActorEventFieldOpCluster_8010FAB4.c's own `u8 vidGetInternalId(s32 index)`
 * (right arg count, wrong types) and game/synthSendKeyOff.c's/game/
 * sndFXCheck.c's own `s32 vidGetInternalId(void)` (0 args - both
 * of those call sites happen to compile to identical bytes anyway
 * because retail's real source ALSO relies on the argument already
 * sitting untouched in r3 from each caller's own incoming parameter -
 * see game/vidGetInternalId.c's own doc comment). */
s32 vidGetInternalId(u32 arg0);

#endif
