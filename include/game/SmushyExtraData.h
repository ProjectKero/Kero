#ifndef GAME_SMUSHYEXTRADATA_H
#define GAME_SMUSHYEXTRADATA_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/AnimBlendState.h"

/* SmushyState.phase */
typedef enum SmushyPhase {
    SMUSHY_PHASE_WAITING = 0,      /* waits for a resting player within 3.0 of it, then grabs it */
    SMUSHY_PHASE_GRAB = 1,         /* logs the squish sequence and starts the sound */
    SMUSHY_PHASE_SQUISH_1 = 2,     /* three seconds of the sequence: the first stage lasts until 2.0 remain */
    SMUSHY_PHASE_SQUISH_2 = 3,     /* until 1.0 remains */
    SMUSHY_PHASE_SQUISH_3 = 4,     /* until the timer runs out */
    SMUSHY_PHASE_THROW = 5,        /* throws the player (ThrowFrogFromSmushy) */
    SMUSHY_PHASE_RECOVER = 6,      /* the thrower's recovery animation, then the idle loop */
    SMUSHY_PHASE_RELEASE_WAIT = 7, /* waits for the player to leave or be gone */
    SMUSHY_PHASE_AWAY = 8,         /* the player left: back to WAITING once it is gone or away */
    SMUSHY_PHASE_GONE_WAIT = 9     /* waits for the player to be gone */
} SmushyPhase;

/* The message a smushy passes its event script (StartKeroFiberAt's last argument). */
typedef enum SmushyEvent {
    SMUSHY_EVENT_GRAB = 1,        /* it grabs the player */
    SMUSHY_EVENT_SQUISH = 2,      /* the squish sequence starts (with its sound) */
    SMUSHY_EVENT_SQUISH_2 = 3,    /* two seconds left */
    SMUSHY_EVENT_SQUISH_3 = 4,    /* one second left */
    SMUSHY_EVENT_THROW = 5,       /* the sequence is over: it throws the player */
    SMUSHY_EVENT_THROWN = 6,      /* the player has been launched */
    SMUSHY_EVENT_PLAYER_GONE = 7  /* the player is gone or has moved away */
} SmushyEvent;

/* The part of an ACTOR_CODE_SMUSHY actor's extra data its state machine runs on (it
 * starts at +0x1C of the extra data): a gadget that grabs the level player,
 * plays a scripted sequence and throws it. Only the fields TickSmushy
 * uses are named. */
typedef struct SmushyState {
    u8 phase;               /* 0x00: a SmushyPhase */
    u8 busy;                /* 0x01: nonzero freezes the machine */
    u8 grabbed;             /* 0x02: nonzero holds the player in MOVEMENT_POSE_CARRIED */
    f32 timer;              /* 0x04: seconds left in the phase */
    u8 pad08[4];
    Actor *log;             /* 0x0C: the actor the sequence is logged on */
    u16 ids[6];             /* 0x10: the entries the sequence logs */
    s32 eventCode;          /* 0x1C: the script event the phases start */
    f32 launchSpeed;        /* 0x20 */
    f32 launchAngle;        /* 0x24 */
    f32 spreadDir;          /* 0x28: how far the throw direction is randomised */
    f32 spreadSpeed;        /* 0x2C */
    f32 spreadAngle;        /* 0x30 */
} SmushyState;

typedef struct SmushyExtraData {
    AnimBlendState anim;
    SmushyState state;
} SmushyExtraData;

#endif
