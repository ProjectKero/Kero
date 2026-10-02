#ifndef GAME_MESHBURSTEXTRADATA_H
#define GAME_MESHBURSTEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* One particle of a MeshBurstGroup (0x58 bytes): a velocity and the three
 * points it moves together. */
typedef struct MeshBurstParticle {
    u8 pad00[4];
    Vec velocity;  /* 0x04 */
    Vec pointA;    /* 0x10 */
    u8 pad1C[0x28 - 0x1C];
    Vec pointB;    /* 0x28 */
    u8 pad34[0x40 - 0x34];
    Vec pointC;    /* 0x40 */
    u8 pad4C[0x58 - 0x4C];
} MeshBurstParticle;

/* A group of particles (0x1608 bytes). */
typedef struct MeshBurstGroup {
    u8 pad00[2];
    u16 count;                   /* 0x02: particles in use */
    u8 pad04[4];
    MeshBurstParticle particles[1]; /* 0x08: really `count` */
} MeshBurstGroup;

/* Actor.extraData of the burst TickMeshParticleBurst steps (see SpawnMeshParticleBurstActor):
 * only the fields that function touches are named. */
typedef struct MeshBurstExtraData {
    u8 pad00[0x1E];
    u16 groupCount;              /* 0x1E */
    u8 pad20[4];
    f32 timer;                   /* 0x24: seconds, counted up to `duration` */
    f32 duration;                /* 0x28 */
    f32 drag;                    /* 0x2C: speed lost per second on every axis */
    f32 gravity;                 /* 0x30: speed lost per second on Y */
    MeshBurstGroup groups[1];    /* 0x34: really `groupCount`, 0x1608 bytes apart */
} MeshBurstExtraData;

#endif
