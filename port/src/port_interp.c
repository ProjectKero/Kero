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
#include "game/GameState.h"
#include "game/GlowRings.h"
#include "game/IndexedElementArray.h"
#include "game/ModelExtraData.h"
#include "game/MotionSweep.h"
#include "game/ParticleEmitter.h"
#include "game/ParticlePools.h"
#include "game/WavePool.h"
#include "game/Trampoline.h"
#include "game/AnimationNodeState.h"
#include "game/AnimSkeleton.h"
#include "game/CameraMatrices.h"
#include "game/Mtx44.h"
#include "game/AnimBlendState.h"
#include "game/GrassBurstExtraData.h"
#include "game/ShapeRecord.h"
#include "game/ShapeSkinning.h"
#include <math.h>
#include "game/NoisePool.h"
#include "game/RibbonPool.h"
#include "game/TrailPool.h"
#include "game/PsVec.h"
#include "game/Quat.h"
#include "game/TrigPoly.h"
#include "game/MathConstants.h"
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
/* How far ahead a turning camera's pivot may be. */
#define CAMERA_PIVOT_RANGE 50.0f
/* The least turn (as its sine) and the most the two lines of sight may miss
 * each other by for a camera to orbit a point. */
#define CAMERA_PIVOT_MIN_SIN 0.01f
#define CAMERA_PIVOT_MISS 0.5f

/* One actor slot as the last tick left it. */
typedef struct ActorTick {
    u8 type;
    Vec pos;
    Mtx33 rot;
    BOOL scaled;
    Vec scale;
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
    BOOL scaled;
    Vec scale;
    u32 animTime;
    Vec rootPos;
    Vec blendedPos;
    Mtx33 blendedRot;
    Vec blendedScale;
    u32 blendedAnimTime;
} ActorBlend;

static ActorPool *sPool;
static s32 sCapacity;
static ActorTick *sTicks;
static ActorBlend *sBlends;
/* The slots that held an actor at the tick, and the ones the blended frame
 * changed, so neither pass walks the pool's empty slots. */
static s32 *sLiveSlots;
static s32 sLiveCount;
static s32 *sActiveSlots;
static s32 sActiveCount;
static SceneCamera sCameraTicks[SCENE_SLOT_COUNT];
static SceneCamera sCameraLive[SCENE_SLOT_COUNT];
static BOOL sCameraBlended[SCENE_SLOT_COUNT];
static SceneCamera sCameraWritten[SCENE_SLOT_COUNT];
static Scene *sTickScene;
static f32 sElapsedTick;
static f32 sElapsedLive;
static BOOL sElapsedBlended;
static BOOL sHaveTick;
static BOOL sBlended;
static f32 sAlpha = 1.0f;

static void Mtx33ToMtx(Mtx out, Mtx33 m) {
    s32 i;

    for (i = 0; i < 3; i++) {
        out[i][0] = m[i][0];
        out[i][1] = m[i][1];
        out[i][2] = m[i][2];
        out[i][3] = 0.0f;
    }
}

static void MtxToMtx33(Mtx33 out, Mtx m) {
    s32 i;

    for (i = 0; i < 3; i++) {
        out[i][0] = m[i][0];
        out[i][1] = m[i][1];
        out[i][2] = m[i][2];
    }
}

static f32 Det3(Mtx m) {
    return m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1]) - m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0]) +
           m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
}

/* Polar decomposition: splits `m` into a rotation and a symmetric stretch,
 * m = rot * stretch, by averaging the rotation estimate with its inverse
 * transpose until it settles. Returns FALSE for a matrix that is singular
 * or mirrored, which has no rotation to blend. */
static BOOL PolarDecompose(Mtx rot, Mtx stretch, Mtx33 m) {
    Mtx inv;
    Mtx rotT;
    s32 iter;
    s32 i;
    s32 k;

    Mtx33ToMtx(rot, m);
    if (Det3(rot) <= 0.0f) {
        return FALSE;
    }
    for (iter = 0; iter < 20; iter++) {
        f32 change = 0.0f;

        if (MTXInverse(rot, inv) == 0) {
            return FALSE;
        }
        for (i = 0; i < 3; i++) {
            for (k = 0; k < 3; k++) {
                f32 next = 0.5f * (rot[i][k] + inv[k][i]);

                change += fabsf(next - rot[i][k]);
                rot[i][k] = next;
            }
        }
        if (change < 1e-6f) {
            break;
        }
    }
    if (Det3(rot) <= 0.0f) {
        return FALSE;
    }
    MTXTranspose(rot, rotT);
    Mtx33ToMtx(stretch, m);
    MTXConcat(rotT, stretch, stretch);
    return TRUE;
}

/* Blends rows from `from` to `to`: the rotation through quaternions and the
 * rest (scale and shear) straight. Returns FALSE, leaving `out` alone, for
 * matrices with no rotation to blend and for turns of more than 90
 * degrees. */
static BOOL BlendRows(Mtx33 out, Mtx33 from, Mtx33 to, f32 t) {
    Mtx fromRot, fromStretch, toRot, toStretch, rot, stretch;
    Mtx33 rows;
    Quaternion a, b, q;
    s32 i;
    s32 k;

    if (!PolarDecompose(fromRot, fromStretch, from) || !PolarDecompose(toRot, toStretch, to)) {
        return FALSE;
    }
    MtxToMtx33(rows, fromRot);
    Mtx33ToQuat(&a, rows);
    MtxToMtx33(rows, toRot);
    Mtx33ToQuat(&b, rows);
    if (fabsf(DotQuat(&a, &b)) < 0.7071f) {
        return FALSE;
    }
    QuatSlerp(&q, &a, &b, t);
    QuatToMtx33(rows, &q);
    Mtx33ToMtx(rot, rows);
    for (i = 0; i < 3; i++) {
        for (k = 0; k < 3; k++) {
            stretch[i][k] = fromStretch[i][k] + (toStretch[i][k] - fromStretch[i][k]) * t;
        }
        stretch[i][3] = 0.0f;
    }
    MTXConcat(rot, stretch, rot);
    MtxToMtx33(out, rot);
    return TRUE;
}

static ModelExtraData *AnimatedModel(Actor *actor) {
    if (actor->type != ACTOR_TYPE_MODEL || actor->extraData == NULL) {
        return NULL;
    }
    return actor->extraData;
}

/* Whether two sets of rows hold the same bits (as memcmp would say, without
 * the call). */
static inline BOOL SameRows(Mtx33 a, Mtx33 b) {
    s32 r;
    s32 c;

    for (r = 0; r < 3; r++) {
        for (c = 0; c < 3; c++) {
            u32 x;
            u32 y;

            memcpy(&x, &a[r][c], sizeof(x));
            memcpy(&y, &b[r][c], sizeof(y));
            if (x != y) {
                return FALSE;
            }
        }
    }
    return TRUE;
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
            sLiveSlots = realloc(sLiveSlots, (size_t) sCapacity * sizeof(*sLiveSlots));
            sActiveSlots = realloc(sActiveSlots, (size_t) sCapacity * sizeof(*sActiveSlots));
        }
    }
    return pool != NULL;
}

/* Effects drawn from values their task steps by time: the countdown of the
 * splash and glow rings, and each particle's age, size, colors and the like
 * in every kind of pool (a pool's noise heights follow its clock). Each value
 * is blended while its guard (the countdown, the particle's age or the
 * pool's clock) moved the way time does over the tick. */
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
    f32 period; /* for an angle that wraps: the turn it wraps by, else 0 */
} ValueTick;

static ValueTick *sValues;
static s32 sValueCount;
static s32 sValueCapacity;
/* The values the blended frame wrote, in the order it wrote them. */
static s32 *sActiveValues;
static s32 sActiveValueCount;

static void RecordValue(void *task, f32 *value, const f32 *guard, BOOL countsDown) {
    ValueTick *tick;

    if (sValueCount == sValueCapacity) {
        sValueCapacity = sValueCapacity != 0 ? sValueCapacity * 2 : 256;
        sValues = realloc(sValues, (size_t) sValueCapacity * sizeof(*sValues));
        sActiveValues = realloc(sActiveValues, (size_t) sValueCapacity * sizeof(*sActiveValues));
    }
    tick = &sValues[sValueCount++];
    tick->task = task;
    tick->value = value;
    tick->guard = guard;
    tick->guardFrom = *guard;
    tick->from = *value;
    tick->countsDown = countsDown;
    tick->active = FALSE;
    tick->period = 0.0f;
}

/* An angle that wraps by `period`: blended the short way across the wrap. */
static void RecordAngle(void *task, f32 *value, const f32 *guard, f32 period) {
    RecordValue(task, value, guard, FALSE);
    sValues[sValueCount - 1].period = period;
}

static void RecordTaskValues(void *task) {
    ParticleHeader *header = task;

    if (header->tick == TickSplash || header->tick == TickFadeOutCountdown) {
        ParticleEmitter *emitter = task;

        if (emitter->timer > 0.0f) {
            RecordValue(task, &emitter->timer, &emitter->timer, TRUE);
        }
    }
    if (header->tick == StepRipplePool) {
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
    } else if (header->tick == UpdateTrailPoolEmitter) {
        TrailPool *pool = task;
        s32 i;
        s32 c;

        for (i = 0; i < header->count; i++) {
            TrailParticle *p = &pool->particles[i];

            if (p->age < 0.0f) {
                continue;
            }
            RecordValue(task, &p->size, &p->age, FALSE);
            RecordValue(task, &p->t, &p->age, FALSE);
            for (c = 0; c < 4; c++) {
                RecordValue(task, &p->color[c], &p->age, FALSE);
            }
            RecordValue(task, &p->age, &p->age, FALSE);
        }
    } else if (header->tick == UpdateRibbonPool) {
        RibbonPool *pool = task;
        s32 i;
        s32 c;

        for (i = 0; i < header->count; i++) {
            RibbonParticle *p = &pool->particles[i];

            if (p->age < 0.0f) {
                continue;
            }
            RecordValue(task, &p->length, &p->age, FALSE);
            RecordValue(task, &p->width, &p->age, FALSE);
            RecordValue(task, &p->t, &p->age, FALSE);
            for (c = 0; c < 4; c++) {
                RecordValue(task, &p->tailColor[c], &p->age, FALSE);
                RecordValue(task, &p->headColor[c], &p->age, FALSE);
            }
            RecordValue(task, &p->age, &p->age, FALSE);
        }
    } else if (header->tick == StepNoisePool) {
        NoisePool *pool = task;
        s32 i;

        for (i = 0; i < header->count; i++) {
            RecordValue(task, &pool->particles[i].height, &pool->time, FALSE);
        }
        /* The pool turns by its spin, wrapping a whole turn either way. */
        RecordAngle(task, &pool->spin, &pool->time, 2.0f * PI_F);
        RecordValue(task, &pool->time, &pool->time, FALSE);
    } else if (header->tick == StepWavePool) {
        WavePool *pool = task;
        s32 i;

        for (i = 0; i < header->count; i++) {
            RecordValue(task, &pool->particles[i].height, &pool->time, FALSE);
        }
        /* The pool turns by its spin, wrapping a whole turn either way. */
        RecordAngle(task, &pool->spin, &pool->time, 2.0f * PI_F);
        RecordValue(task, &pool->time, &pool->time, FALSE);
    } else if (header->stride == sizeof(EmitterParticle) && header->tick == UpdateDelayedEmitter) {
        ParticleEmitter *emitter = task;
        s32 i;
        s32 c;

        for (i = 0; i < header->count; i++) {
            EmitterParticle *p = &emitter->channelParticles[i];

            if (p->age < 0.0f) {
                continue;
            }
            for (c = 0; c < 4; c++) {
                RecordValue(task, &p->channel[c].value, &p->age, FALSE);
                RecordValue(task, &p->colorA[c], &p->age, FALSE);
                RecordValue(task, &p->colorB[c], &p->age, FALSE);
            }
            RecordValue(task, &p->age, &p->age, FALSE);
        }
    } else if (header->stride == sizeof(TaskParticle)) {
        ParticleEmitter *emitter = task;
        s32 i;
        s32 c;

        for (i = 0; i < header->count; i++) {
            TaskParticle *p = &emitter->particles[i];

            if (p->age < 0.0f) {
                continue;
            }
            RecordValue(task, &p->size, &p->age, FALSE);
            RecordValue(task, &p->roll, &p->age, FALSE);
            for (c = 0; c < 4; c++) {
                RecordValue(task, &p->color[c], &p->age, FALSE);
            }
            RecordValue(task, &p->age, &p->age, FALSE);
        }
    } else if (header->stride == sizeof(QuadParticle)) {
        QuadParticleTask *quads = task;
        s32 i;

        for (i = 0; i < header->count; i++) {
            QuadParticle *p = &quads->particles[i];

            if (p->age < 0.0f) {
                continue;
            }
            RecordValue(task, &p->size, &p->age, FALSE);
            RecordValue(task, &p->alpha, &p->age, FALSE);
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
    /* A particle's values are recorded together and share its age as their
     * guard, so the last guard's answer is kept. */
    const f32 *lastGuard = NULL;
    BOOL lastCountsDown = FALSE;
    BOOL moved = FALSE;
    s32 i;

    sActiveValueCount = 0;
    for (i = 0; i < sValueCount; i++) {
        ValueTick *tick = &sValues[i];

        if (tick->task != checked) {
            checked = tick->task;
            alive = TaskAlive(checked);
            lastGuard = NULL;
        }
        if (!alive) {
            continue;
        }
        if (tick->guard != lastGuard || tick->countsDown != lastCountsDown) {
            f32 guard = *tick->guard;

            lastGuard = tick->guard;
            lastCountsDown = tick->countsDown;
            moved = tick->countsDown ? guard < tick->guardFrom : guard > tick->guardFrom;
        }
        if (!moved) {
            continue;
        }
        tick->live = *tick->value;
        if (tick->period != 0.0f) {
            f32 delta = tick->live - tick->from;

            if (delta > 0.5f * tick->period) {
                delta -= tick->period;
            } else if (delta < -0.5f * tick->period) {
                delta += tick->period;
            }
            tick->blended = tick->from + delta * t;
        } else {
            tick->blended = tick->from + (tick->live - tick->from) * t;
        }
        tick->active = TRUE;
        sActiveValues[sActiveValueCount++] = i;
    }
    /* Written once every guard has been read. */
    for (i = 0; i < sActiveValueCount; i++) {
        ValueTick *tick = &sValues[sActiveValues[i]];

        *tick->value = tick->blended;
    }
}

static void RestoreValues(void) {
    s32 i;

    for (i = sActiveValueCount - 1; i >= 0; i--) {
        ValueTick *tick = &sValues[sActiveValues[i]];

        tick->active = FALSE;
        if (*tick->value == tick->blended) {
            *tick->value = tick->live;
        }
    }
    sActiveValueCount = 0;
}

/* Particles. The emitters (ParticleEmitter) and quad emitters
 * (QuadParticleTask) keep each particle's age and position at the same
 * places, so their positions are blended the same way. Other pools place
 * their particles from values blended above (a trail's or ribbon's t). */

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
static BOOL *sParticleBlended;
static s32 sParticleCount;
static s32 sParticleCapacity;

/* The particles of `task` whose positions are blended: an emitter's
 * (`*emitter`) or a quad task's (`*quad`). Returns FALSE for other pools. */
static BOOL TaskParticles(void *task, TaskParticle **emitter, QuadParticle **quad) {
    ParticleHeader *header = task;
    ParticleEmitter *emitterTask = task;
    QuadParticleTask *quadTask = task;

    *emitter = NULL;
    *quad = NULL;
    if (header->stride == sizeof(TaskParticle) && header->tick != UpdateDelayedEmitter) {
        *emitter = emitterTask->particles;
        return TRUE;
    }
    if (header->stride == sizeof(QuadParticle)) {
        *quad = quadTask->particles;
        return TRUE;
    }
    return FALSE;
}

/* Particle `i`'s age and position, from whichever list it is in. */
static void ParticleAt(TaskParticle *emitter, QuadParticle *quad, s32 i, f32 **age, Vec **pos) {
    if (emitter != NULL) {
        *age = &emitter[i].age;
        *pos = &emitter[i].pos;
    } else {
        *age = &quad[i].age;
        *pos = &quad[i].pos;
    }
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
        ParticleHeader *header = task;
        ParticleTaskTick *record;
        TaskParticle *emitter;
        QuadParticle *quad;
        s32 count;
        s32 i;

        if (task != NULL) {
            RecordTaskValues(task);
        }
        if (task == NULL || !TaskParticles(task, &emitter, &quad)) {
            continue;
        }
        count = header->count;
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
            sParticleBlended = realloc(sParticleBlended, (size_t) sParticleCapacity * sizeof(*sParticleBlended));
        }
        record = &sParticleTasks[sParticleTaskCount++];
        record->task = task;
        record->first = sParticleCount;
        record->count = count;
        for (i = 0; i < count; i++) {
            f32 *age;
            Vec *pos;

            ParticleAt(emitter, quad, i, &age, &pos);
            sParticleAges[sParticleCount + i] = *age;
            sParticlePos[sParticleCount + i] = *pos;
            sParticleBlended[sParticleCount + i] = FALSE;
        }
        sParticleCount += count;
    }
}

/* Whether `task` is still the one recorded in slot `record`. */
static BOOL SameParticleTask(const ParticleTaskTick *record) {
    ParticleTaskManager *manager = g_particleTaskManager;
    s32 t;

    /* A task forgotten earlier is NULL, like the manager's free slots. */
    if (manager == NULL || record->task == NULL) {
        return FALSE;
    }
    for (t = 0; t < manager->taskCount; t++) {
        if (manager->tasks[t] == record->task) {
            ParticleHeader *header = record->task;

            return header->count == record->count;
        }
    }
    return FALSE;
}

static void BlendParticles(f32 t) {
    s32 r;

    for (r = 0; r < sParticleTaskCount; r++) {
        ParticleTaskTick *record = &sParticleTasks[r];
        TaskParticle *emitter;
        QuadParticle *quad;
        s32 i;

        if (!SameParticleTask(record) || !TaskParticles(record->task, &emitter, &quad)) {
            record->task = NULL;
            continue;
        }
        for (i = 0; i < record->count; i++) {
            s32 k = record->first + i;
            f32 *age;
            Vec *pos;

            ParticleAt(emitter, quad, i, &age, &pos);

            /* Only a particle that lived through the tick, and moved a
             * believable distance, is blended. */
            if (sParticleAges[k] < 0.0f || *age <= sParticleAges[k] ||
                SquareDistVec(pos, &sParticlePos[k]) > JUMP_DISTANCE * JUMP_DISTANCE) {
                continue;
            }
            sParticleLive[k] = *pos;
            LerpVec(pos, &sParticlePos[k], &sParticleLive[k], t);
            sParticleBlended[k] = TRUE;
        }
    }
}

static void RestoreParticles(void) {
    s32 r;

    for (r = 0; r < sParticleTaskCount; r++) {
        ParticleTaskTick *record = &sParticleTasks[r];
        TaskParticle *emitter;
        QuadParticle *quad;
        s32 i;

        if (record->task == NULL || !TaskParticles(record->task, &emitter, &quad)) {
            continue;
        }
        for (i = 0; i < record->count; i++) {
            s32 k = record->first + i;

            if (sParticleBlended[k]) {
                f32 *age;
                Vec *pos;

                ParticleAt(emitter, quad, i, &age, &pos);
                *pos = sParticleLive[k];
                sParticleBlended[k] = FALSE;
            }
        }
    }
}

/* Tick marks: values the game marks as a tick steps them (the KERO_TWEEN
 * family), which the frames before the next tick blend. They point into
 * game memory that the rest of the tick, or a frame drawn before the next
 * one, may free: a banner that finishes, a level torn down. So every mark
 * names the memory it reads and writes, and the shared code below only
 * hands a kind's blend and restore a mark whose memory is still allocated:
 * when Z_Free frees a block, the marks pointing into it are put back first
 * if they are blended, then dropped. Other marks, and everything else, blend
 * on as usual. A kind of mark is one entry of kTickMarks; its own code never
 * sees a dropped mark. */
#define TICK_MARK_REFS 3

typedef enum TickMarkKindId {
    TICK_MARK_TWEEN,
    TICK_MARK_PATH,
    TICK_MARK_WEB,
    TICK_MARK_TEXTURE_SPIN,
    TICK_MARK_UV_SCROLL,
    TICK_MARK_SHAPE_BLEND,
    TICK_MARK_GRASS,
    TICK_MARK_ATTACH,
    TICK_MARK_FRAME_FLAG,
    TICK_MARK_ROTATION,
    TICK_MARK_KIND_COUNT
} TickMarkKindId;

typedef struct TickMark {
    TickMarkKindId kind;
    s32 index;                         /* in the kind's own records */
    const void *refs[TICK_MARK_REFS]; /* the game memory it uses, NULL for none */
    BOOL live;                         /* FALSE once any of it is freed */
    BOOL blended;
} TickMark;

static TickMark *sMarks;
static s32 sMarkCount;
static s32 sMarkCapacity;

/* Adds the mark for record `index` of `kind`. `a`, `b` and `c` (each may be
 * NULL) must cover every block of game memory the kind's blend and restore
 * read or write for this record, including memory reached through another
 * pointer: a kind that blends foo->bar->x passes both foo and foo->bar.
 * Z_Free only drops marks whose refs fall in the block it frees, so memory
 * left out here can be freed and then written by the blend or restore.
 * A record that needs more than TICK_MARK_REFS blocks raises the count. */
static void AddTickMark(TickMarkKindId kind, s32 index, const void *a, const void *b, const void *c) {
    TickMark *mark;

    if (sMarkCount == sMarkCapacity) {
        sMarkCapacity = sMarkCapacity != 0 ? sMarkCapacity * 2 : 64;
        sMarks = realloc(sMarks, (size_t) sMarkCapacity * sizeof(*sMarks));
    }
    mark = &sMarks[sMarkCount++];
    mark->kind = kind;
    mark->index = index;
    mark->refs[0] = a;
    mark->refs[1] = b;
    mark->refs[2] = c;
    mark->live = TRUE;
    mark->blended = FALSE;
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
} TweenTick;

static TweenTick *sTweens;
static s32 sTweenCount;
static s32 sTweenCapacity;

static void RecordTween(f32 *value, u8 *alpha) {
    TweenTick *tween;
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
    tween = &sTweens[sTweenCount];
    tween->value = value;
    tween->alpha = alpha;
    tween->from = *value;
    AddTickMark(TICK_MARK_TWEEN, sTweenCount, value, alpha, NULL);
    sTweenCount++;
}

void PortInterpTween(f32 *value) { RecordTween(value, NULL); }

void PortInterpTweenFade(f32 *level, u8 *alpha) { RecordTween(level, alpha); }

void PortInterpTweenDrop(f32 *value) {
    s32 i;

    for (i = 0; i < sMarkCount; i++) {
        TickMark *mark = &sMarks[i];

        if (mark->kind == TICK_MARK_TWEEN && sTweens[mark->index].value == value) {
            mark->live = FALSE;
        }
    }
}

static BOOL BlendTween(s32 index, f32 t) {
    TweenTick *tween = &sTweens[index];

    tween->live = *tween->value;
    tween->blended = tween->from + (tween->live - tween->from) * t;
    *tween->value = tween->blended;
    if (tween->alpha != NULL) {
        tween->liveAlpha = *tween->alpha;
        *tween->alpha = (u8) (255.0f * tween->blended);
    }
    return TRUE;
}

static void RestoreTween(s32 index) {
    TweenTick *tween = &sTweens[index];

    if (*tween->value == tween->blended) {
        *tween->value = tween->live;
        if (tween->alpha != NULL) {
            *tween->alpha = tween->liveAlpha;
        }
    }
}

static void ResetTweens(void) { sTweenCount = 0; }

/* The level's aim arc, which the game traces again each tick: its points,
 * landing and launch as the last trace left them. The arc turns about its
 * origin as the player aims, so it blends as a turn of the old arc toward
 * the new one's heading, with the shape blended in between: points blended
 * in a straight line would cut across the turn and drift against the
 * camera, which orbits the same point. */
typedef struct PathTick {
    BOOL recorded;
    Vec *points;
    Vec *live;
    s32 count;
    s32 capacity;
    s32 blendedCount;
    Vec origin;
    Vec anchor;
    Vec landing;
    Vec liveLanding;
} PathTick;

static PathTick sPath;

static Vec *PathPoints(MotionSweep *sweep, s32 *count) {
    if (sweep->path == NULL) {
        *count = 0;
        return NULL;
    }
    *count = sweep->path->count;
    return GetIndexedElementData(sweep->path);
}

void PortInterpTweenPath(MotionSweep *sweep) {
    MotionSweep *level;
    Vec *points;
    s32 count;

    if (!PortTickFrame() || sPath.recorded || g_levelData == NULL) {
        return;
    }
    /* Aiming traces a copy of the level's sweep that shares its path, and
     * copies it back afterwards; the AI traces trial shots in sweeps of its
     * own. Only the level's path is the arc that is drawn. */
    level = &g_levelData->sweep;
    if (sweep->path == NULL || sweep->path != level->path) {
        return;
    }
    points = PathPoints(level, &count);
    if (count > sPath.capacity) {
        sPath.capacity = count;
        sPath.points = realloc(sPath.points, (size_t) count * sizeof(Vec));
        sPath.live = realloc(sPath.live, (size_t) count * sizeof(Vec));
    }
    sPath.count = count;
    memcpy(sPath.points, points, (size_t) count * sizeof(Vec));
    sPath.origin = level->origin;
    sPath.anchor = level->anchor;
    sPath.landing = level->landing;
    sPath.recorded = TRUE;
    /* The points are read from the path as it is when drawn, so a trace
     * that moves them to a bigger block keeps the mark. */
    AddTickMark(TICK_MARK_PATH, 0, g_levelData, level->path, NULL);
}

/* `v` turned by `angle` about the vertical axis (positive turns +z toward
 * +x, as Atan2Poly(x, z) measures a heading). */
static void TurnAboutY(Vec *out, Vec *v, f32 sine, f32 cosine) {
    f32 x = v->x * cosine + v->z * sine;
    f32 z = v->z * cosine - v->x * sine;

    out->x = x;
    out->y = v->y;
    out->z = z;
}

/* A point of the old trace and the matching one of the new, blended: both
 * taken relative to their trace's origin, the new one turned back to the
 * old heading, blended, then turned `t` of the way to the new heading. */
static void BlendArcPoint(Vec *out, Vec *from, Vec *to, Vec *origin, Vec *newOrigin, f32 t, f32 backSin, f32 backCos,
                          f32 turnSin, f32 turnCos) {
    Vec a, b, local;

    SubVec(&a, from, &sPath.origin);
    SubVec(&b, to, newOrigin);
    TurnAboutY(&b, &b, backSin, backCos);
    LerpVec(&local, &a, &b, t);
    TurnAboutY(&local, &local, turnSin, turnCos);
    AddVec(out, origin, &local);
}

static BOOL BlendPath(s32 index, f32 t) {
    MotionSweep *level = &g_levelData->sweep;
    Vec *points;
    Vec origin;
    f32 turn;
    f32 backSin, backCos, turnSin, turnCos;
    s32 count;
    s32 i;

    (void) index;
    points = PathPoints(level, &count);
    /* Only the points both traces reached are blended. */
    sPath.blendedCount = count < sPath.count ? count : sPath.count;
    if (sPath.blendedCount == 0 || SquareDistVec(&level->origin, &sPath.origin) > JUMP_DISTANCE * JUMP_DISTANCE) {
        return FALSE;
    }
    turn = Atan2Poly(level->anchor.x, level->anchor.z) - Atan2Poly(sPath.anchor.x, sPath.anchor.z);
    if (turn > PI_F) {
        turn -= 2.0f * PI_F;
    } else if (turn < -PI_F) {
        turn += 2.0f * PI_F;
    }
    SinCosPoly(&backSin, &backCos, -turn);
    SinCosPoly(&turnSin, &turnCos, t * turn);
    LerpVec(&origin, &sPath.origin, &level->origin, t);
    for (i = 0; i < sPath.blendedCount; i++) {
        sPath.live[i] = points[i];
        BlendArcPoint(&points[i], &sPath.points[i], &sPath.live[i], &origin, &level->origin, t, backSin, backCos,
                      turnSin, turnCos);
    }
    sPath.liveLanding = level->landing;
    BlendArcPoint(&level->landing, &sPath.landing, &sPath.liveLanding, &origin, &level->origin, t, backSin, backCos,
                  turnSin, turnCos);
    return TRUE;
}

static void RestorePath(s32 index) {
    MotionSweep *level = &g_levelData->sweep;
    Vec *points;
    s32 count;

    (void) index;
    points = PathPoints(level, &count);
    if (count >= sPath.blendedCount) {
        memcpy(points, sPath.live, (size_t) sPath.blendedCount * sizeof(Vec));
    }
    level->landing = sPath.liveLanding;
}

static void ResetPaths(void) { sPath.recorded = FALSE; }

/* Spiderwebs pressed or springing back: the tick presses a spoke of the
 * web's shape to a depth and drags the rest of its points along, so the
 * frames between press it to the blended depth. */
#define MAX_WEBS 8

typedef struct WebTick {
    TrampolineExtraData *web;
    ShapeRecord *shape;
    ShapeVertex *vertices;
    s32 spoke;
    f32 from;
    f32 live;
    f32 blended;
} WebTick;

static WebTick sWebs[MAX_WEBS];
static s32 sWebCount;

/* Whether the web's shape still has the recorded points, with its spoke at
 * `height`. */
static BOOL WebShows(const WebTick *tick, f32 height) {
    return tick->shape->firstPrimitive.vertices == tick->vertices && tick->web->spoke == tick->spoke &&
           tick->vertices[tick->spoke].pos.y == height;
}

void PortInterpTweenWeb(TrampolineExtraData *web, ShapeRecord *shape, f32 depth) {
    WebTick *tick;
    s32 i;

    if (!PortTickFrame()) {
        return;
    }
    for (i = 0; i < sWebCount; i++) {
        if (sWebs[i].web == web) {
            return;
        }
    }
    if (sWebCount == MAX_WEBS) {
        return;
    }
    tick = &sWebs[sWebCount];
    tick->web = web;
    tick->shape = shape;
    tick->vertices = shape->firstPrimitive.vertices;
    tick->spoke = web->spoke;
    tick->from = tick->vertices[tick->spoke].pos.y;
    tick->live = depth;
    AddTickMark(TICK_MARK_WEB, sWebCount, web, shape, tick->vertices);
    sWebCount++;
}

static BOOL BlendWeb(s32 index, f32 t) {
    WebTick *tick = &sWebs[index];

    /* Only a web still showing the depth its tick left. */
    if (!WebShows(tick, tick->live)) {
        return FALSE;
    }
    tick->blended = tick->from + (tick->live - tick->from) * t;
    SetSpiderwebSpokeDepth(tick->web, tick->shape, tick->spoke, tick->blended);
    return TRUE;
}

static void RestoreWeb(s32 index) {
    WebTick *tick = &sWebs[index];

    if (WebShows(tick, tick->blended)) {
        SetSpiderwebSpokeDepth(tick->web, tick->shape, tick->spoke, tick->live);
    }
}

static void ResetWebs(void) { sWebCount = 0; }

/* Animation nodes that turn a texture each tick: a matrix spinner turns its
 * spin (drawn re-centered as `shown`), a UV rotation turns an item's
 * indirect matrix. Both blend the angle, the short way round. Animation
 * nodes live in the actor pool, so a node is also checked to still be the
 * live node it was. */
#define MAX_TEXTURE_SPINS 32

typedef struct TextureSpinTick {
    Actor *node;
    AnimationNodeState *state;
    s32 kind;
    DrawItemList *texture;
    s32 entryIndex;
    f32 from;
    DrawItemRecord *entry;
    Mtx44 liveShown;
    Mtx44 blendedShown;
    f32 liveInd[4];
    f32 blendedInd[4];
} TextureSpinTick;

static TextureSpinTick sTextureSpins[MAX_TEXTURE_SPINS];
static s32 sTextureSpinCount;

static f32 SpinnerAngle(const AnimationNodeState *state) {
    return Atan2Poly(state->u.spinner.spin[0][1], state->u.spinner.spin[0][0]);
}

static f32 WrapAngle(f32 angle) {
    if (angle > PI_F) {
        angle -= 2.0f * PI_F;
    } else if (angle < -PI_F) {
        angle += 2.0f * PI_F;
    }
    return angle;
}

void PortInterpTweenTextureSpin(Actor *node, AnimationNodeState *state) {
    TextureSpinTick *tick;
    s32 i;

    if (!PortTickFrame()) {
        return;
    }
    for (i = 0; i < sTextureSpinCount; i++) {
        if (sTextureSpins[i].state == state) {
            return;
        }
    }
    if (sTextureSpinCount == MAX_TEXTURE_SPINS) {
        return;
    }
    tick = &sTextureSpins[sTextureSpinCount];
    tick->node = node;
    tick->state = state;
    tick->kind = state->kind;
    if (state->kind == ANIMATION_KIND_MATRIX_SPIN) {
        tick->texture = NULL;
        tick->entryIndex = 0;
        tick->from = SpinnerAngle(state);
    } else {
        tick->texture = state->u.uv.texture;
        tick->entryIndex = state->u.uv.entry;
        tick->from = state->u.uv.angle;
    }
    AddTickMark(TICK_MARK_TEXTURE_SPIN, sTextureSpinCount, node, state, tick->texture);
    sTextureSpinCount++;
}

/* Whether the recorded node is still the live animation node it was. */
static BOOL TextureSpinAlive(const TextureSpinTick *tick) {
    const AnimationNodeState *state = tick->state;

    if (tick->node->type != ACTOR_TYPE_ANIMATION || tick->node->extraData != state || state->kind != tick->kind) {
        return FALSE;
    }
    return tick->kind == ANIMATION_KIND_MATRIX_SPIN ||
           (state->u.uv.texture == tick->texture && state->u.uv.entry == tick->entryIndex && tick->texture != NULL);
}

/* The spinner's spin at `angle`, re-centered on the texture as the tick
 * draws it. */
static void SpinnerShown(Mtx44 shown, f32 angle) {
    Mtx44 spin;
    Mtx44 center;

    RotZToMtx44(spin, angle);
    Mtx44Identity(center);
    center[2][0] = -0.5f;
    center[2][1] = -0.5f;
    ConcatMtx44(shown, center, spin);
    shown[2][0] += 0.5f;
    shown[2][1] += 0.5f;
}

static void ReadInd(f32 out[4], const DrawItemRecord *entry) {
    out[0] = entry->indMtx00;
    out[1] = entry->indMtx10;
    out[2] = entry->indMtx01;
    out[3] = entry->indMtx11;
}

static void WriteInd(DrawItemRecord *entry, const f32 in[4]) {
    entry->indMtx00 = in[0];
    entry->indMtx10 = in[1];
    entry->indMtx01 = in[2];
    entry->indMtx11 = in[3];
}

static BOOL BlendTextureSpin(s32 index, f32 t) {
    TextureSpinTick *tick = &sTextureSpins[index];
    AnimationNodeState *state = tick->state;

    if (!TextureSpinAlive(tick)) {
        return FALSE;
    }
    if (tick->kind == ANIMATION_KIND_MATRIX_SPIN) {
        f32 angle = tick->from + WrapAngle(SpinnerAngle(state) - tick->from) * t;

        memcpy(tick->liveShown, state->u.spinner.shown, sizeof(Mtx44));
        SpinnerShown(tick->blendedShown, angle);
        memcpy(state->u.spinner.shown, tick->blendedShown, sizeof(Mtx44));
    } else {
        /* The tick drew its item at the angle it started from, so the
         * frames before it show the turn from one step back. */
        f32 *m = state->u.uv.m;
        f32 step = WrapAngle(state->u.uv.angle - tick->from);
        f32 sinA;
        f32 cosA;

        tick->entry = &tick->texture->items[tick->entryIndex];
        ReadInd(tick->liveInd, tick->entry);
        SinCosPoly(&sinA, &cosA, tick->from - step * (1.0f - t));
        tick->blendedInd[0] = m[0] * cosA + m[1] * sinA;
        tick->blendedInd[1] = -m[0] * sinA + m[1] * cosA;
        tick->blendedInd[2] = m[2] * cosA + m[3] * sinA;
        tick->blendedInd[3] = -m[2] * sinA + m[3] * cosA;
        WriteInd(tick->entry, tick->blendedInd);
    }
    return TRUE;
}

static void RestoreTextureSpin(s32 index) {
    TextureSpinTick *tick = &sTextureSpins[index];

    if (!TextureSpinAlive(tick)) {
        return;
    }
    if (tick->kind == ANIMATION_KIND_MATRIX_SPIN) {
        if (memcmp(tick->state->u.spinner.shown, tick->blendedShown, sizeof(Mtx44)) == 0) {
            memcpy(tick->state->u.spinner.shown, tick->liveShown, sizeof(Mtx44));
        }
    } else {
        f32 shown[4];

        ReadInd(shown, tick->entry);
        if (memcmp(shown, tick->blendedInd, sizeof(shown)) == 0) {
            WriteInd(tick->entry, tick->liveInd);
        }
    }
}

static void ResetTextureSpins(void) { sTextureSpinCount = 0; }

/* Texture scrolls (ANIMATION_KIND_SCROLL and GROUP_SCROLL): each tick
 * shifts a shape's texture coordinates by the scroll speed. The frames
 * before the next tick show the coordinates shifted back by the part of
 * that step still to come, and put them back afterwards. */
#define MAX_UV_SCROLLS 32

typedef struct UvScrollTick {
    Actor *node;
    AnimationNodeState *state;
    s32 kind;
    ShapeRecord *shape; /* SCROLL's shape */
    Actor *target;      /* GROUP_SCROLL's parent of the scrolled shapes */
    f32 stepU;
    f32 stepV;
    s16 shiftU;
    s16 shiftV;
} UvScrollTick;

static UvScrollTick sUvScrolls[MAX_UV_SCROLLS];
static s32 sUvScrollCount;

/* The separate texture coordinate pairs after a primitive's vertices. */
static s16 (*PrimitiveUvPairs(ShapePrimitive *primitive))[2] {
    return (s16 (*)[2]) ((ShapeSkinVertex *) primitive->vertices + primitive->vertexCount);
}

static void ShiftPrimitiveUvs(ShapePrimitive *primitive, s16 shiftU, s16 shiftV) {
    s16 (*pair)[2] = PrimitiveUvPairs(primitive);
    s32 k;

    for (k = 0; k < primitive->uvCount; k++) {
        pair[k][0] = (s16) (pair[k][0] + shiftU);
        pair[k][1] = (s16) (pair[k][1] + shiftV);
    }
}

void PortInterpTweenUvScroll(Actor *node, AnimationNodeState *state, f32 dt) {
    UvScrollTick *tick;
    s32 i;

    if (!PortTickFrame()) {
        return;
    }
    for (i = 0; i < sUvScrollCount; i++) {
        if (sUvScrolls[i].state == state) {
            return;
        }
    }
    if (sUvScrollCount == MAX_UV_SCROLLS) {
        return;
    }
    tick = &sUvScrolls[sUvScrollCount];
    tick->node = node;
    tick->state = state;
    tick->kind = state->kind;
    tick->stepU = 1024.0f * (state->u.scroll.speedU * dt);
    tick->stepV = 1024.0f * (state->u.scroll.speedV * dt);
    if (state->kind == ANIMATION_KIND_SCROLL) {
        tick->shape = state->u.scroll.target;
        tick->target = NULL;
        /* A one-shape scroll steps its first primitive once for each
         * primitive the shape has. */
        tick->stepU *= tick->shape->primitiveCount;
        tick->stepV *= tick->shape->primitiveCount;
    } else {
        tick->shape = NULL;
        tick->target = state->target;
    }
    AddTickMark(TICK_MARK_UV_SCROLL, sUvScrollCount, node, state, tick->shape);
    sUvScrollCount++;
}

static BOOL UvScrollAlive(const UvScrollTick *tick) {
    const AnimationNodeState *state = tick->state;

    if (tick->node->type != ACTOR_TYPE_ANIMATION || tick->node->extraData != state || state->kind != tick->kind) {
        return FALSE;
    }
    return tick->kind == ANIMATION_KIND_SCROLL ? state->u.scroll.target == tick->shape && tick->shape != NULL
                                               : state->target == tick->target && tick->target != NULL;
}

/* Shifts what the tick scrolled: the same shapes UpdateScrollAnimation and
 * UpdateGroupScrollAnimation walk. */
static void ShiftScrolledUvs(const UvScrollTick *tick, s16 shiftU, s16 shiftV) {
    Actor *child;

    if (tick->kind == ANIMATION_KIND_SCROLL) {
        ShiftPrimitiveUvs(&tick->shape->firstPrimitive, shiftU, shiftV);
        return;
    }
    for (child = tick->target->child; child != NULL; child = child->next) {
        if (!(child->flags & (ACTOR_FLAG_DISABLED | ACTOR_FLAG_FACE | ACTOR_FLAG_HIDDEN)) &&
            child->type == ACTOR_TYPE_SHAPE) {
            ShapeRecord *shape = g_scene->shapeTable->entries[child->shapeIndex].shape;
            ShapePrimitive *primitive = &shape->firstPrimitive;
            s32 i;

            for (i = 0; i < shape->primitiveCount; i++) {
                ShiftPrimitiveUvs(primitive, shiftU, shiftV);
                primitive = NextShapePrimitive(primitive);
            }
        }
    }
}

static BOOL BlendUvScroll(s32 index, f32 t) {
    UvScrollTick *tick = &sUvScrolls[index];

    if (!UvScrollAlive(tick)) {
        return FALSE;
    }
    tick->shiftU = (s16) -(s32) floorf((1.0f - t) * tick->stepU + 0.5f);
    tick->shiftV = (s16) -(s32) floorf((1.0f - t) * tick->stepV + 0.5f);
    if (tick->shiftU == 0 && tick->shiftV == 0) {
        return FALSE;
    }
    ShiftScrolledUvs(tick, tick->shiftU, tick->shiftV);
    return TRUE;
}

static void RestoreUvScroll(s32 index) {
    UvScrollTick *tick = &sUvScrolls[index];

    if (UvScrollAlive(tick)) {
        ShiftScrolledUvs(tick, (s16) -tick->shiftU, (s16) -tick->shiftV);
    }
}

static void ResetUvScrolls(void) { sUvScrollCount = 0; }

/* Vertex-animated actors (AnimBlendState): a frame-sequence node steps the
 * blend weight between two keyframes each tick. The frames before the next
 * tick blend the weight; when the tick moved on to the next keyframe pair,
 * they blend from the start of the new pair. */
#define MAX_SHAPE_BLENDS 64

typedef struct ShapeBlendTick {
    AnimBlendState *shown;
    u16 fromShape;
    u16 toShape;
    f32 weight;
    f32 live;
    f32 blended;
} ShapeBlendTick;

static ShapeBlendTick sShapeBlends[MAX_SHAPE_BLENDS];
static s32 sShapeBlendCount;

void PortInterpTweenShapeBlend(AnimBlendState *shown) {
    ShapeBlendTick *tick;
    s32 i;

    if (!PortTickFrame()) {
        return;
    }
    for (i = 0; i < sShapeBlendCount; i++) {
        if (sShapeBlends[i].shown == shown) {
            return;
        }
    }
    if (sShapeBlendCount == MAX_SHAPE_BLENDS) {
        return;
    }
    tick = &sShapeBlends[sShapeBlendCount];
    tick->shown = shown;
    tick->fromShape = shown->fromShape;
    tick->toShape = shown->toShape;
    tick->weight = shown->weight;
    AddTickMark(TICK_MARK_SHAPE_BLEND, sShapeBlendCount, shown, NULL, NULL);
    sShapeBlendCount++;
}

static BOOL BlendShapeBlend(s32 index, f32 t) {
    ShapeBlendTick *tick = &sShapeBlends[index];
    AnimBlendState *shown = tick->shown;
    f32 start;

    if (shown->fromShape == tick->fromShape && shown->toShape == tick->toShape) {
        start = tick->weight;
    } else if (shown->fromShape == tick->toShape) {
        start = 0.0f;
    } else {
        return FALSE;
    }
    tick->live = shown->weight;
    tick->blended = start + (tick->live - start) * t;
    shown->weight = tick->blended;
    return TRUE;
}

static void RestoreShapeBlend(s32 index) {
    ShapeBlendTick *tick = &sShapeBlends[index];

    if (tick->shown->weight == tick->blended) {
        tick->shown->weight = tick->live;
    }
}

static void ResetShapeBlends(void) { sShapeBlendCount = 0; }

/* The Snake's grass bursts: each tick moves and turns every blade and
 * rebuilds its corners and normals. The frames before the next tick blend
 * those points. */
#define MAX_GRASS_BURSTS 4

typedef struct GrassTick {
    Actor *actor;
    GrassBurst *burst;
    Vec from[BURST_PIECE_COUNT][5];
    Vec live[BURST_PIECE_COUNT][5];
} GrassTick;

static GrassTick sGrass[MAX_GRASS_BURSTS];
static s32 sGrassCount;

void PortInterpTweenGrass(Actor *actor, GrassBurst *burst) {
    GrassTick *tick;
    s32 i;

    if (!PortTickFrame()) {
        return;
    }
    for (i = 0; i < sGrassCount; i++) {
        if (sGrass[i].burst == burst) {
            return;
        }
    }
    if (sGrassCount == MAX_GRASS_BURSTS) {
        return;
    }
    tick = &sGrass[sGrassCount];
    tick->actor = actor;
    tick->burst = burst;
    for (i = 0; i < BURST_PIECE_COUNT; i++) {
        memcpy(tick->from[i], burst->pieces[i].points, sizeof(tick->from[i]));
    }
    AddTickMark(TICK_MARK_GRASS, sGrassCount, actor, burst, NULL);
    sGrassCount++;
}

static BOOL GrassAlive(const GrassTick *tick) {
    const GrassBurstExtraData *extra = tick->actor->extraData;

    return tick->actor->type != ACTOR_TYPE_NONE && extra != NULL && &extra->burst == tick->burst;
}

static BOOL BlendGrass(s32 index, f32 t) {
    GrassTick *tick = &sGrass[index];
    s32 i;
    s32 p;

    if (!GrassAlive(tick)) {
        return FALSE;
    }
    for (i = 0; i < BURST_PIECE_COUNT; i++) {
        BurstPiece *piece = &tick->burst->pieces[i];

        memcpy(tick->live[i], piece->points, sizeof(tick->live[i]));
        for (p = 0; p < 5; p++) {
            LerpVec(&piece->points[p], &tick->from[i][p], &tick->live[i][p], t);
        }
    }
    return TRUE;
}

static void RestoreGrass(s32 index) {
    GrassTick *tick = &sGrass[index];
    s32 i;

    if (!GrassAlive(tick)) {
        return;
    }
    for (i = 0; i < BURST_PIECE_COUNT; i++) {
        memcpy(tick->burst->pieces[i].points, tick->live[i], sizeof(tick->live[i]));
    }
}

static void ResetGrass(void) { sGrassCount = 0; }

/* An actor held at another's attach point (a frog in the Snake's mouth or on
 * a Salamander's back): each tick puts it where that point is on the
 * holder's pose. The holder usually moves its animation on after that, so on
 * each tick's frame the rider sits a tick's motion behind the point. The
 * frames before the next tick follow the point on the holder's blended pose,
 * offset by that lag (blended from the tick's start to its end), so the rider
 * moves with the holder and still lands where each tick's frame puts it. */
#define MAX_ATTACHED 4

typedef struct AttachTick {
    Actor *rider;
    Actor *host;
    u16 point;
    /* Set once the offsets below are worked out, on the first frame after
     * the tick. */
    BOOL haveOffsets;
    /* Where the game put the rider. Once it is thrown, the game still puts
     * it at the point each tick but then moves it on along its flight. */
    Vec placed;
    /* How far the rider sat from the point at the tick's start and end. */
    Vec fromOffset;
    Vec toOffset;
} AttachTick;

static AttachTick sAttached[MAX_ATTACHED];
static s32 sAttachedCount;

void PortInterpTweenAttach(Actor *rider, Actor *host, u16 point) {
    AttachTick *tick;
    s32 i;

    if (!PortTickFrame()) {
        return;
    }
    for (i = 0; i < sAttachedCount; i++) {
        if (sAttached[i].rider == rider) {
            return;
        }
    }
    if (sAttachedCount == MAX_ATTACHED) {
        return;
    }
    tick = &sAttached[sAttachedCount];
    tick->rider = rider;
    tick->host = host;
    tick->point = point;
    tick->haveOffsets = FALSE;
    tick->placed = rider->pos;
    AddTickMark(TICK_MARK_ATTACH, sAttachedCount, rider, host, NULL);
    sAttachedCount++;
}

/* The rider's blend, when it is a pool actor whose position was blended. */
static ActorBlend *AttachedRiderBlend(const AttachTick *tick) {
    s32 slot = tick->rider - sPool->slots;

    if (slot < 0 || slot >= sPool->highWater || !sBlends[slot].active) {
        return NULL;
    }
    return &sBlends[slot];
}

/* The parts of a holder that place its attach points. */
typedef struct HolderPose {
    Vec pos;
    Mtx33 rot;
    Vec scale;
    u32 animTime;
    Vec rootPos;
} HolderPose;

static void ReadHolderPose(HolderPose *pose, Actor *host, const ModelExtraData *model) {
    pose->pos = host->pos;
    memcpy(pose->rot, host->rotMtx, sizeof(Mtx33));
    pose->scale = host->scale;
    pose->animTime = model->animTime;
    pose->rootPos = model->rootPos;
}

static void WriteHolderPose(Actor *host, ModelExtraData *model, const HolderPose *pose) {
    host->pos = pose->pos;
    memcpy(host->rotMtx, pose->rot, sizeof(Mtx33));
    host->scale = pose->scale;
    model->animTime = pose->animTime;
    model->rootPos = pose->rootPos;
}

static BOOL AttachPointAt(AttachTick *tick, ModelExtraData *model, const HolderPose *pose, Vec *out) {
    u16 point = tick->point;

    WriteHolderPose(tick->host, model, pose);
    return GetAttachPointPositions(tick->host, 1, &point, out, FALSE) != 0;
}

/* Works out how far the rider sat from the point at the tick's start and
 * end, posing the holder as it was then. Leaves the holder as it found it. */
static BOOL AttachOffsets(AttachTick *tick, ModelExtraData *model, ActorBlend *riderBlend) {
    Actor *host = tick->host;
    s32 hostSlot = host - sPool->slots;
    s32 riderSlot = tick->rider - sPool->slots;
    const ActorTick *hostTick;
    const ActorBlend *hostBlend;
    HolderPose blended;
    HolderPose start;
    HolderPose end;
    Vec from;
    Vec to;
    BOOL ok;

    if (hostSlot < 0 || hostSlot >= sPool->highWater) {
        return FALSE;
    }
    hostTick = &sTicks[hostSlot];
    if (hostTick->type != host->type || !hostTick->animated || hostTick->animIndex != model->animIndex) {
        return FALSE;
    }
    ReadHolderPose(&blended, host, model);
    start = blended;
    start.pos = hostTick->pos;
    memcpy(start.rot, hostTick->rot, sizeof(Mtx33));
    if (hostTick->scaled) {
        start.scale = hostTick->scale;
    }
    start.animTime = hostTick->animTime;
    start.rootPos = hostTick->rootPos;
    end = blended;
    hostBlend = &sBlends[hostSlot];
    if (hostBlend->active) {
        end.pos = hostBlend->pos;
        memcpy(end.rot, hostBlend->rot, sizeof(Mtx33));
        if (hostBlend->scaled) {
            end.scale = hostBlend->scale;
        }
        end.animTime = hostBlend->animTime;
        end.rootPos = hostBlend->rootPos;
    }
    ok = AttachPointAt(tick, model, &start, &from) && AttachPointAt(tick, model, &end, &to);
    WriteHolderPose(host, model, &blended);
    if (!ok) {
        return FALSE;
    }
    SubVec(&tick->fromOffset, &from, &sTicks[riderSlot].pos);
    SubVec(&tick->toOffset, &to, &riderBlend->pos);
    tick->haveOffsets = TRUE;
    return TRUE;
}

static BOOL BlendAttach(s32 index, f32 t) {
    AttachTick *tick = &sAttached[index];
    ActorBlend *blend = AttachedRiderBlend(tick);
    ModelExtraData *model;
    u16 point = tick->point;
    Vec offset;
    Vec pos;

    if (blend == NULL || tick->host->type == ACTOR_TYPE_NONE || blend->pos.x != tick->placed.x ||
        blend->pos.y != tick->placed.y || blend->pos.z != tick->placed.z) {
        return FALSE;
    }
    model = AnimatedModel(tick->host);
    if (model == NULL || (!tick->haveOffsets && !AttachOffsets(tick, model, blend)) ||
        !GetAttachPointPositions(tick->host, 1, &point, &pos, FALSE)) {
        return FALSE;
    }
    LerpVec(&offset, &tick->fromOffset, &tick->toOffset, t);
    SubVec(&pos, &pos, &offset);
    /* The actor restore puts the live position back. */
    tick->rider->pos = pos;
    blend->blendedPos = pos;
    return TRUE;
}

static void RestoreAttach(s32 index) { (void) index; }

static void ResetAttached(void) { sAttachedCount = 0; }

/* A "drawn this frame" bit that the game clears each tick (the Bubble
 * Ghost draws its bubble once, from whichever of its primitives comes
 * first). Each frame before the next tick clears it again, or only the
 * first frame of a tick would draw. */
#define MAX_FRAME_FLAGS 16

typedef struct FrameFlagTick {
    u16 *flags;
    u16 bit;
} FrameFlagTick;

static FrameFlagTick sFrameFlags[MAX_FRAME_FLAGS];
static s32 sFrameFlagCount;

void PortInterpFrameFlag(u16 *flags, u16 bit) {
    s32 i;

    if (!PortTickFrame()) {
        return;
    }
    for (i = 0; i < sFrameFlagCount; i++) {
        if (sFrameFlags[i].flags == flags && sFrameFlags[i].bit == bit) {
            return;
        }
    }
    if (sFrameFlagCount == MAX_FRAME_FLAGS) {
        return;
    }
    sFrameFlags[sFrameFlagCount].flags = flags;
    sFrameFlags[sFrameFlagCount].bit = bit;
    AddTickMark(TICK_MARK_FRAME_FLAG, sFrameFlagCount, flags, NULL, NULL);
    sFrameFlagCount++;
}

static BOOL BlendFrameFlag(s32 index, f32 t) {
    (void) t;
    *sFrameFlags[index].flags &= ~sFrameFlags[index].bit;
    return FALSE;
}

static void RestoreFrameFlag(s32 index) { (void) index; }

/* A frame drawn at the tick itself (the Wii's in-between frame, or any
 * frame at a whole tick) isn't blended, but still draws again. */
static void ClearFrameFlags(void) {
    s32 i;

    for (i = 0; i < sFrameFlagCount; i++) {
        BlendFrameFlag(i, 1.0f);
    }
}

static void ResetFrameFlags(void) { sFrameFlagCount = 0; }

/* A rotation the game turns a little each tick (a Bottle Cap the player
 * turns in the gallery). The frames before the next tick blend the turn. */
#define MAX_ROTATIONS 4

typedef struct RotationTick {
    Mtx44Ptr mtx;
    Mtx33 from;
    Mtx33 live;
    Mtx33 blended;
} RotationTick;

static RotationTick sRotations[MAX_ROTATIONS];
static s32 sRotationCount;

static void Mtx44ToRows(Mtx33 out, Mtx44 m) {
    s32 i;

    for (i = 0; i < 3; i++) {
        out[i][0] = m[i][0];
        out[i][1] = m[i][1];
        out[i][2] = m[i][2];
    }
}

static void RowsToMtx44(Mtx44 out, Mtx33 m) {
    s32 i;

    for (i = 0; i < 3; i++) {
        out[i][0] = m[i][0];
        out[i][1] = m[i][1];
        out[i][2] = m[i][2];
    }
}

void PortInterpTweenRotation(Mtx44Ptr mtx) {
    RotationTick *tick;
    s32 i;

    if (!PortTickFrame()) {
        return;
    }
    for (i = 0; i < sRotationCount; i++) {
        if (sRotations[i].mtx == mtx) {
            return;
        }
    }
    if (sRotationCount == MAX_ROTATIONS) {
        return;
    }
    tick = &sRotations[sRotationCount];
    tick->mtx = mtx;
    Mtx44ToRows(tick->from, mtx);
    AddTickMark(TICK_MARK_ROTATION, sRotationCount, mtx, NULL, NULL);
    sRotationCount++;
}

static BOOL BlendRotation(s32 index, f32 t) {
    RotationTick *tick = &sRotations[index];

    Mtx44ToRows(tick->live, tick->mtx);
    if (!BlendRows(tick->blended, tick->from, tick->live, t)) {
        return FALSE;
    }
    RowsToMtx44(tick->mtx, tick->blended);
    return TRUE;
}

static void RestoreRotation(s32 index) {
    RotationTick *tick = &sRotations[index];
    Mtx33 shown;

    Mtx44ToRows(shown, tick->mtx);
    if (memcmp(shown, tick->blended, sizeof(Mtx33)) == 0) {
        RowsToMtx44(tick->mtx, tick->live);
    }
}

static void ResetRotations(void) { sRotationCount = 0; }

/* Each kind of tick mark: blend returns whether it blended the record.
 * Blend and restore may only touch game memory their record passed to
 * AddTickMark (see there); anything reached that wasn't passed is not
 * protected from being freed. */
typedef struct TickMarkKind {
    BOOL (*blend)(s32 index, f32 t);
    void (*restore)(s32 index);
    void (*reset)(void);
} TickMarkKind;

static const TickMarkKind kTickMarks[TICK_MARK_KIND_COUNT] = {
    [TICK_MARK_TWEEN] = {BlendTween, RestoreTween, ResetTweens},
    [TICK_MARK_PATH] = {BlendPath, RestorePath, ResetPaths},
    [TICK_MARK_WEB] = {BlendWeb, RestoreWeb, ResetWebs},
    [TICK_MARK_TEXTURE_SPIN] = {BlendTextureSpin, RestoreTextureSpin, ResetTextureSpins},
    [TICK_MARK_UV_SCROLL] = {BlendUvScroll, RestoreUvScroll, ResetUvScrolls},
    [TICK_MARK_SHAPE_BLEND] = {BlendShapeBlend, RestoreShapeBlend, ResetShapeBlends},
    [TICK_MARK_GRASS] = {BlendGrass, RestoreGrass, ResetGrass},
    [TICK_MARK_ATTACH] = {BlendAttach, RestoreAttach, ResetAttached},
    [TICK_MARK_FRAME_FLAG] = {BlendFrameFlag, RestoreFrameFlag, ResetFrameFlags},
    [TICK_MARK_ROTATION] = {BlendRotation, RestoreRotation, ResetRotations},
};

static void BlendTickMarks(f32 t) {
    s32 i;

    for (i = 0; i < sMarkCount; i++) {
        TickMark *mark = &sMarks[i];

        mark->blended = mark->live && kTickMarks[mark->kind].blend(mark->index, t);
    }
}

static void RestoreTickMark(TickMark *mark) {
    if (mark->blended) {
        mark->blended = FALSE;
        kTickMarks[mark->kind].restore(mark->index);
    }
}

static void RestoreTickMarks(void) {
    s32 i;

    for (i = 0; i < sMarkCount; i++) {
        RestoreTickMark(&sMarks[i]);
    }
}

static void DropTickMarks(void) {
    s32 i;

    for (i = 0; i < TICK_MARK_KIND_COUNT; i++) {
        kTickMarks[i].reset();
    }
    sMarkCount = 0;
}

void PortInterpZoneFree(void *ptr, u32 size) {
    const u8 *start = ptr;
    s32 i;
    s32 r;

    for (i = 0; i < sMarkCount; i++) {
        TickMark *mark = &sMarks[i];

        for (r = 0; r < TICK_MARK_REFS && mark->live; r++) {
            const u8 *ref = mark->refs[r];

            if (ref != NULL && ref >= start && ref < start + size) {
                /* Put back while the block is still there. */
                RestoreTickMark(mark);
                mark->live = FALSE;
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
    DropTickMarks();
    if (scene == NULL || !UsePool(scene->actorPool)) {
        sHaveTick = FALSE;
        return;
    }
    sLiveCount = 0;
    for (i = 0; i < sPool->highWater; i++) {
        Actor *actor = &sPool->slots[i];
        ActorTick *tick = &sTicks[i];
        ModelExtraData *model;

        tick->type = actor->type;
        if (actor->type == ACTOR_TYPE_NONE) {
            continue;
        }
        sLiveSlots[sLiveCount++] = i;
        model = AnimatedModel(actor);
        tick->pos = actor->pos;
        memcpy(tick->rot, actor->rotMtx, sizeof(Mtx33));
        /* A particle node keeps its tasks where other actors keep a scale. */
        tick->scaled = actor->type != ACTOR_TYPE_PARTICLE;
        if (tick->scaled) {
            tick->scale = actor->scale;
        }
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
    DropTickMarks();
}

void PortInterpSetAlpha(f32 alpha) { sAlpha = alpha; }

/* The animation time `t` of the way from the last tick's to this one's, or
 * FALSE when the animation changed or ran backwards. An animation that went
 * past its end and started over (each stroke of the salamander's swim) is
 * blended across the restart; `wrapped` says so. */
static BOOL BlendAnimTime(u32 *out, BOOL *wrapped, const ActorTick *tick, const ModelExtraData *model, f32 t) {
    u32 from = tick->animTime;
    u32 to = model->animTime;
    u32 duration = (u32) model->animDuration;
    u32 step;

    *wrapped = FALSE;
    if (tick->animIndex != model->animIndex) {
        return FALSE;
    }
    if (to >= from) {
        *out = from + (u32) ((f32) (to - from) * t);
        return TRUE;
    }
    /* Only an animation that ran past its end by the tick's own step
     * started over, by looping or by the game playing it again once it
     * held at its end (each round of the snake's shake); anything else is
     * the game restarting it, which snaps. */
    if (from > duration || model->animSpeed <= 0.0f) {
        return FALSE;
    }
    step = duration - from + to;
    if (step > (u32) (s32) (1000.0f * (model->animSpeed * sTickScene->frameDt))) {
        return FALSE;
    }
    *out = from + (u32) ((f32) step * t);
    if (*out > duration) {
        *out -= duration;
    }
    *wrapped = TRUE;
    return TRUE;
}

/* Whether a held actor's position comes from its holder (an ATTACH mark):
 * it is blended even when it didn't move over the tick. */
static BOOL HeldRider(const Actor *actor) {
    s32 i;

    for (i = 0; i < sAttachedCount; i++) {
        if (sAttached[i].rider == actor) {
            return TRUE;
        }
    }
    return FALSE;
}

/* Whether the actor ended the tick as it began it, so blending would only
 * write back what is already there. */
static BOOL ActorUnchanged(Actor *actor, ActorTick *tick) {
    ModelExtraData *model;

    if (actor->pos.x != tick->pos.x || actor->pos.y != tick->pos.y || actor->pos.z != tick->pos.z ||
        !SameRows(tick->rot, actor->rotMtx)) {
        return FALSE;
    }
    if (tick->scaled && (actor->flags & ACTOR_FLAG_SCALED) &&
        (actor->scale.x != tick->scale.x || actor->scale.y != tick->scale.y || actor->scale.z != tick->scale.z)) {
        return FALSE;
    }
    model = AnimatedModel(actor);
    if (model != NULL && tick->animated &&
        (model->animTime != tick->animTime || model->rootPos.x != tick->rootPos.x ||
         model->rootPos.y != tick->rootPos.y || model->rootPos.z != tick->rootPos.z)) {
        return FALSE;
    }
    return !HeldRider(actor);
}

static void BlendActor(s32 i, f32 t) {
    Actor *actor = &sPool->slots[i];
    ActorTick *tick = &sTicks[i];
    ActorBlend *blend = &sBlends[i];
    ModelExtraData *model;

    if (actor->type != tick->type || SquareDistVec(&actor->pos, &tick->pos) > JUMP_DISTANCE * JUMP_DISTANCE ||
        ActorUnchanged(actor, tick)) {
        return;
    }
    blend->active = TRUE;
    sActiveSlots[sActiveCount++] = i;
    blend->pos = actor->pos;
    memcpy(blend->rot, actor->rotMtx, sizeof(Mtx33));
    LerpVec(&actor->pos, &tick->pos, &blend->pos, t);
    blend->blendedPos = actor->pos;
    /* Drawing reads an actor's rows whether or not it is flagged rotated
     * (the flag is for collision), and some turn without it, like the
     * world carousel. A particle node turns too when its tasks are in its
     * own space, like the lights that circle a hole. */
    if (!SameRows(tick->rot, blend->rot)) {
        Mtx33 rot;

        if (BlendRows(rot, tick->rot, blend->rot, t)) {
            memcpy(actor->rotMtx, rot, sizeof(Mtx33));
        }
    }
    memcpy(blend->blendedRot, actor->rotMtx, sizeof(Mtx33));
    blend->scaled = tick->scaled && (actor->flags & ACTOR_FLAG_SCALED);
    if (blend->scaled) {
        blend->scale = actor->scale;
        LerpVec(&actor->scale, &tick->scale, &blend->scale, t);
        blend->blendedScale = actor->scale;
    }
    model = AnimatedModel(actor);
    blend->animTime = 0;
    blend->blendedAnimTime = 0;
    if (model != NULL && tick->animated) {
        u32 time;
        BOOL wrapped;

        blend->animTime = model->animTime;
        blend->rootPos = model->rootPos;
        if (BlendAnimTime(&time, &wrapped, tick, model, t)) {
            model->animTime = time;
            if (wrapped) {
                /* The root jumps back at the restart, so it is read at the
                 * blended time instead. */
                EvaluateAnimChannel(model->skeleton, model->animIndex & ANIM_INDEX_MASK, time);
                model->rootPos = *(Vec *) model->skeleton->root->mtx[3];
            } else {
                LerpVec(&model->rootPos, &tick->rootPos, &blend->rootPos, t);
            }
        }
        blend->blendedAnimTime = model->animTime;
    }
}

/* Where two cameras' lines of sight come closest, if both look toward it
 * from in front: the point a camera turning between them orbits. */
static BOOL CameraPivot(Vec *pivot, SceneCamera *from, SceneCamera *to) {
    Vec w;
    Vec a;
    Vec b;
    f32 cosine = DotVec(&from->forward, &to->forward);
    f32 denom = 1.0f - cosine * cosine;
    f32 d;
    f32 e;
    f32 s;
    f32 u;

    /* Lines of sight that are nearly parallel meet nowhere useful. */
    if (denom < CAMERA_PIVOT_MIN_SIN * CAMERA_PIVOT_MIN_SIN) {
        return FALSE;
    }
    SubVec(&w, &from->eye, &to->eye);
    d = DotVec(&from->forward, &w);
    e = DotVec(&to->forward, &w);
    s = (cosine * e - d) / denom;
    u = (e - cosine * d) / denom;
    if (s <= 0.0f || u <= 0.0f || s > CAMERA_PIVOT_RANGE || u > CAMERA_PIVOT_RANGE) {
        return FALSE;
    }
    ScaleAddVec(&a, &from->forward, s, &from->eye);
    ScaleAddVec(&b, &to->forward, u, &to->eye);
    /* Lines that pass well wide of each other don't share a turning point. */
    if (SquareDistVec(&a, &b) > CAMERA_PIVOT_MISS * CAMERA_PIVOT_MISS) {
        return FALSE;
    }
    LerpVec(pivot, &a, &b, 0.5f);
    return TRUE;
}

/* The camera's eye relative to `pivot`, in the camera's own axes. */
static void EyeInCameraAxes(Vec *out, SceneCamera *camera, Vec *pivot) {
    Vec v;

    SubVec(&v, &camera->eye, pivot);
    out->x = DotVec(&camera->right, &v);
    out->y = DotVec(&camera->up, &v);
    out->z = DotVec(&camera->forward, &v);
}

/* Blends a camera. One that turns about a point (orbiting the player while
 * aiming) keeps its place relative to that point as it turns, so the eye
 * swings around it with the view instead of cutting across. */
static BOOL BlendCamera(SceneCamera *out, SceneCamera *from, SceneCamera *to, f32 t) {
    Vec pivot;

    if (SquareDistVec(&from->eye, &to->eye) > JUMP_DISTANCE * JUMP_DISTANCE) {
        return FALSE;
    }
    if (DotVec(&from->forward, &to->forward) < CAMERA_TURN_COS) {
        return FALSE;
    }
    if (!BlendRows(out->basis, from->basis, to->basis, t)) {
        memcpy(out->basis, to->basis, sizeof(Mtx33));
        LerpVec(&out->eye, &from->eye, &to->eye, t);
    } else if (CameraPivot(&pivot, from, to)) {
        Vec a;
        Vec b;
        Vec local;

        EyeInCameraAxes(&a, from, &pivot);
        EyeInCameraAxes(&b, to, &pivot);
        LerpVec(&local, &a, &b, t);
        out->eye = pivot;
        ScaleAddVec(&out->eye, &out->right, local.x, &out->eye);
        ScaleAddVec(&out->eye, &out->up, local.y, &out->eye);
        ScaleAddVec(&out->eye, &out->forward, local.z, &out->eye);
    } else {
        LerpVec(&out->eye, &from->eye, &to->eye, t);
    }
    return TRUE;
}

void PortInterpBlend(void) {
    Scene *scene = g_scene;
    f32 t = sAlpha;
    s32 i;

    if (!sBlended && !PortTickFrame() && sHaveTick && scene != NULL && scene == sTickScene && scene->actorPool == sPool) {
        ClearFrameFlags();
    }
    if (sBlended || !sHaveTick || t >= 1.0f || scene == NULL || scene != sTickScene ||
        scene->actorPool != sPool) {
        return;
    }
    sBlended = TRUE;
    sActiveCount = 0;
    for (i = 0; i < sLiveCount; i++) {
        BlendActor(sLiveSlots[i], t);
    }
    for (i = 0; i < SCENE_SLOT_COUNT; i++) {
        SceneCamera *camera = &scene->views[i].camera;

        sCameraLive[i] = *camera;
        sCameraBlended[i] = BlendCamera(camera, &sCameraTicks[i], &sCameraLive[i], t);
        sCameraWritten[i] = *camera;
    }
    /* Effects drawn from the scene's clock (texture scrolls, pulses) move
     * on between ticks too. */
    BlendParticles(t);
    BlendValues(t);
    BlendTickMarks(t);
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
    for (i = 0; i < sActiveCount; i++) {
        Actor *actor = &sPool->slots[sActiveSlots[i]];
        ActorBlend *blend = &sBlends[sActiveSlots[i]];
        ModelExtraData *model;

        blend->active = FALSE;
        /* Drawing code that moved, turned or scaled the actor itself (the
         * planet select's planets grow and spin as they are drawn) keeps
         * what it set. */
        if (actor->pos.x == blend->blendedPos.x && actor->pos.y == blend->blendedPos.y &&
            actor->pos.z == blend->blendedPos.z) {
            actor->pos = blend->pos;
        }
        if (SameRows(actor->rotMtx, blend->blendedRot)) {
            memcpy(actor->rotMtx, blend->rot, sizeof(Mtx33));
        }
        if (blend->scaled && actor->scale.x == blend->blendedScale.x && actor->scale.y == blend->blendedScale.y &&
            actor->scale.z == blend->blendedScale.z) {
            actor->scale = blend->scale;
        }
        model = AnimatedModel(actor);
        if (model != NULL && model->animTime == blend->blendedAnimTime) {
            model->animTime = blend->animTime;
            model->rootPos = blend->rootPos;
        }
    }
    for (i = 0; i < SCENE_SLOT_COUNT; i++) {
        /* Drawing code that placed the camera itself (the world hub's
         * turns) keeps it. */
        if (sCameraBlended[i] &&
            memcmp(&scene->views[i].camera, &sCameraWritten[i], sizeof(SceneCamera)) == 0) {
            scene->views[i].camera = sCameraLive[i];
        }
        sCameraBlended[i] = FALSE;
    }
    if (sElapsedBlended) {
        scene->elapsedTime = sElapsedLive;
        sElapsedBlended = FALSE;
    }
    RestoreParticles();
    RestoreValues();
    RestoreTickMarks();
    RestoreWidgets();
}
