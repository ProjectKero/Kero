#ifndef GAME_CHOMPEXTRADATA_H
#define GAME_CHOMPEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AnimBlendState.h"

struct Actor;

/* Actor.extraData of a code 0x1E actor (InitChomp): a launcher that
 * takes hold of the level's player when it comes close, holds it over the
 * actor for a while and shoots it out. */
typedef struct ChompExtraData {
    AnimBlendState anim;
/* ChompExtraData.flags */
#define CHOMP_FLAG_HOLDING 1  /* it has hold of the player */
#define CHOMP_FLAG_TRACKER_RUNNING 2  /* the step tracker is running */

    struct Actor *carried;  /* 0x1C: the player it has hold of, or NULL */
    f32 timer;              /* 0x20: seconds in the current state */
    u8 state;               /* 0x24: see TickChomp */
    u8 pad25[7];
    u16 flags;              /* 0x2C: CHOMP_FLAG_* */
    struct Actor *owner;    /* 0x30: the actor itself */
    struct Actor *child;    /* 0x34: the actor that records the phase logs */
    s16 launchYaw;          /* 0x38: degrees the launch direction is turned about the vertical */
    s16 yawSpread;          /* 0x3A: how far in degrees a random draw may move it */
    Vec home;               /* 0x3C: where the actor rests */
    f32 startY;             /* 0x48: the actor's height when the launch phase began */
    f32 playerY;            /* 0x4C: the player's height when it was taken hold of */
    f32 maxSpeed;           /* 0x50: launch speed ceiling */
    struct Actor *sfx;      /* 0x54: the looping sound emitter, or NULL */
} ChompExtraData;

#endif
