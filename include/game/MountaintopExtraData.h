#ifndef GAME_MOUNTAINTOPEXTRADATA_H
#define GAME_MOUNTAINTOPEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* Actor.extraData of the Mountaintop (code 0x29, ice; InitMountaintop): it
 * waits at `home`, catches the level's player when it comes close, carries
 * it round and flings it out. `owner` is the actor that is drawn and moved
 * along the paths. The block is shared by the states, so several fields are
 * read two ways. Only the fields the handlers touch are named. */
typedef struct MountaintopExtraData {
    u8 pad00[0x1C];
    struct Actor *player;   /* 0x1C: the player it has caught, or NULL */
    f32 timer;              /* 0x20 */
    u8 state;               /* 0x24 */
    u8 index;               /* 0x25: the path segment it is on, or the number of catches */
    u16 flags;              /* 0x26: bit 1 holding the player (or follows pathA in a loop), bit 2 follows pathB once, bit 4 */
    Vec home;               /* 0x28: where the creature sits on the ground */
    struct Actor *owner;    /* 0x34: the actor that is drawn (its `visual`) */
    u8 countA;              /* 0x38: points of pathA */
    u8 countB;              /* 0x39: points of pathB */
    union {
        u8 tierValue;       /* 0x3A: the value of the tier the player is in */
        u8 countBSegments;  /* pathB segments beyond the first two */
    };
    u8 tier;                /* 0x3B: how close the player is, 0 outermost to 2 innermost */
    union {
        Vec caughtPos;      /* 0x3C: where the player was caught */
        Vec origin;         /* where the owner sits while it just drifts */
    };
    Vec pathA[10];          /* 0x48 */
    union {
        Vec pathB[20];      /* 0xC0 */
        struct {
            Vec caughtPos2; /* 0xC0: a second copy of caughtPos */
            u8 padCC[0xD8 - 0xCC];
            Vec lookAt;     /* 0xD8: the point the owner faces */
        };
    };
    f32 timesA[10];         /* 0x1B0: seconds each pathA segment takes */
    f32 timesB[20];         /* 0x1D8 */
    f32 time;               /* 0x228: seconds into the current segment */
    u8 colliderCount;       /* 0x22C */
    u8 pad22D[3];
    struct Actor *colliders[6]; /* 0x230: what the caught player can bump into */
    u8 tierValues[3];       /* 0x248: set per tier by SetMountaintopTier */
    u8 pad24B;
    f32 soundTimer;         /* 0x24C */
    u8 pad250[4];
    u32 sfx;                /* 0x254: the looping sound while it holds the player */
} MountaintopExtraData;

/* How close the frog has to land, per tier (SetMountaintopTier). */
extern f32 g_mountaintopTierRadii[4];

#endif
