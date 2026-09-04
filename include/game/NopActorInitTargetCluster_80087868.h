#ifndef _GAME_NOPACTORINITTARGETCLUSTER_80087868
#define _GAME_NOPACTORINITTARGETCLUSTER_80087868

#include <dolphin/types.h>

void MaybeSetActorExtraDataByteFlag0x10(void *actor);

/* Nop_80087868's real signature is void(void) - deliberately NOT declared
 * here. Its sole caller (game/ActorEventHandlerCluster_8002A730.c's
 * MaybeForwardActorInitValue35) is a documented historical arg-count
 * mismatch (same class as MaybeTestFlagBit1/MaybeSafeCallFn80109248) and
 * keeps its own local extern with the wrong-but-byte-exact void(s32 arg)
 * shape; putting the real prototype here would conflict with that. */

#endif
