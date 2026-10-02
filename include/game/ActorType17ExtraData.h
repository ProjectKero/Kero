#ifndef GAME_ACTORTYPE17EXTRADATA_H
#define GAME_ACTORTYPE17EXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

struct Actor;

/* Actor.extraData of the subtype 0x11 actor whose hit handler is HitActorCode11.
 * Only the fields that function touches are named. */
typedef struct ActorType17ExtraData {
    u8 pad00[0x1C];
    struct Actor *rider;    /* 0x1C: the level's player once it has jumped in */
    u8 state;               /* 0x20: set to 1 when the rider is taken */
    u8 pad21;
    u16 sideFlags;          /* 0x22: bit 0 when the rider came from the negative side, bit 1 otherwise */
    f32 unk24;              /* 0x24 */
    f32 swing;              /* 0x28: one of the four swing amounts, negated for the positive side */
    u8 pad2C[0x54 - 0x2C];
    Vec riderStart;         /* 0x54: where the mover was when it was taken */
    Vec riderRot[3];        /* 0x60: and its basis rows */
    u8 pad84[0x90 - 0x84];
    struct Actor *partA;    /* 0x90 */
    struct Actor *partB;    /* 0x94 */
} ActorType17ExtraData;

#endif
