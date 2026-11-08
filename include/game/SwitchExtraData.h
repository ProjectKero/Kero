#ifndef GAME_SWITCHEXTRADATA_H
#define GAME_SWITCHEXTRADATA_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/KeroVM.h"
#include "game/AnimBlendState.h"

/* SwitchExtraData.state: a frog landing on the switch presses it down, it springs back up and the
 * frog is rewarded and let go. */
typedef enum SwitchState {
    SWITCH_STATE_IDLE = 0,
    SWITCH_STATE_LOWERING = 1,         /* presses the platform and rod down 0.15 units, then flips the linked textures */
    SWITCH_STATE_RAISING = 2,          /* raises them again, then runs SWITCH_EVENT_RAISED */
    SWITCH_STATE_WAIT_EVENT = 3,       /* waits for SWITCH_EVENT_RAISED to end, then rewards and lets go of the rod */
    SWITCH_STATE_WAIT_PLAYER_GONE = 4  /* waits for the level's player to be gone (also the state after Init) */
} SwitchState;

/* The message a switch passes its event script (StartKeroEvent's last argument). */
typedef enum SwitchEvent {
    SWITCH_EVENT_PRESSED = 1,     /* a frog (HitSwitch) or an item (TryPickUpItem) lands on it */
    SWITCH_EVENT_REWARD = 2,      /* the raised event has ended: the frog is rewarded and let go */
    SWITCH_EVENT_TOGGLED_ON = 5,  /* pressed down: the switch list's mode is now 1 */
    SWITCH_EVENT_TOGGLED_OFF = 6, /* pressed down: the switch list's mode is now 0 */
    SWITCH_EVENT_RAISED = 7       /* the platform and rod are back up */
} SwitchEvent;

/* The extra data of a Switch (ACTOR_CODE_SWITCH, Hypnotron and Techtron): it stops
 * the frog that lands on it, presses down, flips between its two textures and rises again. Only the fields TickSwitch
 * uses are named. */
typedef struct SwitchExtraData {
    AnimBlendState anim;
    Actor *rod;             /* 0x1C: the actor that rides the lift's top */
    f32 timer;              /* 0x20: seconds in the current state */
    f32 baseY;              /* 0x24: the platform's height when raised */
    u8 state;               /* 0x28: a SwitchState */
    Actor *platform;        /* 0x2C */
    Actor *lift;            /* 0x30: the lift actor; the rider stands on it once let go */
    KeroFiber *event; /* 0x34: the event of SWITCH_STATE_WAIT_EVENT while it runs */
} SwitchExtraData;

#endif
