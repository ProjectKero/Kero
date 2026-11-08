#ifndef GAME_SQUARETARGETEXTRADATA_H
#define GAME_SQUARETARGETEXTRADATA_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/KeroVM.h"
#include "game/AnimBlendState.h"

/* SquareTargetExtraData.state: a frog resting inside the box is held for a script event and, with
 * a bonus bubble, raised on it. */
typedef enum SquareTargetState {
    SQUARE_TARGET_STATE_WAITING = 0,         /* waits for the standing player to be inside the box */
    SQUARE_TARGET_STATE_WAIT_EVENT = 1,      /* waits for the event; then raises the bubble or lets the frog go */
    SQUARE_TARGET_STATE_RAISE_BUBBLE = 2,    /* raises the bubble through the frog over 2.5 seconds, then pops it */
    SQUARE_TARGET_STATE_WAIT_PLAYER_GONE = 3,
    SQUARE_TARGET_STATE_RESET = 4            /* clears the references, back to WAITING (also the state after Init) */
} SquareTargetState;

/* The message a square target passes its event script (StartKeroEvent's last argument). */
typedef enum SquareTargetEvent {
    SQUARE_TARGET_EVENT_CATCH = 0  /* a resting frog inside it is caught */
} SquareTargetEvent;

/* Actor.extraData of a square target (ACTOR_CODE_SQUARE_TARGET): a square bullseye that
 * catches the frog landing in its box and raises a bonus bubble under it.
 * Only the fields this unit uses are named. */
typedef struct SquareTargetExtraData {
    AnimBlendState anim;
    Actor *held;             /* 0x1C: the player it has taken hold of */
    u8 state;                /* 0x20: a SquareTargetState */
    u8 param;                /* 0x21: InitSquareTarget's `param`; the tick doesn't read it */
    KeroFiber *event; /* 0x24: the record StartKeroEvent bound */
    Actor *bubble;          /* 0x28: the actor the player is handed to, or NULL */
    f32 timer;               /* 0x2C: seconds in SQUARE_TARGET_STATE_RAISE_BUBBLE */
} SquareTargetExtraData;

#endif
