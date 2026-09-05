#ifndef _GAME_FN_800ABF8C
#define _GAME_FN_800ABF8C

#include <dolphin/types.h>

/* Real return type is void* - game/OpSpawnActorFromDirectionVector.c's own real caller
 * meaningfully uses the returned value (`newActor = fn_800ABF8C(pool, 2)`);
 * game/ActorEventHandlerCluster_80028138.c's own call just discards it,
 * which is a behaviorally-identical (zero-codegen-difference) way to call
 * the same real function, not a genuine second signature. */
void *fn_800ABF8C(void *pool, s32 index);

#endif
