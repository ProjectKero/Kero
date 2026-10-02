#ifndef _GAME_INITACTORSUBSTATETYPE3
#define _GAME_INITACTORSUBSTATETYPE3

#include <dolphin/types.h>
#include "game/Actor.h"

/* The two hooks a sub-state type 3 carries: the first starts the state's
 * effect on the chained actors (SetChainedFieldFlag*), the second asks
 * whether it has cleared (IsChainedFieldClear*). */
typedef s32 (*SubStateHook)(void *ctx);

void InitActorSubStateType3(Actor *ctx, f32 value, SubStateHook onStart, SubStateHook isClear);

#endif
