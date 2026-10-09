#ifndef GAME_SQUARETARGETEXTRADATA_H
#define GAME_SQUARETARGETEXTRADATA_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/KeroVM.h"
#include "game/AnimBlendState.h"

/* Actor.extraData of a square target (code 0x41): a square bullseye that
 * catches the frog landing in its box and raises a bonus bubble under it.
 * Only the fields this unit uses are named. */
typedef struct SquareTargetExtraData {
    AnimBlendState anim;
    Actor *held;             /* 0x1C: the player it has taken hold of */
    u8 state;                /* 0x20: 0 waiting, 1 waiting for the event, 2 raising the bubble, 3 waiting for the player to go, 4 reset */
    u8 param;                /* 0x21: InitSquareTarget's `param`; the tick doesn't read it */
    u8 pad22[2];
    KeroFiber *event; /* 0x24: the record StartKeroEvent bound */
    Actor *bubble;          /* 0x28: the actor the player is handed to, or NULL */
    f32 timer;               /* 0x2C: seconds in state 2 */
} SquareTargetExtraData;

#endif
