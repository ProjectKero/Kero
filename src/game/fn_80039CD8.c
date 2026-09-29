#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/MeshBurstExtraData.h"
#include "game/PoolNodeList.h"
#include "game/fn_80039CD8.h"

extern const f32 kMeshParticleTemplateTimerZero; /* 0.0f */

/* `speed` moved toward 0 by `amount`, keeping its sign, and stopping at 0. */
static inline f32 ApproachZero(f32 speed, f32 amount) {
    f32 result;
    s32 negative;

    if (kMeshParticleTemplateTimerZero == speed) {
        return kMeshParticleTemplateTimerZero;
    }
    if (speed < kMeshParticleTemplateTimerZero) {
        negative = 1;
    } else {
        negative = 0;
    }
    if (negative) {
        speed = -speed;
    }
    if (speed < amount) {
        result = kMeshParticleTemplateTimerZero;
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
 * @note Match: 86.2% (fuzzy)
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
s32 fn_80039CD8(ActorTick *tick, Actor *actor) {
    MeshBurstExtraData *extra = (MeshBurstExtraData *) actor->extraData;
    f32 dt = tick->dt;
    f32 dragStep;
    f32 gravityStep;
    MeshBurstGroup *group;
    MeshBurstParticle *particle;
    u16 groups;
    u16 n;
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
        if (n != 0) do {
            vx = ApproachZero(particle->velocity.x, dragStep);
            vy = ApproachZero(particle->velocity.y, dragStep) - gravityStep;
            vz = ApproachZero(particle->velocity.z, dragStep);
            particle->velocity.x = vx;
            particle->velocity.y = vy;
            particle->velocity.z = vz;
            particle->pointA.x += vx * dt;
            particle->pointA.y += vy * dt;
            particle->pointA.z += vz * dt;
            particle->pointB.x += vx * dt;
            particle->pointB.y += vy * dt;
            particle->pointB.z += vz * dt;
            particle->pointC.x += vx * dt;
            particle->pointC.y += vy * dt;
            particle->pointC.z += vz * dt;
            particle++;
            n--;
        } while (n != 0);
        groups--;
        group = (MeshBurstGroup *) ((u8 *) group + 0x1608);
    }
    return 0;
}
