#ifndef GAME_ACTORSWITCHEXTRADATA_H
#define GAME_ACTORSWITCHEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

struct Actor;

/* Actor.extraData of the switch (code 0x28, InitSwitch's partA): a creature
 * that waits for the player near `home`, takes hold of it, swings it to
 * `target` and lets it go with a launch (TickActorCode28); a mover that
 * presses it first stops it (HitSwitch). Its partB (code 0x2C) uses only
 * `held`, which there points back to this switch's actor. */
typedef struct ActorSwitchExtraData {
    u8 pad00[0x1C];
    struct Actor *held;      /* 0x1C: the player it has taken hold of, or the mover that pressed it */
    u8 state;                /* 0x20: TickActorCode28's state; 0xB after InitSwitch, 7 pressed */
    u8 flags;                /* 0x21: 1 pressed (it takes no hold), 2 lets go of the held player
                              * (ReleaseSwitchPlayer), 4 touched */
    s16 launchYaw;           /* 0x22: degrees; -1 until picked at random */
    f32 timer;               /* 0x24: seconds in the current state */
    f32 spin;                /* 0x28: radians, turned about the vertical by 1.05 a second */
    struct Actor *model;     /* 0x2C: the animated creature; HitSwitch starts its anim 4 */
    struct Actor *partA;     /* 0x30: this actor; it and partB get flag 0x40 when pressed */
    struct Actor *partB;     /* 0x34 */
    struct Actor *glow;      /* 0x38: an optional third part, the glow (code 0x3D, TickActorCode3D) */
    Vec home;                /* 0x3C */
    Vec pos;                 /* 0x48: the swing's centre */
    Vec target;              /* 0x54: where the held player is pulled to */
    f32 launchSpeed;         /* 0x60: handed to ResetWalkerForLaunch; 2.5 after InitSwitch */
    f32 tiltX;               /* 0x64: the swing's tilt, kept for the states that do not move it */
    f32 tiltZ;               /* 0x68 */
    struct Actor *idleSfx;   /* 0x6C: its sound emitter, released when pressed */
    struct Actor *holdSfx;   /* 0x70: the sound emitter spawned while the player is held */
    struct Actor *frontEffect; /* 0x74: set by the script (SetSwitchFrontEffect); the glow keeps it
                                * in front of partA, toward the camera; released when pressed */
} ActorSwitchExtraData;

#endif
