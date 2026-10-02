#ifndef GAME_ACTORCODE13EXTRADATA_H
#define GAME_ACTORCODE13EXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

struct Actor;

/* Actor.extraData set up by InitActorCode0D (InitCtxSubtypeAndAllocExtraData code
 * 0xD): a polyline of up to eleven points and the running length at each. Only
 * the fields that function touches are named. */
typedef struct ActorCode13ExtraData {
    u8 pad00[0x1C];
    s32 unk1C;           /* 0x1C */
    u8 unk20;            /* 0x20 */
    u8 unk21;            /* 0x21 */
    u8 pointCount;       /* 0x22: points in use */
    u8 unk23;            /* 0x23 */
    u8 unk24;            /* 0x24 */
    u8 unk25;            /* 0x25 */
    u8 pad26[6];
    Vec points[11];      /* 0x2C */
    u8 padB0[8];
    f32 lengths[11];     /* 0xB8: length of the polyline up to each point */
    u8 padE4[0x224 - 0xE4];
    struct Actor *target; /* 0x224: the second actor the line is drawn to */
    struct Actor *source; /* 0x228 */
} ActorCode13ExtraData;

#endif
