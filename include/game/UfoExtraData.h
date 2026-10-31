#ifndef GAME_UFOEXTRADATA_H
#define GAME_UFOEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AnimBlendState.h"

struct Actor;

/* The UFO ("つりさげUFO", the hanging UFO; code 0x28, InitUfo's dome): it waits for the frog near `home`, takes hold of it, swings it to
 * `target` and lets it go with a launch (TickUfo). A frog that lands on it
 * blows it up (HitUfo). */
typedef struct UfoExtraData {
    AnimBlendState anim;
/* UfoExtraData.flags */
#define UFO_FLAG_BLOWN_UP 1       /* it was blown up and takes no hold */
#define UFO_FLAG_LETS_GO 2        /* it lets go of the held player */
#define UFO_FLAG_PLAYER_REWOUND 4 /* the player was rewound once */

    struct Actor *held;      /* 0x1C: the player it has taken hold of, or the frog that blew it up */
    u8 state;                /* 0x20: TickUfo's state; 0xB after InitUfo, 7 blown up */
    u8 flags;                /* 0x21: 1 blown up (it takes no hold), 2 lets go of the held player
                              * (ReleaseUfoPlayer), 4 touched */
    s16 launchYaw;           /* 0x22: degrees; -1 until picked at random */
    f32 timer;               /* 0x24: seconds in the current state */
    f32 spin;                /* 0x28: radians, turned about the vertical by 1.05 a second */
    struct Actor *model;     /* 0x2C: the animated creature; HitUfo starts its anim 4 */
    struct Actor *dome;     /* 0x30: this actor; it and the saucer are hidden when it blows up */
    struct Actor *saucer;     /* 0x34 */
    struct Actor *beam;      /* 0x38: the optional third part, its beam (code 0x3D, TickUfoBeam) */
    Vec home;                /* 0x3C */
    Vec pos;                 /* 0x48: the swing's centre */
    Vec target;              /* 0x54: where the held player is pulled to */
    f32 launchSpeed;         /* 0x60: handed to ResetWalkerForLaunch; 2.5 after InitUfo */
    f32 tiltX;               /* 0x64: the swing's tilt, kept for the states that do not move it */
    f32 tiltZ;               /* 0x68 */
    struct Actor *idleSfx;   /* 0x6C: its sound emitter, released when it blows up */
    struct Actor *holdSfx;   /* 0x70: the sound emitter spawned while the player is held */
    struct Actor *frontEffect; /* 0x74: set by the script (SetUfoFrontEffect); the beam keeps it
                                * in front of dome, toward the camera; released when it blows up */
} UfoExtraData;

/* Actor.extraData of the UFO's saucer (code 0x2C): hits on it go to the dome. */
typedef struct UfoSaucerExtraData {
    AnimBlendState anim;
    struct Actor *dome;      /* 0x1C */
} UfoSaucerExtraData;

#endif
