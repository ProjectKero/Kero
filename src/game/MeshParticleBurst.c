#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/SharedConstants.h"
#include "game/Actor.h"
#include "game/MeshBurstExtraData.h"
#include "game/PoolNodeList.h"
#include "game/TickMeshParticleBurst.h"
#include "game/SpawnMeshParticleBurstActor.h"
#include "game/AllocActor.h"
#include "game/MTRandom.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/SuppressShapeDraw.h"
#include "game/Scene.h"

/**
 * @note Address: 0x80039CD0
 * @note Size: 0x8
 * @note Match: 100% (fuzzy)
 *
 * A burst actor's draw callback: returns FALSE so the shape is not drawn.
 */
BOOL SuppressShapeDraw(Actor *node, void *item) {
    return FALSE;
}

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
    if (negative) {
        result = -result;
    }
    return result;
}

/**
 * @note Address: 0x80039CD8
 * @note Size: 0x234
 * @note Match: 94.08% (fuzzy)
 *
 * Tick of a mesh particle burst: counts its timer up and releases the actor
 * once it reaches the duration. Otherwise, for every particle of every group,
 * slows its velocity by the drag (and Y by gravity as well), and moves the
 * particle's three points by the new velocity times the frame time. Returns 0.
 *
 * NonMatching: scheduling and register allocation - retail loads a particle's
 * three velocities up front and keeps the zero constant in f5 across the
 * three slowdowns, where the inlined ApproachZero here reloads them.
 */
s32 TickMeshParticleBurst(Scene *scene, Actor *actor) {
    MeshBurstExtraData *extra = (MeshBurstExtraData *) actor->extraData;
    f32 dt = scene->frameDt;
    f32 dragStep;
    f32 gravityStep;
    MeshBurstGroup *group;
    MeshBurstParticle *particle;
    s32 n;
    s32 i;
    u16 groups;
    f32 vx;
    f32 vy;
    f32 vz;

    extra->timer = extra->timer + dt;
    if (extra->timer >= extra->duration) {
        ReleasePoolNode(actor->poolBackLink, actor);
        return 0;
    }
    group = extra->groups;
    dragStep = extra->drag * dt;
    gravityStep = extra->gravity * dt;
    groups = extra->groupCount;
    while (groups != 0) {
        particle = group->particles;
        n = group->count;
        for (i = 0; i < n; i++) {
            f32 x = particle->velocity.x;
            f32 y = particle->velocity.y;
            f32 z = particle->velocity.z;

            vx = ApproachZero(x, dragStep);
            vy = ApproachZero(y, dragStep) - gravityStep;
            vz = ApproachZero(z, dragStep);
            particle->velocity.x = vx;
            particle->velocity.y = vy;
            particle->velocity.z = vz;
            particle->corners[0].pos.x += dt * vx;
            particle->corners[0].pos.y += vy * dt;
            particle->corners[0].pos.z += vz * dt;
            particle->corners[1].pos.x += vx * dt;
            particle->corners[1].pos.y += vy * dt;
            particle->corners[1].pos.z += vz * dt;
            particle->corners[2].pos.x += vx * dt;
            particle->corners[2].pos.y += vy * dt;
            particle->corners[2].pos.z += vz * dt;
            particle++;
        }
        groups--;
        group++;
    }
    return 0;
}

/* A factor within 10% of 1. */
static inline f32 MeshBurstJitter(void) {
    return 6.1035157e-06f * (f32) ((s32) (MTRandom() & 0x7FFF) - 0x4000) + 1.0f;
}

/* Launches `p` along the average of its corners' normals at `speed`, each
 * axis jittered. */
static inline void LaunchMeshBurstParticle(MeshBurstParticle *p, f32 speed) {
    f32 jitter;

    jitter = MeshBurstJitter();
    p->velocity.x = speed * (0.33333334f * (f32) (p->corners[0].normal[0] + (p->corners[1].normal[0] + p->corners[2].normal[0]))) * jitter;
    jitter = MeshBurstJitter();
    p->velocity.y = speed * (0.33333334f * (f32) (p->corners[0].normal[1] + (p->corners[1].normal[1] + p->corners[2].normal[1]))) * jitter;
    jitter = MeshBurstJitter();
    p->velocity.z = speed * (0.33333334f * (f32) (p->corners[0].normal[2] + (p->corners[1].normal[2] + p->corners[2].normal[2]))) * jitter;
}

static inline void CopyMeshBurstSkinCorner(MeshBurstCorner *dst, ShapeSkinVertex *src) {
    dst->pos.x = src->pos.x;
    dst->pos.y = src->pos.y;
    dst->pos.z = src->pos.z;
    dst->normal[0] = src->normal.x;
    dst->normal[1] = src->normal.y;
    dst->normal[2] = src->normal.z;
}

static inline void CopyMeshBurstUV(MeshBurstCorner *dst, s16 *uv) {
    dst->u = uv[0];
    dst->v = uv[1];
}

static inline void CopyMeshBurstCorner(MeshBurstCorner *dst, ShapeVertex *src) {
    dst->pos.x = src->pos.x;
    dst->pos.y = src->pos.y;
    dst->pos.z = src->pos.z;
    dst->normal[0] = src->normal.x;
    dst->normal[1] = src->normal.y;
    dst->normal[2] = src->normal.z;
    dst->u = src->u;
    dst->v = src->v;
}

static inline void ClearMeshBurstUVs(MeshBurstParticle *p) {
    p->corners[0].u = p->corners[0].v = 0;
    p->corners[1].u = p->corners[1].v = 0;
    p->corners[2].u = p->corners[2].v = 0;
}

/* The next particle to fill: the following one until all 64 are used,
 * then a random one to overwrite. */
static inline MeshBurstParticle *NextMeshBurstParticle(MeshBurstGroup *group, MeshBurstParticle *p, s16 count) {
    if (count < 64) {
        return p + 1;
    }
    return &group->particles[MTRandom() & 0x3F];
}

/**
 * @note Address: 0x80039F0C
 * @note Size: 0x16F0
 * @note Match: 89.69% (fuzzy)
 *
 * Shatters `source`'s shape: allocates a type-3 actor copying its extents,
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
 */
Actor *SpawnMeshParticleBurstActor(Actor *source, f32 duration, f32 speed, f32 drag, f32 gravity) {
    ShapeRecord *shape = g_scene->shapeTable->entries[source->shapeIndex].shape;
    u16 primitiveCount = shape->primitiveCount;
    MeshBurstExtraData *extra;
    MeshBurstGroup *group;
    ShapePrimitive *prim;
    u16 groupsLeft;
    Actor *burst;

    if ((s32) primitiveCount == 0) {
        return 0;
    }
    burst = AllocActor(3, (u32) source, -1);
    burst->param2 = source->shapeIndex;
    InitCtxSubtypeAndAllocExtraData(burst, ACTOR_CODE_01);
    extra = burst->extraData;
    burst->callback = SuppressShapeDraw;
    groupsLeft = primitiveCount;
    group = extra->groups;
    prim = &shape->firstPrimitive;
    {
        /* The extents, position and basis: six Vecs in a row. */
        Vec *dst = &burst->vecA;
        Vec *src = &source->vecA;
        s32 i;

        for (i = 0; i < 6; i++) {
            dst[i] = src[i];
        }
    }
    burst->flags |= 0x02000000;
    extra->shape = shape;
    extra->timer = 0.0f;
    extra->duration = duration;
    extra->drag = drag;
    extra->gravity = gravity;
    extra->groupCount = primitiveCount;
    do {
        MeshBurstParticle *p;
        s16 count;
        u16 flags;
        s32 i;

        group->primitive = prim;
        for (i = 0; i < 64; i++) {
            group->particles[i].visible = 1;
        }
        flags = prim->flags;
        p = group->particles;
        count = 0;
        if (!(flags & SHAPE_PRIMITIVE_INDEXED_UVS) || (flags & SHAPE_PRIMITIVE_SEPARATE_UVS)) {
            ShapeSkinVertex *verts = (ShapeSkinVertex *) prim->vertices;
            u8 *afterVerts = (u8 *) (verts + prim->vertexCount);

            if (flags & SHAPE_PRIMITIVE_INDEXED_UVS) {
                /* Each corner is a vertex index and a texture coordinate index. */
                s16 (*uvs)[2] = (s16 (*)[2]) afterVerts;
                u16 *stream = (u16 *) (uvs + prim->uvCount);
                u16 triangleCount = stream[0];
                u16 quadCount = stream[1];
                u16 *idx = stream + 2;

                for (i = 0; i < (s32) triangleCount; i++) {
                    CopyMeshBurstSkinCorner(&p->corners[0], &verts[idx[0]]);
                    CopyMeshBurstUV(&p->corners[0], uvs[idx[1]]);
                    CopyMeshBurstSkinCorner(&p->corners[1], &verts[idx[2]]);
                    CopyMeshBurstUV(&p->corners[1], uvs[idx[3]]);
                    CopyMeshBurstSkinCorner(&p->corners[2], &verts[idx[4]]);
                    CopyMeshBurstUV(&p->corners[2], uvs[idx[5]]);
                    LaunchMeshBurstParticle(p, speed);
                    p = NextMeshBurstParticle(group, p, ++count);
                    idx += 6;
                }
                for (i = 0; i < (s32) quadCount; i++) {
                    CopyMeshBurstSkinCorner(&p->corners[0], &verts[idx[0]]);
                    CopyMeshBurstUV(&p->corners[0], uvs[idx[1]]);
                    CopyMeshBurstSkinCorner(&p->corners[1], &verts[idx[2]]);
                    CopyMeshBurstUV(&p->corners[1], uvs[idx[3]]);
                    CopyMeshBurstSkinCorner(&p->corners[2], &verts[idx[6]]);
                    CopyMeshBurstUV(&p->corners[2], uvs[idx[7]]);
                    LaunchMeshBurstParticle(p, speed);
                    p = NextMeshBurstParticle(group, p, ++count);
                    CopyMeshBurstSkinCorner(&p->corners[0], &verts[idx[2]]);
                    CopyMeshBurstUV(&p->corners[0], uvs[idx[3]]);
                    CopyMeshBurstSkinCorner(&p->corners[1], &verts[idx[4]]);
                    CopyMeshBurstUV(&p->corners[1], uvs[idx[5]]);
                    CopyMeshBurstSkinCorner(&p->corners[2], &verts[idx[6]]);
                    CopyMeshBurstUV(&p->corners[2], uvs[idx[7]]);
                    LaunchMeshBurstParticle(p, speed);
                    p = NextMeshBurstParticle(group, p, ++count);
                    idx += 8;
                }
            } else {
                /* No texture coordinates. */
                u16 *stream = (u16 *) afterVerts;
                u16 triangleCount = stream[0];
                u16 quadCount = stream[1];
                u16 *idx = stream + 2;

                for (i = 0; i < (s32) triangleCount; i++) {
                    CopyMeshBurstSkinCorner(&p->corners[0], &verts[idx[0]]);
                    CopyMeshBurstSkinCorner(&p->corners[1], &verts[idx[1]]);
                    CopyMeshBurstSkinCorner(&p->corners[2], &verts[idx[2]]);
                    ClearMeshBurstUVs(p);
                    LaunchMeshBurstParticle(p, speed);
                    p = NextMeshBurstParticle(group, p, ++count);
                    idx += 3;
                }
                for (i = 0; i < (s32) quadCount; i++) {
                    CopyMeshBurstSkinCorner(&p->corners[0], &verts[idx[0]]);
                    CopyMeshBurstSkinCorner(&p->corners[1], &verts[idx[1]]);
                    CopyMeshBurstSkinCorner(&p->corners[2], &verts[idx[3]]);
                    ClearMeshBurstUVs(p);
                    LaunchMeshBurstParticle(p, speed);
                    p = NextMeshBurstParticle(group, p, ++count);
                    CopyMeshBurstSkinCorner(&p->corners[0], &verts[idx[1]]);
                    CopyMeshBurstSkinCorner(&p->corners[1], &verts[idx[2]]);
                    CopyMeshBurstSkinCorner(&p->corners[2], &verts[idx[3]]);
                    ClearMeshBurstUVs(p);
                    LaunchMeshBurstParticle(p, speed);
                    p = NextMeshBurstParticle(group, p, ++count);
                    idx += 4;
                }
            }
        } else {
            /* Texture coordinates in the vertices. */
            ShapeVertex *verts = prim->vertices;
            u16 *stream = (u16 *) (verts + prim->vertexCount);
            u16 triangleCount = stream[0];
            u16 quadCount = stream[1];
            u16 *idx = stream + 2;

            for (i = 0; i < (s32) triangleCount; i++) {
                CopyMeshBurstCorner(&p->corners[0], &verts[idx[0]]);
                CopyMeshBurstCorner(&p->corners[1], &verts[idx[1]]);
                CopyMeshBurstCorner(&p->corners[2], &verts[idx[2]]);
                LaunchMeshBurstParticle(p, speed);
                p = NextMeshBurstParticle(group, p, ++count);
                idx += 3;
            }
            for (i = 0; i < (s32) quadCount; i++) {
                CopyMeshBurstCorner(&p->corners[0], &verts[idx[0]]);
                CopyMeshBurstCorner(&p->corners[1], &verts[idx[1]]);
                CopyMeshBurstCorner(&p->corners[2], &verts[idx[3]]);
                LaunchMeshBurstParticle(p, speed);
                p = NextMeshBurstParticle(group, p, ++count);
                CopyMeshBurstCorner(&p->corners[0], &verts[idx[1]]);
                CopyMeshBurstCorner(&p->corners[1], &verts[idx[2]]);
                CopyMeshBurstCorner(&p->corners[2], &verts[idx[3]]);
                LaunchMeshBurstParticle(p, speed);
                p = NextMeshBurstParticle(group, p, ++count);
                idx += 4;
            }
        }
        group->count = count > 64 ? 64 : count;
        groupsLeft--;
        group++;
        prim = (ShapePrimitive *) ((u8 *) prim + prim->size);
    } while ((s32) groupsLeft != 0);
    return burst;
}
