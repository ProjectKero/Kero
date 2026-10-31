#ifndef GAME_SPINSWITCHEXTRADATA_H
#define GAME_SPINSWITCHEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AnimBlendState.h"

/* SpinSwitchExtraData.flags */
#define SPIN_SWITCH_FLAG_HIT_FROM_A 1  /* hit from the first side */
#define SPIN_SWITCH_FLAG_HIT_FROM_B 2  /* hit from the second side */

/* The extra data of a code 0x11 actor (made by InitSpinSwitch, which also makes
 * its code 0x16 partner). Only the fields the pair's code touches are named. */
typedef struct SpinSwitchExtraData {
    AnimBlendState anim;
    Actor *hitter;     /* 0x1C: the level's player, set when the partner is hit */
    u8 state;          /* 0x20: what TickSpinSwitch is doing, 0 idle to 4 swinging home */
    u16 flags;         /* 0x22: SPIN_SWITCH_FLAG_* */
    f32 timer;         /* 0x24: seconds in the current state */
    f32 swing;         /* 0x28: one of the four swing amounts, negated for the positive side */
    f32 homeY;         /* 0x2C: the actor's y at link time; it sinks from here and returns to it */
    Vec basis[3];      /* 0x30: its orientation basis at link time */
    Vec hitPos;        /* 0x54: where the hitter was */
    Vec hitBasis[3];   /* 0x60: the hitter's basis */
    Actor *partner;    /* 0x84: the Spin Switch base (code 0x16) */
    f32 launchSpeed;   /* 0x88: speed a hit launches the player at */
    u8 pad8C[4];
    Actor *markerB;    /* 0x90: child actors, see InitSpinSwitch */
    Actor *markerC;    /* 0x94 */
} SpinSwitchExtraData;

#endif
