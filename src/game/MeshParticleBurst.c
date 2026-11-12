#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/Actor.h"
#include "game/ActorPool.h"
#include "game/MeshParticleBurst.h"
#include "game/ActorTreeOps.h"
#include "game/DispatchActorHit.h"
#include "game/Scene.h"
#include <dolphin/mtx.h>
#include "game/ShapeRecord.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/ActorShape.h"
#include "game/AnimBlendState.h"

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

/* `speed` moved toward 0 by `amount`, keeping its sign, and stopping at 0. */
static inline f32 ApproachZero(f32 speed, f32 amount) {
    f32 result;
    s32 negative;

    if (0.0f == speed) {
        return 0.0f;
    }
    if (speed < 0.0f) {
        negative = 1;
    } else {
        negative = 0;
    }
    if (negative) {
        speed = -speed;
    }
    if (speed < amount) {
        result = 0.0f;
    } else {
        result = speed - amount;
    }
    speed = result;
    if (negative) {
        speed = -speed;
    }
    return speed;
}

#define MESH_BURST_JITTER() (6.1035157e-06f * ((s32) (MTRandom() & 0x7FFF) - 0x4000) + 1.0f)

/* Launches `p` along the average of its corners' normals at `speed`, each
 * axis jittered. */
static void LaunchMeshBurstParticle(MeshBurstParticle *p, f32 speed) {
    p->velocity.x = speed * (0.33333334f * (p->corners[0].normal[0] + p->corners[1].normal[0] + p->corners[2].normal[0])) * MESH_BURST_JITTER();
    p->velocity.y = speed * (0.33333334f * (p->corners[0].normal[1] + p->corners[1].normal[1] + p->corners[2].normal[1])) * MESH_BURST_JITTER();
    p->velocity.z = speed * (0.33333334f * (p->corners[0].normal[2] + p->corners[1].normal[2] + p->corners[2].normal[2])) * MESH_BURST_JITTER();
}

static void CopyMeshBurstSkinCorner(MeshBurstCorner *dst, ShapeSkinVertex *src) {
    dst->pos.x = src->pos.x;
    dst->pos.y = src->pos.y;
    dst->pos.z = src->pos.z;
    dst->normal[0] = src->normal.x;
    dst->normal[1] = src->normal.y;
    dst->normal[2] = src->normal.z;
}

static void CopyMeshBurstUV(MeshBurstCorner *dst, s16 *uv) {
    dst->u = uv[0];
    dst->v = uv[1];
}

static void CopyMeshBurstCorner(MeshBurstCorner *dst, ShapeVertex *src) {
    dst->pos.x = src->pos.x;
    dst->pos.y = src->pos.y;
    dst->pos.z = src->pos.z;
    dst->normal[0] = src->normal.x;
    dst->normal[1] = src->normal.y;
    dst->normal[2] = src->normal.z;
    dst->u = src->u;
    dst->v = src->v;
}

/**
 * @note Address: 0x8003B5FC
 * @note Size: 0x24
 *
 * Returns the bytes of MeshBurstGroups a mesh burst of `source`'s shape
 * needs: one per primitive. InitCtxSubtypeAndAllocExtraData adds the
 * MeshBurstExtraData header.
 */
s32 MeshBurstGroupsSize(Actor *source) {
    ShapeTable *table = g_scene->shapeTable;
    u16 idx = source->shapeIndex;
    ShapeRecord *shape = table->entries[idx].shape;

    return shape->primitiveCount * sizeof(MeshBurstGroup);
}

/**
 * @note Address: 0x80039F0C
 * @note Size: 0x16F0
 *
 * Shatters `source`'s shape: allocates a coded actor copying its extents,
 * position and basis, with a MeshBurstExtraData holding one
 * MeshBurstGroup per primitive. Every triangle of a primitive (each quad
 * as two) becomes a particle with the triangle's corners, launched along
 * the corners' averaged normal at `speed` with each axis jittered by up
 * to 10%. A group holds 64 particles; past that, each new triangle
 * overwrites a random one. The primitive's flags pick the vertex layout:
 * ShapeSkinVertex with separate indexed texture coordinates or none, or
 * ShapeVertex with them inline. TickMeshParticleBurst then moves the
 * particles for `duration` seconds, slowing them by `drag` and pulling
 * them down by `gravity`. Returns NULL for a shape with no primitives.
 * Spawned by the event script (OpSpawnMeshParticleBurstActor).
 *
 * `primitiveCount` is reused, once the groups are built, as the particle
 * counter (the loop that shows the 64 particles, then the count of particles
 * launched), and `p` is reused as the fill pointer. The counts are read with
 * `*idx++` and the next particle is picked after every triangle. All three
 * layouts share the one `idx` pointer: past the vertices, then (for skin
 * vertices) past the texture coordinates when there are any. Each corner is
 * copied with its own helper call (CopyMeshBurstSkinCorner, CopyMeshBurstUV,
 * CopyMeshBurstCorner), and LaunchMeshBurstParticle launches each particle.
 */
Actor *SpawnMeshParticleBurstActor(Actor *source, f32 duration, f32 speed, f32 drag, f32 gravity) {
    ShapeRecord *shape;
    s32 primitiveCount;
    MeshBurstExtraData *extra;
    Actor *burst;
    MeshBurstGroup *group;
    ShapePrimitive *prim;
    s32 groupsLeft;

    shape = GetActorShape(source);
    primitiveCount = shape->primitiveCount;
    if (primitiveCount == 0) {
        return 0;
    }
    burst = AllocActor(ACTOR_TYPE_SHAPE, source, -1);
    burst->shapeIndex = source->shapeIndex;
    InitCtxSubtypeAndAllocExtraData(burst, ACTOR_CODE_MESH_PARTICLE_BURST);
    extra = burst->extraData;
    burst->callback = SuppressShapeDraw;
    groupsLeft = primitiveCount;
    group = extra->groups;
    prim = &shape->firstPrimitive;
    burst->extentMin = source->extentMin;
    burst->extentMax = source->extentMax;
    burst->pos = source->pos;
    burst->rot[0] = source->rot[0];
    burst->rot[1] = source->rot[1];
    burst->rot[2] = source->rot[2];
    burst->flags |= ACTOR_FLAG_UNUSED_2000000;
    extra->shape = shape;
    extra->timer = 0.0f;
    extra->duration = duration;
    extra->drag = drag;
    extra->gravity = gravity;
    extra->groupCount = primitiveCount;
    while (groupsLeft != 0) {
        MeshBurstParticle *p;
        u16 *idx;
        s32 i;

        group->primitive = prim;
        p = group->particles;
        for (primitiveCount = 0; primitiveCount < 64; primitiveCount++, p++) {
            p->visible = 1;
        }
        p = group->particles;
        primitiveCount = 0;
        if (!(prim->flags & SHAPE_PRIMITIVE_INDEXED_UVS) || (prim->flags & SHAPE_PRIMITIVE_SEPARATE_UVS)) {
            ShapeSkinVertex *verts = (ShapeSkinVertex *) prim->vertices;

            idx = (u16 *) (verts + prim->vertexCount);

            if (prim->flags & SHAPE_PRIMITIVE_INDEXED_UVS) {
                /* Each corner is a vertex index and a texture coordinate index. */
                s16 (*uvs)[2] = (s16 (*)[2]) idx;
                s32 triangleCount;
                s32 quadCount;

                idx = (u16 *) (uvs + prim->uvCount);
                triangleCount = *idx++;
                quadCount = *idx++;

                for (i = 0; i < triangleCount; i++) {
                    CopyMeshBurstSkinCorner(&p->corners[0], &verts[idx[0]]);
                    CopyMeshBurstUV(&p->corners[0], uvs[idx[1]]);
                    CopyMeshBurstSkinCorner(&p->corners[1], &verts[idx[2]]);
                    CopyMeshBurstUV(&p->corners[1], uvs[idx[3]]);
                    CopyMeshBurstSkinCorner(&p->corners[2], &verts[idx[4]]);
                    CopyMeshBurstUV(&p->corners[2], uvs[idx[5]]);
                    LaunchMeshBurstParticle(p, speed);
                    if (++primitiveCount < 64) {
                        p++;
                    } else {
                        p = &group->particles[MTRandom() & 0x3F];
                    }
                    idx += 6;
                }
                for (i = 0; i < quadCount; i++) {
                    CopyMeshBurstSkinCorner(&p->corners[0], &verts[idx[0]]);
                    CopyMeshBurstUV(&p->corners[0], uvs[idx[1]]);
                    CopyMeshBurstSkinCorner(&p->corners[1], &verts[idx[2]]);
                    CopyMeshBurstUV(&p->corners[1], uvs[idx[3]]);
                    CopyMeshBurstSkinCorner(&p->corners[2], &verts[idx[6]]);
                    CopyMeshBurstUV(&p->corners[2], uvs[idx[7]]);
                    LaunchMeshBurstParticle(p, speed);
                    if (++primitiveCount < 64) {
                        p++;
                    } else {
                        p = &group->particles[MTRandom() & 0x3F];
                    }
                    CopyMeshBurstSkinCorner(&p->corners[0], &verts[idx[2]]);
                    CopyMeshBurstUV(&p->corners[0], uvs[idx[3]]);
                    CopyMeshBurstSkinCorner(&p->corners[1], &verts[idx[4]]);
                    CopyMeshBurstUV(&p->corners[1], uvs[idx[5]]);
                    CopyMeshBurstSkinCorner(&p->corners[2], &verts[idx[6]]);
                    CopyMeshBurstUV(&p->corners[2], uvs[idx[7]]);
                    LaunchMeshBurstParticle(p, speed);
                    if (++primitiveCount < 64) {
                        p++;
                    } else {
                        p = &group->particles[MTRandom() & 0x3F];
                    }
                    idx += 8;
                }
            } else {
                /* No texture coordinates. */
                s32 triangleCount;
                s32 quadCount;

                triangleCount = *idx++;
                quadCount = *idx++;

                for (i = 0; i < triangleCount; i++) {
                    CopyMeshBurstSkinCorner(&p->corners[0], &verts[idx[0]]);
                    CopyMeshBurstSkinCorner(&p->corners[1], &verts[idx[1]]);
                    CopyMeshBurstSkinCorner(&p->corners[2], &verts[idx[2]]);
                    p->corners[0].u = p->corners[0].v = 0;
                    p->corners[1].u = p->corners[1].v = 0;
                    p->corners[2].u = p->corners[2].v = 0;
                    LaunchMeshBurstParticle(p, speed);
                    if (++primitiveCount < 64) {
                        p++;
                    } else {
                        p = &group->particles[MTRandom() & 0x3F];
                    }
                    idx += 3;
                }
                for (i = 0; i < quadCount; i++) {
                    CopyMeshBurstSkinCorner(&p->corners[0], &verts[idx[0]]);
                    CopyMeshBurstSkinCorner(&p->corners[1], &verts[idx[1]]);
                    CopyMeshBurstSkinCorner(&p->corners[2], &verts[idx[3]]);
                    p->corners[0].u = p->corners[0].v = 0;
                    p->corners[1].u = p->corners[1].v = 0;
                    p->corners[2].u = p->corners[2].v = 0;
                    LaunchMeshBurstParticle(p, speed);
                    if (++primitiveCount < 64) {
                        p++;
                    } else {
                        p = &group->particles[MTRandom() & 0x3F];
                    }
                    CopyMeshBurstSkinCorner(&p->corners[0], &verts[idx[1]]);
                    CopyMeshBurstSkinCorner(&p->corners[1], &verts[idx[2]]);
                    CopyMeshBurstSkinCorner(&p->corners[2], &verts[idx[3]]);
                    p->corners[0].u = p->corners[0].v = 0;
                    p->corners[1].u = p->corners[1].v = 0;
                    p->corners[2].u = p->corners[2].v = 0;
                    LaunchMeshBurstParticle(p, speed);
                    if (++primitiveCount < 64) {
                        p++;
                    } else {
                        p = &group->particles[MTRandom() & 0x3F];
                    }
                    idx += 4;
                }
            }
        } else {
            /* Texture coordinates in the vertices. */
            ShapeVertex *verts = prim->vertices;
            s32 triangleCount;
            s32 quadCount;

            idx = (u16 *) (verts + prim->vertexCount);

            triangleCount = *idx++;
            quadCount = *idx++;

            for (i = 0; i < triangleCount; i++) {
                CopyMeshBurstCorner(&p->corners[0], &verts[idx[0]]);
                CopyMeshBurstCorner(&p->corners[1], &verts[idx[1]]);
                CopyMeshBurstCorner(&p->corners[2], &verts[idx[2]]);
                LaunchMeshBurstParticle(p, speed);
                if (++primitiveCount < 64) {
                    p++;
                } else {
                    p = &group->particles[MTRandom() & 0x3F];
                }
                idx += 3;
            }
            for (i = 0; i < quadCount; i++) {
                CopyMeshBurstCorner(&p->corners[0], &verts[idx[0]]);
                CopyMeshBurstCorner(&p->corners[1], &verts[idx[1]]);
                CopyMeshBurstCorner(&p->corners[2], &verts[idx[3]]);
                LaunchMeshBurstParticle(p, speed);
                if (++primitiveCount < 64) {
                    p++;
                } else {
                    p = &group->particles[MTRandom() & 0x3F];
                }
                CopyMeshBurstCorner(&p->corners[0], &verts[idx[1]]);
                CopyMeshBurstCorner(&p->corners[1], &verts[idx[2]]);
                CopyMeshBurstCorner(&p->corners[2], &verts[idx[3]]);
                LaunchMeshBurstParticle(p, speed);
                if (++primitiveCount < 64) {
                    p++;
                } else {
                    p = &group->particles[MTRandom() & 0x3F];
                }
                idx += 4;
            }
        }
        group->count = primitiveCount > 64 ? 64 : primitiveCount;
        groupsLeft--;
        group++;
        prim = NextShapePrimitive(prim);
    }
    return burst;
}

/**
 * @note Address: 0x80039CD8
 * @note Size: 0x234
 *
 * Tick of a mesh particle burst: counts its timer up and releases the actor
 * once it reaches the duration. Otherwise, for every particle of every group,
 * slows its velocity by the drag (and Y by gravity as well), and moves the
 * particle's three points by the new velocity times the frame time. Returns 0.
 */
s32 TickMeshParticleBurst(Scene *scene, Actor *actor) {
    MeshBurstExtraData *extra = actor->extraData;
    f32 dt = scene->frameDt;
    f32 dragStep;
    f32 gravityStep;
    MeshBurstGroup *group;
    MeshBurstParticle *particle;
    s32 n;
    s32 groups;
    f32 vx;
    f32 vy;
    f32 vz;
    f32 dx;
    f32 dy;
    f32 dz;

    extra->timer += dt;
    if (extra->timer >= extra->duration) {
        ReleaseActor(actor->poolBackLink, actor);
    } else {
        group = extra->groups;
        dragStep = extra->drag * dt;
        gravityStep = extra->gravity * dt;
        groups = extra->groupCount;
        while (groups != 0) {
            particle = group->particles;
            n = group->count;
            while (n != 0) {
                f32 x = particle->velocity.x;
                f32 y = particle->velocity.y;
                f32 z = particle->velocity.z;

                vx = ApproachZero(x, dragStep);
                vy = ApproachZero(y, dragStep);
                vz = ApproachZero(z, dragStep);
                vy -= gravityStep;
                particle->velocity.x = vx;
                particle->velocity.y = vy;
                particle->velocity.z = vz;
                dx = vx * dt;
                dy = vy * dt;
                dz = vz * dt;
                particle->corners[0].pos.x += dx;
                particle->corners[0].pos.y += dy;
                particle->corners[0].pos.z += dz;
                particle->corners[1].pos.x += dx;
                particle->corners[1].pos.y += dy;
                particle->corners[1].pos.z += dz;
                particle->corners[2].pos.x += dx;
                particle->corners[2].pos.y += dy;
                particle->corners[2].pos.z += dz;
                particle++;
                n--;
            }
            groups--;
            group++;
        }
    }
    return 0;
}

/**
 * @note Address: 0x80039CD0
 * @note Size: 0x8
 *
 * A burst actor's draw callback: returns FALSE so the shape is not drawn. Nothing else draws the
 * burst's particles either, so a burst is never visible.
 */
BOOL SuppressShapeDraw(Actor *node, void *item) {
    return FALSE;
}
