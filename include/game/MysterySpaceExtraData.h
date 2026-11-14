#ifndef GAME_MYSTERYSPACEEXTRADATA_H
#define GAME_MYSTERYSPACEEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/KeroVM.h"
#include "game/AnimBlendState.h"

struct Actor;

/* MysterySpaceExtraData.state: a balloon takes hold of a player that lands in it, pops to show its
 * prize model, which turns for four seconds, and lets the player go. */
typedef enum MysterySpaceState {
    MYSTERY_SPACE_STATE_WAITING = 0,          /* waits for a player landing inside its radius */
    MYSTERY_SPACE_STATE_WAIT_GRAB_EVENT = 1,  /* waits for the grab event, then runs MYSTERY_SPACE_EVENT_GRABBED */
    MYSTERY_SPACE_STATE_PAUSE = 2,            /* half a second */
    MYSTERY_SPACE_STATE_POP = 3,              /* MYSTERY_SPACE_EVENT_POP: the balloon hides and the prize model appears with a burst */
    MYSTERY_SPACE_STATE_SPIN = 4,             /* the model turns for four seconds */
    MYSTERY_SPACE_STATE_SPIN_DONE = 5,
    MYSTERY_SPACE_STATE_HIDE_MODEL = 6,       /* MYSTERY_SPACE_EVENT_HIDE_MODEL: the model is hidden again */
    MYSTERY_SPACE_STATE_SETTLE = 7,
    MYSTERY_SPACE_STATE_RELEASE = 8,          /* MYSTERY_SPACE_EVENT_RELEASE: lets the player go and stops ticking */
    MYSTERY_SPACE_STATE_SHOW_BALLOON = 9,     /* un-hides the balloon once the level has no player */
    MYSTERY_SPACE_STATE_RESET = 10            /* puts it back to its start once the level has no player */
} MysterySpaceState;

/* The message a mystery space passes its event script (StartKeroEvent's last argument). */
typedef enum MysterySpaceEvent {
    MYSTERY_SPACE_EVENT_GRAB = 0,       /* it takes hold of the frog */
    MYSTERY_SPACE_EVENT_GRABBED = 1,    /* the grab event has ended */
    MYSTERY_SPACE_EVENT_POP = 2,        /* it pops and hides itself */
    MYSTERY_SPACE_EVENT_HIDE_MODEL = 3, /* the spin is done; its model hides */
    MYSTERY_SPACE_EVENT_RELEASE = 4     /* it lets the frog go */
} MysterySpaceEvent;

/* Actor.extraData of a Mystery Space (ACTOR_CODE_MYSTERY_SPACE), the red ? balloon
 * hovering over a spot the player can land on: it bobs about `home` until the
 * level's player lands inside its radius, then pops and shows one of the
 * g_mysterySpacePrizeModels prizes. */
typedef struct MysterySpaceExtraData {
    AnimBlendState anim;
/* MysterySpaceExtraData.flags */
#define MYSTERY_SPACE_FLAG_ARMED 1 /* the balloon is armed */
#define MYSTERY_SPACE_FLAG_POP_SOUND_PLAYED 0x2 /* the pop sound has played */

    struct Actor *target;    /* 0x1C: the player that landed */
    u8 state;                /* 0x20: a MysterySpaceState */
    s8 kind;                 /* 0x21: row (plus one) of kMysterySpacePrizeOffsets, -1 for none */
    u8 flags;                /* 0x22: MYSTERY_SPACE_FLAG_* */
    u8 mode;                 /* 0x23: 1 or 2 makes it bob */
    struct Actor *model;     /* 0x24: the prize model it shows when it pops */
    f32 timer;               /* 0x28: seconds in the current state */
    f32 radius;              /* 0x2C: how close the player must land */
    f32 unused30;            /* 0x30: zeroed when the space rearms (MYSTERY_SPACE_STATE_RESET), never read */
    Vec home;                /* 0x34 */
    f32 groundY;             /* 0x40: the height of the nearest ground node below */
    u8 pad44[4];
    struct Actor *link;      /* 0x48 */
    KeroFiber *event; /* 0x4C: the event it is waiting for, or NULL */
} MysterySpaceExtraData;

#endif
