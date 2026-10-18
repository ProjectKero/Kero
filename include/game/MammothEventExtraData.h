#ifndef GAME_MAMMOTHEVENTEXTRADATA_H
#define GAME_MAMMOTHEVENTEXTRADATA_H

#include <dolphin/types.h>
#include "game/AnimBlendState.h"

struct Actor;

/* Actor.extraData of the type set up by SpawnMammothEvent (InitCtxSubtypeAndAllocExtraData
 * code 0xA): a copy of another actor, ticked by TickMammothEvent. */
typedef struct MammothEventExtraData {
    AnimBlendState anim;
    u8 state;              /* 0x1C: TickMammothEvent's state, 0-9 */
    u8 paused;             /* 0x1D: TickMammothEvent does nothing while it is set */
    u8 touched;            /* 0x1E: set by MarkMammothEventTouched, cleared every tick */
    u8 sfxPlayed;          /* 0x1F: set once state 4's sound has played */
    u8 holdPlayer;         /* 0x20: while set, the player's pose is held at 8 */
    u8 pad21[3];
    f32 countdown;         /* 0x24: state 7's countdown, seconds */
    struct Actor *source;  /* 0x28: the actor it copies */
    struct Actor *nearActor; /* 0x2C: SpawnMammothEvent's `b`; the player must come within 6 units of it */
    s32 eventIndex;        /* 0x30: SpawnMammothEvent's `c`; the event the states start */
    f32 recoverTime;       /* 0x34: seconds state 9 has waited */
} MammothEventExtraData; /* size 0x38 */

#endif
