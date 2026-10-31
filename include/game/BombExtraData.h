#ifndef GAME_BOMBEXTRADATA_H
#define GAME_BOMBEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/GrabberFlags.h"
#include "game/KeroVM.h"
#include "game/AnimBlendState.h"

struct Actor;

/* Actor.extraData of a code 0x1D actor (InitBomb): it takes hold of the
 * level's player when the player is close, swells and flashes, then lets it
 * go launched. */
typedef struct BombExtraData {
    AnimBlendState anim;
/* BombExtraData.flags */
#define BOMB_FLAG_CAN_GRAB 2     /* it can take hold of a player */
#define BOMB_FLAG_UNUSED_4 4     /* only ever cleared */
#define BOMB_FLAG_SWELL_BEGUN 8 /* the swell's first event has run */
#define BOMB_FLAG_SWELL_MID 0x10 /* its second event has run, one second in */
#define BOMB_FLAG_SWELL_END 0x20 /* its third event has run, two seconds in */

/* BombExtraData.flags */
#define BOMB_FLAG_CAN_GRAB 2     /* it can take hold of a player */
#define BOMB_FLAG_UNUSED_4 4     /* only ever cleared */
#define BOMB_FLAG_SWELL_BEGUN 8  /* the swell's first event has run */
#define BOMB_FLAG_SWELL_MID 0x10 /* its second event has run, one second in */
#define BOMB_FLAG_SWELL_END 0x20 /* its third event has run, two seconds in */

    struct Actor *target;   /* 0x1C: the player it has hold of */
    u8 state;               /* 0x20: see TickBomb */
    u8 tevColor;            /* 0x21: how much the actor's TEV color 0 is lit (ApplyBombGlowColor) */
    u16 flags;              /* 0x22: BOMB_FLAG_* */
    f32 timer;              /* 0x24: seconds in the current state */
    struct Actor *linked;   /* 0x28: another actor that is shown and hidden with it, or NULL */
    KeroFiber *event; /* 0x2C: the event it is waiting for, or NULL */
    Vec baseScale;          /* 0x30: its scale at rest */
    u8 pad3C[2];
    u8 unused3E;            /* 0x3E: cleared at init and every tick; never read */
    f32 launchSpeed;        /* 0x40: the speed the player is let go at */
} BombExtraData;

#endif
