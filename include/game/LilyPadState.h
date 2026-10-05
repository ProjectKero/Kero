#ifndef GAME_LILYPADSTATE_H
#define GAME_LILYPADSTATE_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* LilyPadState.mode */
#define LILY_PAD_WAIT 0       /* waiting for the frog to land on the lily pad */
#define LILY_PAD_SETTLE 1     /* the frog settles onto the pad */
#define LILY_PAD_TILT 2       /* the pad tilts forward, the frog riding it up: the cue that it is about to launch */
#define LILY_PAD_SPIRAL 3     /* TickLilyPadSpiral */
#define LILY_PAD_LAUNCH 4     /* LaunchFromLilyPad */
#define LILY_PAD_COOLDOWN 5

/* The state block at Actor.extraData+0x1C of a lily pad: the frog lands on it,
 * is spun around it and is flung toward a target (ACTOR_CODE_LILY_PAD). TickLilyPad steps
 * `mode`; TickLilyPadSpiral and LaunchFromLilyPad take the block. */
typedef struct LilyPadState {
    u8 mode;          /* 0x00: LILY_PAD_* */
    u8 armed;         /* 0x01: set by whoever wants the frog taken; cleared every tick */
    u8 paused;        /* 0x02: nothing runs while it is set */
    u8 courseGroup;   /* 0x03: 0-3 by the current course's index, in bands of 4 from 12; picks the sounds */
    u8 launched;      /* 0x04: the frog is held (pose 8) while it is set */
    u8 pad05[3];
    struct Actor *owner; /* 0x08: SetLilyPadTextures' owner, searched for a kind 0x15 child */
    Actor *follower;  /* 0x0C: the emitter trailing the frog's orbit, or NULL */
    s16 textures[4];  /* 0x10: scene texture ids from SetLilyPadTextures */
    Actor *pad;       /* 0x18: the lily pad actor the frog is flung from */
    s32 eventIndex;   /* 0x1C: event started when the orbit begins and ends */
    f32 targetX;      /* 0x20: where the frog is flung to */
    f32 targetZ;      /* 0x24 */
    f32 dirX;         /* 0x28: unit offset direction from the anchor, turned each tick */
    f32 dirZ;         /* 0x2C */
    f32 startY;       /* 0x30: the height the orbit began at */
    f32 radius;       /* 0x34: orbit distance at the start of the spiral */
    f32 progress;     /* 0x38: spiral progress, eased toward its limit */
    f32 timer;        /* 0x3C: seconds left in the cooldown */
    f32 launchSpeed;  /* 0x40: launch speed, before the random spread */
    f32 launchAngle;  /* 0x44 */
    f32 spinAngle;    /* 0x48: accumulated angle turning the player's basis */
    f32 orbitRadius;  /* 0x4C: how far from the pad the orbit starts */
    f32 aimSpread;    /* 0x50: random spread of the aim, radians (the script gives degrees) */
    f32 speedSpread;  /* 0x54 */
    f32 angleSpread;  /* 0x58 */
} LilyPadState;

/* Actor.extraData of ACTOR_CODE_LILY_PAD. */
typedef struct LilyPadExtraData {
    u8 pad00[0x1C];
    LilyPadState state; /* 0x1C */
} LilyPadExtraData;

#endif
