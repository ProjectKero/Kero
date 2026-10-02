#ifndef GAME_ACTORTYPE41EXTRADATA_H
#define GAME_ACTORTYPE41EXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

struct Actor;

/* Actor.extraData of the type 0x29 actor set up by InitActorCode2A. Only the
 * fields fn_80073AFC touches are named. */
typedef struct ActorType41ExtraData {
    u8 pad00[0x25];
    u8 index;             /* 0x25: the path segment it is on */
    u16 flags;            /* 0x26: bit 1 follows pathA in a loop, bit 2 follows pathB once */
    u8 pad28[0x34 - 0x28];
    struct Actor *owner;  /* 0x34: the actor the path moves */
    u8 countA;            /* 0x38: points of pathA */
    u8 countB;            /* 0x39: points of pathB */
    u8 countBSegments;    /* 0x3A: pathB segments beyond the first two */
    u8 pad3B;
    Vec origin;           /* 0x3C: where the owner sits while it just drifts */
    Vec pathA[10];        /* 0x48 */
    Vec pathB[20];        /* 0xC0 */
    f32 timesA[10];       /* 0x1B0: seconds each pathA segment takes */
    f32 timesB[20];       /* 0x1D8 */
    f32 time;             /* 0x228: seconds into the current segment */
} ActorType41ExtraData;

#endif
