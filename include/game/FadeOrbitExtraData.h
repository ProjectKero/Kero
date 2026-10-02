#ifndef GAME_FADEORBITEXTRADATA_H
#define GAME_FADEORBITEXTRADATA_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* FadeOrbitExtraData.mode */
#define FADE_ORBIT_WAIT 0       /* waiting for the frog to land on the pad */
#define FADE_ORBIT_DESCEND 1    /* the frog sinks to the pad's height */
#define FADE_ORBIT_SPIN_UP 2    /* it orbits the pad, rising to the ring */
#define FADE_ORBIT_FADE_IN 3    /* TickFadeInOrbitEffect */
#define FADE_ORBIT_LAUNCH 4     /* LaunchFromOrbit */
#define FADE_ORBIT_COOLDOWN 5

/* The state block at Actor.extraData+0x1C of a pad that spins the frog around
 * itself and flings it toward a target (ACTOR_CODE_12). TickActorCode12 steps
 * `mode`; TickFadeInOrbitEffect and LaunchFromOrbit take the block. */
typedef struct FadeOrbitExtraData {
    u8 mode;          /* 0x00: FADE_ORBIT_* */
    u8 armed;         /* 0x01: set by whoever wants the frog taken; cleared every tick */
    u8 paused;        /* 0x02: nothing runs while it is set */
    u8 courseGroup;   /* 0x03: 0-3 by the current course's index, in bands of 4 from 12; picks the sounds */
    u8 launched;      /* 0x04: the frog is held (pose 8) while it is set */
    u8 pad05[3];
    s32 unk08;        /* 0x08 */
    Actor *follower;  /* 0x0C: the emitter trailing the frog's orbit, or NULL */
    u8 pad10[8];
    Actor *pad;       /* 0x18: the pad actor the frog is flung from */
    s32 eventIndex;   /* 0x1C: event started when the orbit begins and ends */
    f32 targetX;      /* 0x20: where the frog is flung to */
    f32 targetZ;      /* 0x24 */
    f32 dirX;         /* 0x28: unit offset direction from the anchor, turned each tick */
    f32 dirZ;         /* 0x2C */
    f32 startY;       /* 0x30: the height the orbit began at */
    f32 radius;       /* 0x34: orbit distance at the start of the fade */
    f32 progress;     /* 0x38: fade progress, eased toward its limit */
    f32 timer;        /* 0x3C: seconds left in the cooldown */
    f32 launchSpeed;  /* 0x40: launch speed, before the random spread */
    f32 launchAngle;  /* 0x44 */
    f32 spinAngle;    /* 0x48: accumulated angle turning the player's basis */
    f32 orbitRadius;  /* 0x4C: how far from the pad the orbit starts */
    f32 aimSpread;    /* 0x50: random spread of the aim, in degrees */
    f32 speedSpread;  /* 0x54 */
    f32 angleSpread;  /* 0x58 */
} FadeOrbitExtraData;

/* Actor.extraData of ACTOR_CODE_12. */
typedef struct ActorCode12ExtraData {
    u8 pad00[0x1C];
    FadeOrbitExtraData fade; /* 0x1C */
} ActorCode12ExtraData;

#endif
