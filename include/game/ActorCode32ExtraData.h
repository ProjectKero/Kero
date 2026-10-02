#ifndef GAME_ACTORCODE32EXTRADATA_H
#define GAME_ACTORCODE32EXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

struct Actor;

/* Actor.extraData set up by InitActorCode20 (InitCtxSubtypeAndAllocExtraData code
 * 0x20). Only the fields that function touches are named. */
typedef struct ActorCode32ExtraData {
    u8 pad00[0x18];
    struct Actor *linked;   /* 0x18: read before it is set here */
    u8 pad1C[4];
    f32 unk20;              /* 0x20 */
    u16 flags;              /* 0x24: bit 8 set once built */
    u8 unk26;               /* 0x26 */
    u8 unk27;               /* 0x27 */
    u8 tier;                /* 0x28: row of kGadgetPointTable */
    u8 pad29[3];
    s16 unk2C;              /* 0x2C */
    s16 unk2E;              /* 0x2E */
    f32 unk30;              /* 0x30 */
    f32 unk34;              /* 0x34 */
    f32 unk38;              /* 0x38: a random 0-4 */
    struct Actor *child;    /* 0x3C */
    struct Actor *partner;  /* 0x40 */
    struct Actor *effectA;  /* 0x44 */
    struct Actor *effectB;  /* 0x48 */
    u8 pad4C[0x6C - 0x4C];
    Vec home;               /* 0x6C */
} ActorCode32ExtraData;

/* The extra data of the `partner` InitActorCode20 pairs with. Only the fields it
 * sets are named. */
typedef struct GadgetPartnerExtraData {
    u8 pad00[0x1F];
    u8 mode : 7;          /* 0x1F, upper seven bits */
    u8 unk1F_0 : 1;
    u8 pad20[0x3C - 0x20];
    void *effectData;     /* 0x3C: the second effect's data (+0x1C) */
    struct Actor *owner;  /* 0x40 */
} GadgetPartnerExtraData;

#endif
