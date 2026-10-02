#ifndef GAME_ACTORTYPE8SEQUENCEEXTRADATA_H
#define GAME_ACTORTYPE8SEQUENCEEXTRADATA_H

#include <dolphin/types.h>

struct Actor;

/* Actor.extraData set up by InitActorCode08 (InitCtxSubtypeAndAllocExtraData code
 * 8): a child actor and the render slots of six actors it steps through.
 * Only the fields that function writes are named. */
typedef struct ActorType8SequenceExtraData {
    u8 pad00[0x1C];
    u8 unk1C;              /* 0x1C */
    u8 pad1D[0xB];
    struct Actor *child;   /* 0x28: from AllocChildActorWithShapeRecordBuffer */
    u16 slots[6];          /* 0x2C: the shape indices of the six actors */
    s32 unk38;             /* 0x38 */
    f32 unk3C;             /* 0x3C */
    f32 unk40;             /* 0x40 */
    f32 unk44;             /* 0x44 */
    f32 unk48;             /* 0x48 */
    f32 unk4C;             /* 0x4C */
} ActorType8SequenceExtraData;

#endif
