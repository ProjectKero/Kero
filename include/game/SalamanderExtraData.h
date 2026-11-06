#ifndef GAME_SALAMANDEREXTRADATA_H
#define GAME_SALAMANDEREXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AnimBlendState.h"

/* SalamanderExtraData.flags */
#define SALAMANDER_FLAG_STAND_ON_GROUND 1    /* settle onto the ground height */
#define SALAMANDER_FLAG_CARRYING 2           /* it is carrying the rider */
#define SALAMANDER_FLAG_THROW_SOUND_PLAYED 4 /* the throw sound has played */

/* SalamanderExtraData.state: the salamander takes a player falling in front of it, carries it,
 * walks it to `target` and puts it down, then goes back home. */
typedef enum SalamanderState {
    SALAMANDER_STATE_WAITING = 0,  /* waits for a falling player within 1.2 units in front of it */
    SALAMANDER_STATE_TURN = 1,     /* turns to the rider for 0.4 seconds */
    SALAMANDER_STATE_CARRY = 3,    /* the carry animation (StepSalamanderCarry) */
    SALAMANDER_STATE_WALK = 4,     /* walks the carried player to `target` */
    SALAMANDER_STATE_UNUSED_5 = 5, /* never entered; HoldRider holds the player higher in it */
    SALAMANDER_STATE_PUT_DOWN = 6, /* puts the player down (StepSalamanderPutDown) */
    SALAMANDER_STATE_UNUSED_7 = 7, /* never entered; as UNUSED_5 */
    SALAMANDER_STATE_FINISH = 8,   /* the animation ended: runs SALAMANDER_EVENT_FINISH */
    SALAMANDER_STATE_RESET = 9     /* back at `home`, starts again (also the state after Init) */
} SalamanderState;

/* The message a salamander passes its body's event script (StartKeroEvent's last argument). */
typedef enum SalamanderEvent {
    SALAMANDER_EVENT_CATCH = 1,    /* it catches a falling player in front of it */
    SALAMANDER_EVENT_PICK_UP = 3,  /* it picks the player up */
    SALAMANDER_EVENT_WALK = 4,     /* the carry animation reaches the walk */
    SALAMANDER_EVENT_PUT_DOWN = 8, /* it reaches `target` and puts the player down */
    SALAMANDER_EVENT_THROW = 9,    /* it throws the player */
    SALAMANDER_EVENT_FINISH = 10,  /* the put-down animation is over */
    SALAMANDER_EVENT_SPLASH = 11  /* it goes into or comes out of the water with the player (the scripts start a water splash; with the pick-up or release sound) */
} SalamanderEvent;

/* The extra data of ACTOR_CODE_SALAMANDER (0x90 bytes), the controller of a creature
 * that takes the player in its arms and carries it off: `owner` is the
 * creature's render slot, `rider` the player it has hold of. */
typedef struct SalamanderExtraData {
    AnimBlendState anim;
    Actor *rider;           /* 0x1C: the player it is going for or carrying, or NULL */
    u8 state;               /* 0x20: a SalamanderState */
    u8 holderCount;         /* 0x21 */
    u16 flags;              /* 0x22: SALAMANDER_FLAG_* */
    Actor *holders[10];     /* 0x24: actors told about the rider as the creature passes them */
    f32 timer;              /* 0x4C: seconds in the state */
    f32 eventClock;         /* 0x50: seconds the course's hazard events count on */
    f32 stride;             /* 0x54: how far one unit of the creature's root motion moves it */
    Actor *owner;           /* 0x58 */
    Vec home;               /* 0x5C: where the creature starts and returns to */
    Vec homeForward;        /* 0x68: its heading there */
    union {
        Vec secondPoint;    /* 0x74: SetSalamanderPoint's mode 2; only its y is kept on the ground, nothing reads it */
        struct {
            u8 pad74[4];
            f32 groundY;    /* 0x78 */
        };
    };
    Vec target;             /* 0x80: where it takes the rider */
    Actor *sfxEmitter;      /* 0x8C: the sound it plays while it walks back, or NULL */
} SalamanderExtraData;

#endif
