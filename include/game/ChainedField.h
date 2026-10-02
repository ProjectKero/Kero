#ifndef GAME_CHAINEDFIELD_H
#define GAME_CHAINEDFIELD_H

#include <dolphin/types.h>

/* The hook pairs InitActorSubStateType3 is given: the Set* function starts the
 * effect on the chained actors, the IsChainedFieldClear* function reports
 * whether it has cleared. */
s32 SetChainedFieldFlag(void *ctx);
s32 IsChainedFieldClear(void *ctx);
s32 SetChainedFieldFlag2(void *ctx);
s32 IsChainedFieldClear2(void *ctx);
s32 SetChainedFieldFlag3(void *ctx);
s32 IsChainedFieldClear3(void *ctx);

#endif
