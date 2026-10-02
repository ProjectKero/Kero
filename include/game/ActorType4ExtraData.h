#ifndef GAME_ACTORTYPE4EXTRADATA_H
#define GAME_ACTORTYPE4EXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

struct Actor;

/* Actor.extraData of the subtype 4 actor whose hit handler is HitActorCode04 and
 * whose tick is TickActorType4Swing (TickActorType4SwingOut and TickActorType4Wobble are its states 1 and 4). Only the fields those touch are named. */
typedef struct ActorType4ExtraData {
    u8 pad00[0x1C];
    struct Actor *rider;   /* 0x1C: the mover it swings */
    f32 timer;             /* 0x20 */
    f32 turn;              /* 0x24: total turn about Y */
    Vec axis;              /* 0x28: the swing axis */
    u16 state;             /* 0x34: set to 4 once the swing is done */
    u16 flags;             /* 0x36: bit 0 = the rider is still attached */
    f32 unk38;             /* 0x38: passed to ResetWalkerForLaunch when the rider is let go */
    f32 duration;          /* 0x3C: seconds the swing lasts */
    f32 settleDuration;    /* 0x40: seconds the swing back lasts */
    f32 swingAngle;        /* 0x44: total turn about the axis */
    Vec baseRot[3];        /* 0x48: the actor's basis rows when the swing began */
    Vec riderStartRot[3];  /* 0x6C: and the rider's, as the swing turns them */
    Vec riderRot[3];       /* 0x90: the rider's basis rows to copy at the end */
    Vec riderOffset;       /* 0xB4: the rider's start offset from the actor */
} ActorType4ExtraData;

#endif
