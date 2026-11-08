#ifndef GAME_BOMBEXTRADATA_H
#define GAME_BOMBEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/KeroVM.h"
#include "game/AnimBlendState.h"

struct Actor;

/* BombExtraData.state: the bomb takes hold of a player that comes close, swells and flashes, then
 * throws the player away from itself. */
typedef enum BombState {
    BOMB_STATE_IDLE = 0,      /* waits for the level's player to be ready to be held */
    BOMB_STATE_GRABBED = 1,   /* holds the player; waits for the first script event to end */
    BOMB_STATE_SWELL = 2,     /* swells and flashes for three seconds, running BOMB_EVENT_SWELL_BEGIN to BOMB_EVENT_SWELL_DONE on the way */
    BOMB_STATE_WAIT_HOLD = 3, /* waits for the hold flag, then hides itself */
    BOMB_STATE_LAUNCH = 4,    /* lets the player go, aimed away from the bomb */
    BOMB_STATE_SPENT = 5      /* nothing more happens */
} BombState;

/* The message a bomb passes its event script (StartKeroEvent's last argument). */
typedef enum BombEvent {
    BOMB_EVENT_GRAB = 1,        /* it takes hold of the player */
    BOMB_EVENT_HELD = 2,        /* the grab event has ended; the swell starts */
    BOMB_EVENT_SWELL_BEGIN = 3, /* the swell's first frame */
    BOMB_EVENT_SWELL_MID = 4,   /* one second into the swell */
    BOMB_EVENT_SWELL_END = 5,   /* two seconds into the swell */
    BOMB_EVENT_SWELL_DONE = 6,  /* three seconds in: the swell is over (with the launch sound) */
    BOMB_EVENT_LAUNCH = 7       /* the hold flag is set: the bomb hides and throws the player */
} BombEvent;

/* Actor.extraData of an ACTOR_CODE_BOMB actor (InitBomb): it takes hold of the
 * level's player when the player is close, swells and flashes, then lets it
 * go launched. */
typedef struct BombExtraData {
    AnimBlendState anim;
/* BombExtraData.flags */
#define BOMB_FLAG_CAN_GRAB 2     /* it can take hold of a player */
#define BOMB_FLAG_UNUSED_4 4     /* only ever cleared */
#define BOMB_FLAG_SWELL_BEGUN 8 /* the swell's first event has run */
#define BOMB_FLAG_SWELL_MID 0x10 /* its second event has run, one second in */
#define BOMB_FLAG_SWELL_END 0x20 /* its third event has run, two seconds in */

    struct Actor *target;   /* 0x1C: the player it has hold of */
    u8 state;               /* 0x20: a BombState */
    u8 tevColor;            /* 0x21: how much the actor's TEV color 0 is lit (ApplyBombGlowColor) */
    u16 flags;              /* 0x22: BOMB_FLAG_* */
    f32 timer;              /* 0x24: seconds in the current state */
    struct Actor *linked;   /* 0x28: another actor that is shown and hidden with it, or NULL */
    KeroFiber *event; /* 0x2C: the event it is waiting for, or NULL */
    Vec baseScale;          /* 0x30: its scale at rest */
    u8 pad3C[2];
    u8 unused3E;            /* 0x3E: cleared at init and every tick; never read */
    f32 launchSpeed;        /* 0x40: the speed the player is let go at */
} BombExtraData;

#endif
