#ifndef GAME_ACTORCODE3EXTRADATA_H
#define GAME_ACTORCODE3EXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* Actor.extraData set up by InitActorCode03 (InitCtxSubtypeAndAllocExtraData code
 * 3). Only the fields that function writes are named. */
typedef struct ActorCode3ExtraData {
    u8 pad00[0x20];
    s16 kind;         /* 0x20: 0-2 */
    u8 unk22;         /* 0x22 */
    u8 pad23[3];
    u8 unk26;         /* 0x26 */
    u8 pad27;
    f32 unk28;        /* 0x28: a random 0-3 */
    u8 pad2C[4];
    Vec home;         /* 0x30: where it was placed */
} ActorCode3ExtraData;

#endif
