#ifndef _GAME_FN_800CBF34
#define _GAME_FN_800CBF34

#include <dolphin/types.h>

/* Still fully unclaimed - real signature inferred strictly from real
 * call sites (game/ActorEventHandlerCluster_8002AE94.c's own
 * OpSpawnActorWithColor1/OpSpawnActorWithColor2, 2 int/1 float/2 int
 * args). Declared s32-returning (both real callers ultimately store
 * the result as/into an s32 field either way). */
s32 fn_800CBF34(s32 a, s32 b, f32 c, s32 d, s32 e);

#endif
