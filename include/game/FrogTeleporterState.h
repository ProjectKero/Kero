#ifndef GAME_FROGTELEPORTERSTATE_H
#define GAME_FROGTELEPORTERSTATE_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/AnimBlendState.h"

/* FrogTeleporterState.mode */
#define FROG_TELEPORTER_WAIT 0     /* waiting for the frog to land on it */
#define FROG_TELEPORTER_SETTLE 1   /* the frog settles onto it */
#define FROG_TELEPORTER_TILT 2     /* it tilts forward, the frog riding it up: the cue that the launch is coming */
#define FROG_TELEPORTER_SPIRAL 3   /* TickFrogTeleporterSpiral */
#define FROG_TELEPORTER_LAUNCH 4   /* LaunchFromFrogTeleporter */
#define FROG_TELEPORTER_COOLDOWN 5

/* The message a frog teleporter passes its event script (StartKeroFiberAt's last argument). */
typedef enum FrogTeleporterEvent {
    FROG_TELEPORTER_EVENT_LANDED = 1,      /* the frog lands on it (with the teleport sound) */
    FROG_TELEPORTER_EVENT_LAUNCH = 2,      /* the spiral is over: the frog is launched */
    FROG_TELEPORTER_EVENT_COOLED_DOWN = 3  /* the cooldown is over or the player is gone */
} FrogTeleporterEvent;

/* The state block at Actor.extraData+0x1C of a Frog Teleporter
 * (ACTOR_CODE_FROG_TELEPORTER, set up in pairs by InitFrogTeleporter): the
 * frog lands on it, spirals in and is flung toward `target`, by its partner.
 * TickFrogTeleporter steps `mode`; TickFrogTeleporterSpiral and
 * LaunchFromFrogTeleporter take the block. */
typedef struct FrogTeleporterState {
    u8 mode;          /* 0x00: FROG_TELEPORTER_* */
    u8 armed;         /* 0x01: set by whoever wants the frog taken; cleared every tick */
    u8 paused;        /* 0x02: nothing runs while it is set */
    u8 courseGroup;   /* 0x03: 0-3 by the current course's index, in bands of 4 from 12; picks the sounds */
    u8 launched;      /* 0x04: the frog is held (MOVEMENT_POSE_CARRIED) while it is set */
    struct Actor *owner; /* 0x08: SetFrogTeleporterTextures' owner, searched for a kind 0x15 child */
    Actor *follower;  /* 0x0C: the emitter trailing the frog's orbit, or NULL */
    s16 textures[4];  /* 0x10: scene texture ids from SetFrogTeleporterTextures */
    Actor *launchPad; /* 0x18: the actor the frog is launched from */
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
    f32 orbitRadius;  /* 0x4C: how far from the teleporter the orbit starts */
    f32 aimSpread;    /* 0x50: random spread of the aim, radians (the script gives degrees) */
    f32 speedSpread;  /* 0x54 */
    f32 angleSpread;  /* 0x58 */
} FrogTeleporterState;

/* Actor.extraData of ACTOR_CODE_FROG_TELEPORTER. */
typedef struct FrogTeleporterExtraData {
    AnimBlendState anim;
    FrogTeleporterState state; /* 0x1C */
} FrogTeleporterExtraData;

#endif
