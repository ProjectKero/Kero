#ifndef GAME_QUADBATCHEXTRADATA_H
#define GAME_QUADBATCHEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* One quad of a QuadBatchExtraData (0x74 bytes): three corners and the
 * normal of its front face, plus the normal of the back face. */
typedef struct QuadBatchBlock {
    u8 pad00[0xC];
    Vec corner[3];   /* 0x0C */
    Vec frontNormal; /* 0x30 */
    Vec backNormal;  /* 0x3C */
    u8 pad48[0x74 - 0x48];
} QuadBatchBlock;

/* 64 quads and the tint they are drawn with. */
typedef struct QuadBatch {
    QuadBatchBlock quads[64]; /* 0x00 */
    u32 tint;                 /* 0x1D00 */
} QuadBatch;

/* Actor.extraData of the node DrawQuadBatchNode draws. */
typedef struct QuadBatchExtraData {
    u8 pad00[0x1C];
    QuadBatch batch;          /* 0x1C */
} QuadBatchExtraData;

#endif
