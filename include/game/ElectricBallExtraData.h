#ifndef GAME_ELECTRICBALLEXTRADATA_H
#define GAME_ELECTRICBALLEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AnimBlendState.h"

struct Actor;

/* ElectricBallExtraData.state */
typedef enum ElectricBallState {
    ELECTRIC_BALL_OFF = 0,
    ELECTRIC_BALL_RUNNING = 1 /* set by StartElectricBall until its duration is up */
} ElectricBallState;

/* Actor.extraData of an electric ball (ACTOR_CODE_ELECTRIC_BALL): crackling electricity
 * around the frog. While running it keeps its two actors (the ball and its
 * shell) on the frog, pulsing the shell's scale, until `duration` is up.
 * InitElectricBall sets it up and StartElectricBall starts it. */
typedef struct ElectricBallExtraData {
    AnimBlendState anim;
    struct Actor *link;    /* 0x1C: the actor StartElectricBall attached it to (may be NULL); cleared
                            * when the ball ends, nothing reads it */
    struct Actor *first;   /* 0x20 */
    struct Actor *second;  /* 0x24: the one it scales */
    f32 timer;             /* 0x28 */
    u16 unused2C;          /* 0x2C: write-only: cleared by InitElectricBall, nothing reads it */
    u8 state;              /* 0x2E: an ElectricBallState */
    Vec direction;         /* 0x30: what the scale is applied along */
    f32 wobble;            /* 0x3C: the running time wrapped to 4 seconds, times 32; nothing
                            * here reads it */
    f32 shimmerClock;      /* 0x40: the timer, copied each tick; the shell's shimmer wave
                            * follows it (ShapeShimmerState.clock) */
    f32 pulse;             /* 0x44 */
    f32 duration;          /* 0x48 */
    Vec startPlayerPos;    /* 0x4C: the player's position when it was started; nothing reads it */
} ElectricBallExtraData;

#endif
