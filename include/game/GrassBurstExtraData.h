#ifndef GAME_GRASSBURSTEXTRADATA_H
#define GAME_GRASSBURSTEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AnimBlendState.h"

/* One piece of an ACTOR_CODE_GRASS_BURST burst (0x74 bytes): a point, the
 * blade drawn around it and its normals, the cosines and sines of three turning
 * angles that orient the shape and of one that keeps spinning it, and its
 * size and speed. */
typedef struct BurstPiece {
    Vec pos;          /* 0x00 */
    Vec points[5];    /* 0x0C: the blade's three corners, then its front and back normals; rebuilt every tick */
    f32 pitchCos;     /* 0x48: the direction it moves in: this is its angle above the ground... */
    f32 pitchSin;     /* 0x4C */
    f32 headingCos;   /* 0x50: ...and this its heading */
    f32 headingSin;   /* 0x54 */
    f32 tumbleCos;    /* 0x58: the angle the shape tumbles through */
    f32 tumbleSin;    /* 0x5C */
    f32 spinCos;      /* 0x60: how far the tumble turns each tick */
    f32 spinSin;      /* 0x64 */
    f32 length;       /* 0x68 */
    f32 width;        /* 0x6C */
    f32 speed;        /* 0x70 */
} BurstPiece;

#define BURST_PIECE_COUNT 64

/* The state of an ACTOR_CODE_GRASS_BURST burst: 64 grass blades thrown up
 * from the ground when the Snake pops up out of the terrain. */
typedef struct GrassBurst {
    BurstPiece pieces[BURST_PIECE_COUNT]; /* 0x0000 */
    s32 value;                            /* 0x1D00: what the spawner passed in; the blades' color (TEV color 0) */
    f32 timer;                            /* 0x1D04: seconds the burst has left */
} GrassBurst;

/* Actor.extraData of ACTOR_CODE_GRASS_BURST. */
typedef struct GrassBurstExtraData {
    AnimBlendState anim;
    GrassBurst burst; /* 0x1C */
} GrassBurstExtraData;

#endif
