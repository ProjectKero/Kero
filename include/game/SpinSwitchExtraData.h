#ifndef GAME_SPINSWITCHEXTRADATA_H
#define GAME_SPINSWITCHEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AnimBlendState.h"

/* SpinSwitchExtraData.flags */
#define SPIN_SWITCH_FLAG_HIT_FROM_A 1 /* hit from the first side */
#define SPIN_SWITCH_FLAG_HIT_FROM_B 2 /* hit from the second side */

/* SpinSwitchExtraData.state: a hit turns the switch about Y while it sinks, carrying the hitter
 * round, then it rises and launches the player and turns back. */
typedef enum SpinSwitchState {
    SPIN_SWITCH_STATE_IDLE = 0,
    SPIN_SWITCH_STATE_TURN_OUT = 1,  /* turns by its swing angle while sinking, with the hitter on it */
    SPIN_SWITCH_STATE_PAUSE = 2,     /* 0.3 seconds */
    SPIN_SWITCH_STATE_RISE = 3,      /* rises back; the player is launched along its facing */
    SPIN_SWITCH_STATE_TURN_BACK = 4  /* turns back to its starting basis */
} SpinSwitchState;

/* The message a spin switch passes its event script (StartKeroEvent's last argument). */
typedef enum SpinSwitchEvent {
    SPIN_SWITCH_EVENT_HIT = 1,         /* it is hit and starts turning (sent twice per hit) */
    SPIN_SWITCH_EVENT_TURNED = 2,      /* the turn out is over */
    SPIN_SWITCH_EVENT_RISEN = 3,       /* it has risen back and launched the player */
    SPIN_SWITCH_EVENT_TURNED_BACK = 4  /* it is back at its starting basis */
} SpinSwitchEvent;

/* The extra data of an ACTOR_CODE_SPIN_SWITCH actor (made by InitSpinSwitch, which also makes
 * its ACTOR_CODE_SPIN_SWITCH_BASE partner). Only the fields the pair's code touches are named. */
typedef struct SpinSwitchExtraData {
    AnimBlendState anim;
    Actor *hitter;     /* 0x1C: the level's player, set when the partner is hit */
    u8 state;          /* 0x20: a SpinSwitchState */
    u16 flags;         /* 0x22: SPIN_SWITCH_FLAG_* */
    f32 timer;         /* 0x24: seconds in the current state */
    f32 swing;         /* 0x28: one of the four swing amounts, negated for the positive side */
    f32 homeY;         /* 0x2C: the actor's y at link time; it sinks from here and returns to it */
    Vec basis[3];      /* 0x30: its orientation basis at link time */
    Vec hitPos;        /* 0x54: where the hitter was */
    Vec hitBasis[3];   /* 0x60: the hitter's basis */
    Actor *partner;    /* 0x84: the Spin Switch base (ACTOR_CODE_SPIN_SWITCH_BASE) */
    f32 launchSpeed;   /* 0x88: speed a hit launches the player at */
    u8 pad8C[4];
    Actor *markerB;    /* 0x90: child actors, see InitSpinSwitch */
    Actor *markerC;    /* 0x94 */
} SpinSwitchExtraData;

#endif
