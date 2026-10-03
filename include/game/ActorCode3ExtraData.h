#ifndef GAME_ACTORCODE3EXTRADATA_H
#define GAME_ACTORCODE3EXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* Actor.extraData set up by InitActorCode03 (InitCtxSubtypeAndAllocExtraData code
 * 3), a floating pad the level player can land on; ticked by TickActorCode03. */
typedef struct ActorCode3ExtraData {
    u8 pad00[0x1C];
    Actor *held;      /* 0x1C: the player it has caught */
    u16 kind;         /* 0x20: 0-2, picks the sound of the landing */
    u8 unk22;         /* 0x22 */
    u8 settled;       /* 0x23: set once the player has been thrown, stops the bobbing */
    s16 frame;        /* 0x24: the bobbing frame from g_actorCode03FrameCycle */
    u8 state;         /* 0x26: 0 waiting, 1 holding, 2 fading, 4 done */
    u8 pad27;
    f32 unk28;        /* 0x28: seconds, starts at a random 0-3 */
    f32 holdTimer;    /* 0x2C: seconds the player has been held */
    Vec home;         /* 0x30: where it was placed */
    u8 pad3C[4];
    Actor *emitter;   /* 0x40: the sound emitter of the landing */
} ActorCode3ExtraData;

/* The 16 bobbing frames, indexed by the pad clock. */
extern u8 g_actorCode03FrameCycle[16];

#endif
