#ifndef GAME_SPINSWITCHCONFIG_H
#define GAME_SPINSWITCHCONFIG_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* Set up by InitSpinSwitchConfig; read by InitSpinSwitch. */
typedef struct SpinSwitchConfig {
    f32 swingAngles[4];     /* 0x00: the swing a hit picks at random (rand & 3), pi/2 for [0..2];
                             * [3] (1.2) is also how far the switch sinks */
    f32 turnDuration;       /* 0x10: seconds of the swing and sink (SPIN_SWITCH_STATE_TURN_OUT) */
    f32 riseDuration;       /* 0x14: seconds of the rise that launches the player (SPIN_SWITCH_STATE_RISE) */
    f32 turnBackDuration;   /* 0x18: seconds of the turn back to rest (SPIN_SWITCH_STATE_TURN_BACK) */
    Actor *actors[5]; /* 0x1C: each actor's shapeIndex is a marker kind for InitSpinSwitch */
    f32 unused30;     /* 0x30: InitSpinSwitchConfig's last argument, never read */
    f32 scale;        /* 0x34: base scale InitSpinSwitch passes to AppendTextureKeyframe */
} SpinSwitchConfig;


#endif
