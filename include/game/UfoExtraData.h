#ifndef GAME_UFOEXTRADATA_H
#define GAME_UFOEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AnimBlendState.h"

struct Actor;

/* UfoExtraData.state, TickUfo's phases: it waits for the frog, takes hold of it, shows the beam,
 * pulls the frog to `target`, lets it go with a launch and waits to be reset. A frog landing on
 * it blows it up instead (BLOWUP_START on, ending in BLOWN_UP). */
typedef enum UfoState {
    UFO_STATE_WAITING = 0,       /* waits for the frog to rest within two units of `home` */
    UFO_STATE_GRAB_ANIM = 1,     /* the creature's grab animation plays */
    UFO_STATE_BEAM_DELAY = 2,    /* two seconds, then the beam appears */
    UFO_STATE_BEAM_ON = 3,       /* two seconds, then the hold sound starts and the frog is tilted */
    UFO_STATE_PULL = 4,          /* the frog is eased to `target` over three seconds */
    UFO_STATE_RELEASE_DELAY = 5, /* 1.5 seconds, then the creature's release animation */
    UFO_STATE_LAUNCH = 6,        /* when the animation ends the frog is launched at a random yaw */
    UFO_STATE_BLOWUP_START = 7,  /* a frog landed on it: waits for the creature's blow-up animation */
    UFO_STATE_BLOWUP_ANIM = 8,   /* the animation plays out */
    UFO_STATE_BLOWN_UP = 9,      /* gone for good; lets go of a held frog when told to */
    UFO_STATE_RESPAWN_WAIT = 10, /* after a launch: waits for the player to be gone */
    UFO_STATE_RESET = 11         /* solid again; back to WAITING (also the state after InitUfo) */
} UfoState;

/* The message a UFO passes its event script (StartKeroEvent's last argument). */
typedef enum UfoEvent {
    UFO_EVENT_GRAB = 0,        /* it grabs the resting frog */
    UFO_EVENT_GRABBED = 1,     /* the grab animation has the frog */
    UFO_EVENT_PULLED = 2,      /* the three-second pull is over */
    UFO_EVENT_LAUNCH = 3,      /* it launches the frog; the scripts turn the camera back to it */
    UFO_EVENT_LAUNCH_SCORE = 4, /* sent right after LAUNCH: the scripts score the ride and pop up the points */
    UFO_EVENT_FIRST_TOUCH = 5, /* a frog's first touch: the frog is rewound */
    UFO_EVENT_BLOWN_UP = 6,    /* a frog landed on it and blows it up */
    UFO_EVENT_BLOWUP_DONE = 7  /* the blow-up animation is over */
} UfoEvent;

/* The UFO ("つりさげUFO", the hanging UFO; ACTOR_CODE_UFO, InitUfo's dome): it waits for the frog near `home`, takes hold of it, swings it to
 * `target` and lets it go with a launch (TickUfo). A frog that lands on it
 * blows it up (HitUfo). */
typedef struct UfoExtraData {
    AnimBlendState anim;
/* UfoExtraData.flags */
#define UFO_FLAG_BLOWN_UP 1       /* it was blown up and takes no hold */
#define UFO_FLAG_LETS_GO 2        /* it lets go of the held player */
#define UFO_FLAG_PLAYER_REWOUND 4 /* the player was rewound once */

    struct Actor *held;      /* 0x1C: the player it has taken hold of, or the frog that blew it up */
    u8 state;                /* 0x20: a UfoState */
    u8 flags;                /* 0x21: 1 blown up (it takes no hold), 2 lets go of the held player
                              * (ReleaseUfoPlayer), 4 touched */
    s16 launchYaw;           /* 0x22: degrees; -1 until picked at random */
    f32 timer;               /* 0x24: seconds in the current state */
    f32 spin;                /* 0x28: radians, turned about the vertical by 1.05 a second */
    struct Actor *model;     /* 0x2C: the animated creature; HitUfo starts its UFO_ALIEN_ANIM_STAND_BAD */
    struct Actor *dome;     /* 0x30: this actor; it and the saucer are hidden when it blows up */
    struct Actor *saucer;     /* 0x34 */
    struct Actor *beam;      /* 0x38: the optional third part, its beam (ACTOR_CODE_UFO_BEAM, TickUfoBeam) */
    Vec home;                /* 0x3C */
    Vec pos;                 /* 0x48: the swing's centre */
    Vec target;              /* 0x54: where the held player is pulled to */
    f32 launchSpeed;         /* 0x60: handed to LaunchFrog; 2.5 after InitUfo */
    f32 tiltX;               /* 0x64: the swing's tilt, kept for the states that do not move it */
    f32 tiltZ;               /* 0x68 */
    struct Actor *idleSfx;   /* 0x6C: its sound emitter, released when it blows up */
    struct Actor *holdSfx;   /* 0x70: the sound emitter spawned while the player is held */
    struct Actor *frontEffect; /* 0x74: set by the script (SetUfoFrontEffect); the beam keeps it
                                * in front of dome, toward the camera; released when it blows up */
} UfoExtraData;

/* Actor.extraData of the UFO's saucer (ACTOR_CODE_UFO_SAUCER): hits on it go to the dome. */
typedef struct UfoSaucerExtraData {
    AnimBlendState anim;
    struct Actor *dome;      /* 0x1C */
} UfoSaucerExtraData;

#endif
