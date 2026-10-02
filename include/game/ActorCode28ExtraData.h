#ifndef GAME_ACTORCODE28EXTRADATA_H
#define GAME_ACTORCODE28EXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* Actor.extraData of code 0x28: waits until the player comes within two
 * units of `home` while it is walking, takes hold of it, moves it to `target`
 * and later lets it go with a launch. Only the fields TickActorCode28 uses
 * are named. */
typedef struct ActorCode28ExtraData {
    u8 pad00[0x1C];
    Actor *held;        /* 0x1C: the player it has taken hold of */
    u8 state;           /* 0x20: the switch in TickActorCode28 */
    u8 flags;           /* 0x21: bit 0 stops it taking hold, bit 1 lets go of the held player */
    s16 launchAngle;    /* 0x22: degrees; negative until picked at random */
    f32 timer;          /* 0x24: seconds in the current state */
    f32 spin;           /* 0x28: radians, turned about the vertical by 1.05 a second */
    Actor *creature;    /* 0x2C: the animated render slot */
    Actor *partA;       /* 0x30: nodes TickActorCode28's swing helper moves */
    Actor *partB;       /* 0x34 */
    Actor *marker;      /* 0x38 */
    Vec home;           /* 0x3C */
    Vec pos;            /* 0x48: the swing's centre */
    Vec target;         /* 0x54: where the held player is pulled to */
    f32 launchSpeed;    /* 0x60: handed to ResetWalkerForLaunch */
    f32 tiltX;          /* 0x64: the swing's tilt, kept for the states that do not move it */
    f32 tiltZ;          /* 0x68 */
    u8 pad6C[4];
    Actor *sfx;         /* 0x70: the sound emitter spawned while the player is held */
} ActorCode28ExtraData;

#endif
