#ifndef GAME_ACTORPAIREFFECTEXTRADATA_H
#define GAME_ACTORPAIREFFECTEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

struct Actor;

/* Actor.extraData of the actor TickActorCode18 ticks: a timed effect that
 * scales a pair of actors along a direction. Only the fields that function
 * touches are named. */
typedef struct ActorPairEffectExtraData {
    u8 pad00[0x1C];
    s32 unk1C;             /* 0x1C */
    struct Actor *first;   /* 0x20 */
    struct Actor *second;  /* 0x24: the one it scales */
    f32 timer;             /* 0x28 */
    u8 pad2C[2];
    u8 state;              /* 0x2E: 1 while running */
    u8 pad2F;
    Vec direction;         /* 0x30: what the scale is applied along */
    f32 unk3C;             /* 0x3C */
    f32 unk40;             /* 0x40 */
    f32 pulse;             /* 0x44 */
    f32 duration;          /* 0x48 */
} ActorPairEffectExtraData;

#endif
