#ifndef GAME_CLOUDEXTRADATA_H
#define GAME_CLOUDEXTRADATA_H

#include <dolphin/types.h>
#include "game/AnimBlendState.h"

struct Actor;

/* CloudExtraData.phase: a cloud takes the player and sends it along a track, or holds it for a
 * scripted sequence and puts it back down. */
typedef enum CloudPhase {
    CLOUD_PHASE_WAITING = 0,          /* waits for a player to rest near it or touch it */
    CLOUD_PHASE_LAUNCH = 1,           /* a touched player is launched along its track segment */
    CLOUD_PHASE_LAUNCHED = 2,         /* back to WAITING once the player is gone, or grabs it again */
    CLOUD_PHASE_GRAB_EVENTS = 3,      /* a near grab: runs CLOUD_EVENT_RELEASE and _RELEASE_UNUSED */
    CLOUD_PHASE_RELEASE = 4,          /* puts the player back to rest and lets go */
    CLOUD_PHASE_WAIT_PLAYER_GONE = 5  /* waits for the player to be gone */
} CloudPhase;

/* The message a cloud passes its event script (StartKeroFiberAt's last argument). */
typedef enum CloudEvent {
    CLOUD_EVENT_GRAB = 1,           /* it grabs a resting player within three units (the scripts turn the camera on it) */
    CLOUD_EVENT_RELEASE = 2,        /* the grab is over (the scripts score it and hand the camera back) */
    CLOUD_EVENT_TOUCH = 3,          /* a player touches it and is launched (with the catch sound; the scripts pop up points) */
    CLOUD_EVENT_RELEASE_UNUSED = 4  /* sent right after RELEASE; no stage's cloud script handles it */
} CloudEvent;

/* Actor.extraData of a Cloud (ACTOR_CODE_CLOUD, InitCloud). Only the fields that
 * function writes are named. */
typedef struct CloudExtraData {
    AnimBlendState anim;
    u8 phase;              /* 0x1C: a CloudPhase */
    u8 touched;            /* 0x1D: set by HitCloud */
    u8 busy;               /* 0x1E: nonzero freezes the machine */
    u8 order;              /* 0x1F: 0-2, the order the three entries are queued in (and the kind of grab: 2 is the special one) */
    u8 held;               /* 0x20: nonzero keeps the player in MOVEMENT_POSE_GRABBED */
    struct Actor *actor;   /* 0x24 */
    struct Actor *child;   /* 0x28 */
    s32 eventCode;         /* 0x2C: the script event the phases start */
} CloudExtraData;

#endif
