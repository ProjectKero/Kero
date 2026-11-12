#ifndef GAME_MESHPARTICLEBURST_H
#define GAME_MESHPARTICLEBURST_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/AnimBlendState.h"
#include "game/ShapeRecord.h"
#include <dolphin/mtx.h>

/* A corner of a MeshBurstParticle, copied from a ShapeVertex. The
 * normal is read back unsigned when the particle is launched. */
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
    AnimBlendState anim;
    u8 pad1C[2];
    u16 groupCount;              /* 0x1E: the shape's primitive count */
    ShapeRecord *shape;          /* 0x20 */
    f32 timer;                   /* 0x24: seconds, counted up to `duration` */
    f32 duration;                /* 0x28 */
    f32 drag;                    /* 0x2C: speed lost per second on every axis */
    f32 gravity;                 /* 0x30: speed lost per second on Y */
    MeshBurstGroup groups[1];    /* 0x34: really `groupCount` */
} MeshBurstExtraData;

BOOL SuppressShapeDraw(Actor *node, void *item);
s32 TickMeshParticleBurst(Scene *scene, Actor *actor);
Actor *SpawnMeshParticleBurstActor(Actor *source, f32 duration, f32 speed, f32 drag, f32 gravity);

struct Actor;

/* The bytes of MeshBurstGroups a mesh burst of `source`'s shape needs. */
s32 MeshBurstGroupsSize(struct Actor *source);

#endif
