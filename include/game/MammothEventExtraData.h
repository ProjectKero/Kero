#ifndef GAME_MAMMOTHEVENTEXTRADATA_H
#define GAME_MAMMOTHEVENTEXTRADATA_H

#include <dolphin/types.h>
#include "game/AnimBlendState.h"

struct Actor;

/* MammothEventExtraData.state: the mammoth takes hold of a resting player, plays its animation
 * (the script events follow the animation's tick marks), then throws the player. */
typedef enum MammothEventState {
    MAMMOTH_EVENT_STATE_WAITING = 0,       /* waits for a resting player to come near */
    MAMMOTH_EVENT_STATE_WAITING_AGAIN = 1, /* like WAITING, but a player that leaves sends it back to WAITING */
    MAMMOTH_EVENT_STATE_GRABBED = 2,       /* the player is held; sound and MAMMOTH_EVENT_MSG_ANIM_START */
    MAMMOTH_EVENT_STATE_ANIM_START = 3,    /* switches the owner to MAMMOTH_ANIM_AC */
    MAMMOTH_EVENT_STATE_ANIM_1 = 4,        /* until tick 0x3E8 (a sound at 0x14A) */
    MAMMOTH_EVENT_STATE_ANIM_2 = 5,        /* until tick 0x7D0 */
    MAMMOTH_EVENT_STATE_ANIM_3 = 6,        /* until tick 0xBB8 */
    MAMMOTH_EVENT_STATE_RELEASE_WAIT = 7,  /* half a second */
    MAMMOTH_EVENT_STATE_LAUNCH = 8,        /* launches the player away from the owner */
    MAMMOTH_EVENT_STATE_RECOVER = 9        /* after the launch: waits for the player to be gone and the owner to recover */
} MammothEventState;

/* The message a mammoth passes its event script (StartKeroFiberAt's last argument). */
typedef enum MammothEventMessage {
    MAMMOTH_EVENT_MSG_GRAB = 1,       /* it grabs the player */
    MAMMOTH_EVENT_MSG_ANIM_START = 2, /* its animation sequence starts */
    MAMMOTH_EVENT_MSG_ANIM_1 = 3,     /* the first animation starts */
    MAMMOTH_EVENT_MSG_ANIM_2 = 4,     /* animation frame 0x3E8 */
    MAMMOTH_EVENT_MSG_ANIM_3 = 5,     /* animation frame 0x7D0 */
    MAMMOTH_EVENT_MSG_RELEASE = 6,    /* animation frame 0xBB8: it lets go (with the release sound) */
    MAMMOTH_EVENT_MSG_RECOVERED = 7,  /* it is idle and solid again, waiting */
    MAMMOTH_EVENT_MSG_LAUNCH = 8      /* half a second after the release: the player is launched */
} MammothEventMessage;

/* Actor.extraData of the type set up by SpawnMammothEvent (InitCtxSubtypeAndAllocExtraData
 * ACTOR_CODE_MAMMOTH_EVENT): a copy of another actor, ticked by TickMammothEvent. */
typedef struct MammothEventExtraData {
    AnimBlendState anim;
    u8 state;              /* 0x1C: a MammothEventState */
    u8 paused;             /* 0x1D: TickMammothEvent does nothing while it is set */
    u8 touched;            /* 0x1E: set by MarkMammothEventTouched, cleared every tick */
    u8 sfxPlayed;          /* 0x1F: set once MAMMOTH_EVENT_STATE_ANIM_1's sound has played */
    u8 holdPlayer;         /* 0x20: while set, the player's pose is held at 8 */
    f32 countdown;         /* 0x24: MAMMOTH_EVENT_STATE_RELEASE_WAIT's countdown, seconds */
    struct Actor *source;  /* 0x28: the actor it copies */
    struct Actor *nearActor; /* 0x2C: SpawnMammothEvent's `b`; the player must come within 6 units of it */
    s32 eventIndex;        /* 0x30: SpawnMammothEvent's `c`; the event the states start */
    f32 recoverTime;       /* 0x34: seconds MAMMOTH_EVENT_STATE_RECOVER has waited */
} MammothEventExtraData; /* size 0x38 */

#endif
