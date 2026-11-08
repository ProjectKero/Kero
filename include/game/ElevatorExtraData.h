#ifndef GAME_ELEVATOREXTRADATA_H
#define GAME_ELEVATOREXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "musyx/musyx.h"
#include "game/AnimBlendState.h"

/* ElevatorExtraData.state: a frog that lands on the elevator is carried along its waypoints and
 * thrown off at the end of the segment. */
typedef enum ElevatorState {
    ELEVATOR_STATE_WAITING = 0,          /* waits for a frog to land on it */
    ELEVATOR_STATE_BOARDED = 1,          /* three seconds, then the motor sound starts */
    ELEVATOR_STATE_CARRYING = 2,         /* moves from waypoint `cur` to `next`, turning, with the frog on it */
    ELEVATOR_STATE_ARRIVED = 3,          /* runs ELEVATOR_EVENT_ARRIVED and stops the motor sound */
    ELEVATOR_STATE_UNLOAD_WAIT = 4,      /* one second, then the frog is launched and ELEVATOR_EVENT_THROWN runs */
    ELEVATOR_STATE_UNLOADED = 5,         /* runs ELEVATOR_EVENT_UNLOADED */
    ELEVATOR_STATE_WAIT_PLAYER_GONE = 6, /* waits for the level's player to be gone */
    ELEVATOR_STATE_NEXT_WAYPOINT = 7,    /* steps to the next segment (also the state after InitElevator) */
    ELEVATOR_STATE_UNUSED_8 = 8          /* handled by TickElevator, never entered */
} ElevatorState;

/* The message an elevator passes its event script (StartKeroEvent's last argument). */
typedef enum ElevatorEvent {
    ELEVATOR_EVENT_BOARDED = 0,  /* a frog lands on it */
    ELEVATOR_EVENT_ARRIVED = 1,  /* it reached the end of the segment */
    ELEVATOR_EVENT_THROWN = 2,   /* the frog is thrown off */
    ELEVATOR_EVENT_UNLOADED = 3  /* the throw is over; it waits for the player to be gone */
} ElevatorEvent;

/* Actor.extraData of an Elevator (ACTOR_CODE_ELEVATOR, space4): a platform with a face
 * that takes hold of the frog landing on it, carries it, spinning, to its
 * next waypoint and launches it off. Its face shows `texture0` while it
 * waits and `texture1` once it has the frog (BindElevatorFace). */
typedef struct ElevatorExtraData {
    AnimBlendState anim;
    Actor *held;            /* 0x1C: the frog it holds */
    f32 timer;              /* 0x20: seconds in the current state */
    f32 age;                /* 0x24: seconds since it was built, flags the actor 0x100 after 3.0f */
    u8 state;               /* 0x28: an ElevatorState */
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
