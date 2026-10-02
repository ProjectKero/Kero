#ifndef GAME_ACTORCODE3AEXTRADATA_H
#define GAME_ACTORCODE3AEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "musyx/musyx.h"

/* The extra data of a code 0x3A actor, a gadget that takes hold of the actor
 * that touches it and carries it between its waypoints. Only the fields
 * HitActorCode3A and TickActorCode3A use are named. */
typedef struct ActorCode3AExtraData {
    u8 pad00[0x1C];
    Actor *held;            /* 0x1C: the actor it holds */
    f32 timer;              /* 0x20: seconds in the current state */
    f32 age;                /* 0x24: seconds since it was built, flags the actor 0x100 after lbl_8029E854 */
    u8 state;               /* 0x28: 0 moving to the next waypoint, 1 holding, 2 carrying, 3 to 6 releasing, 7 picking the next waypoint */
    s8 cur;                 /* 0x29: the waypoint it is leaving */
    s8 next;                /* 0x2A: the waypoint it moves to */
    s8 count;               /* 0x2B: how many waypoints */
    s16 launchAngle;        /* 0x2C: degrees, turns the launch about the up axis */
    u8 pad2E[2];
    f32 launchSpeed;        /* 0x30 */
    f32 segmentTime;        /* 0x34: seconds the carry between two waypoints takes */
    f32 speed;              /* 0x38: how fast the carry is */
    Vec gadgetBasis[3];     /* 0x3C: the gadget's own basis when it took hold */
    Vec waypoints[2];       /* 0x60 */
    Vec offset;             /* 0x78: where the held actor is from the gadget */
    Vec heldBasis[3];       /* 0x84: the held actor's basis once turned level */
    u8 padA8[8];
    SND_VOICEID voice;      /* 0xB0 */
} ActorCode3AExtraData;

#endif
