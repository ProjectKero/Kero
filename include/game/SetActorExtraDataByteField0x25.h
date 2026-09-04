#ifndef _GAME_SETACTOREXTRADATABYTEFIELD0X25
#define _GAME_SETACTOREXTRADATABYTEFIELD0X25

#include <dolphin/types.h>

void MaybeSetActorExtraDataByteField0x25(void *actor, s8 value);

/* MaybeSetActorExtraDataIntField0xA4's real signature is (void *actor,
 * s32 value) - deliberately NOT declared here. Its sole caller (game/
 * ActorEventHandlerCluster_8002E2AC.c's MaybeForwardParams3_2) is a
 * documented historical mismatch (extra dead float argument) and keeps
 * its own local extern; putting the real prototype here would conflict
 * with that. */

#endif
