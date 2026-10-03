#ifndef _GAME_FN_8008699C
#define _GAME_FN_8008699C

#include <dolphin/types.h>
#include "game/Actor.h"

/* The code 0x35 actors, registered by InitActorCode35, and the toggle their
 * hits flip (HitActorCode35). */
typedef struct ActorCode35Set {
    u8 toggle;        /* 0x00 */
    u8 count;         /* 0x01 */
    u8 pad02[2];
    Actor *actors[5]; /* 0x04 */
} ActorCode35Set;

extern ActorCode35Set g_actorCode35Set;

void InitActorCode35(Actor *actor);

#endif
