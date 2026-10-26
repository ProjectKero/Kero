#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <stddef.h>

#include "game/Actor.h"
#include "game/WaterSplashExtraData.h"
#include "game/AlignedMtx44.h"
#include "game/ModelNodeDraw.h"
#include "game/PsVec.h"
#include "game/TransformPoints.h"
#include "game/Salamander.h"
#include "game/ActorAlloc.h"
#include "game/ActorCode.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/SalamanderExtraData.h"
#include "game/BillboardNumberActor.h"
#include "game/Vec3Math.h"
#include "game/GroundHeightProbes.h"
#include "game/ActorMovement.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/GameState.h"
#include "game/ShapeSkinning.h"
#include "game/GroundProbe.h"
#include "game/SfxEmitters.h"
#include "game/ReleasePoolNode.h"
#include "game/RenderSlotExtraData.h"
#include "game/ResolvedCourseHandle.h"
#include "game/Scene.h"
#include "game/KeroVM.h"
#include "game/SteerHeading.h"
#include "game/ActorTreeOps.h"
#include "game/MotionSweep.h"
#include "game/fabsf.h"
#include "game/ActorEvent.h"

/* The attach points a held rider is carried between. */
u16 kRiderAttachPoints[2] = {0, 1};
f32 kSteerRate = 5.0f;

static void HoldRider(f32 dt, Actor *actor, SalamanderExtraData *state, Actor *rider, Vec *attach, Vec *heading);
static BOOL HasRootMotion(RenderSlotExtraData *extra);
static s32 StepSalamanderThrow(Scene *scene, Actor *actor, SalamanderExtraData *state);
static s32 StepSalamanderCarry(Scene *scene, Actor *actor, SalamanderExtraData *state);

/**
 * @note Address: 0x8008DDB4
 * @note Size: 0xC8
 * @note Match: 100%
 *
 * `parent` is a real `Actor *` (game/Actor.h) - confirmed by this
 * function's own field reads, which land exactly on Actor's already-
 * independently-confirmed fields: `+0x38/0x3C/0x40` (posX/Y/Z),
 * `+0x5C/0x60/0x64` (the rotation matrix's own 3rd row), `+0x74`
 * (extraData), `+0x10` (flags). Declared directly as the PARAMETER's own
 * type (not an internal `Actor *parent = (Actor *) parentArg;` local) -
 * that distinction matters: introducing an extra local regressed this
 * previously-TRUE-100%-confirmed function to 47 real diffs by forcing
 * an extra register shuffle (retail keeps `parent` in r30/`child` in
 * r31; the extra-local version swapped them). Retyping the parameter
 * itself instead reproduces retail's exact r30/r31 assignment - TRUE
 * 100% confirmed. Sets bits
 * 0x08000000/0x104 in parent's own flags, allocates a coded actor,
 * dispatches InitCtxSubtypeAndAllocExtraData(child, ACTOR_CODE_SALAMANDER), then copies parent's position and
 * rotation 3rd row into the child's own extra-data sub-struct at
 * {0x5C,0x60,0x64} and {0x68,0x6C,0x70} respectively, along with a
 * back-pointer to parent at +0x58. Links the child into
 * parent->extraData->0x4, ORs bit 0x04000000 into parent->extraData->0,
 * clears bit 4 from parent's own flags, and initializes the child
 * sub-struct's +0x4C timer to 0.0f and +0x20 state byte to 9. Called from game/
 * KeroNatives_8002E934.c (0x8002EB40, part of the
 * g_keroNatives dispatch table) as a 1-arg getter whose return
 * value becomes dest->result.
 */
Actor *SpawnSalamanderController(Actor *parent) {
    Actor *child;
    SalamanderExtraData *sub;
    RenderSlotExtraData *parentSub;

    parent->flags |= ACTOR_FLAG_ROTATED | 0x104;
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
    parentSub->flags |= 0x04000000;
    parent->flags &= ~ACTOR_FLAG_SOLID;
    sub->timer = 0.0f;
    sub->state = 9;
    return child;
}

/**
 * @note Address: 0x8008DD60
 * @note Size: 0x54
 * @note Match: 100%
 *
 * `ctx` is a real `Actor *` (game/ Actor.h) - reaches into its own extra-data
 * buffer and copies 3 floats (a Vec3) from `values` into one of 2 possible
 * field slots depending on `mode`: mode==2 writes +0x74/+0x78/+0x7C, mode==1
 * writes +0x80/+0x84/+0x88, any other mode is a no-op. A plain `switch` here
 * (case 2 before case 1) reproduces retail's exact
 * branch chain and case-body layout order - an if/else chain compiles to a
 * different (non-matching) layout for this one, unlike some other 2-way
 * dispatchers. Only one direct `bl` caller found:
 * `OpSlotGroundPosition` (KeroNatives_8002E934,
 * 0x8002EAF8), which calls this at 0x8002EB2C. Which slot means
 * "position" vs "scale"/"rotation" is unconfirmed.
 */
void SetSalamanderPoint(Actor *ctx, void *values, s32 mode) {
    SalamanderExtraData *dst = ctx->extraData;
    f32 *src = (f32 *) values;

    switch (mode) {
    case 2:
        dst->unk74.x = src[0];
        dst->unk74.y = src[1];
        dst->unk74.z = src[2];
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
 * @note Match: 100%
 *
 * Appends `holder`
 * to a small array hanging off `actor`: reads `actorWord->0x74`'s own object, uses
 * its +0x21 byte as a running count/cursor (post-incrementing it in
 * place), and stores `holder` into that object's own `+0x24 + count*4` slot.
 * Part of a large "forward 2 values to a 2-arg target" opcode
 * cluster (see this file's sole caller, KeroNatives_8002E934).
 *
 * The table is indexed from a base with its offset added, `((s32 *) (obj + 0x24))[count]`.
 */
void AddSalamanderBonusBubble(Actor *actor, Actor *holder) {
    u8 count;
    SalamanderExtraData *obj = actor->extraData;

    count = obj->holderCount;

    obj->holderCount = count + 1;
    obj->holders[count] = holder;
}

/* Ticks the carry: the creature picks the rider up once its animation reaches tick 0x2C0. */
static inline void PickUpSalamanderRider(SalamanderExtraData *state, Scene *scene, RenderSlotExtraData *ownerExtra, Actor *rider) {
    state->timer += scene->frameDt;
    state->stride = 1.0f;
    if (ownerExtra->animTime >= 0x2C0 && !(state->flags & 2)) {
        LevelData *level;
        Actor *player;
        Actor *partner;

        ownerExtra->pendingAnim = 2;
        state->flags |= 2;
        SwitchAnimChannel(rider, 0);
        SetMovementPose(rider, 8);
        level = g_levelData;
        player = level->player;
        partner = level->itemIcon;
        if (player != NULL) {
            player->flags |= ACTOR_FLAG_HIDDEN;
        }
        if (level->activeItem != -1) {
            partner->flags |= ACTOR_FLAG_HIDDEN;
        }
        StartActorEvent(state->owner, 3);
        StartActorEvent(state->owner, 0xB);
        PlaySfxAtPositionB(0x120, &state->owner->pos, 40.0f);
    }
}

/**
 * @note Address: 0x8008D8B4
 * @note Size: 0x48C
 * @note Match: 99.47% (fuzzy) 21 (objcmp) 21 (rawdiff) equivalent
 *
 * State 3 of ACTOR_CODE_SALAMANDER, the carry: the creature faces the rider until
 * its animation reaches tick 0x2C0 and then picks it up (carrying flag; both
 * players are frozen with flag 0x40, the rider's animation reset, events 3 and
 * 0xB run and a sound plays). Once carrying it turns toward `target`, before
 * that toward the rider. Walks on by its root motion and, when its animation
 * has come to 2, ends the carry: state 4 and the sound of its steps. Returns 1
 * when it ended.
 *
 * NonMatching: register numbering and the scheduling of the paired-single
 * loads.
 */
static s32 StepSalamanderCarry(Scene *scene, Actor *actor, SalamanderExtraData *state) {
    Actor *owner = state->owner;
    Actor *rider = state->rider;
    RenderSlotExtraData *ownerExtra = owner->extraData;
    Vec dir;
    Vec heading;

    PickUpSalamanderRider(state, scene, ownerExtra, rider);
    if (state->flags & 2) {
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
    if (ownerExtra->animIndex == 2) {
        StartActorEvent(state->owner, 4);
        ownerExtra->flags &= 0xBFFFFFFF;
        state->timer = 0.0f;
        state->state = 4;
        state->sfxEmitter = SpawnSfxEmitterActor(0x121, state->owner, 20.0f);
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
 * @note Match: 100%
 *
 * State 6 of ACTOR_CODE_SALAMANDER, the creature putting the player down: keeps the
 * creature's state flag 0x40000000 set; once the creature sets 0x80000000,
 * ends the state (state 8, cleared value at +0x4C). At tick 0x1D7 of the
 * creature's timer it runs the creature's event 0xB and plays a sound
 * (once). At tick 0x2FC, if it is carrying an actor (flag 2), it gives that
 * actor the creature's basis, keeps the creature's drop point, hands the
 * level's two actors their flag (0x40 cleared), lets go of it, runs the
 * creature's event 9 and plays another sound. Returns 0.
 *
 * The `pair` struct (item icon and player) and the LevelItemIcon call (the
 * level's item icon actor) reproduce the retail object byte for byte.
 */
static s32 StepSalamanderThrow(Scene *scene, Actor *actor, SalamanderExtraData *state)
{
  Actor *child = state->rider;
  RenderSlotExtraData *ownerExtra = state->owner->extraData;
  Actor *owner;
  struct {
    Actor *itemIcon;
    Actor *player;
  } pair;
  MotionSweep *part;
  LevelData *level;
  ownerExtra->flags |= 0x40000000;
  if (ownerExtra->flags & 0x80000000)
  {
    state->timer = 0.0f;
    state->state = 8;
    return 1;
  }
  if ((ownerExtra->animTime >= 0x1D7) && (!(state->flags & 4)))
  {
    owner = state->owner;
    StartActorEvent(owner, 0xB);
    state->flags |= 4;
    PlaySfxAtPositionB(0x128, &state->owner->pos, 40.0f);
  }
  if ((ownerExtra->animTime >= 0x2FC) && (state->flags & 2))
  {
    owner = state->owner;
    part = ((RenderSlotExtraData *) child->extraData)->sweep;
    part->anchor = owner->rot[2];
    child->rot[0] = state->owner->rot[0];
    child->rot[1] = state->owner->rot[1];
    child->rot[2] = state->owner->rot[2];
    level = g_levelData;
    pair.player = level->player;
    pair.itemIcon = LevelItemIcon(level);
    if (pair.player != 0)
    {
      pair.player->flags &= ~0x00000040;
    }
    if (level->activeItem != (-1))
    {
      pair.itemIcon->flags &= ~0x00000040;
    }
    ResetWalkerForLaunch(child, 0, 3.0f, -0.43633232f);
    state->rider = 0;
    ((RenderSlotExtraData *) child->extraData)->sweep->angle = -1.0471976f;
    state->flags &= ~2;
    ownerExtra->flags |= 0x40000000;
    owner = state->owner;
    StartActorEvent(owner, 9);
    PlaySfxAtPositionB(0x122, &state->owner->pos, 30.0f);
  }
  return 0;
}

/* The salamander's own actor. */
static inline Actor *GetSalamanderBody(SalamanderExtraData *state) {
    return state->owner;
}

/* Whether `player` is rolling (pose 0x11 or 0x13) within reach of the point
 * just ahead of the creature's mouth. */
static inline BOOL IsPlayerAtMouth(SalamanderExtraData *state, Actor *player) {
    Vec ahead;
    f32 dz;
    f32 dx;
    u8 pose;

    ScaleAddVec(&ahead, &GetSalamanderBody(state)->rot[2], 1.2f, &GetSalamanderBody(state)->pos);
    dz = player->pos.z;
    dz -= ahead.z;
    dx = player->pos.x;
    dx -= ahead.x;
    if (dz * dz + dx * dx < 1.44f && ((pose = ((RenderSlotExtraData *) player->extraData)->pose) == 0x13 || pose == 0x11)) {
        return TRUE;
    }
    return FALSE;
}

/* The height FindFirstGroundHit found under `probe` (0 when none). */
static inline f32 GroundHitHeight(GroundProbe *probe) {
    s32 hit = FindFirstGroundHit(probe);

    if (hit != 0) {
        switch (hit) {
        case 1:
            return probe->floorY;
        case 2:
            return probe->ceilY;
        case 3:
            return probe->ceilY;
        }
    }
    return 0.0f;
}

/* Starts the carry (state 3), the body on its animation channel 3. */
static inline void StartSalamanderCarry(SalamanderExtraData *state) {
    SwitchAnimChannel(GetSalamanderBody(state), 3);
    state->timer = 0.0f;
    state->state = 3;
}

/* Moves on to `next` with the body's event `event`, the timer restarted. */
static inline void StartSalamanderStep(SalamanderExtraData *state, s32 event, s32 next) {
    StartActorEvent(GetSalamanderBody(state), event);
    state->timer = 0.0f;
    state->state = next;
}

/* State 1: turns the creature toward the rider for 0.4 seconds, then starts
 * the carry; `dir` and `heading` are the caller's scratch Vecs. */
static inline void TurnToRider(Scene *scene, SalamanderExtraData *state, Vec *dir, Vec *heading) {
    Actor *body = state->owner;
    Actor *target = state->rider;

    state->timer += scene->frameDt;
    if (state->timer >= 0.4f) {
        StartSalamanderCarry(state);
    } else {
        SubVecXZ(dir, &target->pos, &body->pos);
        NormalizeVec3(dir);
        SteerHeadingToward(heading, body, dir, scene->frameDt);
        FaceBasisAlong(body->rot, heading);
    }
}

/* State 4: walks the carried player to `target`; `dir` and `heading` are the
 * caller's scratch Vecs. */
static inline void WalkToTarget(Scene *scene, SalamanderExtraData *state, Vec *dir, Vec *heading) {
    Actor *body = state->owner;
    RenderSlotExtraData *bodyExtra;
    f32 dx;
    f32 dz;

    dx = state->target.x - body->pos.x;
    dz = state->target.z - body->pos.z;
    bodyExtra = body->extraData;
    dx *= dx;
    dx += dz * dz;
    if (dx <= 2.4837759f) {
        bodyExtra->pendingAnim = 4;
    }
    ComputeNormalizedDelta(dir, &body->pos, &state->target);
    SteerHeadingToward(heading, body, dir, scene->frameDt);
    FaceBasisAlong(body->rot, heading);
    if (bodyExtra->animIndex == 4) {
        if (state->sfxEmitter != NULL) {
            ReleaseActor(g_scene->actorPool, state->sfxEmitter);
            state->sfxEmitter = NULL;
        }
        StartSalamanderStep(state, 8, 6);
    }
}

/**
 * @note Address: 0x8008CB1C
 * @note Size: 0xB80
 * @note Match: 99.17% (fuzzy) 85 (objcmp) 85 (rawdiff) equivalent
 *
 * The tick of a Salamander (actor code 0x39, Bottle Cap #24), the controller of a creature that picks the
 * player up. State 0 waits for the player to come within 1.2 units in front
 * of it in the pose of a fall (0x11 or 0x13) and takes it: the creature goes
 * to state 1 (turning to it) when the player is facing the way it faces, and
 * otherwise straight to 3, its carry (StepSalamanderCarry). State 1 turns to
 * the player for 0.4 seconds, then 3. State 4 walks the carried player to
 * `target` and, when it is there, lets the sound of its steps go and goes to
 * 6, putting it down (StepSalamanderThrow); 8 and 9 end the cycle: the
 * creature is put back at `home` and starts again. In the states that move
 * it (all but 0 and 3) the root motion of its animation walks it forward, and
 * any actor in `holders` the player is near gets HitBonusBubble. The
 * player is held at the creature's attach point 0 (states 3, 4 and 6) or 1
 * (5 and 7, with the player turning to face where the creature faces).
 *
 * NonMatching: equivalent; retail numbers a dozen FPRs differently
 * (vtrace: no single renumbering fixes them). The ground-hit switch is
 * GroundHitHeight's: a test of 0 first, then the 1..3 tree, both missing it
 * sharing one `return 0.0f`, as in retail.
 *
 * Copies retail keeps: `owner` is read once and `ownerExtra` reads
 * `state->owner` again, and the holder test reads `state->holders[i]` again.
 * Each repeat becomes a CSE temp that the next uses read, and the local is
 * its copy (retail's `mr r29, r4` and `mr r23, r3`). HoldRider takes `dt`
 * and tests the rider itself: the argument is loaded before the test.
 * TurnToRider and WalkToTarget keep `body` as their own local, so
 * FaceBasisAlong gets `body->rot` as a value of its own (an inline argument
 * that is a local of another inline is not substituted).
 *
 * Stack slots: state 0's reach test is an inline helper (IsPlayerAtMouth),
 * and states 1 and 4 and HoldRider work in Vecs the caller declares
 * (`heading` first), as retail's slots show: an inline's own locals would
 * be created last, when the bottom-up inliner expands it, and land below the
 * other inlined bodies' (MWCC gives slots in reverse order of creation).
 */
void TickSalamander(Scene *scene, Actor *actor) {
    SalamanderExtraData *state = actor->extraData;
    Actor *owner = state->owner;
    Actor *rider = state->rider;
    RenderSlotExtraData *ownerExtra = state->owner->extraData;
    int i;

    if (state->flags & 1) {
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
        state->flags &= ~1;
    }
    owner->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    switch (state->state) {
    case 0: {
        Actor *player = g_levelData->player;

        if (player != NULL) {
            BOOL near;

            if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
                near = FALSE;
            } else {
                near = IsPlayerAtMouth(state, player);
            }
            if (near) {
                state->rider = player;
                if (DotVec(&player->rot[2], &GetSalamanderBody(state)->rot[2]) > 0.0f) {
                    state->timer = 0.0f;
                    state->state = 1;
                } else {
                    StartSalamanderCarry(state);
                }
                StartActorEvent(GetSalamanderBody(state), 1);
                PlaySfxAtPositionB(0x128, &GetSalamanderBody(state)->pos, 40.0f);
            }
        }
        break;
    }
    case 1: {
        Vec heading;
        Vec dir;

        TurnToRider(scene, state, &dir, &heading);
        break;
    }
    case 3:
        StepSalamanderCarry(scene, actor, state);
        break;
    case 4: {
        Vec heading;
        Vec dir;

        WalkToTarget(scene, state, &dir, &heading);
        break;
    }
    case 6:
        StepSalamanderThrow(scene, actor, state);
        break;
    case 8:
        StartSalamanderStep(state, 10, 9);
        break;
    case 9: {
        RenderSlotExtraData *bodyExtra = GetSalamanderBody(state)->extraData;

        bodyExtra->flags &= 0xBFFFFFFF;
        bodyExtra->pendingAnim = -1;
        GetSalamanderBody(state)->pos = state->home;
        SwitchAnimChannel(GetSalamanderBody(state), 0);
        FaceBasisAlong(GetSalamanderBody(state)->rot, &state->homeForward);
        state->flags = 0;
        state->flags |= 1;
        state->timer = 0.0f;
        state->state = 0;
        break;
    }
    }
    if (state->state != 0 && state->state != 3 && HasRootMotion(ownerExtra)) {
        ScaleAddVec(&owner->pos, &owner->rot[2], ownerExtra->rootDelta.y, &owner->pos);
        if (rider != NULL) {
            for (i = 0; i < state->holderCount; i++) {
                Actor *holder = state->holders[i];

                if (state->holders[i] != NULL && IsBonusBubbleUnpopped(holder)) {
                    Vec gap;

                    f32 reach = holder->extentMax.z * holder->scale.x;

                    SubVecXZ(&gap, &rider->pos, &holder->pos);
                    if (ComputeXZDistance(&gap.x) < 0.5f + reach) {
                        HitBonusBubble(holder, rider, &holder->pos);
                    }
                }
            }
        }
        if (rider != NULL && g_resolvedCourseHandle.hazardSoundSlot != 0) {
            f32 clock = state->eventClock + scene->frameDt;
            f32 whole;

            SplitFloatToFloat(&whole, clock);
            if (whole > state->eventClock) {
                StartKeroEvent(g_scene->vm, g_resolvedCourseHandle.hazardSoundSlot, 6, whole);
            }
            state->eventClock = clock;
        }
    }
    {
        Vec heading;
        Vec attach;

        HoldRider(scene->frameDt, actor, state, rider, &attach, &heading);
    }
    AdvanceAnimTimerAndEvaluate(owner, scene->frameDt);
    ownerExtra->prevPos = owner->pos;
}

/* Whether the creature's animation moved it this frame. */
static BOOL HasRootMotion(RenderSlotExtraData *extra) {
    return fabsf(extra->rootDelta.y) > 1e-07f;
}

/* Holds the carried player at the creature's attach point: point 0 in
 * states 3, 4 and 6; point 1, a little higher, in 5 and 7, turning the
 * player toward where the creature faces. `attach` and `heading` are the
 * caller's scratch Vecs. */
static void HoldRider(f32 dt, Actor *actor, SalamanderExtraData *state, Actor *rider, Vec *attach, Vec *heading) {
    if (rider == NULL || !(state->flags & 2)) {
        return;
    }
    switch (state->state) {
    case 3:
    case 4:
    case 6:
        GetAttachPointPositions(GetSalamanderBody(state), 1, &kRiderAttachPoints[0], attach, FALSE);
        rider->pos = *attach;
        break;
    case 5:
    case 7:
        GetAttachPointPositions(((SalamanderExtraData *) actor->extraData)->owner, 1,
                                &kRiderAttachPoints[1], attach, FALSE);
        attach->y += 0.1f;
        rider->pos = *attach;
        SteerHeadingToward(heading, rider, &GetSalamanderBody(state)->rot[2], dt);
        FaceBasisAlong(rider->rot, heading);
        break;
    }
}

/**
 * @note Address: 0x8008CAB0
 * @note Size: 0x6C
 * @note Match: 100%
 *
 * Makes `node` a water splash (code 0x40), hidden until StartWaterSplash,
 * drawn as kind 2, with a child actor to play its frames. Returns `node`.
 *
 * Retail's call to AllocChildActorWithShapeRecordBuffer leaves r4 = 2 from
 * the draw kind store; the callee takes one argument and never reads it.
 */
Actor *InitWaterSplash(Actor *node) {
    WaterSplashExtraData *sub;

    InitCtxSubtypeAndAllocExtraData(node, ACTOR_CODE_WATER_SPLASH);
    sub = node->extraData;
    node->flags |= (ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    node->drawKind = 2;
    sub->sequence = AllocChildActorWithShapeRecordBuffer(node);
    return node;
}

/**
 * @note Address: 0x8008CA48
 * @note Size: 0x68
 * @note Match: 100%
 *
 * Adds model `frame` to `splash` with the colour `color` (0xRRGGBB), shown
 * for `duration` 1/30 s frames after the previous one.
 */
void AppendWaterSplashFrame(s32 splash, s32 frame, s32 duration, s32 color) {
    WaterSplashExtraData *extraData = ((Actor *) splash)->extraData;

    extraData->frames[extraData->count] = (Actor *) frame;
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
 * @note Match: 100%
 *
 * Plays the water splash `actor` at `offset` from `parent`: shows it, puts
 * it there with the parent's orientation, and queues each frame's model on
 * its player child for that frame's time.
 */
void StartWaterSplash(Actor *actor, Actor *parent, Vec *offset) {
    WaterSplashExtraData *extra;
    AlignedMtx44 mtx;
    f32 scale;
    int i;

    actor->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    extra = (WaterSplashExtraData *) actor->extraData;
    extra->parent = parent;
    extra->index = 0;
    extra->timer = 0.0f;
    extra->parent = parent;
    extra->offset = *offset;
    if (parent != NULL) {
        BuildNodeLocalToWorldMtx(mtx.m, extra->parent);
        TransformPoint(&actor->pos, &extra->offset, mtx.m);
        actor->rot[0] = ((Actor *) extra->parent)->rot[0];
        actor->rot[1] = ((Actor *) extra->parent)->rot[1];
        actor->rot[2] = ((Actor *) extra->parent)->rot[2];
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
 * @note Match: 100%
 *
 * Tick of a water splash: steps to the next frame each time the timer passes
 * its end and hides the splash after the last; otherwise blends the frame's
 * colour toward the next one's and keeps the splash on its parent.
 */
void TickWaterSplash(Scene *scene, Actor *actor) {
    WaterSplashExtraData *extra = (WaterSplashExtraData *) actor->extraData;
    AlignedMtx44 mtx;
    int i;

    extra->timer += scene->frameDt;
    while (extra->timer >= 0.033333335f * extra->times[extra->index + 1]) {
        if (++extra->index >= extra->count) {
            actor->flags |= ACTOR_FLAG_DISABLED | 0x40;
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
        actor->rot[0] = ((Actor *) extra->parent)->rot[0];
        actor->rot[1] = ((Actor *) extra->parent)->rot[1];
        actor->rot[2] = ((Actor *) extra->parent)->rot[2];
    }
}
