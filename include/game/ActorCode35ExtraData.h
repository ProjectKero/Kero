#ifndef GAME_ACTORCODE35EXTRADATA_H
#define GAME_ACTORCODE35EXTRADATA_H

#include <dolphin/types.h>

struct Actor;

/* Actor.extraData of code 0x35 (InitActorCode35, 0x28 bytes): HitActorCode35
 * takes the mover and TickActorCode35 runs its events. */
typedef struct ActorCode35ExtraData {
    u8 pad00[0x1C];
    struct Actor *mover;   /* 0x1C: the mover that hit it, until state 2 ends */
    u8 state;              /* 0x20: 0 idle, 1 hit, 2 counting, 3 reset */
    u8 pad21[3];
    f32 timer;             /* 0x24: seconds in state 2 */
} ActorCode35ExtraData;

#endif
