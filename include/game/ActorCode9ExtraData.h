#ifndef GAME_ACTORCODE9EXTRADATA_H
#define GAME_ACTORCODE9EXTRADATA_H

#include <dolphin/types.h>

struct Actor;

/* Actor.extraData set up by InitActorCode09 (InitCtxSubtypeAndAllocExtraData code
 * 9). Only the fields that function writes are named. */
typedef struct ActorCode9ExtraData {
    u8 pad00[0x1C];
    u8 unk1C;              /* 0x1C */
    u8 pad1D[2];
    u8 order;              /* 0x1F: 0-2, the order the three entries are queued in */
    u8 pad20[4];
    struct Actor *actor;   /* 0x24 */
    struct Actor *child;   /* 0x28 */
    s32 unk2C;             /* 0x2C */
} ActorCode9ExtraData;

#endif
