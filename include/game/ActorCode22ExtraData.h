#ifndef GAME_ACTORCODE22EXTRADATA_H
#define GAME_ACTORCODE22EXTRADATA_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* Actor.extraData of code 0x22: a ring of six actors orbiting a centre actor
 * (see OrbitRing.h). */
typedef struct ActorCode22ExtraData {
    u8 pad00[0x34];
    Actor *center;      /* 0x34: the actor the extra data belongs to; the ring orbits it */
    Actor *hub;         /* 0x38: sits above the centre */
    Actor *spare;       /* 0x3C: optional, sits a little higher than the hub */
    Actor *ring[6];     /* 0x40: the six actors that orbit */
    Actor *spark[6];    /* 0x58: one effect actor per ring member, NULL for none */
    Actor *top;         /* 0x70: sits above the hub */
    Actor *shadow;      /* 0x74: carries the texture keyframes of the centre and the marker */
    u8 pad78[0xDA - 0x78];
    u8 unkDA;           /* 0xDA */
    u8 padDB;
    Actor *emitter;     /* 0xDC: the sound emitter that follows the centre */
} ActorCode22ExtraData;

/* Actor.extraData of code 0x24, which the hub, the ring members and the top
 * actor carry: which part of the orbit ring they are. */
typedef struct ActorCode24ExtraData {
    u8 pad00[0x1C];
    s16 part;                   /* 0x1C: ring index 0-5, -1 for the hub, -2 for the top */
    u8 pad1E[2];
    ActorCode22ExtraData *ring; /* 0x20 */
    Actor *center;              /* 0x24 */
} ActorCode24ExtraData;

#endif
