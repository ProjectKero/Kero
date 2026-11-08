#ifndef GAME_SNAKESTATE_H
#define GAME_SNAKESTATE_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/AnimBlendState.h"
#include <dolphin/mtx.h>

/* SnakeState.state: a snake lies in the grass. A frog that comes near is ambushed: the snake pops
 * up, chases and bites it, holds it while the player shakes the C stick, and flings it away when
 * it escapes or the rounds run out. With no player around it wanders up out of the grass now and
 * then. */
typedef enum SnakePhase {
    SNAKE_PHASE_DORMANT = 0,         /* hidden; ambient wandering starts when there is no player, an ambush when one is near */
    SNAKE_PHASE_AMBUSH_WAIT = 1,     /* waits for the player to rest, then holds it */
    SNAKE_PHASE_EMERGE_ANIM = 2,     /* the pop-up animation plays; at its end SNAKE_EVENT_CHASE */
    SNAKE_PHASE_CHASE = 3,           /* moves toward the player until within one unit */
    SNAKE_PHASE_BITE = 4,            /* the bite animation; at tick 0x258 the player is turned and bitten */
    SNAKE_PHASE_GRAB = 5,            /* carries the player at its attach point until the animation ends */
    SNAKE_PHASE_HOLD = 6,            /* up to five rounds of the stick-shaking check */
    SNAKE_PHASE_LAUNCH = 9,          /* carries the player until tick 0xFA, then launches it */
    SNAKE_PHASE_RETREAT_ANIM = 10,   /* the retreat animation plays */
    SNAKE_PHASE_RETREAT_WAIT = 11,   /* hides once the player is gone and the animation ends */
    SNAKE_PHASE_AMBIENT_WAIT = 12,   /* hidden at home; a timer, then pops up for no one */
    SNAKE_PHASE_AMBIENT_POP = 13,    /* pops up facing away from the camera */
    SNAKE_PHASE_AMBIENT_EMERGE = 14, /* pops up facing a random way */
    SNAKE_PHASE_AMBIENT_WALK = 15,   /* walks for three animation cycles */
    SNAKE_PHASE_AMBIENT_RETREAT = 16,/* goes back down */
    SNAKE_PHASE_POP_UP = 17          /* throws up the grass burst (StartSnakePopUp) */
} SnakePhase;

/* The message a snake passes its event script (StartKeroFiberAt's last argument). */
typedef enum SnakeEvent {
    SNAKE_EVENT_POP_UP = 1,  /* it pops up (at the resting player, or for no one) */
    SNAKE_EVENT_CHASE = 2,   /* the pop-up animation is over; it heads for the player */
    SNAKE_EVENT_BITE = 3,    /* within one unit: the bite animation starts */
    SNAKE_EVENT_BITTEN = 4,  /* the bite lands and it has hold of the player */
    SNAKE_EVENT_HOLD = 5,    /* the stick-shaking rounds start */
    SNAKE_EVENT_LAUNCH = 8,  /* the player shook free or five rounds passed: it throws the player */
    SNAKE_EVENT_RETREAT = 9  /* the throw animation is over; it waits to hide */
} SnakeEvent;

/* The state block at Actor.extraData+0x1C of ACTOR_CODE_SNAKE. Only the fields
 * StartSnakePopUp and TickSnakeAmbientWait touch are named. */
typedef struct SnakeState {
    u8 state;         /* 0x00: a SnakePhase */
    u8 pauseCount;    /* 0x01: TickSnake does nothing while it is nonzero */
    u8 escaped;       /* 0x02: the player wiggled free (SNAKE_PHASE_GRAB waits on it) */
    u8 playerNear;    /* 0x03: set by the player's approach, cleared every tick */
    u8 counter;       /* 0x04 */
    u8 playerHeld;    /* 0x05: the player is held, to be launched */
    Actor *target;    /* 0x08: the actor the sub-states act on */
    Actor *sfxEmitter; /* 0x0C */
    s32 eventIndex;   /* 0x10: the event the sub-states start */
    s32 burstValue;   /* 0x14: handed to the burst it spawns */
    f32 launchAimX;   /* 0x18: the XZ point the released player is launched toward */
    f32 launchAimZ;   /* 0x1C */
    f32 launchSpeed;  /* 0x20: LaunchFrog's arguments for the release */
    f32 launchLift;   /* 0x24 */
    Vec home;         /* 0x28: where the target is put back */
    f32 timer;        /* 0x34: seconds left in SNAKE_PHASE_AMBIENT_WAIT */
} SnakeState;

typedef struct SnakeExtraData {
    AnimBlendState anim;
    SnakeState state; /* 0x1C */
    u8 pad54[8];
} SnakeExtraData;

#endif
