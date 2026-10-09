#ifndef GAME_ACTORCODE11EXTRADATA_H
#define GAME_ACTORCODE11EXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AnimBlendState.h"

/* The extra data of a code 0x11 actor (made by LinkActorPair, which also makes
 * its code 0x16 partner). Only the fields the pair's code touches are named. */
typedef struct ActorCode11ExtraData {
    AnimBlendState anim;
    Actor *hitter;     /* 0x1C: the level's player, set when the partner is hit */
    u8 state;          /* 0x20: what TickActorCode11 is doing, 0 idle to 4 swinging home */
    u8 pad21;
    u16 flags;         /* 0x22: bit 0 or bit 1 set by HitActorCode16 for the side it was hit from */
    f32 timer;         /* 0x24: seconds in the current state */
    f32 unk28;         /* 0x28 */
    f32 unk2C;         /* 0x2C: the actor's y */
    Vec basis[3];      /* 0x30: its orientation basis at link time */
    Vec hitPos;        /* 0x54: where the hitter was */
    Vec hitBasis[3];   /* 0x60: the hitter's basis */
    Actor *partner;    /* 0x84: the code 0x16 actor */
    f32 unk88;         /* 0x88 */
    u8 pad8C[4];
    Actor *markerB;    /* 0x90: child actors, see LinkActorPair */
    Actor *markerC;    /* 0x94 */
} ActorCode11ExtraData;

#endif
