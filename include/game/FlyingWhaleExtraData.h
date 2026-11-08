#ifndef GAME_FLYINGWHALEEXTRADATA_H
#define GAME_FLYINGWHALEEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AnimBlendState.h"

/* FlyingWhaleExtraData.state: the whale waits for the level's player, catches it, carries it along
 * its path and flings it out. */
typedef enum FlyingWhaleState {
    FLYING_WHALE_STATE_WAITING = 0, /* waits for the player to come close */
    FLYING_WHALE_STATE_CATCH = 1,   /* the catch animation plays; at its end the path starts */
    FLYING_WHALE_STATE_CARRY = 2,   /* carries the player; counts rounds, with the hazard event on a timer */
    FLYING_WHALE_STATE_THROW = 3,   /* holds the player until the throwing frame, then flings it */
    FLYING_WHALE_STATE_THROWN = 4,  /* the player is gone; the whale finishes its path */
    FLYING_WHALE_STATE_RESET = 6    /* end of the path: back to rest (also the state after Init) */
} FlyingWhaleState;

/* The message a flying whale passes its owner's event script (StartKeroEvent's last argument). */
typedef enum FlyingWhaleEvent {
    FLYING_WHALE_EVENT_CATCH = 1,   /* it stops and catches the player */
    FLYING_WHALE_EVENT_CARRY = 2,   /* the catch animation is over: it flies off along its path */
    FLYING_WHALE_EVENT_THROWN = 3,  /* it lets go of the player */
    FLYING_WHALE_EVENT_RUN_END = 4  /* it has run out of path and resets */
} FlyingWhaleEvent;

/* Actor.extraData of the Flying Whale (ACTOR_CODE_FLYING_WHALE, ice; InitFlyingWhale): it
 * waits at `home`, picks up a frog that lands on its tour button, carries
 * it round and flings it out. `owner` is the actor that is drawn and moved
 * along the paths. The block is shared by the states, so several fields are
 * read two ways. Only the fields the handlers touch are named. */
typedef struct FlyingWhaleExtraData {
    AnimBlendState anim;
/* FlyingWhaleExtraData.flags */
#define FLYING_WHALE_FLAG_HOLD_SOUND 1 /* the hold sound has started */
#define FLYING_WHALE_FLAG_PATH_A 2     /* follows path A in a loop */
#define FLYING_WHALE_FLAG_PATH_B 4     /* follows path B once */

    struct Actor *player;   /* 0x1C: the player it has caught, or NULL */
    f32 timer;              /* 0x20 */
    u8 state;               /* 0x24: a FlyingWhaleState */
    u8 index;               /* 0x25: the path segment it is on, or the number of catches */
    u16 flags;              /* 0x26: FLYING_WHALE_FLAG_* */
    Vec home;               /* 0x28: where the creature sits on the ground */
    struct Actor *owner;    /* 0x34: the actor that is drawn (its `visual`) */
    u8 countA;              /* 0x38: points of pathA */
    u8 countB;              /* 0x39: points of pathB */
    union {
        u8 ringValue;       /* 0x3A: the value of the ring the player is in */
        u8 countBSegments;  /* pathB segments beyond the first two */
    };
    u8 ring;                /* 0x3B: how close the player is, 0 outermost to 2 innermost */
    union {
        Vec caughtPos;      /* 0x3C: where the player was caught */
        Vec origin;         /* where the owner sits while it just drifts */
    };
    Vec pathA[10];          /* 0x48 */
    union {
        Vec pathB[20];      /* 0xC0 */
        struct {
            Vec caughtPos2; /* 0xC0: a second copy of caughtPos */
            u8 padCC[0xD8 - 0xCC];
            Vec lookAt;     /* 0xD8: the point the owner faces */
        };
    };
    f32 timesA[10];         /* 0x1B0: seconds each pathA segment takes */
    f32 timesB[20];         /* 0x1D8 */
    f32 time;               /* 0x228: seconds into the current segment */
    u8 colliderCount;       /* 0x22C */
    struct Actor *colliders[6]; /* 0x230: what the caught player can bump into */
    u8 ringValues[3];       /* 0x248: set per ring by SetFlyingWhaleRing */
    f32 soundTimer;         /* 0x24C */
    u8 pad250[4];
    u32 sfx;                /* 0x254: the looping sound while it holds the player */
} FlyingWhaleExtraData;

#endif
