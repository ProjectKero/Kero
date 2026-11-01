#include <dolphin/types.h>
#include <stddef.h>
#include "game/Actor.h"
#include "game/GameState.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/ParticleTask.h"
#include "game/ParticleTasks.h"
#include "game/PsVec.h"
#include "game/TrigPoly.h"
#include "game/DirtClod.h"
#include "game/FrogTeleporter.h"
#include "game/ParticleEffectPresets.h"
#include "dolphin/mtx.h"
#include "game/LevelEffectActors.h"
#include "game/Scene.h"
#include "game/ActorPool.h"
#include "game/DepthSortedDrawList.h"
#include "game/ActorTrails.h"

/* The tick every preset emitter shares: it steps the live particles, works
 * out how many start this frame from emitRate and the unspent fraction in
 * emitAccum and, for each free slot it starts, places the particle at a
 * random point of the way the emitter moved since the last tick and lets
 * `preset` fill in the rest. Each tick below runs it with its own preset. */
static inline s32 TickPresetEmitter(ParticleTask *task, f32 dt, void (*preset)(void **, TaskParticle *)) {
    s32 spawn;
    s32 i;
    f32 owed;
    TaskParticle *p;
    Vec emitVel;

    task->liveCount = StepParticleTask(task, dt);
    owed = task->emitRate * dt + task->emitAccum;
    spawn = owed;
    if (task->bounds != NULL) {
        task->pos = task->bounds->pos;
    }
    if (!(task->flags & PARTICLE_TASK_PAUSED)) {
        task->emitAccum = owed - spawn;
        SubVec(&emitVel, &task->pos, &task->prevPos);
        ScaleVec(&emitVel, &emitVel, 1.0f / dt);
    } else {
        task->emitAccum = owed;
        spawn = 0;
    }

    p = task->particles;
    for (i = 0; spawn > 0 && i < task->count; i++, p++) {
        if (p->age >= 0.0f) {
            continue;
        }
        p->age = 0.0f;
        ScaleAddVec(&p->pos, &emitVel, dt * MTRandomFloat(), &task->prevPos);
        p->prevPos = task->pos;
        p->pos = task->pos;
        if (preset != NULL) {
            preset((void **) &task->bounds, p);
        }
        spawn--;
        task->liveCount++;
    }

    task->prevPos = task->pos;
    return 0;
}

/* The effect setup ConfigureInwardHalfScatterEffect and ConfigureOutwardScatterEffect share. */
static inline void FillScatterEffect(void *task) {
    ParticleTask *base = task;
    f32 t2, t1, t0;

    base->vertexArray = 0;
    t0 = 512.0f;
    base->kind = 0xd;
    t1 = 1.0f;
    base->emitRate = 0;
    t2 = 0.0f;
    base->emitAccum = t0;
    base->speed = t1;
    base->speedSpread = t2;
}

/* The effect setup both ConfigureDirtClodDustEffect and ConfigureUnusedDirtClodDustEffect perform. */
static inline void FillDirtClodDustEffect(void *task) {
    ParticleTask *base = task;
    f32 t2, t1, t0;

    base->vertexArray = 0;
    t0 = 128.0f;
    base->kind = 0xd;
    t1 = 1.0f;
    base->emitRate = 0;
    t2 = 0.0f;
    base->emitAccum = t0;
    base->speed = t1;
    base->speedSpread = t2;
}

/* The effect setup both ConfigureTexturedDirtClodDustEffect and ConfigureUnusedTexturedDirtClodDustEffect perform. */
static inline void FillTexturedDirtClodDustEffect(void *task) {
    ParticleTask *base = task;
    f32 t2, t1, t0;

    base->vertexArray = 0;
    t0 = 32.0f;
    base->kind = 0x11;
    t1 = 1.0f;
    base->emitRate = 0;
    t2 = 0.0f;
    base->emitAccum = t0;
    base->speed = t1;
    base->speedSpread = t2;
}

/**
 * @note Address: 0x8008A7D0
 * @note Size: 0x70
 * @note Match: 100%
 *
 * Effect actor `idx`, made on first use: a type-5 particle node with no
 * items yet.
 */
Actor *GetLevelEffectActor(s32 idx) {
    Actor *actor = g_levelData->effectActors[idx];

    if (actor == NULL) {
        actor = AllocActorSlot(g_scene->actorPool);
        g_levelData->effectActors[idx] = actor;
        actor->type = ACTOR_TYPE_PARTICLE;
        actor->particleTasks[3] = NULL;
        actor->particleTasks[2] = NULL;
        actor->particleTasks[1] = NULL;
        actor->particleTasks[0] = NULL;
    }
    return actor;
}

/**
 * @note Address: 0x8008A758
 * @note Size: 0x78
 * @note Match: 100%
 *
 * Ticks the trail pools of each enabled effect actor.
 */
void TickLevelEffectActorTrails(LevelData *level, Scene *scene) {
    s32 i;

    for (i = 0; i < 4; i++) {
        Actor *actor = g_levelData->effectActors[i];
        if (actor != NULL && (actor->flags & ACTOR_FLAG_DISABLED) == 0) {
            TickActorTrailPools(scene, actor);
        }
    }
}

/**
 * @note Address: 0x8008A620
 * @note Size: 0x138
 * @note Match: 100%
 *
 * Draws the particle items of each effect actor that is not hidden (flag
 * 0x40) through the particle item draw table.
 */
void DrawLevelEffectActors(LevelData *level, Scene *scene) {
    s32 i;
    Actor *actor;
    ParticleTask *item;

    for (i = 0; i < 4; i++) {
        actor = g_levelData->effectActors[i];
        if (actor != NULL && (actor->flags & ACTOR_FLAG_HIDDEN) == 0) {
            item = actor->particleTasks[0];
            if (item != NULL) {
                g_particleItemDrawFns[item->kind](scene->activeView, actor, item);
            }
            item = actor->particleTasks[1];
            if (item != NULL) {
                g_particleItemDrawFns[item->kind](scene->activeView, actor, item);
            }
            item = actor->particleTasks[2];
            if (item != NULL) {
                g_particleItemDrawFns[item->kind](scene->activeView, actor, item);
            }
            item = actor->particleTasks[3];
            if (item != NULL) {
                g_particleItemDrawFns[item->kind](scene->activeView, actor, item);
            }
        }
    }
}

/* The level's four effect actors (LevelData.effectActors): particle nodes
 * that event scripts make on first use with GetLevelEffectActor. The level
 * states tick their trails, draw their items and release them at exit. The
 * level and scene parameters are never read; each function reads the
 * globals again. */

/**
 * @note Address: 0x8008A5BC
 * @note Size: 0x64
 * @note Match: 100%
 *
 * Gives each effect actor back to the scene's actor pool.
 */
void ReleaseLevelEffectActors(LevelData *level, Scene *scene) {
    s32 i;

    for (i = 0; i < 4; i++) {
        Actor *actor = g_levelData->effectActors[i];

        if (actor != NULL) {
            ReleaseActor(g_scene->actorPool, actor);
        }
    }
}

/**
 * @note Address: 0x8008A4F8
 * @note Size: 0xC4
 * @note Match: 100%
 *
 * Fills an effect preset record with fixed values (+0x4 to +0x6C, in the
 * words below) and a random heading scaled by 2.0f: +0x28 is
 * twice the cosine and +0x30 twice the sine of a random angle, +0x2C zero.
 */
void InitSmushySmokePreset(void **owner, TaskParticle *record) {
    f32 cosine;
    f32 sine;

    record->lifetime = 3.5f;
    record->size = 0.5f;
    record->sizeRate = 0.42857146f;
    record->color[0] = 0.7f;
    record->colorStep[0] = 0.085714296f;
    record->color[1] = 0.7f;
    record->colorStep[1] = 0.085714296f;
    record->color[2] = 0.7f;
    record->colorStep[2] = 0.085714296f;
    record->color[3] = 0.6f;
    record->colorStep[3] = -0.17142859f;
    record->gravityScale = 0.0f;
    record->gravityRate = -0.0057142857f;
    record->roll = 0.0f;
    record->rollRate = 0.0f;
    SinCosPoly(&sine, &cosine, 6.2831855f * MTRandomFloat());
    record->velocity.x = 2.0f * cosine;
    record->velocity.y = 0.0f;
    record->velocity.z = 2.0f * sine;
}

/**
 * @note Address: 0x8008A4CC
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Preset-init: id=0xd (+0xa, u16), +0x34=0x1e (s32), +0x48=5.0f,
 * +0x3c=2.0f, +0x40=-0.5571429f.
 */
void ConfigureSmushySmokeEffect(void *task) {
    ParticleTask *base = task;

    base->vertexArray = 0xd;
    base->emitRate = 0x1e;
    base->emitAccum = 5.0f;
    base->speed = 2.0f;
    base->speedSpread = -0.5571429f;
}

/**
 * @note Address: 0x8008A218
 * @note Size: 0x2B4
 * @note Match: 100%
 *
 * The tick of the effect task whose particles InitSmushySmokePreset sets up.
 */
s32 TickSmushySmokePreset(void *task, f32 dt) {
    return TickPresetEmitter(task, dt, InitSmushySmokePreset);
}

/**
 * @note Address: 0x8008A15C
 * @note Size: 0xBC
 * @note Match: 100%
 *
 * Fills an effect preset record with fixed values (+0x4 to +0x68, in the
 * words below) and a random heading: +0x28 is the cosine and +0x30 the sine
 * of a random angle, +0x2C zero.
 *
 * `owner` is not read; the record is the second argument.
 */
void InitSmushyFlashPreset(void **owner, TaskParticle *record) {
    f32 cosine;
    f32 sine;

    record->lifetime = 0.5f;
    record->size = 1.0f;
    record->sizeRate = 2.0f;
    record->color[0] = 1.0f;
    record->colorStep[0] = -0.39999998f;
    record->color[1] = 1.0f;
    record->colorStep[1] = -0.39999998f;
    record->color[2] = 0.6f;
    record->colorStep[2] = -0.8000001f;
    record->color[3] = 0.5f;
    record->colorStep[3] = -1.0f;
    record->gravityScale = 0.1f;
    record->gravityRate = -0.4f;
    record->roll = 0.0f;
    record->rollRate = 0.0f;
    SinCosPoly(&sine, &cosine, 6.2831855f * MTRandomFloat());
    record->velocity.x = cosine;
    record->velocity.y = 0.0f;
    record->velocity.z = sine;
}

/**
 * @note Address: 0x8008A130
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Preset-init: id=0xd (+0xa, u16), +0x34=0x3c (s32), +0x48=5.0f,
 * +0x3c=1.0f, +0x40=-0.28285715f.
 */
void ConfigureSmushyFlashEffect(void *task) {
    ParticleTask *base = task;

    base->vertexArray = 0xd;
    base->emitRate = 0x3c;
    base->emitAccum = 5.0f;
    base->speed = 1.0f;
    base->speedSpread = -0.28285715f;
}

/**
 * @note Address: 0x80089E84
 * @note Size: 0x2AC
 * @note Match: 100%
 *
 * The tick of the effect task whose particles InitSmushyFlashPreset sets up.
 */
s32 TickSmushyFlashPreset(void *task, f32 dt) {
    return TickPresetEmitter(task, dt, InitSmushyFlashPreset);
}

/**
 * @note Address: 0x80089D24
 * @note Size: 0x160
 * @note Match: 100%
 *
 * Another member of the InitOutwardScatterPreset / InitInwardScatterPreset family of scatter effect
 * presets: fixed values (+0x4 to +0xC), a random spin (+0x60 to +0x6C), a
 * random scatter moving the position fields +0x1C and +0x24 (and dropping
 * +0x20 by 5) and a velocity +0x28, +0x30 opposite to the scatter direction.
 * The owner's effect then adds the record (AddPerpendicularXZ, then SetSplashParticleFade
 * with scale 0.5).
 */
void InitInwardHalfScatterPreset(void **owner, TaskParticle *record) {
    f32 cosine;
    f32 sine;
    f32 scatter;
    f32 spinA;
    f32 spinB;
    void **effect;

    record->lifetime = 2.0f;
    record->size = 0.008f;
    record->sizeRate = 0.0f;
    spinA = -0.3f - 0.7f * MTRandomFloat();
    spinB = 3.0f * MTRandomFloat() + 2.0f;
    record->gravityScale = spinA;
    record->gravityRate = 0.5f * (spinB - spinA);
    record->roll = 6.2831855f * MTRandomFloat();
    record->rollRate = 0.4f * (MTRandomFloat() - 0.5f);
    scatter = 0.15f * MTRandomFloat() + 0.3f;
    SinCosPoly(&sine, &cosine, 6.2831855f * MTRandomFloat());
    record->pos.x = cosine * scatter + record->pos.x;
    record->pos.y -= 5.0f;
    record->pos.z = sine * scatter + record->pos.z;
    record->velocity.x = 0.3f * -cosine;
    record->velocity.y = 0.0f;
    record->velocity.z = 0.3f * -sine;
    effect = *owner;
    AddPerpendicularXZ(*effect, &record->pos, &record->velocity);
    SetSplashParticleFade(*effect, record, 0.5f);
}

/**
 * @note Address: 0x80089CF4
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Sets up an effect task like ConfigureOutwardScatterEffect: kind 0xD, no
 * vertex array, emitRate 0, emitAccum 512.0f, speed 1.0f, no speed spread.
 */
void ConfigureInwardHalfScatterEffect(void *task) {
    FillScatterEffect(task);
}

/**
 * @note Address: 0x800899C8
 * @note Size: 0x32C
 * @note Match: 100%
 *
 * The tick of the effect task whose particles InitInwardHalfScatterPreset sets up.
 */
s32 TickInwardHalfScatterPreset(void *task, f32 dt) {
    return TickPresetEmitter(task, dt, InitInwardHalfScatterPreset);
}

/**
 * @note Address: 0x80089870
 * @note Size: 0x158
 * @note Match: 100%
 *
 * Sibling of InitUnusedDirtClodDustPreset: fills an effect preset record with fixed
 * values (+0x4 to +0xC), a random spin (+0x60 to +0x6C) and a random
 * scatter that moves the position fields +0x1C and +0x24 (and drops +0x20 by
 * 5) and sets the velocity +0x28, +0x30 to the direction scaled by 0.4. The
 * owner's effect then adds the record (AddPerpendicularXZ with the position and
 * velocity, SetSplashParticleFade with scale 0.5).
 */
void InitOutwardScatterPreset(void **owner, TaskParticle *record) {
    f32 cosine;
    f32 sine;
    f32 scatter;
    f32 spinA;
    f32 spinB;
    void **effect;

    record->lifetime = 2.0f;
    record->size = 0.01f;
    record->sizeRate = 0.0f;
    spinA = -0.8f - 0.7f * MTRandomFloat();
    spinB = 4.0f * MTRandomFloat() + 3.0f;
    record->gravityScale = spinA;
    record->gravityRate = 0.5f * (spinB - spinA);
    record->roll = 6.2831855f * MTRandomFloat();
    record->rollRate = 0.4f * (MTRandomFloat() - 0.5f);
    scatter = 0.3f * MTRandomFloat() + 0.2f;
    SinCosPoly(&sine, &cosine, 6.2831855f * MTRandomFloat());
    record->pos.x = cosine * scatter + record->pos.x;
    record->pos.y -= 5.0f;
    record->pos.z = sine * scatter + record->pos.z;
    record->velocity.x = 0.4f * cosine;
    record->velocity.y = 0.0f;
    record->velocity.z = 0.4f * sine;
    effect = *owner;
    AddPerpendicularXZ(*effect, &record->pos, &record->velocity);
    SetSplashParticleFade(*effect, record, 0.5f);
}

/**
 * @note Address: 0x80089840
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Sets up an effect task: kind 0xD, no vertex array, emitRate 0, emitAccum
 * 512.0f, speed 1.0f, no speed spread.
 *
 * Identical to ConfigureInwardHalfScatterEffect; the game keeps the copies as separate functions.
 */
void ConfigureOutwardScatterEffect(void *task) {
    FillScatterEffect(task);
}

/**
 * @note Address: 0x8008951C
 * @note Size: 0x324
 * @note Match: 100%
 *
 * The tick of the effect task whose particles InitOutwardScatterPreset sets up.
 */
s32 TickOutwardScatterPreset(void *task, f32 dt) {
    return TickPresetEmitter(task, dt, InitOutwardScatterPreset);
}

/**
 * @note Address: 0x800893C0
 * @note Size: 0x15C
 * @note Match: 100%
 *
 * Sibling of InitOutwardScatterPreset: fills an effect preset record with fixed values
 * (+0x4 to +0xC), a random spin (+0x60 to +0x6C) and a random scatter that
 * moves the position fields +0x1C and +0x24 (and drops +0x20 by 5), but
 * sets the velocity +0x28, +0x30 to the opposite direction. The owner's
 * effect then adds the record (AddPerpendicularXZ with the position and velocity,
 * SetSplashParticleFade with scale 1).
 */
void InitInwardScatterPreset(void **owner, TaskParticle *record) {
    f32 cosine;
    f32 sine;
    f32 scatter;
    f32 spinA;
    f32 spinB;
    void **effect;
    f32 spinScale = 1.0f;

    record->lifetime = 1.0f;
    record->size = 0.01f;
    record->sizeRate = 0.0f;
    spinA = -0.1f - 0.1f * MTRandomFloat();
    spinB = 0.2f * MTRandomFloat() + 0.2f;
    record->gravityScale = spinA;
    record->gravityRate = spinScale * (spinB - spinA);
    record->roll = 6.2831855f * MTRandomFloat();
    record->rollRate = 0.4f * (MTRandomFloat() - 0.5f);
    scatter = 0.1f * MTRandomFloat() + 0.2f;
    SinCosPoly(&sine, &cosine, 6.2831855f * MTRandomFloat());
    record->pos.x = cosine * scatter + record->pos.x;
    record->pos.y -= 5.0f;
    record->pos.z = sine * scatter + record->pos.z;
    record->velocity.x = 0.3f * -cosine;
    record->velocity.y = 0.0f;
    record->velocity.z = 0.3f * -sine;
    effect = *owner;
    AddPerpendicularXZ(*effect, &record->pos, &record->velocity);
    SetSplashParticleFade(*effect, record, 1.0f);
}

/**
 * @note Address: 0x80089390
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Sets up an effect task: kind 0xD, no vertex array, emitRate 0x12C,
 * emitAccum 0.0f, speed 1.0f, no speed spread.
 */
void ConfigureInwardScatterEffect(void *task) {
    ParticleTask *base = task;
    f32 t2, t1, t0;

    base->vertexArray = 0;
    t0 = 0.0f;
    base->kind = 0xd;
    t1 = 1.0f;
    base->emitRate = 0x12c;
    t2 = 0.0f;
    base->emitAccum = t0;
    base->speed = t1;
    base->speedSpread = t2;
}

/**
 * @note Address: 0x80089068
 * @note Size: 0x328
 * @note Match: 100%
 *
 * The tick of the effect task whose particles InitInwardScatterPreset sets up.
 */
s32 TickInwardScatterPreset(void *task, f32 dt) {
    return TickPresetEmitter(task, dt, InitInwardScatterPreset);
}

/**
 * @note Address: 0x80088F08
 * @note Size: 0x160
 * @note Match: 100%
 *
 * Fills an effect preset record with a random size (+0x4, +0x8), an
 * identity-like block of constants (+0x40 to +0x5C), a random spin (+0x60
 * to +0x6C) and a velocity (+0x28, +0x30): the ground-plane vector from
 * the owner's actor to the level's player (level data +0x294), turned by a
 * random small angle and scaled by a random amount.
 */
void InitPlayerChasePreset(void **owner, TaskParticle *record) {
    f32 cosine;
    f32 sine;
    f32 speed;
    f32 spin;
    f32 reach;
    f32 dx;
    f32 dz;
    f32 turnedX;
    f32 turnedZ;
    Actor *target;
    Actor *player;
    void **effect;
    Actor *levelPlayer;

    record->lifetime = 0.7f;
    record->size = 0.07f * MTRandomFloat() + 0.02f;
    record->sizeRate = 0.0f;
    record->color[0] = 1.0f;
    record->colorStep[0] = 0.0f;
    record->color[1] = 1.0f;
    record->colorStep[1] = 0.0f;
    record->color[2] = 1.0f;
    record->colorStep[2] = 0.0f;
    record->color[3] = 1.0f;
    record->colorStep[3] = 0.0f;
    levelPlayer = g_levelData->player;
    effect = *owner;
    /* Artificial: dead test, kept for register allocation. */
    if (effect && effect && effect) {
    }
    target = *effect;
    player = levelPlayer;
    spin = 1.3f * (MTRandomFloat() - 0.5f);
    reach = 0.3f + 2.2f * MTRandomFloat();
    record->gravityScale = spin;
    record->gravityRate = (reach - spin) * 1.4285715f;
    record->roll = 0.0f;
    record->rollRate = 0.0f;
    speed = 3.0f * MTRandomFloat() + 0.5f;
    SinCosPoly(&sine, &cosine, MTRandomFloat() - 0.5f);
    reach = player->pos.x - target->pos.x;
    dz = player->pos.z - target->pos.z;
    dx = reach;
    turnedX = cosine * dx - sine * dz;
    turnedZ = sine * dx + cosine * dz;
    record->velocity.x = -turnedX * speed;
    record->velocity.y = 0.0f;
    record->velocity.z = -turnedZ * speed;
}

/**
 * @note Address: 0x80088ED8
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Sets up an effect task: kind 0xE, no vertex array, emitRate 0x82,
 * emitAccum 0.0f, speed 1.0f, no speed spread.
 */
void ConfigurePlayerChaseEffect(void *task) {
    ParticleTask *base = task;
    f32 t2, t1, t0;

    base->vertexArray = 0;
    t0 = 0.0f;
    base->kind = 0xe;
    t1 = 1.0f;
    base->emitRate = 0x82;
    t2 = 0.0f;
    base->emitAccum = t0;
    base->speed = t1;
    base->speedSpread = t2;
}

/**
 * @note Address: 0x80088C90
 * @note Size: 0x248
 * @note Match: 100%
 *
 * The tick of the effect task whose particles InitPlayerChasePreset sets up. It puts
 * the emitter's node on the level's player first.
 */
s32 TickPlayerChasePreset(void *task, f32 dt) {
    ((ParticleTask *) task)->bounds->pos = (g_levelData->player)->pos;
    return TickPresetEmitter(task, dt, InitPlayerChasePreset);
}

/**
 * @note Address: 0x80088B64
 * @note Size: 0x12C
 * @note Match: 100%
 *
 * Fills an effect preset record with fixed values (+0x4 to +0xC), a random
 * spin (+0x60 to +0x6C) and a random scatter: a direction at a random angle
 * and distance moves the position fields +0x1C and +0x24, and the same
 * direction scaled by 0.8 becomes the velocity +0x28, +0x30. The owner's
 * effect then adds the record (AddPerpendicularXZ3C with the position and velocity,
 * SetDirtClodDustColor with scale 1). A second copy of InitUnusedDirtClodDustPreset,
 * for another effect's preset table.
 */
void InitDirtClodDustPreset(void **owner, TaskParticle *record) {
    f32 cosine;
    f32 sine;
    f32 scatter;
    f32 spin;
    void *effect;

    record->lifetime = 1.0f;
    record->size = 0.15f;
    record->sizeRate = 0.0f;
    spin = 0.2f * MTRandomFloat();
    MTRandomFloat();
    record->gravityScale = spin;
    record->gravityRate = 0.0f;
    record->roll = 6.2831855f * MTRandomFloat();
    record->rollRate = 0.4f * (MTRandomFloat() - 0.5f);
    scatter = 0.8f * MTRandomFloat();
    SinCosPoly(&sine, &cosine, 6.2831855f * MTRandomFloat());
    record->pos.x = cosine * scatter + record->pos.x;
    record->pos.z = sine * scatter + record->pos.z;
    record->velocity.x = 0.8f * cosine;
    record->velocity.y = 0.0f;
    record->velocity.z = 0.8f * sine;
    effect = *owner;
    AddPerpendicularXZ3C(*(void **) effect, &record->pos, &record->velocity);
    SetDirtClodDustColor(*(void **) effect, record, 1.0f);
}

/**
 * @note Address: 0x80088B34
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Sets up an effect task like ConfigureUnusedDirtClodDustEffect: kind 0xD,
 * no vertex array, emitRate 0, emitAccum 128.0f, speed 1.0f, no speed spread.
 */
void ConfigureDirtClodDustEffect(void *task) {
    FillDirtClodDustEffect(task);
}

/**
 * @note Address: 0x80088B04
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Sets up an effect task like ConfigureUnusedTexturedDirtClodDustEffect:
 * kind 0x11, no vertex array, emitRate 0, emitAccum 32.0f, speed 1.0f, no
 * speed spread.
 */
void ConfigureTexturedDirtClodDustEffect(void *task) {
    FillTexturedDirtClodDustEffect(task);
}

/**
 * @note Address: 0x8008880C
 * @note Size: 0x2F8
 * @note Match: 100%
 *
 * The tick of the effect task whose particles InitDirtClodDustPreset sets up.
 */
s32 TickDirtClodDustPreset(void *task, f32 dt) {
    return TickPresetEmitter(task, dt, InitDirtClodDustPreset);
}

/**
 * @note Address: 0x800886E0
 * @note Size: 0x12C
 * @note Match: 100%
 *
 * Fills an effect preset record with fixed values (+0x4 to +0xC), a random
 * spin (+0x60 to +0x6C) and a random scatter: a direction at a random angle
 * and distance moves the position fields +0x1C and +0x24, and the same
 * direction scaled by 0.8 becomes the velocity +0x28, +0x30. The owner's
 * effect then adds the record (AddPerpendicularXZ3C with the position and velocity,
 * SetDirtClodDustColor with scale 1).
 *
 * Identical to InitDirtClodDustPreset; the game keeps the copies as separate functions.
 */
void InitUnusedDirtClodDustPreset(void **owner, TaskParticle *record) {
    f32 cosine;
    f32 sine;
    f32 scatter;
    f32 spin;
    void *effect;

    record->lifetime = 1.0f;
    record->size = 0.15f;
    record->sizeRate = 0.0f;
    spin = 0.2f * MTRandomFloat();
    MTRandomFloat();
    record->gravityScale = spin;
    record->gravityRate = 0.0f;
    record->roll = 6.2831855f * MTRandomFloat();
    record->rollRate = 0.4f * (MTRandomFloat() - 0.5f);
    scatter = 0.8f * MTRandomFloat();
    SinCosPoly(&sine, &cosine, 6.2831855f * MTRandomFloat());
    record->pos.x = cosine * scatter + record->pos.x;
    record->pos.z = sine * scatter + record->pos.z;
    record->velocity.x = 0.8f * cosine;
    record->velocity.y = 0.0f;
    record->velocity.z = 0.8f * sine;
    effect = *owner;
    AddPerpendicularXZ3C(*(void **) effect, &record->pos, &record->velocity);
    SetDirtClodDustColor(*(void **) effect, record, 1.0f);
}

/**
 * @note Address: 0x800886B0
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Sets up an effect task: kind 0xD, no vertex array, emitRate 0, emitAccum
 * 128.0f, speed 1.0f, no speed spread.
 *
 * Identical to ConfigureDirtClodDustEffect; the game keeps the copies as separate functions.
 */
void ConfigureUnusedDirtClodDustEffect(void *task) {
    FillDirtClodDustEffect(task);
}

/**
 * @note Address: 0x80088680
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Sets up an effect task: kind 0x11, no vertex array, emitRate 0, emitAccum
 * 32.0f, speed 1.0f, no speed spread.
 *
 * Identical to ConfigureTexturedDirtClodDustEffect; the game keeps the copies as separate functions.
 */
void ConfigureUnusedTexturedDirtClodDustEffect(void *task) {
    FillTexturedDirtClodDustEffect(task);
}

/**
 * @note Address: 0x80088388
 * @note Size: 0x2F8
 * @note Match: 100%
 *
 * The tick of the effect task whose particles InitUnusedDirtClodDustPreset sets up.
 */
s32 TickUnusedDirtClodDustPreset(void *task, f32 dt) {
    return TickPresetEmitter(task, dt, InitUnusedDirtClodDustPreset);
}
