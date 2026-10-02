#ifndef GAME_ACTORCODE33EXTRADATA_H
#define GAME_ACTORCODE33EXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

struct Actor;

/* Actor.extraData set up by InitActorCode21 (InitCtxSubtypeAndAllocExtraData code
 * 0x21). Only the fields that function writes are named. */
typedef struct ActorCode33ExtraData {
    u8 pad00[0x20];
    f32 unk20;             /* 0x20 */
    u8 unk24;              /* 0x24 */
    u8 pad25;
    s16 unk26;             /* 0x26 */
    Vec toEnd;             /* 0x28: copy of the third vector */
    Vec from;              /* 0x34: copy of the first vector */
    Vec to;                /* 0x40: copy of the second vector */
    struct Actor *source;  /* 0x4C */
    u8 pad50[0x60 - 0x50];
    Mtx basis;             /* 0x60: from the direction (BuildBasisFromDirection) */
    Vec toCopy;            /* 0x90: to again */
    u8 pad9C[4];
    Vec zero;              /* 0xA0 */
} ActorCode33ExtraData;

#endif
