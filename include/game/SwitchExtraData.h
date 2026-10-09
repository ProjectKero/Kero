#ifndef GAME_SWITCHEXTRADATA_H
#define GAME_SWITCHEXTRADATA_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/KeroVM.h"
#include "game/AnimBlendState.h"

/* The extra data of a Switch (code 0x37, Hypnotron and Techtron): it stops
 * the frog that lands on it, presses down, flips between its two textures and rises again. Only the fields TickSwitch
 * uses are named. */
typedef struct SwitchExtraData {
    AnimBlendState anim;
    Actor *rod;             /* 0x1C: the actor that rides the lift's top */
    f32 timer;              /* 0x20: seconds in the current state */
    f32 baseY;              /* 0x24: the platform's height when raised */
    u8 state;               /* 0x28: 0 idle, 1 lowering, 2 raising, 3 waiting on its event, 4 waiting for the player to go */
    u8 pad29[3];
    Actor *platform;        /* 0x2C */
    Actor *self;            /* 0x30: the lift's own actor; the rider stands on it once let go */
    KeroFiber *event; /* 0x34: the event of state 3 while it runs */
} SwitchExtraData;

#endif
