#ifndef GAME_ACTORTYPE51EXTRADATA_H
#define GAME_ACTORTYPE51EXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

struct Actor;
struct Actor;

/* The template InitActorCode33 copies into the actor's extra data (0x30 bytes). */
typedef struct Actor51Template {
    s32 unk0;
    f32 v[6];        /* 0x04: copied to extraData.v */
    s32 unk1C;       /* 0x1C: narrowed to extraData.unk4C */
    s32 words[4];    /* 0x20: copied to extraData.words[1], [2], [3] and [0] */
} Actor51Template;

/* Actor.extraData set up by InitActorCode33 (InitCtxSubtypeAndAllocExtraData code
 * 0x33), drawn by PreDrawActorCode33. Only the fields InitActorCode33 writes are named. */
typedef struct ActorType51ExtraData {
    u8 pad00[0x1C];
    f32 unk1C;             /* 0x1C */
    u8 pad20[4];
    u8 unk24;              /* 0x24 */
    u8 pad25[7];
    struct Actor *owner;   /* 0x2C */
    u8 pad30[4];
    f32 v[6];              /* 0x34 */
    s16 unk4C;             /* 0x4C */
    u8 pad4E[2];
    s32 words[4];          /* 0x50 */
    u8 pad60[0xA0 - 0x60];
    s32 texture;           /* 0xA0: texture id of the actor's shape */
    u8 padA4[0xB0 - 0xA4];
    Vec home;              /* 0xB0: where it was placed */
    u8 padBC[4];
    struct Actor *linked; /* 0xC0: the second node DrawActorCode33 draws */
    u8 padC4[4];
    f32 unkC8;             /* 0xC8: set on the linked node's scale */
    f32 unkCC;             /* 0xCC */
    s32 unkD0;             /* 0xD0: texture id of the linked node's shape */
} ActorType51ExtraData;

#endif
