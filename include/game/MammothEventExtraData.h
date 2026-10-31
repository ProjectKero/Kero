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
    MAMMOTH_EVENT_STATE_GRABBED = 2,       /* the player is held; sound and event 2 */
    MAMMOTH_EVENT_STATE_ANIM_START = 3,    /* switches the owner to animation 1 */
    MAMMOTH_EVENT_STATE_ANIM_1 = 4,        /* until tick 0x3E8 (a sound at 0x14A) */
    MAMMOTH_EVENT_STATE_ANIM_2 = 5,        /* until tick 0x7D0 */
    MAMMOTH_EVENT_STATE_ANIM_3 = 6,        /* until tick 0xBB8 */
    MAMMOTH_EVENT_STATE_RELEASE_WAIT = 7,  /* half a second */
    MAMMOTH_EVENT_STATE_LAUNCH = 8,        /* launches the player away from the owner */
    MAMMOTH_EVENT_STATE_RECOVER = 9        /* after the launch: waits for the player to be gone and the owner to recover */
} MammothEventState;

/* Actor.extraData of the type set up by SpawnMammothEvent (InitCtxSubtypeAndAllocExtraData
 * code 0xA): a copy of another actor, ticked by TickMammothEvent. */
typedef struct MammothEventExtraData {
    AnimBlendState anim;
    u8 state;              /* 0x1C: a MammothEventState */
    u8 paused;             /* 0x1D: TickMammothEvent does nothing while it is set */
    u8 touched;            /* 0x1E: set by MarkMammothEventTouched, cleared every tick */
    u8 sfxPlayed;          /* 0x1F: set once state 4's sound has played */
    u8 holdPlayer;         /* 0x20: while set, the player's pose is held at 8 */
    f32 countdown;         /* 0x24: state 7's countdown, seconds */
    struct Actor *source;  /* 0x28: the actor it copies */
    struct Actor *nearActor; /* 0x2C: SpawnMammothEvent's `b`; the player must come within 6 units of it */
    s32 eventIndex;        /* 0x30: SpawnMammothEvent's `c`; the event the states start */
    f32 recoverTime;       /* 0x34: seconds state 9 has waited */
} MammothEventExtraData; /* size 0x38 */

#endif
