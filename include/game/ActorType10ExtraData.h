#ifndef GAME_ACTORTYPE10EXTRADATA_H
#define GAME_ACTORTYPE10EXTRADATA_H

#include <dolphin/types.h>

struct Actor;

/* Actor.extraData of the type set up by SpawnActorCopy (InitCtxSubtypeAndAllocExtraData
 * code 0xA): a copy of another actor. Only the fields that function writes are named. */
typedef struct ActorType10ExtraData {
    u8 pad00[0x1C];
    u8 unk1C;              /* 0x1C */
    u8 pad1D[0xB];
    struct Actor *source;  /* 0x28: the actor it copies */
    s32 unk2C;             /* 0x2C */
    s32 unk30;             /* 0x30 */
} ActorType10ExtraData;

#endif
