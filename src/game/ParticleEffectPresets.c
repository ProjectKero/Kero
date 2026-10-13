#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/ParticleTask.h"
#include "game/ParticleTasks.h"
#include "game/PsVec.h"
#include "game/SharedConstants.h"
#include "game/BlizzardMonster.h"
#include "game/TrigPoly.h"
#include "game/DirtClod.h"
#include "game/FrogTeleporter.h"
#include "game/ParticleEffectPresets.h"

/* The tick every preset emitter shares: it steps the live particles, works
 * out how many start this frame from emitRate and the unspent fraction in
 * emitAccum and, for each free slot it starts, places the particle at a
 * random point of the way the emitter moved since the last tick and lets
 * `preset` fill in the rest. Each tick below inlines it with its own preset. */
static inline s32 TickPresetEmitter(ParticleTask *task, f32 dt, void (*preset)(void **, TaskParticle *)) {
    s32 spawn;
    s32 i;
    f32 owed;
    TaskParticle *p;
    Vec emitVel;

    task->liveCount = StepParticleTask(task, dt);
    owed = (f32) task->emitRate * dt + task->emitAccum;
    spawn = (s32) owed;
    if (task->bounds != NULL) {
        task->pos = task->bounds->pos;
    }
    if (!(task->flags & PARTICLE_TASK_PAUSED)) {
        task->emitAccum = owed - (f32) spawn;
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

/**
 * @note Address: 0x8008A4F8
 * @note Size: 0xC4
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 12 (rawdiff)
 *
 * Fills an effect preset record with fixed values (+0x4 to +0x6C, in the
 * words below) and a random heading scaled by 2.0f: +0x28 is
 * twice the cosine and +0x30 twice the sine of a random angle, +0x2C zero.
 */
void InitRandomHeadingPresetB(void **owner, TaskParticle *record) {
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
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 3 (rawdiff)
 *
 * Preset-init: id=0xd (+0xa, u16), +0x34=0x1e (s32), +0x48=5.0f,
 * +0x3c=2.0f, +0x40=-0.5571429f.
 */
void ConfigureRandomHeadingEffectB(void *arg0) {
    ParticleTask *base = arg0;

    base->vertexArray = 0xd;
    base->emitRate = 0x1e;
    base->emitAccum = 5.0f;
    base->speed = 2.0f;
    base->speedSpread = -0.5571429f;
}

/**
 * @note Address: 0x8008A218
 * @note Size: 0x2B4
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 16 (rawdiff)
 *
 * The tick of the effect task whose particles InitRandomHeadingPresetB sets up.
 */
s32 TickRandomHeadingPresetB(void *task, f32 dt) {
    return TickPresetEmitter(task, dt, InitRandomHeadingPresetB);
}

/**
 * @note Address: 0x8008A15C
 * @note Size: 0xBC
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 12 (rawdiff)
 *
 * Fills an effect preset record with fixed values (+0x4 to +0x68, in the
 * words below) and a random heading: +0x28 is the cosine and +0x30 the sine
 * of a random angle, +0x2C zero.
 *
 * `owner` is not read; the record is the second argument.
 */
void InitRandomHeadingPreset(void **owner, TaskParticle *record) {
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
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 3 (rawdiff)
 *
 * Preset-init: id=0xd (+0xa, u16), +0x34=0x3c (s32), +0x48=5.0f,
 * +0x3c=1.0f, +0x40=-0.28285715f.
 */
void ConfigureRandomHeadingEffect(void *arg0) {
    ParticleTask *base = arg0;

    base->vertexArray = 0xd;
    base->emitRate = 0x3c;
    base->emitAccum = 5.0f;
    base->speed = 1.0f;
    base->speedSpread = -0.28285715f;
}

/**
 * @note Address: 0x80089E84
 * @note Size: 0x2AC
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 16 (rawdiff)
 *
 * The tick of the effect task whose particles InitRandomHeadingPreset sets up.
 */
s32 TickRandomHeadingPreset(void *task, f32 dt) {
    return TickPresetEmitter(task, dt, InitRandomHeadingPreset);
}

/**
 * @note Address: 0x80089D24
 * @note Size: 0x160
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 18 (rawdiff)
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
    effect = (void **) *owner;
    AddPerpendicularXZ(*effect, &record->pos, &record->velocity);
    SetSplashParticleFade(*effect, record, 0.5f);
}

/**
 * @note Address: 0x80089CF4
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 3 (rawdiff)
 *
 * Byte-identical duplicate of ConfigureOutwardScatterEffect - see
 * its own comment for the full field-shape writeup.
 */
void ConfigureInwardHalfScatterEffect(void *a) {
    ParticleTask *base = a;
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

/**
 * @note Address: 0x800899C8
 * @note Size: 0x32C
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 22 (rawdiff)
 *
 * The tick of the effect task whose particles InitInwardHalfScatterPreset sets up.
 */
s32 TickInwardHalfScatterPreset(void *task, f32 dt) {
    return TickPresetEmitter(task, dt, InitInwardHalfScatterPreset);
}

/**
 * @note Address: 0x80089870
 * @note Size: 0x158
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 18 (rawdiff)
 *
 * Sibling of InitScatterPreset: fills an effect preset record with fixed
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
    effect = (void **) *owner;
    AddPerpendicularXZ(*effect, &record->pos, &record->velocity);
    SetSplashParticleFade(*effect, record, 0.5f);
}

/**
 * @note Address: 0x80089840
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 3 (rawdiff)
 *
 * Preset-init, same shape as ConfigureScatterEffect32: id=0xd (+0xc),
 * +0x48=512.0f. The 3 float temps `t2, t1, t0` must
 * stay declared in that reverse order to reproduce retail's real
 * register assignment - do not reorder them.
 */
void ConfigureOutwardScatterEffect(void *a) {
    ParticleTask *base = a;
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

/**
 * @note Address: 0x8008951C
 * @note Size: 0x324
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 22 (rawdiff)
 *
 * The tick of the effect task whose particles InitOutwardScatterPreset sets up.
 */
s32 TickOutwardScatterPreset(void *task, f32 dt) {
    return TickPresetEmitter(task, dt, InitOutwardScatterPreset);
}

/**
 * @note Address: 0x800893C0
 * @note Size: 0x15C
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 17 (rawdiff)
 *
 * Sibling of InitOutwardScatterPreset: fills an effect preset record with fixed values
 * (+0x4 to +0xC), a random spin (+0x60 to +0x6C) and a random scatter that
 * moves the position fields +0x1C and +0x24 (and drops +0x20 by 5), but
 * sets the velocity +0x28, +0x30 to the opposite direction. The owner's
 * effect then adds the record (AddPerpendicularXZ with the position and velocity,
 * SetSplashParticleFade with scale 1). Retail loads 0.2 afresh at each use, hence no
 * common subexpression elimination.
 */
#pragma opt_common_subs off
/**
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 17 (rawdiff)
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
    effect = (void **) *owner;
    AddPerpendicularXZ(*effect, &record->pos, &record->velocity);
    SetSplashParticleFade(*effect, record, 1.0f);
}
#pragma opt_common_subs reset

/**
 * @note Address: 0x80089390
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 2 (rawdiff)
 *
 * Preset-init, same shape as ConfigureScatterEffect32: id=0xd (+0xc),
 * +0x34=0x12c, +0x48=0.0f (reusing the same shared zero
 * constant as +0x40). The 3 float temps `t2, t1, t0` must stay
 * declared in that reverse order to reproduce retail's real register
 * assignment - do not reorder them.
 */
void ConfigureInwardScatterEffect(void *a) {
    ParticleTask *base = a;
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
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 21 (rawdiff)
 *
 * The tick of the effect task whose particles InitInwardScatterPreset sets up.
 */
#pragma opt_common_subs off
/**
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 21 (rawdiff)
 */
s32 TickInwardScatterPreset(void *task, f32 dt) {
    return TickPresetEmitter(task, dt, InitInwardScatterPreset);
}
#pragma opt_common_subs reset

#pragma dont_inline on
/**
 * @note Address: 0x80088F08
 * @note Size: 0x160
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 15 (rawdiff)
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
    effect = (void **) *owner;
    /* An artificial register-allocator perturbation (found with the permuter): it
     * has no meaning, but retail's register assignment for the loads below needs it. */
    if (effect && effect && effect) {
    }
    target = (Actor *) *effect;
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
#pragma dont_inline reset

/**
 * @note Address: 0x80088ED8
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 2 (rawdiff)
 *
 * Preset-init, same shape as ConfigureScatterEffect32: id=0xe (+0xc),
 * +0x34=0x82, +0x48=0.0f (reusing the same shared zero
 * constant as +0x40). The 3 float temps `t2, t1, t0` must stay
 * declared in that reverse order to reproduce retail's real register
 * assignment - do not reorder them.
 */
void ConfigurePlayerChaseEffect(void *a) {
    ParticleTask *base = a;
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
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 4 (rawdiff)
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
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 13 (rawdiff)
 *
 * Fills an effect preset record with fixed values (+0x4 to +0xC), a random
 * spin (+0x60 to +0x6C) and a random scatter: a direction at a random angle
 * and distance moves the position fields +0x1C and +0x24, and the same
 * direction scaled by 0.8 becomes the velocity +0x28, +0x30. The owner's
 * effect then adds the record (AddPerpendicularXZ3C with the position and velocity,
 * SetDirtClodDustColor with scale 1). A second copy of InitScatterPreset, which retail
 * has for another effect's preset table.
 */
void InitScatterPresetCopy(void **owner, TaskParticle *record) {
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
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 3 (rawdiff)
 *
 * Byte-identical duplicate of ConfigureScatterEffect128 - see
 * its own comment for the full field-shape writeup.
 */
void ConfigureScatterEffect128Copy(void *a) {
    ParticleTask *base = a;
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

/**
 * @note Address: 0x80088B04
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 3 (rawdiff)
 *
 * Byte-identical duplicate of ConfigureScatterEffect32 - see
 * its own comment for the full field-shape writeup.
 */
void ConfigureScatterEffect32Copy(void *a) {
    ParticleTask *base = a;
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
 * @note Address: 0x8008880C
 * @note Size: 0x2F8
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 17 (rawdiff)
 *
 * The tick of the effect task whose particles InitScatterPresetCopy sets up.
 */
s32 TickScatterPresetCopy(void *task, f32 dt) {
    return TickPresetEmitter(task, dt, InitScatterPresetCopy);
}

/**
 * @note Address: 0x800886E0
 * @note Size: 0x12C
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 13 (rawdiff)
 *
 * Fills an effect preset record with fixed values (+0x4 to +0xC), a random
 * spin (+0x60 to +0x6C) and a random scatter: a direction at a random angle
 * and distance moves the position fields +0x1C and +0x24, and the same
 * direction scaled by 0.8 becomes the velocity +0x28, +0x30. The owner's
 * effect then adds the record (AddPerpendicularXZ3C with the position and velocity,
 * SetDirtClodDustColor with scale 1).
 */
void InitScatterPreset(void **owner, TaskParticle *record) {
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
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 3 (rawdiff)
 *
 * Preset-init, same shape as ConfigureScatterEffect32 above: id=0xd (+0xc),
 * +0x48=128.0f.
 */
void ConfigureScatterEffect128(void *a) {
    ParticleTask *base = a;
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

/**
 * @note Address: 0x80088680
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 3 (rawdiff)
 *
 * Preset-init: sets +0xa=0, +0xc=0x11 (both u16), +0x34=0 (s32), +0x3c/+0x40
 * to shared constants 1.0f/0.0f, and +0x48 to
 * 32.0f. Real struct/field names unconfirmed. The 3 float
 * temps `t2, t1, t0` must stay declared in that reverse order to reproduce
 * retail's real f2/f1/f0 register assignment - do not reorder them.
 */
void ConfigureScatterEffect32(void *a) {
    ParticleTask *base = a;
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
 * @note Address: 0x80088388
 * @note Size: 0x2F8
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 17 (rawdiff)
 *
 * The tick of the effect task whose particles InitScatterPreset sets up.
 */
s32 TickScatterPreset(void *task, f32 dt) {
    return TickPresetEmitter(task, dt, InitScatterPreset);
}
