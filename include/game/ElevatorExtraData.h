#ifndef GAME_ELEVATOREXTRADATA_H
#define GAME_ELEVATOREXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "musyx/musyx.h"
#include "game/AnimBlendState.h"

/* Actor.extraData of an Elevator (code 0x3A, space4): a platform with a face
 * that takes hold of the frog landing on it, carries it, spinning, to its
 * next waypoint and launches it off. Its face shows `texture0` while it
 * waits and `texture1` once it has the frog (BindElevatorFace). */
typedef struct ElevatorExtraData {
    AnimBlendState anim;
    Actor *held;            /* 0x1C: the frog it holds */
    f32 timer;              /* 0x20: seconds in the current state */
    f32 age;                /* 0x24: seconds since it was built, flags the actor 0x100 after 3.0f */
    u8 state;               /* 0x28: 0 waiting, 1 holding, 2 carrying, 3 to 6 launching, 7 picking the next waypoint */
    s8 cur;                 /* 0x29: the waypoint it is leaving */
    s8 next;                /* 0x2A: the waypoint it moves to */
    s8 count;               /* 0x2B: how many waypoints (AppendElevatorWaypoint) */
    s16 launchAngle;        /* 0x2C: degrees, turns the launch about the up axis */
    s16 unused2E;           /* 0x2E: zeroed by InitElevator, never read */
    f32 launchSpeed;        /* 0x30 */
    f32 segmentTime;        /* 0x34: seconds the carry between two waypoints takes */
    f32 speed;              /* 0x38: units a second */
    Vec startBasis[3];     /* 0x3C: its own basis when it took hold */
    Vec waypoints[2];       /* 0x60: its own position, then the one the script appends */
    Vec offset;             /* 0x78: where the held frog is from the elevator */
    Vec heldBasis[3];       /* 0x84: the held frog's basis once turned level */
    s16 texture0;           /* 0xA8: the face while waiting (the first primitive's texture) */
    s16 texture1;           /* 0xAA: the face while busy (the second primitive's texture) */
    u8 padAC[4];
    SND_VOICEID voice;      /* 0xB0: the motor sound while it carries */
} ElevatorExtraData;

#endif
