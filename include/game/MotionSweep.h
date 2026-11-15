#ifndef GAME_MOTIONSWEEP_H
#define GAME_MOTIONSWEEP_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/IndexedElementArray.h"
#include "game/SweepContact.h"

/* The record at extraData+0x110 of an actor that sweeps along a path, and
 * the shot record at ctx+0x300 of the golf-style modes (0x160 bytes): a
 * launch (speed, elevation, heading, from `origin`), the arc it makes
 * (`path`, `landing`) and what that touches (`touchedNodes`, `contacts`).
 * LaunchFrog sets one up, CollectSweepHits collects what it hits. Only the
 * fields those touch are named. */
typedef struct MotionSweep {
    f32 speed;                 /* +0x00 */
    f32 maxSpeed;              /* +0x04: the aim inputs keep `speed` within it */
    u8 pad08[4];
    f32 angle;                 /* +0x0C: launch elevation, radians */
    f32 gravityScale;          /* +0x10: scales the pull that bends the arc down */
    f32 windScale;             /* +0x14: the player kind's params[3]: how hard the wind pushes the shot */
    Vec origin;                /* +0x18: the actor's position when the sweep began */
    Vec anchor;                /* +0x24: the heading (unit vector) the arc is launched along */
    Vec extraAccel;            /* +0x30: the wind, an acceleration added (scaled by gravityScale * windScale) when SimulateProjectileLanding is asked to */
    u8 pad3C[0x54 - 0x3C];
    Vec landing;               /* +0x54: where the arc came down */
    Vec landingNormal;         /* +0x60: the ground's normal there */
    Vec aimPoint;              /* +0x6C: the point the shot is aimed at */
    IndexedElementArray *path; /* +0x78: Vec points of the path */
    s16 apexStep;              /* +0x7C: the step at which the arc started to fall; -1 until it does */
    u16 pathCursor;            /* +0x7E: the path point a walker following it has reached */
    u16 pathCount;             /* +0x80: points in `path` */
    u8 landed : 1;             /* +0x82: the arc reached the ground */
    u8 pad82 : 7;
    f32 ribbonHue;             /* +0x84: the aim ribbon's starting hue (DrawChampionAimRibbon); while aiming it is counted down by 0.02 a frame, wrapping back up by 1 */
    f32 aimCharge;             /* +0x88: ramps to 1 while the aim stick is held, speeding up the aim */
    f32 sideAccel;             /* +0x8C: sideways acceleration (perpendicular to the heading) */
    Actor *touchedNodes; /* +0x90: the nodes the path was found to touch, linked through listNext */
    s32 contactCount;          /* +0x94 */
    union {
        SweepContact contacts[10]; /* +0x98 */
        /* The level's aim-trail tint shares its memory with the last two
         * contacts, from the middle of contacts[8] on: a shot touching more
         * than eight things overwrites it, and tinting the trail overwrites
         * those contacts. */
        struct {
            SweepContact contactsBeforeTint[8];
            s32 tintKey;
            f32 tintX;
            f32 trailTint[4];      /* the aim trail's tint: green for a putt, red when speed-boosted */
            f32 trailTintLevel;    /* how far the trail is tinted, 0 to 1, eased in and out while aiming */
        };
    };
} MotionSweep;


/* The node flag a sweep sets on the nodes it touches or has contacts with, and clears before the next. */
#define SWEEP_NODE_FLAG_CONTACT 0x80000

#endif
