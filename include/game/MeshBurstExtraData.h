#ifndef GAME_MESHBURSTEXTRADATA_H
#define GAME_MESHBURSTEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/ShapeRecord.h"

/* A corner of a MeshBurstParticle, copied from a ShapeVertex. Retail
 * reads the normal back unsigned when it launches the particle. */
typedef struct MeshBurstCorner {
    Vec pos;       /* 0x00 */
    u16 normal[3]; /* 0x0C */
    u16 pad12;
    s16 u;         /* 0x14 */
    s16 v;         /* 0x16 */
} MeshBurstCorner; /* 0x18 */

/* One triangle of the shape, flying off along its averaged normal
 * (0x58 bytes). */
typedef struct MeshBurstParticle {
    u8 visible;                /* 0x00: set for all 64 when the burst spawns */
    u8 pad01[3];
    Vec velocity;              /* 0x04 */
    MeshBurstCorner corners[3]; /* 0x10 */
} MeshBurstParticle;

/* The particles made from one ShapePrimitive (0x1608 bytes). */
typedef struct MeshBurstGroup {
    u8 pad00[2];
    u16 count;                      /* 0x02: particles in use, up to 64 */
    ShapePrimitive *primitive;      /* 0x04 */
    MeshBurstParticle particles[64]; /* 0x08 */
} MeshBurstGroup;

/* Actor.extraData of a mesh burst (SpawnMeshParticleBurstActor): one
 * MeshBurstGroup per primitive of the shape, stepped by
 * TickMeshParticleBurst until `duration` runs out. */
typedef struct MeshBurstExtraData {
    u8 pad00[0x1E];
    u16 groupCount;              /* 0x1E: the shape's primitive count */
    ShapeRecord *shape;          /* 0x20 */
    f32 timer;                   /* 0x24: seconds, counted up to `duration` */
    f32 duration;                /* 0x28 */
    f32 drag;                    /* 0x2C: speed lost per second on every axis */
    f32 gravity;                 /* 0x30: speed lost per second on Y */
    MeshBurstGroup groups[1];    /* 0x34: really `groupCount` */
} MeshBurstExtraData;

#endif
