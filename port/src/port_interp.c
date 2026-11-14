/* Frames between the game's ticks. The game steps its world 30 times a
 * second; when the port shows more frames than that, each one in between is
 * drawn with the cameras, actors and animations moved part of the way from
 * where the last tick left them to where this one does. Nothing the game
 * steps is changed: the blended values are written in only while a frame is
 * drawn, and the tick's own values are put back once it is shown. */
#include <math.h>
#include <string.h>
#include <stdlib.h>

#include "game/Actor.h"
#include "game/ActorPool.h"
#include "game/FrogEffects.h"
#include "game/GlowRings.h"
#include "game/ModelExtraData.h"
#include "game/ParticleEmitter.h"
#include "game/ParticleTaskManager.h"
#include "game/QuadParticleEmitters.h"
#include "game/QuadParticleTask.h"
#include "game/Scene.h"
#include "game/WidgetRecords.h"
#include "kero_port.h"
#include "port.h"

/* Moves longer than these in one tick are cuts and teleports: drawn where
 * they end, not blended. */
#define JUMP_DISTANCE 5.0f
#define CAMERA_TURN_COS 0.5f

typedef struct Quat {
    f32 x, y, z, w;
} Quat;

/* One actor slot as the last tick left it. */
typedef struct ActorTick {
    u8 type;
    BOOL rotated;
    Vec pos;
    Mtx33 rot;
    BOOL animated;
    s32 animIndex;
    u32 animTime;
    Vec rootPos;
} ActorTick;

/* What a blended frame overwrote in one actor slot, and what it wrote. */
typedef struct ActorBlend {
    BOOL active;
    Vec pos;
    Mtx33 rot;
    u32 animTime;
    Vec rootPos;
    Vec blendedPos;
    u32 blendedAnimTime;
} ActorBlend;

static ActorPool *sPool;
static s32 sCapacity;
static ActorTick *sTicks;
static ActorBlend *sBlends;
static SceneCamera sCameraTicks[SCENE_SLOT_COUNT];
static SceneCamera sCameraLive[SCENE_SLOT_COUNT];
static BOOL sCameraBlended[SCENE_SLOT_COUNT];
static Scene *sTickScene;
static f32 sElapsedTick;
static f32 sElapsedLive;
static BOOL sElapsedBlended;
static BOOL sHaveTick;
static BOOL sBlended;
static f32 sAlpha = 1.0f;

static f32 DistanceSq(const Vec *a, const Vec *b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static void BlendVec(Vec *out, const Vec *from, const Vec *to, f32 t) {
    out->x = from->x + (to->x - from->x) * t;
    out->y = from->y + (to->y - from->y) * t;
    out->z = from->z + (to->z - from->z) * t;
}

/* The rotation whose matrix has rows `m` (row-vector convention). */
static Quat QuatFromRows(Mtx33 m) {
    Quat q;
    f32 trace = m[0][0] + m[1][1] + m[2][2];

    if (trace > 0.0f) {
        f32 s = sqrtf(trace + 1.0f) * 2.0f;

        q.w = 0.25f * s;
        q.x = (m[1][2] - m[2][1]) / s;
        q.y = (m[2][0] - m[0][2]) / s;
        q.z = (m[0][1] - m[1][0]) / s;
    } else if (m[0][0] > m[1][1] && m[0][0] > m[2][2]) {
        f32 s = sqrtf(1.0f + m[0][0] - m[1][1] - m[2][2]) * 2.0f;

        q.w = (m[1][2] - m[2][1]) / s;
        q.x = 0.25f * s;
        q.y = (m[1][0] + m[0][1]) / s;
        q.z = (m[2][0] + m[0][2]) / s;
    } else if (m[1][1] > m[2][2]) {
        f32 s = sqrtf(1.0f + m[1][1] - m[0][0] - m[2][2]) * 2.0f;

        q.w = (m[2][0] - m[0][2]) / s;
        q.x = (m[1][0] + m[0][1]) / s;
        q.y = 0.25f * s;
        q.z = (m[2][1] + m[1][2]) / s;
    } else {
        f32 s = sqrtf(1.0f + m[2][2] - m[0][0] - m[1][1]) * 2.0f;

        q.w = (m[0][1] - m[1][0]) / s;
        q.x = (m[2][0] + m[0][2]) / s;
        q.y = (m[2][1] + m[1][2]) / s;
        q.z = 0.25f * s;
    }
    return q;
}

static void RowsFromQuat(Mtx33 m, Quat q) {
    f32 xx = q.x * q.x, yy = q.y * q.y, zz = q.z * q.z;
    f32 xy = q.x * q.y, xz = q.x * q.z, yz = q.y * q.z;
    f32 wx = q.w * q.x, wy = q.w * q.y, wz = q.w * q.z;

    m[0][0] = 1.0f - 2.0f * (yy + zz);
    m[0][1] = 2.0f * (xy + wz);
    m[0][2] = 2.0f * (xz - wy);
    m[1][0] = 2.0f * (xy - wz);
    m[1][1] = 1.0f - 2.0f * (xx + zz);
    m[1][2] = 2.0f * (yz + wx);
    m[2][0] = 2.0f * (xz + wy);
    m[2][1] = 2.0f * (yz - wx);
    m[2][2] = 1.0f - 2.0f * (xx + yy);
}

/* Whether the rows are a rotation: unit length and at right angles, as
 * blending through a quaternion needs. */
static BOOL IsRotation(Mtx33 m) {
    s32 i;

    for (i = 0; i < 3; i++) {
        f32 len = m[i][0] * m[i][0] + m[i][1] * m[i][1] + m[i][2] * m[i][2];

        if (fabsf(len - 1.0f) > 0.01f) {
            return FALSE;
        }
    }
    return fabsf(m[0][0] * m[1][0] + m[0][1] * m[1][1] + m[0][2] * m[1][2]) < 0.01f &&
           fabsf(m[0][0] * m[2][0] + m[0][1] * m[2][1] + m[0][2] * m[2][2]) < 0.01f &&
           fabsf(m[1][0] * m[2][0] + m[1][1] * m[2][1] + m[1][2] * m[2][2]) < 0.01f;
}

/* Blends rotation rows from `from` to `to`, or returns FALSE if they are not
 * both rotations. Turns of more than 90 degrees are left alone. */
static BOOL BlendRows(Mtx33 out, Mtx33 from, Mtx33 to, f32 t) {
    Quat a, b, q;
    f32 dot;
    f32 len;

    if (!IsRotation(from) || !IsRotation(to)) {
        return FALSE;
    }
    a = QuatFromRows(from);
    b = QuatFromRows(to);
    dot = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
    if (dot < 0.0f) {
        b.x = -b.x;
        b.y = -b.y;
        b.z = -b.z;
        b.w = -b.w;
        dot = -dot;
    }
    if (dot < 0.7071f) {
        return FALSE;
    }
    q.x = a.x + (b.x - a.x) * t;
    q.y = a.y + (b.y - a.y) * t;
    q.z = a.z + (b.z - a.z) * t;
    q.w = a.w + (b.w - a.w) * t;
    len = sqrtf(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
    q.x /= len;
    q.y /= len;
    q.z /= len;
    q.w /= len;
    RowsFromQuat(out, q);
    return TRUE;
}

static ModelExtraData *AnimatedModel(Actor *actor) {
    if (actor->type != ACTOR_TYPE_MODEL || actor->extraData == NULL) {
        return NULL;
    }
    return actor->extraData;
}

/* Sizes the per-slot records for the scene's actor pool. */
static BOOL UsePool(ActorPool *pool) {
    if (pool != sPool) {
        sPool = pool;
        sHaveTick = FALSE;
        if (pool != NULL && pool->capacity > sCapacity) {
            sCapacity = pool->capacity;
            sTicks = realloc(sTicks, (size_t) sCapacity * sizeof(*sTicks));
            sBlends = realloc(sBlends, (size_t) sCapacity * sizeof(*sBlends));
            memset(sBlends, 0, (size_t) sCapacity * sizeof(*sBlends));
        }
    }
    return pool != NULL;
}

/* Effects drawn from values their task steps by time: the countdown of the
 * splash and glow rings, and each ripple's age, size and color. Each value
 * is blended while its guard (the countdown, or the ripple's age) moved the
 * way time does over the tick. */
typedef struct ValueTick {
    void *task;
    f32 *value;
    const f32 *guard;
    f32 guardFrom;
    f32 from;
    f32 live;
    f32 blended;
    BOOL countsDown;
    BOOL active;
} ValueTick;

static ValueTick *sValues;
static s32 sValueCount;
static s32 sValueCapacity;

static void RecordValue(void *task, f32 *value, const f32 *guard, BOOL countsDown) {
    ValueTick *tick;

    if (sValueCount == sValueCapacity) {
        sValueCapacity = sValueCapacity != 0 ? sValueCapacity * 2 : 256;
        sValues = realloc(sValues, (size_t) sValueCapacity * sizeof(*sValues));
    }
    tick = &sValues[sValueCount++];
    tick->task = task;
    tick->value = value;
    tick->guard = guard;
    tick->guardFrom = *guard;
    tick->from = *value;
    tick->countsDown = countsDown;
    tick->active = FALSE;
}

static void RecordTaskValues(void *task) {
    ParticleHeader *header = task;

    if (header->tick == TickSplash || header->tick == TickFadeOutCountdown) {
        ParticleEmitter *emitter = task;

        if (emitter->timer > 0.0f) {
            RecordValue(task, &emitter->timer, &emitter->timer, TRUE);
        }
    } else if (header->tick == StepRipplePool) {
        RipplePool *pool = task;
        s32 i;
        s32 c;

        for (i = 0; i < header->count; i++) {
            RippleParticle *p = &pool->particles[i];

            if (p->age < 0.0f) {
                continue;
            }
            RecordValue(task, &p->size, &p->age, FALSE);
            for (c = 0; c < 4; c++) {
                RecordValue(task, &p->color.v[c], &p->age, FALSE);
            }
            /* The age last: it is the others' guard. */
            RecordValue(task, &p->age, &p->age, FALSE);
        }
    }
}

/* Whether `task` is still one of the particle task manager's. */
static BOOL TaskAlive(void *task) {
    ParticleTaskManager *manager = g_particleTaskManager;
    s32 t;

    if (manager == NULL) {
        return FALSE;
    }
    for (t = 0; t < manager->taskCount; t++) {
        if (manager->tasks[t] == task) {
            return TRUE;
        }
    }
    return FALSE;
}

static void BlendValues(f32 t) {
    void *checked = NULL;
    BOOL alive = FALSE;
    s32 i;

    for (i = 0; i < sValueCount; i++) {
        ValueTick *tick = &sValues[i];
        f32 guard;

        if (tick->task != checked) {
            checked = tick->task;
            alive = TaskAlive(checked);
        }
        if (!alive) {
            continue;
        }
        guard = *tick->guard;
        if (tick->countsDown ? !(guard < tick->guardFrom) : !(guard > tick->guardFrom)) {
            continue;
        }
        tick->live = *tick->value;
        tick->blended = tick->from + (tick->live - tick->from) * t;
        tick->active = TRUE;
    }
    /* Written once every guard has been read. */
    for (i = 0; i < sValueCount; i++) {
        if (sValues[i].active) {
            *sValues[i].value = sValues[i].blended;
        }
    }
}

static void RestoreValues(void) {
    s32 i;

    for (i = sValueCount - 1; i >= 0; i--) {
        ValueTick *tick = &sValues[i];

        if (tick->active) {
            tick->active = FALSE;
            if (*tick->value == tick->blended) {
                *tick->value = tick->live;
            }
        }
    }
}

/* Particles. The emitters (ParticleEmitter) and quad emitters
 * (QuadParticleTask) keep each particle's age and position at the same
 * places, so both are blended the same way; the other pools (ribbons,
 * trails, noise and wave pools, and the delayed emitters' value channels)
 * step at the tick. */

/* One task's particles as the last tick left them, at `first` in the
 * arrays below. */
typedef struct ParticleTaskTick {
    void *task;
    s32 first;
    s32 count;
} ParticleTaskTick;

static ParticleTaskTick *sParticleTasks;
static s32 sParticleTaskCount;
static s32 sParticleTaskCapacity;
static f32 *sParticleAges;
static Vec *sParticlePos;
static Vec *sParticleLive;
static u8 *sParticleBlended;
static s32 sParticleCount;
static s32 sParticleCapacity;

/* The particles of `task` and their size, or NULL if its particles are not
 * blended. */
static u8 *TaskParticles(void *task, s32 *stride) {
    ParticleHeader *header = task;

    if (header->stride == sizeof(TaskParticle) && header->tick != UpdateDelayedEmitter) {
        *stride = sizeof(TaskParticle);
        return (u8 *) ((ParticleEmitter *) task)->particles;
    }
    if (header->stride == sizeof(QuadParticle)) {
        *stride = sizeof(QuadParticle);
        return (u8 *) ((QuadParticleTask *) task)->particles;
    }
    return NULL;
}

/* A particle's age and position: the same words in both layouts. */
static TaskParticle *ParticleAt(u8 *particles, s32 stride, s32 i) {
    return (TaskParticle *) (particles + (size_t) stride * i);
}

static void RecordParticles(void) {
    ParticleTaskManager *manager = g_particleTaskManager;
    s32 t;

    sParticleTaskCount = 0;
    sParticleCount = 0;
    sValueCount = 0;
    if (manager == NULL) {
        return;
    }
    for (t = 0; t < manager->taskCount; t++) {
        void *task = manager->tasks[t];
        ParticleTaskTick *record;
        u8 *particles;
        s32 stride;
        s32 count;
        s32 i;

        if (task != NULL) {
            RecordTaskValues(task);
        }
        if (task == NULL || (particles = TaskParticles(task, &stride)) == NULL) {
            continue;
        }
        count = ((ParticleHeader *) task)->count;
        if (sParticleTaskCount == sParticleTaskCapacity) {
            sParticleTaskCapacity = sParticleTaskCapacity != 0 ? sParticleTaskCapacity * 2 : 64;
            sParticleTasks = realloc(sParticleTasks, (size_t) sParticleTaskCapacity * sizeof(*sParticleTasks));
        }
        if (sParticleCount + count > sParticleCapacity) {
            while (sParticleCount + count > sParticleCapacity) {
                sParticleCapacity = sParticleCapacity != 0 ? sParticleCapacity * 2 : 1024;
            }
            sParticleAges = realloc(sParticleAges, (size_t) sParticleCapacity * sizeof(*sParticleAges));
            sParticlePos = realloc(sParticlePos, (size_t) sParticleCapacity * sizeof(*sParticlePos));
            sParticleLive = realloc(sParticleLive, (size_t) sParticleCapacity * sizeof(*sParticleLive));
            sParticleBlended = realloc(sParticleBlended, (size_t) sParticleCapacity);
        }
        record = &sParticleTasks[sParticleTaskCount++];
        record->task = task;
        record->first = sParticleCount;
        record->count = count;
        for (i = 0; i < count; i++) {
            TaskParticle *p = ParticleAt(particles, stride, i);

            sParticleAges[sParticleCount + i] = p->age;
            sParticlePos[sParticleCount + i] = p->pos;
            sParticleBlended[sParticleCount + i] = FALSE;
        }
        sParticleCount += count;
    }
}

/* Whether `task` is still the one recorded in slot `record`. */
static BOOL SameParticleTask(const ParticleTaskTick *record) {
    ParticleTaskManager *manager = g_particleTaskManager;
    s32 t;

    if (manager == NULL) {
        return FALSE;
    }
    for (t = 0; t < manager->taskCount; t++) {
        if (manager->tasks[t] == record->task) {
            return ((ParticleHeader *) record->task)->count == record->count;
        }
    }
    return FALSE;
}

static void BlendParticles(f32 t) {
    s32 r;

    for (r = 0; r < sParticleTaskCount; r++) {
        ParticleTaskTick *record = &sParticleTasks[r];
        u8 *particles;
        s32 stride;
        s32 i;

        if (!SameParticleTask(record) || (particles = TaskParticles(record->task, &stride)) == NULL) {
            record->task = NULL;
            continue;
        }
        for (i = 0; i < record->count; i++) {
            TaskParticle *p = ParticleAt(particles, stride, i);
            s32 k = record->first + i;
            f32 age = sParticleAges[k];

            /* Only a particle that lived through the tick, and moved a
             * believable distance, is blended. */
            if (age < 0.0f || p->age <= age || DistanceSq(&p->pos, &sParticlePos[k]) > JUMP_DISTANCE * JUMP_DISTANCE) {
                continue;
            }
            sParticleLive[k] = p->pos;
            BlendVec(&p->pos, &sParticlePos[k], &sParticleLive[k], t);
            sParticleBlended[k] = TRUE;
        }
    }
}

static void RestoreParticles(void) {
    s32 r;

    for (r = 0; r < sParticleTaskCount; r++) {
        ParticleTaskTick *record = &sParticleTasks[r];
        u8 *particles;
        s32 stride;
        s32 i;

        if (record->task == NULL || (particles = TaskParticles(record->task, &stride)) == NULL) {
            continue;
        }
        for (i = 0; i < record->count; i++) {
            s32 k = record->first + i;

            if (sParticleBlended[k]) {
                ParticleAt(particles, stride, i)->pos = sParticleLive[k];
                sParticleBlended[k] = FALSE;
            }
        }
    }
}

/* Values the game marks as it steps them (KERO_TWEEN): menu tweens and
 * fade clocks. */
typedef struct TweenTick {
    f32 *value;
    u8 *alpha; /* an OverlayFade's alpha, 255 times its level, or NULL */
    u8 liveAlpha;
    f32 from;
    f32 live;
    f32 blended;
    BOOL active;
} TweenTick;

static TweenTick *sTweens;
static s32 sTweenCount;
static s32 sTweenCapacity;

static void RecordTween(f32 *value, u8 *alpha) {
    s32 i;

    if (!PortTickFrame()) {
        return;
    }
    /* A value stepped twice before a frame is drawn blends from the first. */
    for (i = 0; i < sTweenCount; i++) {
        if (sTweens[i].value == value) {
            return;
        }
    }
    if (sTweenCount == sTweenCapacity) {
        sTweenCapacity = sTweenCapacity != 0 ? sTweenCapacity * 2 : 64;
        sTweens = realloc(sTweens, (size_t) sTweenCapacity * sizeof(*sTweens));
    }
    sTweens[sTweenCount].value = value;
    sTweens[sTweenCount].alpha = alpha;
    sTweens[sTweenCount].from = *value;
    sTweens[sTweenCount].active = FALSE;
    sTweenCount++;
}

void PortInterpTween(f32 *value) { RecordTween(value, NULL); }

void PortInterpTweenFade(f32 *level, u8 *alpha) { RecordTween(level, alpha); }

static void BlendTweens(f32 t) {
    s32 i;

    for (i = 0; i < sTweenCount; i++) {
        TweenTick *tween = &sTweens[i];

        tween->live = *tween->value;
        tween->blended = tween->from + (tween->live - tween->from) * t;
        *tween->value = tween->blended;
        if (tween->alpha != NULL) {
            tween->liveAlpha = *tween->alpha;
            *tween->alpha = (u8) (255.0f * tween->blended);
        }
        tween->active = TRUE;
    }
}

static void RestoreTweens(void) {
    s32 i;

    for (i = 0; i < sTweenCount; i++) {
        TweenTick *tween = &sTweens[i];

        if (tween->active) {
            tween->active = FALSE;
            if (*tween->value == tween->blended) {
                *tween->value = tween->live;
                if (tween->alpha != NULL) {
                    *tween->alpha = tween->liveAlpha;
                }
            }
        }
    }
}

/* Text boxes: their open and close animation. */
#define MAX_WIDGETS 8

static u8 sWidgetMask;
static f32 sWidgetPhase[MAX_WIDGETS];
static f32 sWidgetLive[MAX_WIDGETS];
static f32 sWidgetBlended[MAX_WIDGETS];
static u8 sWidgetBlendMask;

static void RecordWidgets(void) {
    WidgetRecordManager *manager = g_widgetRecordManager;
    s32 i;

    sWidgetMask = 0;
    if (manager == NULL) {
        return;
    }
    for (i = 0; i < manager->count && i < MAX_WIDGETS; i++) {
        if (manager->activeMask & (1 << i)) {
            sWidgetMask |= 1 << i;
            sWidgetPhase[i] = manager->records[i].phase;
        }
    }
}

static void BlendWidgets(f32 t) {
    WidgetRecordManager *manager = g_widgetRecordManager;
    s32 i;

    sWidgetBlendMask = 0;
    if (manager == NULL) {
        return;
    }
    for (i = 0; i < manager->count && i < MAX_WIDGETS; i++) {
        WidgetRecord *record = &manager->records[i];

        if ((manager->activeMask & sWidgetMask & (1 << i)) && fabsf(record->phase - sWidgetPhase[i]) < 0.5f) {
            sWidgetLive[i] = record->phase;
            record->phase = sWidgetPhase[i] + (sWidgetLive[i] - sWidgetPhase[i]) * t;
            sWidgetBlended[i] = record->phase;
            sWidgetBlendMask |= 1 << i;
        }
    }
}

static void RestoreWidgets(void) {
    WidgetRecordManager *manager = g_widgetRecordManager;
    s32 i;

    for (i = 0; i < MAX_WIDGETS; i++) {
        if ((sWidgetBlendMask & (1 << i)) && manager != NULL && manager->records[i].phase == sWidgetBlended[i]) {
            manager->records[i].phase = sWidgetLive[i];
        }
    }
    sWidgetBlendMask = 0;
}

void PortInterpRecordTick(void) {
    Scene *scene = g_scene;
    s32 i;

    PortInterpRestore();
    sTweenCount = 0;
    if (scene == NULL || !UsePool(scene->actorPool)) {
        sHaveTick = FALSE;
        return;
    }
    for (i = 0; i < sPool->highWater; i++) {
        Actor *actor = &sPool->slots[i];
        ActorTick *tick = &sTicks[i];
        ModelExtraData *model = AnimatedModel(actor);

        tick->type = actor->type;
        tick->rotated = (actor->flags & ACTOR_FLAG_ROTATED) != 0;
        tick->pos = actor->pos;
        memcpy(tick->rot, actor->rotMtx, sizeof(Mtx33));
        tick->animated = model != NULL;
        if (model != NULL) {
            tick->animIndex = model->animIndex;
            tick->animTime = model->animTime;
            tick->rootPos = model->rootPos;
        }
    }
    for (i = 0; i < SCENE_SLOT_COUNT; i++) {
        sCameraTicks[i] = scene->views[i].camera;
    }
    sElapsedTick = scene->elapsedTime;
    RecordParticles();
    RecordWidgets();
    sTickScene = scene;
    sHaveTick = TRUE;
}

void PortInterpForget(void) {
    PortInterpRestore();
    sHaveTick = FALSE;
}

void PortInterpSetAlpha(f32 alpha) { sAlpha = alpha; }

/* The animation time `t` of the way from the last tick's to this one's, or
 * FALSE when the animation changed or ran backwards. A looping animation
 * that wrapped is blended across the wrap. */
static BOOL BlendAnimTime(u32 *out, const ActorTick *tick, const ModelExtraData *model, f32 t) {
    u32 from = tick->animTime;
    u32 to = model->animTime;

    if (tick->animIndex != model->animIndex) {
        return FALSE;
    }
    if (to >= from) {
        *out = from + (u32) ((f32) (to - from) * t);
        return TRUE;
    }
    return FALSE;
}

static void BlendActor(s32 i, f32 t) {
    Actor *actor = &sPool->slots[i];
    ActorTick *tick = &sTicks[i];
    ActorBlend *blend = &sBlends[i];
    ModelExtraData *model;

    blend->active = FALSE;
    if (actor->type == ACTOR_TYPE_NONE || actor->type != tick->type ||
        DistanceSq(&actor->pos, &tick->pos) > JUMP_DISTANCE * JUMP_DISTANCE) {
        return;
    }
    blend->active = TRUE;
    blend->pos = actor->pos;
    memcpy(blend->rot, actor->rotMtx, sizeof(Mtx33));
    BlendVec(&actor->pos, &tick->pos, &blend->pos, t);
    blend->blendedPos = actor->pos;
    if (tick->rotated && (actor->flags & ACTOR_FLAG_ROTATED)) {
        Mtx33 rot;

        if (BlendRows(rot, tick->rot, blend->rot, t)) {
            memcpy(actor->rotMtx, rot, sizeof(Mtx33));
        }
    }
    model = AnimatedModel(actor);
    blend->animTime = 0;
    blend->blendedAnimTime = 0;
    if (model != NULL && tick->animated) {
        u32 time;

        blend->animTime = model->animTime;
        blend->rootPos = model->rootPos;
        if (BlendAnimTime(&time, tick, model, t)) {
            model->animTime = time;
            BlendVec(&model->rootPos, &tick->rootPos, &blend->rootPos, t);
        }
        blend->blendedAnimTime = model->animTime;
    }
}

static BOOL BlendCamera(SceneCamera *out, SceneCamera *from, SceneCamera *to, f32 t) {
    if (DistanceSq(&from->eye, &to->eye) > JUMP_DISTANCE * JUMP_DISTANCE) {
        return FALSE;
    }
    if (from->forward.x * to->forward.x + from->forward.y * to->forward.y + from->forward.z * to->forward.z <
        CAMERA_TURN_COS) {
        return FALSE;
    }
    BlendVec(&out->eye, &from->eye, &to->eye, t);
    if (!BlendRows(out->basis, from->basis, to->basis, t)) {
        memcpy(out->basis, to->basis, sizeof(Mtx33));
    }
    return TRUE;
}

void PortInterpBlend(void) {
    Scene *scene = g_scene;
    f32 t = sAlpha;
    s32 i;

    if (sBlended || !sHaveTick || t >= 1.0f || scene == NULL || scene != sTickScene ||
        scene->actorPool != sPool) {
        return;
    }
    sBlended = TRUE;
    for (i = 0; i < sPool->highWater; i++) {
        BlendActor(i, t);
    }
    for (i = 0; i < SCENE_SLOT_COUNT; i++) {
        SceneCamera *camera = &scene->views[i].camera;

        sCameraLive[i] = *camera;
        sCameraBlended[i] = BlendCamera(camera, &sCameraTicks[i], &sCameraLive[i], t);
    }
    /* Effects drawn from the scene's clock (texture scrolls, pulses) move
     * on between ticks too. */
    BlendParticles(t);
    BlendValues(t);
    BlendTweens(t);
    BlendWidgets(t);
    sElapsedLive = scene->elapsedTime;
    sElapsedBlended = sElapsedLive >= sElapsedTick && sElapsedLive - sElapsedTick < 1.0f;
    if (sElapsedBlended) {
        scene->elapsedTime = sElapsedTick + (sElapsedLive - sElapsedTick) * t;
    }
}

void PortInterpRestore(void) {
    Scene *scene = sTickScene;
    s32 i;

    if (!sBlended) {
        return;
    }
    sBlended = FALSE;
    for (i = 0; i < sPool->highWater; i++) {
        Actor *actor = &sPool->slots[i];
        ActorBlend *blend = &sBlends[i];
        ModelExtraData *model;

        if (!blend->active) {
            continue;
        }
        blend->active = FALSE;
        /* Drawing code that moved the actor itself keeps its move. */
        if (actor->pos.x == blend->blendedPos.x && actor->pos.y == blend->blendedPos.y &&
            actor->pos.z == blend->blendedPos.z) {
            actor->pos = blend->pos;
            memcpy(actor->rotMtx, blend->rot, sizeof(Mtx33));
        }
        model = AnimatedModel(actor);
        if (model != NULL && model->animTime == blend->blendedAnimTime) {
            model->animTime = blend->animTime;
            model->rootPos = blend->rootPos;
        }
    }
    for (i = 0; i < SCENE_SLOT_COUNT; i++) {
        if (sCameraBlended[i]) {
            scene->views[i].camera = sCameraLive[i];
            sCameraBlended[i] = FALSE;
        }
    }
    if (sElapsedBlended) {
        scene->elapsedTime = sElapsedLive;
        sElapsedBlended = FALSE;
    }
    RestoreParticles();
    RestoreValues();
    RestoreTweens();
    RestoreWidgets();
}
