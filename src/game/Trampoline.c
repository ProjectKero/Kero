#include <dolphin/types.h>
#include <stddef.h>
#include <float.h>
#include <dolphin/mtx.h>
#include <string.h>

#include "doom/z_zone.h"
#include "game/Planet.h"
#include "game/Actor.h"
#include "game/ShapeTable.h"
#include "game/ProjectileSweep.h"
#include "game/DolphinRuntimeState.h"
#include "game/Trampoline.h"
#include "game/Vec3Math.h"
#include "game/TrigPoly.h"
#include "game/FastSqrt.h"
#include "game/FrogMovement.h"
#include "game/GameState.h"
#include "game/SoundPlayback.h"
#include "game/PsVec.h"
#include "game/ShapeSkinning.h"
#include "game/ModelExtraData.h"
#include "game/SaveSlotState.h"
#include "game/Scene.h"
#include "game/ShapeRecord.h"
#include "game/TrampolineExtraData.h"
#include "game/KeroNatives.h"
#include "game/fabsf.h"
#include <dolphin/os/OSCache.h>
#include "game/MotionSweep.h"


#include "game/RandomAndFloatSplitUtils.h"
#include "game/ActorTreeOps.h"
#include "game/ActorCode.h"
#include "game/DispatchActorHit.h"
#include "game/ActorEvent.h"
#include "game/ActorShape.h"
#include "game/SplatVec.h"
#include "game/SfxIds.h"
#include "game/MathConstants.h"
#include "game/PortHooks.h"

s32 g_ringShapeIndex = -1;
s32 g_ringTargetShapeIndex = -1;

Actor *g_spiderWebCandidates[30];

s32 g_spiderLoadCount[2];
s32 g_spiderCount;
Actor *g_spiders[2];
s32 g_spiderWebCandidateCount;
s32 g_spiderWebIndex[2];
Actor *g_currentSpiderweb;
s32 g_spidersSettled;


/* One triangle of the ring shape's index stream: the vertex indices of its
 * three corners (the centre fan; vertex 0 is the centre). */
typedef struct {
    u16 v0;
    u16 v1;
    u16 v2;
} FanIndexEntry;

/* One quad of the ring shape's index stream: the vertex indices of its four
 * corners, joining a ring to the next one out. */
typedef struct {
    u16 v0;
    u16 v1;
    u16 v2;
    u16 v3;
} QuadIndexEntry;

/* The ring shape: a centre vertex and four rings of eight. */
#define RING_SHAPE_VERTICES 33
#define RING_SHAPE_FANS 8   /* the centre to the first ring */
#define RING_SHAPE_QUADS 24 /* each ring to the next one out */

/* What follows the ring shape's vertices: the triangle and quad counts,
 * then their index streams. */
typedef struct RingShapeIndices {
    u16 fanCount;
    u16 quadCount;
    FanIndexEntry fans[RING_SHAPE_FANS];
    QuadIndexEntry quads[RING_SHAPE_QUADS];
} RingShapeIndices;

/* The index streams after `shape`'s vertices. */
#define RingShapeIndicesOf(shape) ((RingShapeIndices *) &(shape)->firstPrimitive.vertices[RING_SHAPE_VERTICES])

/* The whole ring shape record: header, one primitive, its vertices and
 * index streams. */
#define RING_SHAPE_SIZE \
    (offsetof(ShapeRecord, firstPrimitive.vertices) + RING_SHAPE_VERTICES * sizeof(ShapeVertex) + sizeof(RingShapeIndices))

static s32 StepSpiderwebRebound(Scene *scene, Actor *actor, TrampolineExtraData *web);

/**
 * @note Address: 0x80086658
 * @note Size: 0x158
 *
 * Sets `actor` up as a spiderweb trampoline: installs ResetSpidersSettled
 * as its callback, allocates its TrampolineExtraData and stores `radius` and
 * `launchPower` there. The first trampoline builds the two shared ring shapes
 * (g_ringShapeIndex and g_ringTargetShapeIndex, from the actor's original
 * shape's texture); every trampoline then draws with the first. The extents
 * become a fixed flat box, a radius other than 1 scales the actor uniformly,
 * and the parent group is flagged. Called by OpInitTrampoline and by
 * InitTargetWeb.
 */
void InitTrampoline(Actor *actor, f32 radius, f32 launchPower) {
    ShapeTable *table = g_scene->shapeTable;
    u16 shapeIdx = actor->shapeIndex;
    TrampolineExtraData *extra;
    ShapeRecord *shape = table->entries[shapeIdx].shape;

    actor->callback = ResetSpidersSettled;
    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_TRAMPOLINE);

    extra = actor->extraData;
    extra->radius = radius;
    extra->launchPower = launchPower;
    extra->hasSpider = 0;
    extra->state = SPIDERWEB_DONE;

    {
        s32 cached = g_ringShapeIndex;

        if (cached == -1) {
            g_ringShapeIndex = CreateActorRingShapeRecord(shape->firstPrimitive.textureId, 1.0f);
            g_ringTargetShapeIndex = CreateActorRingShapeRecord(shape->firstPrimitive.textureId, 1.0f);
            cached = g_ringShapeIndex;
        }

        actor->shapeIndex = cached;
    }

    actor->extentMax.x = 1.0f;
    actor->extentMax.y = 0.0f;
    actor->extentMax.z = 1.0f;
    actor->extentMin.x = -1.0f;
    actor->extentMin.y = -0.1f;
    actor->extentMin.z = -1.0f;

    if (1.0f != radius) {
        actor->scale.x = radius;
        actor->scale.y = radius;
        actor->scale.z = radius;
        actor->flags |= ACTOR_FLAG_SCALED;
    }

    actor->flags |= ACTOR_FLAG_NO_FADE;
    FlagParentGroup(actor);

    {
        f32 storedB = extra->radius;

        extra->normalY = storedB / 4.0f + PI_F * storedB / 8.0f;
    }
}

/**
 * @note Address: 0x80086648
 * @note Size: 0x10
 *
 * Resets g_spidersSettled to 0 and returns 1. InitTrampoline installs
 * it as the spiderweb's callback.
 */
BOOL ResetSpidersSettled(Actor *actor, void *item) {
    g_spidersSettled = 0;
    return 1;
}

/**
 * @note Address: 0x80086624
 * @note Size: 0x54
 *
 * Resets 6 s32 globals: g_ringShapeIndex/g_ringTargetShapeIndex to -1,
 * g_spidersSettled/g_currentSpiderweb/g_spiderCount/g_spiderLoadCount to 0. Called
 * by ResetLevelExitState (game/EasingAndBasis.c), called
 * unconditionally as the first step of ExitLevelState
 * (ExitLevelState).
 */
void ResetSpiderGlobals(void) {
    g_ringShapeIndex = -1;
    g_ringTargetShapeIndex = -1;
    g_currentSpiderweb = NULL;
    g_spiderLoadCount[0] = 0;
    g_spiderCount = 0;
    g_spidersSettled = 0;
}

/**
 * @note Address: 0x8008647C
 * @note Size: 0x1A8
 *
 * Empties the web pool of AddSpiderWebCandidate and loads g_spiders with the
 * actors of the `count` render slot handles that start at 1-based slot
 * `firstSlot`, then remembers `count` in g_spiderLoadCount. The actors are the course's spider models
 * (kind 10: g_spider.msf and the like), which the script places under 1 or 2 random webs; the green
 * and fire courses and space1 to space3 do this, always for 1 or 2 spiders (green4 for exactly 1).
 */
void LoadSpiders(s32 firstSlot, s32 count) {
    s32 i;

    for (i = 0; (s32) i < 30; i++) {
        g_spiderWebCandidates[i] = NULL;
    }
    g_spiderWebCandidateCount = 0;
    for (i = 0; i < count; i++) {
        g_spiders[i] = g_actorTable[firstSlot - 1 + i];
    }
    g_spiderLoadCount[0] = count;
}

/**
 * @note Address: 0x8008645C
 * @note Size: 0x20
 *
 * Pushes `actor` onto the end of the g_spiderWebCandidates pool and bumps its
 * count (g_spiderWebCandidateCount). LoadSpiders empties the pool, and
 * PlaceSpidersUnderRandomWebs draws from it at random.
 */
void AddSpiderWebCandidate(Actor *actor) {
    g_spiderWebCandidates[g_spiderWebCandidateCount++] = actor;
}

/**
 * @note Address: 0x80086384
 * @note Size: 0xD8
 *
 * Draws `count` distinct random webs from g_spiderWebCandidates (one
 * whose short flag at extraData+0x2E is not yet 1), records the drawn index
 * and marks the web, moves the next spider onto the web's
 * position with its 0x40 flag cleared, snaps it to the ground and restarts
 * its animation 0.
 */
void PlaceSpidersUnderRandomWebs(s32 count) {
    s32 i;

    g_spiderCount = 0;
    for (i = 0; i < count; i++) {
        Actor *web;
        s32 pick;
        TrampolineExtraData *webExtra;
        Actor *spider;
        s32 n;

        do {
            pick = MTRandomSmall() % g_spiderWebCandidateCount;
            web = g_spiderWebCandidates[pick];
            webExtra = web->extraData;
        } while (webExtra->hasSpider == 1);
        n = g_spiderCount;
        g_spiderWebIndex[n] = pick;
        spider = g_spiders[n];
        g_spiderCount = n + 1;
        spider->pos = web->pos;
        spider->flags &= ~ACTOR_FLAG_HIDDEN;
        SnapActorToGroundHeight(spider);
        SwitchAnimChannel(spider, 0);
        webExtra->hasSpider = 1;
    }
}

/**
 * @note Address: 0x80086378
 * @note Size: 0xC
 *
 * Returns the web's `hasSpider` flag (a u16 in its extra data at +0x2E).
 * The courses' web-landing scripts pass it as the variant of scoring event 3: 30 points for
 * an empty web, 60 for one with a spider under it.
 * Called by the script native OpIsSpiderUnderWeb.
 */
s32 IsSpiderUnderWeb(Actor *actor) {
    TrampolineExtraData *extraData = actor->extraData;
    return extraData->hasSpider;
}

/**
 * @note Address: 0x80086020
 * @note Size: 0x358
 *
 * The spring-back after a press: the pressed spoke rings at a period set by
 * the holder's weight, its swing dying away over six seconds, the holder
 * riding it. When the swing first goes upward the holder is launched (the
 * speed from the web's reach and the shot power, the angle from the
 * holder's own, kept between two limits). When the time is up the web is
 * done and the launch counts toward the 50-launch Bottle Cap. Returns 1
 * when the web is done.
 */
static s32 StepSpiderwebRebound(Scene *scene, Actor *actor, TrampolineExtraData *web) {
    f32 remaining;
    f32 amplitude;
    Actor *holder;
    s32 course;
    u16 count;

    web->timer = web->timer + scene->frameDt;
    holder = web->holder;
    remaining = 6.0f - web->timer;
    if (remaining <= 0.0f) {
        web->timer = 0.0f;
        web->amplitude = 0.0f;
        web->state = SPIDERWEB_DONE;
        StartActorEvent(actor, SPIDERWEB_EVENT_SETTLED);
        count = g_currentSaveSlot->webBounceCount;
        if (count < 50) {
            count++;
            g_currentSaveSlot->webBounceCount = count;
            if (count >= 50) {
                UnlockBottleCap(BOTTLE_CAP_SPIDER_WEB);
            }
        }
        return 1;
    }
    remaining = remaining / 6.0f;
    amplitude = web->amplitude * CosPoly(web->timer * FastSqrt(20.0f / web->mass));
    amplitude *= remaining;
    KERO_TWEEN_WEB(web, GetActorShape(actor), amplitude);
    SetSpiderwebSpokeDepth(web, GetActorShape(actor), web->spoke, amplitude);
    if (holder != NULL) {
        holder->pos.y = actor->scale.y * GetShapeVertexHeight(actor, web->spoke) + actor->pos.y;
    } else if (!(actor->flags & ACTOR_FLAG_SOLID)) {
        web->idleTimer = web->idleTimer + scene->frameDt;
        if (web->idleTimer >= 0.5f) {
            actor->flags |= ACTOR_FLAG_SOLID;
        }
    }
    if (amplitude > 0.0f && holder != NULL) {
        ModelExtraData *holderExtra = holder->extraData;
        MotionSweep *part = holderExtra->sweep;
        f32 angle;
        f32 speed;

        part->sideAccel = 0.0f;
        part->anchor = holderExtra->moveDir;
        NormalizeVec3(&part->anchor);
        angle = part->angle;
        if (angle >= -1e-07f) {
            angle = -DEG_TO_RAD(60.0f);
            speed = CalcProjectileSpeed(2.0f * web->radius, angle, web->mass);
        } else {
            f32 projected;

            if (angle < -DEG_TO_RAD(75.0f)) {
                angle = -DEG_TO_RAD(75.0f);
            }
            speed = web->launchPower * g_levelData->shot.power;
            projected = CalcProjectileSpeed(2.0f * web->radius, angle, web->mass);
            if (speed < projected) {
                speed = projected;
            }
        }
        course = g_levelData->courseIndex;
        if (course == COURSE_FROSTICLE_1 || (u32) (course - COURSE_FROSTICLE_2) <= 1 || course == COURSE_FROSTICLE_4) {
            PlaySfxAtPositionB(SFX_FROSTICLE_TRAMPOLINE_LAUNCH, &actor->pos, 20.0f);
        } else {
            PlaySfxAtPositionB(SFX_TRAMPOLINE_LAUNCH, &actor->pos, 20.0f);
        }
        LaunchFrog(holder, 0, speed, angle);
        web->holder = NULL;
        StartActorEvent(actor, SPIDERWEB_EVENT_LAUNCHED);
    }
    return 0;
}

/**
 * @note Address: 0x80085D84
 * @note Size: 0x29C
 *
 * Per-frame update of a spiderweb: while pressing, the frog sinks along a
 * cosine until the press time is up, then the web rebounds
 * (StepSpiderwebRebound); a finished web is put back to rest. Once per level
 * it also lets the spider actors play their first animation through, and
 * moves them onto their webIndex positions when it ends.
 */
void TickTrampoline(Scene *scene, Actor *actor) {
    Actor *holder;
    TrampolineExtraData *web = actor->extraData;
    s32 i;

    switch (web->state) {
    case SPIDERWEB_IDLE:
        break;
    case SPIDERWEB_PRESSING: {
        holder = web->holder;
        web->timer = web->timer + scene->frameDt;
        if (web->timer >= 0.8f) {
            web->timer = 0.0f;
            web->amplitude = web->depth;
            web->state = SPIDERWEB_REBOUND;
            StartActorEvent(actor, SPIDERWEB_EVENT_REBOUND);
        } else {
            KERO_TWEEN_WEB(web, GetActorShape(actor), web->depth * CosPoly(web->timer / 0.8f));
            SetSpiderwebSpokeDepth(web, GetActorShape(actor), web->spoke,
                                   web->depth * CosPoly(web->timer / 0.8f));
            holder->pos.y = actor->scale.y * GetShapeVertexHeight(actor, web->spoke) + actor->pos.y;
        }
        break;
    }
    case SPIDERWEB_REBOUND:
        StepSpiderwebRebound(scene, actor, web);
        break;
    case SPIDERWEB_DONE:
        actor->flags |= ACTOR_FLAG_SOLID;
        web->state = SPIDERWEB_IDLE;
        actor->shapeIndex = g_ringShapeIndex;
        if (g_currentSpiderweb == actor) {
            g_currentSpiderweb = NULL;
        }
        break;
    }
    if (g_spidersSettled == 0) {
        for (i = 0; i < g_spiderCount; i++) {
            Actor *spider = g_spiders[i];
            ModelExtraData *spiderExtra = spider->extraData;

            AdvanceAnimTimerAndEvaluate(spider, scene->frameDt);
            if (fabsf(spiderExtra->rootDelta.y) > 1e-07f) {
                Vec moved;

                ScaleAddVec(&moved, &spider->rot[2], spiderExtra->rootDelta.y, &spider->pos);
                spider->pos = moved;
            }
            if (!(spiderExtra->flags & MODEL_ANIM_HOLD)) {
                spiderExtra->flags |= MODEL_ANIM_HOLD;
            }
            if (spiderExtra->flags & MODEL_ANIM_DONE) {
                s32 webIndex = g_spiderWebIndex[i];

                spider->pos.x = g_spiderWebCandidates[webIndex]->pos.x;
                spider->pos.z = g_spiderWebCandidates[webIndex]->pos.z;
                spiderExtra->flags &= ~MODEL_ANIM_HOLD;
                SwitchAnimChannel(spider, 0);
            }
        }
        g_spidersSettled = 1;
    }
}

/* The distance from `b` to `a`. */
static inline f32 DistanceBetween(Vec *a, Vec *b) {
    Vec delta;

    SubVec(&delta, a, b);
    return ComputeDistance3D(&delta.x);
}

/* HitTrampoline's own copy of FindNearestShapePoint's search. */
static inline s32 FindNearestRingPoint(Actor *actor, Vec *pos) {
    s32 best = -1;
    ShapeVertex *points;
    ShapeVertex *vertex;
    TrampolineExtraData *extra = actor->extraData;
    ShapeRecord *shape = g_scene->shapeTable->entries[actor->shapeIndex].shape;
    f32 bestDist = FLT_MAX;
    Vec delta;
    Vec point;
    f32 dist;
    s32 i;

    points = shape->firstPrimitive.vertices;

    SubVec(&delta, pos, &actor->pos);
    delta.y = 0.0f;
    if (extra->radius < ComputeDistance3D(&delta.x)) {
        return -1;
    }
    vertex = points;
    for (i = 0; i < shape->firstPrimitive.vertexCount - 8; vertex++, i++) {
        point.x = vertex->pos.x;
        point.y = 0.0f;
        point.z = vertex->pos.z;
        ScaleVec(&point, &point, extra->radius);
        dist = SquareDistVec(&point, &delta);
        if (bestDist > dist) {
            bestDist = dist;
            best = i;
        }
    }
    return best;
}

/**
 * @note Address: 0x80085AD4
 * @note Size: 0x2B0
 *
 * The spiderweb's hit handler: a frog that lands within the web's reach
 * sinks into the nearest ring point, which starts the web pressing. The web
 * becomes the one the frog is on (a previous web is put to rest) and is
 * drawn with the ring shape. Returns 0 for a frog that can't be caught, 2
 * for a miss or when input is locked.
 */
s32 HitTrampoline(Actor *target, Actor *mover, Vec *moverPos) {
    ModelExtraData *moverExtra = mover->extraData;
    s32 spoke;
    s32 course;
    TrampolineExtraData *web;

    if (moverExtra->flags & MODEL_REWOUND) {
        return 0;
    }
    if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
        return 2;
    }
    spoke = FindNearestRingPoint(target, moverPos);
    if (spoke >= 0) {
        web = target->extraData;
        web->idleTimer = 0.0f;
        SetMovementPose(mover, MOVEMENT_POSE_CARRIED);
        web->holder = mover;
        moverExtra->lavaBounces = 0;
        web->timer = 0.0f;
        web->spoke = spoke;
        web->mass = moverExtra->scale;
        web->depth = -0.5f;
        web->state = SPIDERWEB_PRESSING;
        web->holderDistance = 30.0f * DistanceBetween(&moverExtra->prevPos, &web->holder->pos);
        StartActorEvent(target, SPIDERWEB_EVENT_LANDED);
        course = g_levelData->courseIndex;
        if (course == COURSE_FROSTICLE_1 || (u32) (course - COURSE_FROSTICLE_2) <= 1 || course == COURSE_FROSTICLE_4) {
            PlaySfxAtPositionB(SFX_FROSTICLE_TRAMPOLINE_PRESS, &mover->pos, 20.0f);
        } else {
            PlaySfxAtPositionB(SFX_TRAMPOLINE_PRESS, &mover->pos, 20.0f);
        }
        if (g_currentSpiderweb != NULL) {
            TrampolineExtraData *previous = g_currentSpiderweb->extraData;

            if (previous != web) {
                previous->state = SPIDERWEB_DONE;
            }
            g_currentSpiderweb->shapeIndex = g_ringShapeIndex;
        }
        g_currentSpiderweb = target;
        target->shapeIndex = g_ringTargetShapeIndex;
        target->flags &= ~ACTOR_FLAG_SOLID;
        return 1;
    }
    return 2;
}

/**
 * @note Address: 0x80085980
 * @note Size: 0x154
 *
 * Finds the point of the actor's shape (the shape table entry its shapeIndex
 * picks) nearest to `pos`, comparing on the ground plane after scaling
 * the points by the actor's extraData scale. Gives up with -1 when `pos`
 * is farther than that scale from the actor. Returns the point's index,
 * or -1 when none is close enough. The last 8 vertices are not searched.
 */
s32 FindNearestShapePoint(Actor *actor, Vec *pos) {
    ShapeRecord *shape = GetActorShape(actor);
    s32 best = -1;
    ShapeVertex *points = shape->firstPrimitive.vertices;
    ShapeVertex *vertex;
    TrampolineExtraData *extra = actor->extraData;
    f32 bestDist = FLT_MAX;
    Vec delta;
    Vec point;
    f32 dist;
    s32 i;

    SubVec(&delta, pos, &actor->pos);
    delta.y = 0.0f;
    if (extra->radius < ComputeDistance3D(&delta.x)) {
        return -1;
    }
    vertex = points;
    for (i = 0; i < shape->firstPrimitive.vertexCount - 8; vertex++, i++) {
        point.x = vertex->pos.x;
        point.y = 0.0f;
        point.z = vertex->pos.z;
        ScaleVec(&point, &point, extra->radius);
        dist = SquareDistVec(&point, &delta);
        if (bestDist > dist) {
            bestDist = dist;
            best = i;
        }
    }
    return best;
}

/**
 * @note Address: 0x800854B0
 * @note Size: 0x4D0
 *
 * Allocates a fresh RING_SHAPE_SIZE-byte "shape" record (Z_Malloc, memset to
 * 0xFF first), then:
 *  - fills a fixed AABB-ish box (extentMin/extentMax, independent of
 *    both arguments - always +-(4/sqrt(2)) on X/Z, +-2/sqrt(2) on Y),
 *    duplicated into a second copy 0x20 bytes later in the record,
 *  - stores `scale` at +0x1c (ShapeRecord.radius) and `texId` at +0x2e
 *    (its first primitive's textureId, which game/GetSceneTextureId.c
 *    reads back),
 *  - stamps a run of fixed constant fields (+0xc/0xd/0xe, +0x2c, +0x3c,
 *    +0x3e, +0x40, +0x44/0x48/0x4a, +0x4c/0x4d/0x4e, +0x50-0x58 (zero
 *    Vec), +0x5c-0x66),
 *  - builds a 32-vertex (4 rings * 8 points/ring) circular fan at +0x68:
 *    each ring's radius is `0.25*(ring+1)*scale` (a linear 0.25/0.5/
 *    0.75/1.0 ramp to the caller's own `scale`), each point's angle is
 *    `i * (pi/4)` via the SinCosPoly (a full 8-point
 *    octagon per ring), position (x,z) = (cos,sin)*radius with y=0, and
 *    a texture coordinate radially mapped into [0,1024] via the
 *    standard `1024*((cos_or_sin*ringFactor)+1)*0.5` transform (ringFactor
 *    being the SAME 0.25/0.5/0.75/1.0 ramp, not multiplied by scale) -
 *    i.e. a radial gradient UV, consistent with a bullseye/target-ring
 *    texture,
 *  - writes the index streams after the vertices: 8 triangles of the
 *    centre fan at +0x36c and 24 quads joining each ring to the next at
 *    +0x39c,
 *  - flushes the whole record from cache (DCFlushRange) and appends it
 *    to `g_scene->shapeTable` via AppendShapeTableEntry (game/ShapeTable.c),
 *    returning ITS return value (the new shape's own index)
 *    as this function's own result - this is the value
 *    InitTrampoline caches into
 *    g_ringShapeIndex/g_ringTargetShapeIndex and writes back into `actor->shapeIndex`.
 *
 * The box half-extent is 4.0f / FastSqrt(2.0f).
 */
s32 CreateActorRingShapeRecord(u16 texId, f32 scale) {
    s32 ring, i;
    ShapeVertex *vtx;
    FanIndexEntry *fan;
    QuadIndexEntry *quad;
    ShapeRecord *raw;
    ShapeRecord *entry;
    Vec *extentMin;
    Vec *extentMax;
    Vec *primMin;
    Vec *primMax;
    Vec *zeroVec;
    f32 diag;
    f32 angleStep = DEG_TO_RAD(45.0f);

    raw = Z_Malloc(RING_SHAPE_SIZE);
    entry = raw;
    extentMin = &entry->min;
    extentMax = &entry->max;
    primMin = &entry->firstPrimitive.min;
    primMax = &entry->firstPrimitive.max;
    zeroVec = &entry->firstPrimitive.vertices[0].pos;
    memset(raw, 0xFF, RING_SHAPE_SIZE);

    fan = RingShapeIndicesOf(entry)->fans;
    /* Artificial: the quads are reached past the fans, not through RingShapeIndices, kept for code generation. */
    quad = (QuadIndexEntry *) (fan + RING_SHAPE_FANS);

    diag = 4.0f / FastSqrt(2.0f);

    entry->primitiveCount = 1;
    entry->flags = SHAPE_RECORD_HEAP_OWNED;
    entry->kind = 1;
    entry->radius = scale;

    extentMax->x = diag;
    extentMax->y = 0.0f;
    extentMax->z = diag;

    extentMin->x = -diag;
    extentMin->y = -diag / 2.0f;
    extentMin->z = -diag;

    entry->firstPrimitive.flags = SHAPE_PRIMITIVE_TRANSLUCENT | SHAPE_PRIMITIVE_INDEXED_UVS;
    entry->firstPrimitive.unused2C = 1;
    entry->firstPrimitive.textureId = texId;
    entry->firstPrimitive.vertexCount = RING_SHAPE_VERTICES;
    entry->firstPrimitive.triangleCount = RING_SHAPE_FANS + RING_SHAPE_QUADS;
    entry->firstPrimitive.unused1E = 0x7a;
    entry->firstPrimitive.size = RING_SHAPE_SIZE - offsetof(ShapeRecord, firstPrimitive);

    *primMax = *extentMax;
    *primMin = *extentMin;

    entry->firstPrimitive.skinDataSize = 0;
    entry->firstPrimitive.uvCount = 0;
    entry->firstPrimitive.uvSetCount = 1;
    entry->firstPrimitive.unused2E = 0;
    RingShapeIndicesOf(entry)->fanCount = RING_SHAPE_FANS;
    RingShapeIndicesOf(entry)->quadCount = RING_SHAPE_QUADS;

    SplatVec(zeroVec, 0.0f);

    entry->firstPrimitive.vertices[0].v = 0x200;
    entry->firstPrimitive.vertices[0].u = 0x200;
    entry->firstPrimitive.vertices[0].normal.x = 0;
    entry->firstPrimitive.vertices[0].normal.y = 0x4000;
    entry->firstPrimitive.vertices[0].normal.z = 0;
    entry->firstPrimitive.vertices[0].normalW = 0;

    vtx = &entry->firstPrimitive.vertices[1];

    for (ring = 0; ring < 4; ring++) {
        f32 ringFactor = 0.25f * (ring + 1);
        f32 radius = ringFactor * scale;

        for (i = 0; i < 8; i++) {
            f32 s, c;

            SinCosPoly(&s, &c, i * angleStep);

            vtx->pos.x = c * radius;
            vtx->pos.y = 0.0f;
            vtx->pos.z = s * radius;
            vtx->normal.x = 0;
            vtx->normal.y = 0x4000;
            vtx->normal.z = 0;
            vtx->normalW = 0;
            vtx->u = (1024.0f * ((c * ringFactor) + 1.0f) / 2.0f);
            vtx->v = (1024.0f * ((s * ringFactor) + 1.0f) / 2.0f);
            vtx++;
        }
    }

    for (i = 0; i < 8; i++) {
        fan->v2 = 0;
        fan->v1 = (i + 1);
        fan->v0 = (i != 7) ? (i + 2) : 1;
        fan++;
    }

    for (ring = 0; ring < 3; ring++) {
        s32 first, lo;

        first = ring * 8 + 1;
        lo = ring * 8;

        for (i = 0; i < 8; i++) {
            if (i == 7) {
                quad->v0 = first;
                quad->v1 = (ring + 1) * 8 + 1;
                quad->v2 = (i + 1 + (ring + 1) * 8);
                quad->v3 = (i + 1 + lo);
            } else {
                quad->v0 = (i + 2 + lo);
                quad->v1 = (i + 2 + (ring + 1) * 8);
                quad->v2 = (i + 1 + (ring + 1) * 8);
                quad->v3 = (i + 1 + lo);
            }
            quad++;
        }
    }

    DCFlushRange(raw, RING_SHAPE_SIZE);
    return AppendShapeTableEntry(g_scene->shapeTable, raw);
}

/**
 * @note Address: 0x800851E0
 * @note Size: 0x2D0
 *
 * Presses the spiderweb's ring point `spoke` down to `depth` and drags the
 * rest of the ring's points with it, each by the share of `depth` that its
 * distance from the web's edge leaves (measured along whichever of x and z
 * it is farther out on, scaled by the web's radius). Then it rebuilds the
 * stored normals of the points from the heights it left, and flushes the
 * points to memory.
 */
void SetSpiderwebSpokeDepth(TrampolineExtraData *web, ShapeRecord *shape, s32 spoke, f32 depth) {
    ShapeVertex *pressed;
    ShapeVertex *vertex;
    Vec normal;
    Vec up;
    Vec down;
    Vec left;
    Vec right;
    Vec before;
    Vec after;
    Vec inner;
    Vec outer;
    s32 index;
    s32 innerIndex;
    s32 outerIndex;
    s32 ringStart;
    s32 ringEnd;
    s32 side;
    s32 ring;
    s32 i;
    ShapeVertex *vertices;

    vertices = shape->firstPrimitive.vertices;
    SetGQR6(PSVEC_GQR6_FIXED14);
    vertex = vertices;
    pressed = vertices + spoke;
    pressed->pos.y = depth;
    for (i = 0; i < 25; vertex++, i++) {
        if (i != spoke) {
            if (fabsf(vertex->pos.x - pressed->pos.x) > fabsf(vertex->pos.z - pressed->pos.z)) {
                f32 whole;
                f32 part;

                if (vertex->pos.x > pressed->pos.x) {
                    whole = web->radius - pressed->pos.x;
                    part = web->radius - vertex->pos.x;
                } else {
                    whole = web->radius + pressed->pos.x;
                    part = web->radius + vertex->pos.x;
                }
                vertex->pos.y = part * depth / whole;
            } else {
                f32 whole;
                f32 part;

                if (vertex->pos.z > pressed->pos.z) {
                    whole = web->radius - pressed->pos.z;
                    part = web->radius - vertex->pos.z;
                } else {
                    whole = web->radius + pressed->pos.z;
                    part = web->radius + vertex->pos.z;
                }
                vertex->pos.y = part * depth / whole;
            }
        }
    }

    S16VecToVecGQR6(&up, &vertices[1].normal);
    S16VecToVecGQR6(&down, &vertices[5].normal);
    S16VecToVecGQR6(&right, &vertices[8].normal);
    S16VecToVecGQR6(&left, &vertices[7].normal);
    normal.x = right.y - left.y;
    normal.z = up.y - down.y;
    normal.y = web->normalY;
    NormalizeVec3(&normal);
    VecToS16VecGQR6(&vertices[0].normal, &normal);

    for (ring = 0, ringStart = 0, ringEnd = 8; ring < 3; ring++, ringStart += 8, ringEnd += 8) {
        index = ringStart;
        innerIndex = (ring - 1) * 8;
        outerIndex = (ring + 1) * 8;

        for (side = 0; side < 8; index++, innerIndex++, outerIndex++, side++) {
            s32 beforeIndex = side != 0 ? side : ringEnd;
            s32 afterIndex = side != 7 ? side + 2 : index + 2;
            s32 innerOf = ring == 0 ? 0 : innerIndex + 1;

            S16VecToVecGQR6(&before, &vertices[beforeIndex].normal);
            S16VecToVecGQR6(&after, &vertices[afterIndex].normal);
            S16VecToVecGQR6(&outer, &vertices[outerIndex + 1].normal);
            S16VecToVecGQR6(&inner, &vertices[innerOf].normal);
            normal.x = before.y - after.y;
            normal.z = inner.y - outer.y;
            normal.y = web->normalY;
            NormalizeVec3(&normal);
            VecToS16VecGQR6(&vertices[index + 1].normal, &normal);
        }
    }
    DCFlushRange(vertices, shape->firstPrimitive.vertexCount * sizeof(ShapeVertex));
}

/**
 * @note Address: 0x800851B8
 * @note Size: 0x28
 *
 * Returns the height of vertex `index` of the first primitive of `actor`'s
 * shape.
 */
f32 GetShapeVertexHeight(Actor *actor, s32 index) {
    ShapeRecord *shape = GetActorShape(actor);

    return shape->firstPrimitive.vertices[index].pos.y;
}
