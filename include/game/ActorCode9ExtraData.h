#ifndef GAME_ACTORCODE9EXTRADATA_H
#define GAME_ACTORCODE9EXTRADATA_H

#include <dolphin/types.h>

struct Actor;

/* Actor.extraData set up by InitActorCode09 (InitCtxSubtypeAndAllocExtraData code
 * 9). Only the fields that function writes are named. */
typedef struct ActorCode9ExtraData {
    u8 pad00[0x1C];
    u8 phase;              /* 0x1C: 0 waiting, 1 and 3 the grab, 2 the launch, 4 and 5 the release */
    u8 pad1D;
    u8 busy;               /* 0x1E: nonzero freezes the machine */
    u8 order;              /* 0x1F: 0-2, the order the three entries are queued in (and the kind of grab: 2 is the special one) */
    u8 held;               /* 0x20: nonzero keeps the player in pose 7 */
    u8 pad21[3];
    struct Actor *actor;   /* 0x24 */
    struct Actor *child;   /* 0x28 */
    s32 eventCode;         /* 0x2C: the script event the phases start */
} ActorCode9ExtraData;

#endif
