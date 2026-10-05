#ifndef GAME_ACTORPAIREFFECTEXTRADATA_H
#define GAME_ACTORPAIREFFECTEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

struct Actor;

/* Actor.extraData of the actor TickActorCode18 ticks: a timed effect that
 * scales a pair of actors along a direction. Only the fields that function
 * touches are named. */
typedef struct ActorPairEffectExtraData {
    u8 pad00[4];
    u8 code;               /* 0x04: ACTOR_CODE_18, set by InitCtxSubtypeAndAllocExtraData */
    u8 pad05[0x10 - 5];
    f32 scrollU;           /* 0x10: how fast the surface's texture coordinate u runs, per second */
    f32 scrollV;           /* 0x14: and v */
    s32 slotOffset;        /* 0x18: the render slot of the surface's model relative to the node's own */
    s32 unk1C;             /* 0x1C */
    struct Actor *first;   /* 0x20 */
    struct Actor *second;  /* 0x24: the one it scales */
    f32 timer;             /* 0x28 */
    u16 unk2C;             /* 0x2C: cleared by InitActorLink */
    u8 state;              /* 0x2E: 1 while running */
    u8 pad2F;
    Vec direction;         /* 0x30: what the scale is applied along */
    f32 unk3C;             /* 0x3C */
    f32 unk40;             /* 0x40 */
    f32 pulse;             /* 0x44 */
    f32 duration;          /* 0x48 */
} ActorPairEffectExtraData;

#endif
