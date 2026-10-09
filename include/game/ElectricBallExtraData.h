#ifndef GAME_ELECTRICBALLEXTRADATA_H
#define GAME_ELECTRICBALLEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AnimBlendState.h"

struct Actor;

/* Actor.extraData of an electric ball (code 0x18): crackling electricity
 * around the frog. While running it keeps its two actors (the ball and its
 * shell) on the frog, pulsing the shell's scale, until `duration` is up.
 * Only the fields TickElectricBall and InitElectricBall touch are named. */
typedef struct ElectricBallExtraData {
    AnimBlendState anim;
    s32 unk1C;             /* 0x1C */
    struct Actor *first;   /* 0x20 */
    struct Actor *second;  /* 0x24: the one it scales */
    f32 timer;             /* 0x28 */
    u16 unk2C;             /* 0x2C: cleared by InitElectricBall */
    u8 state;              /* 0x2E: 1 while running */
    u8 pad2F;
    Vec direction;         /* 0x30: what the scale is applied along */
    f32 unk3C;             /* 0x3C */
    f32 unk40;             /* 0x40 */
    f32 pulse;             /* 0x44 */
    f32 duration;          /* 0x48 */
    u8 pad4C[0xC];
} ElectricBallExtraData;

#endif
