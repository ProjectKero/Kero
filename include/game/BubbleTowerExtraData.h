#ifndef GAME_BUBBLETOWEREXTRADATA_H
#define GAME_BUBBLETOWEREXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AnimBlendState.h"

/* BubbleTowerExtraData.flags */
#define BUBBLE_TOWER_FLAG_SKIP_CATCH 4  /* skip the catch event and sound */

/* Actor.extraData of code 0x22: a ring of six actors orbiting a centre actor
 * (see OrbitRing.h). */
typedef struct BubbleTowerExtraData {
    AnimBlendState anim;
    Actor *held;        /* 0x1C: the actor the ring is carrying, or NULL */
    f32 timer;          /* 0x20: seconds in the current state */
    f32 delay;          /* 0x24: seconds the idle ring has run, until the top actor is let go of */
    f32 angle;          /* 0x28: how far the ring is turned, handed to TurnBubbleTower */
    f32 baseAngle;      /* 0x2C: the ring angle the held actor was taken at */
    f32 unused30;       /* 0x30: cleared when the ring is reset, never read */

    Actor *center;      /* 0x34: the actor the extra data belongs to; the ring orbits it */
    Actor *hub;         /* 0x38: sits above the centre */
    Actor *spare;       /* 0x3C: optional, sits a little higher than the hub */
    Actor *ring[6];     /* 0x40: the six actors that orbit */
    Actor *bubble[6];    /* 0x58: one effect actor per ring member, NULL for none */
    Actor *top;         /* 0x70: sits above the hub */
    Actor *shadow;      /* 0x74: carries the texture keyframes of the centre and the marker */
    Vec axis;           /* 0x78: the axis the spinning states turn the ring about */
    Vec hubBasis[3];    /* 0x84: the hub's orientation to start the spin from */
    Vec heldBasis[3];   /* 0xA8: the held actor's orientation, which the spinning states turn into the actor */
    Vec heldPos;        /* 0xCC: the held actor's position, which the spinning states turn into the actor */
    u16 flags;          /* 0xD8: BUBBLE_TOWER_FLAG_* */
    u8 state;           /* 0xDA: TickBubbleTower's state, 0-8 */
    Actor *emitter;     /* 0xDC: the sound emitter that follows the centre */
} BubbleTowerExtraData;

/* Actor.extraData of a Bubble Tower part (code 0x24): the hub, a ring car
 * or the top, and which one it is. */
typedef struct BubbleTowerPartExtraData {
    AnimBlendState anim;
    s16 part;                   /* 0x1C: ring index 0-5, -1 for the hub, -2 for the top */
    BubbleTowerExtraData *ring; /* 0x20 */
    Actor *center;              /* 0x24 */
} BubbleTowerPartExtraData;

#endif
