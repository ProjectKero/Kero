#ifndef GAME_CHOMPEXTRADATA_H
#define GAME_CHOMPEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AnimBlendState.h"

struct Actor;

/* ChompExtraData.state: Chomp takes a player standing at its mouth, plays three timed animation
 * phases, spits the player out and rests. */
typedef enum ChompState {
    CHOMP_STATE_WAITING = 0, /* rests a second, then takes a player within the grab radius */
    CHOMP_STATE_GRAB = 1,    /* the first phase log plays */
    CHOMP_STATE_CHEW = 2,    /* the second log, with the step tracker running (UpdateChompTrackedPhase) */
    CHOMP_STATE_SPIT = 3,    /* the third log; the player is shot out at 0.73 seconds */
    CHOMP_STATE_REST = 4,    /* rests one second */
    CHOMP_STATE_RESET = 5    /* plays the fourth log and puts the actor back home (also the state after Init) */
} ChompState;

/* The message a chomp passes its event script (StartKeroEvent's last argument). */
typedef enum ChompEvent {
    CHOMP_EVENT_GRAB = 1,      /* it takes the player */
    CHOMP_EVENT_THROWN = 2,    /* it shoots the player out (with the throw sound) */
    CHOMP_EVENT_SPIT_OVER = 3  /* the spit log is over */
} ChompEvent;

/* Actor.extraData of an ACTOR_CODE_CHOMP actor (InitChomp): a launcher that
 * takes hold of the level's player when it comes close, holds it over the
 * actor for a while and shoots it out. */
typedef struct ChompExtraData {
    AnimBlendState anim;
/* ChompExtraData.flags */

/* ChompExtraData.flags */

    struct Actor *carried;  /* 0x1C: the player it has hold of, or NULL */
    f32 timer;              /* 0x20: seconds in the current state */
    u8 state;               /* 0x24: a ChompState */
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
