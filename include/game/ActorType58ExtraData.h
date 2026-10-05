#ifndef GAME_ACTORTYPE58EXTRADATA_H
#define GAME_ACTORTYPE58EXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* Actor.extraData of the type set up by InitActorCode3A (InitCtxSubtypeAndAllocExtraData
 * code 0x3A). Only the fields that function writes are named. */
typedef struct ActorType58ExtraData {
    u8 pad00[0x28];
    u8 unk28;         /* 0x28 */
    s8 unk29;         /* 0x29 */
    u8 pad2A;
    s8 pointCount;    /* 0x2B: entries of `points` in use */
    s16 angle;        /* 0x2C */
    s16 unk2E;        /* 0x2E */
    f32 unk30;        /* 0x30 */
    f32 unk34;        /* 0x34 */
    f32 unk38;        /* 0x38 */
    u8 pad3C[0x60 - 0x3C];
    Vec points[6];    /* 0x60: the actor's positions as it was spawned and since */
    s16 texture0;     /* 0xA8: texture ids of the actor's shape's first two primitives (BindStateTexture reads them signed) */
    s16 texture1;     /* 0xAA */
} ActorType58ExtraData;

#endif
