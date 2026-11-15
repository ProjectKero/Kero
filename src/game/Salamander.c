#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <stddef.h>

#include "game/Actor.h"
#include "game/WaterSplashExtraData.h"
#include "game/AlignedMtx44.h"
#include "game/ModelNodeDraw.h"
#include "game/PsVec.h"
#include "game/Mtx44.h"
#include "game/Salamander.h"
#include "game/ActorAlloc.h"
#include "game/ActorCode.h"
#include "game/DispatchActorHit.h"
#include "game/SalamanderExtraData.h"
#include "game/BonusBubble.h"
#include "game/Vec3Math.h"
#include "game/GroundHeightProbes.h"
#include "game/FrogMovement.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/GameState.h"
#include "game/PortHooks.h"
#include "game/ShapeSkinning.h"
#include "game/GroundProbe.h"
#include "game/SoundPlayback.h"
#include "game/ActorPool.h"
#include "game/ModelExtraData.h"
#include "game/ResolvedCourseHandle.h"
#include "game/Scene.h"
#include "game/KeroVM.h"
#include "game/ActorTreeOps.h"
#include "game/MotionSweep.h"
#include "game/fabsf.h"
#include "game/ActorEvent.h"
#include "game/SfxIds.h"
#include "game/MathConstants.h"
#include "game/ModelAnim.h"
#include "game/UnitAxes.h"

/* Puts in `heading` the direction `actor` faces turned toward the unit
 * direction `want`: kSteerRate times the difference, over `dt` seconds. */
static inline void SteerHeadingToward(Vec *heading, Actor *actor, Vec *want, f32 dt) {
    Vec delta;
    f32 turn;

    SubVec(&delta, want, &actor->rot[2]);
    turn = kSteerRate * NormalizeVec3(&delta);
    if (fabsf(turn) <= 1e-07f) {
        heading->x = actor->rot[2].x;
        heading->y = actor->rot[2].y;
        heading->z = actor->rot[2].z;
        NormalizeVec3(heading);
    } else {
        ScaleAddVec(heading, &delta, turn * dt, &actor->rot[2]);
        NormalizeVec3(heading);
    }
}

/* Faces the basis `rot` (an actor's rot) along `heading` and rebuilds the rest
 * of it around the world up axis. */
static inline void FaceBasisAlong(Vec *rot, Vec *heading) {
    NormalizeVec3Into(&rot[2], heading);
    CrossVec(&g_unitAxes[1], &rot[2], &rot[0]);
    NormalizeVec3(&rot[0]);
    CrossVec(&rot[2], &rot[0], &rot[1]);
    NormalizeVec3(&rot[1]);
}

/* The attach points a held rider is carried between. */
u16 kRiderAttachPoints[2] = {0, 1};
f32 kSteerRate = 5.0f;

static void HoldRider(f32 dt, Actor *actor, SalamanderExtraData *state, Actor *rider);
static s32 StepSalamanderPutDown(Scene *scene, Actor *actor, SalamanderExtraData *state);
static s32 StepSalamanderCarry(Scene *scene, Actor *actor, SalamanderExtraData *state);

/**
 * @note Address: 0x8008DDB4
 * @note Size: 0xC8
 *
 * Gives `parent` (the creature) a Salamander controller: sets
 * ACTOR_FLAG_ROTATED and 0x104 in parent's flags, allocates a coded child
 * actor (InitCtxSubtypeAndAllocExtraData(child, ACTOR_CODE_SALAMANDER)),
 * and records parent as its owner, parent's position as its home and
 * parent's rotation 3rd row as its home facing. Makes the child parent's
 * support node, ORs 0x04000000 into parent's extra-data flags, clears
 * ACTOR_FLAG_SOLID from parent, and starts the child in SALAMANDER_STATE_RESET with its
 * timer at 0.0f. Called from a g_keroNatives entry as a 1-arg getter
 * whose return value becomes dest->result.
 */
Actor *SpawnSalamanderController(Actor *parent) {
    Actor *child;
    SalamanderExtraData *sub;
    ModelExtraData *parentSub;

    parent->flags |= ACTOR_FLAG_ROTATED | ACTOR_FLAG_STEPPABLE | ACTOR_FLAG_SOLID;
    child = AllocActor(ACTOR_TYPE_SHAPE, parent, -1);
    InitCtxSubtypeAndAllocExtraData(child, ACTOR_CODE_SALAMANDER);
    sub = child->extraData;
    sub->owner = parent;
    sub->home.x = parent->pos.x;
    sub->home.y = parent->pos.y;
    sub->home.z = parent->pos.z;
    sub->homeForward.x = parent->rot[2].x;
    sub->homeForward.y = parent->rot[2].y;
    sub->homeForward.z = parent->rot[2].z;
    parentSub = parent->extraData;
    parentSub->supportNode = child;
    parentSub->flags |= MODEL_SKIP_CULL;
    parent->flags &= ~ACTOR_FLAG_SOLID;
    sub->timer = 0.0f;
    sub->state = SALAMANDER_STATE_RESET;
    return child;
}

/**
 * @note Address: 0x8008DD60
 * @note Size: 0x54
 *
 * Copies 3 floats (a Vec3) from `values` into one of 2 points of `ctx`'s
 * controller depending on `mode`: mode==2 writes `secondPoint`, mode==1 writes
 * `target`, any other mode is a no-op. The only caller is
 * `OpSetSalamanderPoint`.
 */
void SetSalamanderPoint(Actor *ctx, void *values, s32 mode) {
    SalamanderExtraData *dst = ctx->extraData;
    f32 *src = values;

    switch (mode) {
    case 2:
        dst->secondPoint.x = src[0];
        dst->secondPoint.y = src[1];
        dst->secondPoint.z = src[2];
        break;
    case 1:
        dst->target.x = src[0];
        dst->target.y = src[1];
        dst->target.z = src[2];
        break;
    }
}

/**
 * @note Address: 0x8008DD40
 * @note Size: 0x20
 *
 * Appends `holder` to `actor`'s controller's `holders` list (counted by
 * holderCount). Called from the script natives.
 */
void AddSalamanderBonusBubble(Actor *actor, Actor *holder) {
    u8 count;
    SalamanderExtraData *obj = actor->extraData;

    count = obj->holderCount;

    obj->holderCount = count + 1;
    obj->holders[count] = holder;
}

/* Ticks the carry: the creature picks the rider up once its animation reaches tick 0x2C0. */
static inline void PickUpSalamanderRider(SalamanderExtraData *state, Scene *scene, ModelExtraData *ownerExtra, Actor *rider) {
    state->timer += scene->frameDt;
    state->stride = 1.0f;
    if (ownerExtra->animTime >= 0x2C0 && !(state->flags & SALAMANDER_FLAG_CARRYING)) {
        LevelData *level;
        Actor *player;
        Actor *partner;

        ownerExtra->pendingAnim = SALAMANDER_ANIM_SWIM;
        state->flags |= SALAMANDER_FLAG_CARRYING;
        SwitchAnimChannel(rider, FROG_ANIM_STAND);
        SetMovementPose(rider, MOVEMENT_POSE_CARRIED);
        level = g_levelData;
        player = level->player;
        partner = level->itemIcon;
        if (player != NULL) {
            player->flags |= ACTOR_FLAG_HIDDEN;
        }
        if (level->activeItem != -1) {
            partner->flags |= ACTOR_FLAG_HIDDEN;
        }
        StartActorEvent(state->owner, SALAMANDER_EVENT_PICK_UP);
        StartActorEvent(state->owner, SALAMANDER_EVENT_SPLASH);
        PlaySfxAtPositionB(SFX_SALAMANDER_PICK_UP, &state->owner->pos, 40.0f);
    }
}

/**
 * @note Address: 0x8008D8B4
 * @note Size: 0x48C
 *
 * SALAMANDER_STATE_CARRY of ACTOR_CODE_SALAMANDER: the creature faces the rider until
 * its animation reaches tick 0x2C0 and then picks it up (carrying flag; both
 * players are frozen with flag 0x40, the rider's animation reset, SALAMANDER_EVENT_PICK_UP and
 * SALAMANDER_EVENT_SPLASH run and a sound plays). Once carrying it turns toward `target`, before
 * that toward the rider. Walks on by its root motion and, when its animation
 * has come to 2, ends the carry: SALAMANDER_STATE_WALK and the sound of its steps. Returns 1
 * when it ended.
 */
static s32 StepSalamanderCarry(Scene *scene, Actor *actor, SalamanderExtraData *state) {
    Actor *owner = state->owner;
    Actor *rider = state->rider;
    ModelExtraData *ownerExtra = owner->extraData;
    Vec dir;
    Vec heading;

    PickUpSalamanderRider(state, scene, ownerExtra, rider);
    if (state->flags & SALAMANDER_FLAG_CARRYING) {
        SubVecXZ(&dir, &state->target, &owner->pos);
        NormalizeVec3(&dir);
        SteerHeadingToward(&heading, owner, &dir, scene->frameDt);
    } else {
        SubVecXZ(&dir, &rider->pos, &owner->pos);
        NormalizeVec3(&dir);
        SteerHeadingToward(&heading, owner, &dir, scene->frameDt);
    }
    FaceBasisAlong(owner->rot, &heading);
    if (fabsf(ownerExtra->rootDelta.y) > 1e-07f) {
        ScaleAddVec(&owner->pos, &owner->rot[2], ownerExtra->rootDelta.y * state->stride, &owner->pos);
    }
    if (ownerExtra->animIndex == SALAMANDER_ANIM_SWIM) {
        StartActorEvent(state->owner, SALAMANDER_EVENT_WALK);
        ownerExtra->flags &= ~MODEL_ANIM_HOLD;
        state->timer = 0.0f;
        state->state = SALAMANDER_STATE_WALK;
        state->sfxEmitter = SpawnSfxEmitterActor(SFX_SALAMANDER_CARRY, state->owner, 20.0f);
        return 1;
    }
    return 0;
}

inline struct Actor *LevelItemIcon(LevelData *level)
{
  return level->itemIcon;
}

/**
 * @note Address: 0x8008D69C
 * @note Size: 0x218
 *
 * SALAMANDER_STATE_PUT_DOWN of ACTOR_CODE_SALAMANDER, the creature putting the player down: keeps the
 * creature's state flag 0x40000000 set; once the creature sets 0x80000000,
 * ends the state (SALAMANDER_STATE_FINISH, cleared value at +0x4C). At tick 0x1D7 of the
 * creature's timer it runs the creature's SALAMANDER_EVENT_SPLASH and plays a sound
 * (once). At tick 0x2FC, if it is carrying an actor (flag 2), it gives that
 * actor the creature's basis, keeps the creature's drop point, hands the
 * level's two actors their flag (0x40 cleared), lets go of it, runs the
 * creature's SALAMANDER_EVENT_THROW and plays another sound. Returns 0.
 */
static s32 StepSalamanderPutDown(Scene *scene, Actor *actor, SalamanderExtraData *state)
{
  Actor *child = state->rider;
  ModelExtraData *ownerExtra = state->owner->extraData;
  Actor *owner;
  struct {
    Actor *itemIcon;
    Actor *player;
  } pair;
  MotionSweep *part;
  LevelData *level;
  ownerExtra->flags |= MODEL_ANIM_HOLD;
  if (ownerExtra->flags & MODEL_ANIM_DONE)
  {
    state->timer = 0.0f;
    state->state = SALAMANDER_STATE_FINISH;
    return 1;
  }
  if ((ownerExtra->animTime >= 0x1D7) && (!(state->flags & SALAMANDER_FLAG_THROW_SOUND_PLAYED)))
  {
    owner = state->owner;
    StartActorEvent(owner, SALAMANDER_EVENT_SPLASH);
    state->flags |= SALAMANDER_FLAG_THROW_SOUND_PLAYED;
    PlaySfxAtPositionB(SFX_SALAMANDER_RELEASE, &state->owner->pos, 40.0f);
  }
  if ((ownerExtra->animTime >= 0x2FC) && (state->flags & SALAMANDER_FLAG_CARRYING))
  {
    owner = state->owner;
    part = ((ModelExtraData *) child->extraData)->sweep;
    part->anchor = owner->rot[2];
    child->rot[0] = state->owner->rot[0];
    child->rot[1] = state->owner->rot[1];
    child->rot[2] = state->owner->rot[2];
    level = g_levelData;
    pair.player = level->player;
    pair.itemIcon = LevelItemIcon(level);
    if (pair.player != 0)
    {
      pair.player->flags &= ~ACTOR_FLAG_HIDDEN;
    }
    if (level->activeItem != (-1))
    {
      pair.itemIcon->flags &= ~ACTOR_FLAG_HIDDEN;
    }
    LaunchFrog(child, 0, 3.0f, -DEG_TO_RAD(25.0f));
    state->rider = 0;
    ((ModelExtraData *) child->extraData)->sweep->angle = -DEG_TO_RAD(60.0f);
    state->flags &= ~SALAMANDER_FLAG_CARRYING;
    ownerExtra->flags |= MODEL_ANIM_HOLD;
    owner = state->owner;
    StartActorEvent(owner, SALAMANDER_EVENT_THROW);
    PlaySfxAtPositionB(SFX_SALAMANDER_THROW, &state->owner->pos, 30.0f);
  }
  return 0;
}

/* The salamander's own actor. */
static inline Actor *GetSalamanderBody(SalamanderExtraData *state) {
    return state->owner;
}

/* Whether `player` is swimming (MOVEMENT_POSE_SPLASH_DOWN or SWIM) within reach of the point
 * just ahead of the creature's mouth. */
static inline BOOL IsPlayerAtMouth(SalamanderExtraData *state, Actor *player) {
    Vec ahead;
    u8 pose;

    ScaleAddVec(&ahead, &GetSalamanderBody(state)->rot[2], 1.2f, &GetSalamanderBody(state)->pos);
    if (SquareDistXZ(&player->pos, &ahead) < 1.44f && ((pose = ((ModelExtraData *) player->extraData)->pose) == MOVEMENT_POSE_SWIM || pose == MOVEMENT_POSE_SPLASH_DOWN)) {
        return TRUE;
    }
    return FALSE;
}

/* The height of the liquid surface FindLiquidSurface found at `probe` (0 when none). */
static inline f32 GroundHitHeight(GroundProbe *probe) {
    s32 hit = FindLiquidSurface(probe);

    if (hit != 0) {
        switch (hit) {
        case GROUND_PROBE_FLOOR:
            return probe->floorY;
        case GROUND_PROBE_CEILING:
            return probe->ceilY;
        case GROUND_PROBE_FLOOR_AND_CEILING:
            return probe->ceilY;
        }
    }
    return 0.0f;
}

/* Starts the carry (SALAMANDER_STATE_CARRY), the body eating (SALAMANDER_ANIM_EAT). */
static inline void StartSalamanderCarry(SalamanderExtraData *state) {
    SwitchAnimChannel(GetSalamanderBody(state), SALAMANDER_ANIM_EAT);
    state->timer = 0.0f;
    state->state = SALAMANDER_STATE_CARRY;
}

/* Moves on to `next` with the body's event `event`, the timer restarted. */
static inline void StartSalamanderStep(SalamanderExtraData *state, s32 event, s32 next) {
    StartActorEvent(GetSalamanderBody(state), event);
    state->timer = 0.0f;
    state->state = next;
}

/* SALAMANDER_STATE_TURN: turns the creature toward the rider for 0.4 seconds, then starts
 * the carry. */
static inline void TurnToRider(Scene *scene, SalamanderExtraData *state) {
    Actor *body = state->owner;
    Actor *target = state->rider;
    Vec *rot;
    Vec dir;
    Vec heading;

    state->timer += scene->frameDt;
    if (state->timer >= 0.4f) {
        StartSalamanderCarry(state);
    } else {
        SubVecXZ(&dir, &target->pos, &body->pos);
        NormalizeVec3(&dir);
        SteerHeadingToward(&heading, body, &dir, scene->frameDt);
        rot = body->rot;
        FaceBasisAlong(rot, &heading);
    }
}

/* SALAMANDER_STATE_WALK: walks the carried player to `target`. */
static inline void WalkToTarget(Scene *scene, SalamanderExtraData *state) {
    Actor *body = state->owner;
    ModelExtraData *bodyExtra = body->extraData;
    Vec dir;
    Vec heading;

    if (SquareDistXZ(&state->target, &body->pos) <= 2.4837759f) {
        bodyExtra->pendingAnim = SALAMANDER_ANIM_SPIT;
    }
    ComputeNormalizedDelta(&dir, &body->pos, &state->target);
    SteerHeadingToward(&heading, body, &dir, scene->frameDt);
    FaceBasisAlong(body->rot, &heading);
    if (bodyExtra->animIndex == SALAMANDER_ANIM_SPIT) {
        if (state->sfxEmitter != NULL) {
            ReleaseActor(g_scene->actorPool, state->sfxEmitter);
            state->sfxEmitter = NULL;
        }
        StartSalamanderStep(state, SALAMANDER_EVENT_PUT_DOWN, SALAMANDER_STATE_PUT_DOWN);
    }
}

/* Puts the body back at its home position, idle, facing the home direction. */
static inline void PutSalamanderBodyHome(SalamanderExtraData *state) {
    GetSalamanderBody(state)->pos = state->home;
    SwitchAnimChannel(GetSalamanderBody(state), SALAMANDER_ANIM_STAND);
    FaceBasisAlong(GetSalamanderBody(state)->rot, &state->homeForward);
}

/* Whether the salamander can take `player` now: at its mouth, and not while the round is ending. */
static inline BOOL CanSalamanderGrab(SalamanderExtraData *state, Actor *player) {
    if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
        return FALSE;
    }
    return IsPlayerAtMouth(state, player);
}

/* SALAMANDER_STATE_WAITING: catches the player once they stand at the creature's mouth,
 * turning to them first if they face the same way. */
static inline void WaitForRider(Scene *scene, SalamanderExtraData *state) {
    Actor *player = g_levelData->player;

    if (player != NULL) {
        BOOL near;

        near = CanSalamanderGrab(state, player);
        if (near) {
            state->rider = player;
            if (DotVec(&player->rot[2], &GetSalamanderBody(state)->rot[2]) > 0.0f) {
                state->timer = 0.0f;
                state->state = SALAMANDER_STATE_TURN;
            } else {
                StartSalamanderCarry(state);
            }
            StartActorEvent(GetSalamanderBody(state), SALAMANDER_EVENT_CATCH);
            PlaySfxAtPositionB(SFX_SALAMANDER_RELEASE, &GetSalamanderBody(state)->pos, 40.0f);
        }
    }
}

/* SALAMANDER_STATE_RESET: puts the creature back home and waits for the next ride. */
static inline void ResetSalamander(SalamanderExtraData *state) {
    ModelExtraData *bodyExtra = GetSalamanderBody(state)->extraData;

    bodyExtra->flags &= ~MODEL_ANIM_HOLD;
    bodyExtra->pendingAnim = -1;
    PutSalamanderBodyHome(state);
    state->flags = 0;
    state->flags |= SALAMANDER_FLAG_STAND_ON_GROUND;
    state->timer = 0.0f;
    state->state = SALAMANDER_STATE_WAITING;
}

/* The XZ-plane distance from `b` to `a`. */
static inline f32 XZDistanceBetween(Vec *a, Vec *b) {
    Vec gap;

    SubVecXZ(&gap, a, b);
    return ComputeXZDistance(&gap.x);
}

/**
 * @note Address: 0x8008CB1C
 * @note Size: 0xB80
 *
 * The tick of a Salamander (ACTOR_CODE_SALAMANDER, Bottle Cap #24), the controller of a creature that picks the
 * player up. WAITING waits for the player to come within 1.2 units in front
 * of it while it swims (MOVEMENT_POSE_SPLASH_DOWN or SWIM) and takes it: the creature goes
 * to TURN when the player is facing the way it faces, and otherwise straight
 * to CARRY (StepSalamanderCarry). TURN turns to the player for 0.4 seconds,
 * then CARRY. WALK walks the carried player to `target` and, when it is
 * there, lets the sound of its steps go and goes to PUT_DOWN
 * (StepSalamanderPutDown); FINISH and RESET end the cycle: the creature is put
 * back at `home` and starts again. In the states that move it (all but
 * WAITING and CARRY) the root motion of its animation walks it forward, and
 * any actor in `holders` the player is near gets HitBonusBubble. The
 * player is held at the creature's attach point 0 (CARRY, WALK and PUT_DOWN) or 1
 * (the never-entered UNUSED_5 and UNUSED_7, with the player turning to face where the creature faces).
 */
void TickSalamander(Scene *scene, Actor *actor) {
    SalamanderExtraData *state = actor->extraData;
    Actor *owner = state->owner;
    Actor *rider = state->rider;
    ModelExtraData *ownerExtra = state->owner->extraData;
    s32 i;

    if (state->flags & SALAMANDER_FLAG_STAND_ON_GROUND) {
        GroundProbe probe;
        f32 y;

        probe.pos.x = owner->pos.x;
        probe.pos.y = owner->pos.y;
        probe.pos.z = owner->pos.z;
        y = GroundHitHeight(&probe);
        state->home.y = y;
        state->target.y = y;
        state->groundY = y;
        owner->pos.y = y;
        state->flags &= ~SALAMANDER_FLAG_STAND_ON_GROUND;
    }
    owner->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    switch (state->state) {
    case SALAMANDER_STATE_WAITING: {
        Actor *player = g_levelData->player;

        if (player != NULL) {
            BOOL near;

            near = CanSalamanderGrab(state, player);
            if (near) {
                state->rider = player;
                if (DotVec(&player->rot[2], &GetSalamanderBody(state)->rot[2]) > 0.0f) {
                    state->timer = 0.0f;
                    state->state = SALAMANDER_STATE_TURN;
                } else {
                    StartSalamanderCarry(state);
                }
                StartActorEvent(GetSalamanderBody(state), SALAMANDER_EVENT_CATCH);
                PlaySfxAtPositionB(SFX_SALAMANDER_RELEASE, &GetSalamanderBody(state)->pos, 40.0f);
            }
        }
        break;
    }
    case SALAMANDER_STATE_TURN:
        TurnToRider(scene, state);
        break;
    case SALAMANDER_STATE_CARRY:
        StepSalamanderCarry(scene, actor, state);
        break;
    case SALAMANDER_STATE_WALK:
        WalkToTarget(scene, state);
        break;
    case SALAMANDER_STATE_PUT_DOWN:
        StepSalamanderPutDown(scene, actor, state);
        break;
    case SALAMANDER_STATE_FINISH:
        StartSalamanderStep(state, SALAMANDER_EVENT_FINISH, SALAMANDER_STATE_RESET);
        break;
    case SALAMANDER_STATE_RESET:
        ResetSalamander(state);
        break;
    }
    if (state->state != SALAMANDER_STATE_WAITING && state->state != SALAMANDER_STATE_CARRY) {
        /* How far its animation's root moved it this frame. */
        f32 motion = fabsf(ownerExtra->rootDelta.y);

        if (motion > 1e-07f) {
            ScaleAddVec(&owner->pos, &owner->rot[2], ownerExtra->rootDelta.y, &owner->pos);
            if (rider != NULL) {
                for (i = 0; i < state->holderCount; i++) {
                    Actor *holder = state->holders[i];

                    if (state->holders[i] != NULL && IsBonusBubbleUnpopped(holder)) {
                        f32 reach = holder->extentMax.z * holder->scale.x;

                        if (XZDistanceBetween(&rider->pos, &holder->pos) < 0.5f + reach) {
                            HitBonusBubble(holder, rider, &holder->pos);
                        }
                    }
                }
            }
            if (rider != NULL && g_resolvedCourseHandle.courseEventId != 0) {
                f32 clock = state->eventClock + scene->frameDt;
                f32 whole;

                SplitFloatToFloat(&whole, clock);
                if (whole > state->eventClock) {
                    StartKeroEvent(g_scene->vm, g_resolvedCourseHandle.courseEventId, COURSE_EVENT_SALAMANDER_SECOND, whole);
                }
                state->eventClock = clock;
            }
        }
    }
    HoldRider(scene->frameDt, actor, state, rider);
    AdvanceAnimTimerAndEvaluate(owner, scene->frameDt);
    ownerExtra->prevPos = owner->pos;
}

/* Holds the carried player at the creature's attach point: point 0 in
 * CARRY, WALK and PUT_DOWN; point 1, a little higher, in UNUSED_5 and UNUSED_7, turning the
 * player toward where the creature faces. */
static void HoldRider(f32 dt, Actor *actor, SalamanderExtraData *state, Actor *rider) {
    Vec attach;
    Vec heading;

    if (rider == NULL || !(state->flags & SALAMANDER_FLAG_CARRYING)) {
        return;
    }
    switch (state->state) {
    case SALAMANDER_STATE_CARRY:
    case SALAMANDER_STATE_WALK:
    case SALAMANDER_STATE_PUT_DOWN:
        GetAttachPointPositions(GetSalamanderBody(state), 1, &kRiderAttachPoints[0], &attach, FALSE);
        rider->pos = attach;
        KERO_TWEEN_ATTACH(rider, GetSalamanderBody(state), kRiderAttachPoints[0]);
        break;
    case SALAMANDER_STATE_UNUSED_5:
    case SALAMANDER_STATE_UNUSED_7:
        GetAttachPointPositions(((SalamanderExtraData *) actor->extraData)->owner, 1,
                                &kRiderAttachPoints[1], &attach, FALSE);
        attach.y += 0.1f;
        rider->pos = attach;
        SteerHeadingToward(&heading, rider, &GetSalamanderBody(state)->rot[2], dt);
        FaceBasisAlong(rider->rot, &heading);
        break;
    }
}

/**
 * @note Address: 0x8008CAB0
 * @note Size: 0x6C
 *
 * Makes `node` a water splash (ACTOR_CODE_WATER_SPLASH), hidden until StartWaterSplash,
 * drawn as kind 2, with a child actor to play its frames. Returns `node`.
 */
Actor *InitWaterSplash(Actor *node) {
    WaterSplashExtraData *sub;

    InitCtxSubtypeAndAllocExtraData(node, ACTOR_CODE_WATER_SPLASH);
    sub = node->extraData;
    node->flags |= (ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    node->drawKind = DRAW_KIND_DENTED;
    sub->sequence = AllocShapeFramesAnimation(node);
    return node;
}

/**
 * @note Address: 0x8008CA48
 * @note Size: 0x68
 *
 * Adds model `frame` to `splash` with the colour `color` (0xRRGGBB), shown
 * for `duration` 1/30 s frames after the previous one.
 */
void AppendWaterSplashFrame(Actor *splash, Actor *frame, s32 duration, s32 color) {
    WaterSplashExtraData *extraData = splash->extraData;

    extraData->frames[extraData->count] = frame;
    extraData->times[extraData->count] = duration;
    ((s32 *) extraData->colors)[extraData->count] = color;

    if (extraData->count != 0) {
        extraData->times[extraData->count] = (duration + extraData->times[extraData->count - 1]);
        extraData->times[extraData->count + 1] = duration;
    }

    extraData->count += 1;
}

/**
 * @note Address: 0x8008C890
 * @note Size: 0x1B8
 *
 * Plays the water splash `actor` at `offset` from `parent`: shows it, puts
 * it there with the parent's orientation, and queues each frame's model on
 * its player child for that frame's time.
 */
void StartWaterSplash(Actor *actor, Actor *parent, Vec *offset) {
    WaterSplashExtraData *extra;
    AlignedMtx44 mtx;
    f32 scale;
    s32 i;

    actor->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    extra = actor->extraData;
    extra->parent = parent;
    extra->index = 0;
    extra->timer = 0.0f;
    extra->parent = parent;
    extra->offset = *offset;
    if (parent != NULL) {
        BuildNodeLocalToWorldMtx(mtx.m, extra->parent);
        TransformPoint(&actor->pos, &extra->offset, mtx.m);
        actor->rot[0] = (extra->parent)->rot[0];
        actor->rot[1] = (extra->parent)->rot[1];
        actor->rot[2] = (extra->parent)->rot[2];
    }
    ResetAnimationPlayback(extra->sequence);
    scale = 0.033333335f;
    for (i = 0; i < extra->count; i++) {
        AppendAnimationFrame(extra->sequence, extra->frames[i]->shapeIndex, scale * extra->times[i + 1] - scale * extra->times[i],
                                0);
    }
    SetAnimationFramesRepeats(extra->sequence, 1);
}

/**
 * @note Address: 0x8008C6C8
 * @note Size: 0x1C8
 *
 * Tick of a water splash: steps to the next frame each time the timer passes
 * its end and hides the splash after the last; otherwise blends the frame's
 * colour toward the next one's and keeps the splash on its parent.
 */
void TickWaterSplash(Scene *scene, Actor *actor) {
    WaterSplashExtraData *extra = actor->extraData;
    AlignedMtx44 mtx;
    int i;

    extra->timer += scene->frameDt;
    while (extra->timer >= 0.033333335f * extra->times[extra->index + 1]) {
        if (++extra->index >= extra->count) {
            actor->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
            return;
        }
    }
    i = extra->index;
    {
        f32 t = (extra->timer - 0.033333335f * extra->times[i]) / (0.033333335f * (extra->times[i + 1] - extra->times[i]));

        LerpColor(&extra->color, &extra->colors[i], &extra->colors[i + 1], t);
    }
    if (extra->parent != NULL) {
        BuildNodeLocalToWorldMtx(mtx.m, extra->parent);
        TransformPoint(&actor->pos, &extra->offset, mtx.m);
        actor->rot[0] = (extra->parent)->rot[0];
        actor->rot[1] = (extra->parent)->rot[1];
        actor->rot[2] = (extra->parent)->rot[2];
    }
}
