#ifndef GAME_SMUSHYEXTRADATA_H
#define GAME_SMUSHYEXTRADATA_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/AnimBlendState.h"

/* The part of a code 8 actor's extra data its state machine runs on (it
 * starts at +0x1C of the extra data): a gadget that grabs the level player,
 * plays a scripted sequence and throws it. Only the fields TickSmushy
 * uses are named. */
typedef struct SmushyState {
    u8 phase;               /* 0x00: 0 waiting, 1 to 4 the grab sequence, 5 the throw, 6 the release, 7 and 9 waiting, 8 away */
    u8 busy;                /* 0x01: nonzero freezes the machine */
    u8 grabbed;             /* 0x02: nonzero holds the player in pose 8 */
    u8 pad03;
    f32 timer;              /* 0x04: seconds left in the phase */
    u8 pad08[4];
    Actor *log;             /* 0x0C: the actor the sequence is logged on */
    u16 ids[6];             /* 0x10: the entries the sequence logs */
    s32 eventCode;          /* 0x1C: the script event the phases start */
    f32 launchSpeed;        /* 0x20 */
    f32 launchAngle;        /* 0x24 */
    f32 spreadDir;          /* 0x28: how far the throw direction is randomised */
    f32 spreadSpeed;        /* 0x2C */
    f32 spreadAngle;        /* 0x30 */
} SmushyState;

typedef struct SmushyExtraData {
    AnimBlendState anim;
    SmushyState state;
} SmushyExtraData;

#endif
