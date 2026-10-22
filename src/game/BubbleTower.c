#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <stddef.h>

#include "game/ActorCode.h"
#include "game/Actor.h"
#include "game/BubbleTowerExtraData.h"
#include "game/BombExtraData.h"
#include "game/MotionNodeState.h"
#include "game/MotionNodeOps.h"
#include "game/GameState.h"
#include "game/Vec3Math.h"
#include "game/PsVec.h"
#include "game/RenderSlotExtraData.h"
#include "game/Scene.h"
#include "game/ActorMovement.h"
#include "game/KeroVM.h"
#include "game/UnitAxes.h"
#include "game/AlignedMtx44.h"
#include "game/CameraMatrices.h"
#include "game/ResetLevelExitGlobals.h"
#include "game/Mtx44Identity.h"
#include "game/MtxRowConcat.h"
#include "game/MathConstants.h"
#include "game/BubbleTower.h"
#include "game/PlainMtx44.h"
#include "game/Bomb.h"
#include "game/TransformPoints.h"
#include "game/BillboardNumberActor.h"
#include "game/SfxEmitters.h"
#include "game/BonusBubbleExtraData.h"
#include "game/AllocMotionActor.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/MotionSweep.h"

/* The orbit ring's tuning: [0] the angle it turns at, per second, [1] the
 * spin angle StepBubbleTowerSpin reaches, [4] how long StepBubbleTowerTurn
 * runs; the rest are not read. */
f32 g_bubbleTowerParams[5] = {DEG_TO_RAD(35.0f), -DEG_TO_RAD(20.0f), 4.5f, 1.5f, 3.5f};

static BOOL IsAboveRingTop(BubbleTowerExtraData *extra, Actor *player);

/* Whether `actor` is a live actor in one of the airborne poses 9 to 0x15. */
static inline s32 IsInAirbornePose(Actor *actor) {
    s32 result;

    if (actor != NULL) {
        RenderSlotExtraData *extra = actor->extraData;

        result = 0;
        if ((s32) extra->pose >= 9 && (s32) extra->pose <= 0x15) {
            result = 1;
        }
    } else {
        result = 0;
    }
    return result;
}

/* How far apart a and b are on the ground, squared. */
static inline f32 GroundDistanceSquared(Vec *a, Vec *b) {
    f32 dx = a->x - b->x;
    f32 dz = a->z - b->z;

    dx *= dx;
    dx += dz * dz;
    return dx;
}

/**
 * @note Address: 0x80068DC0
 * @note Size: 0x2C4
 * @note Match: 100%
 *
 * Sets up a Bubble Tower (Bottle Cap #35) on `actor` (extra data code 0x22). The hub, the six
 * ring actors and the top actor get extra data code 0x24 that says which part
 * of the ring they are; the bubbles become tower bonus bubbles (code 0x25). With a `shapeSource` a
 * shadow actor is made that shows the textures of `actor` and `shapeSource`.
 * Finally a sound emitter is started on `actor` and the ring is placed.
 */
void InitBubbleTower(Actor *actor, Actor *shapeSource, Actor *hub, Actor *spare, Actor *ring0, Actor *ring1, Actor *ring2, Actor *ring3,
                 Actor *ring4, Actor *ring5, Actor *bubble0, Actor *bubble1, Actor *bubble2, Actor *bubble3, Actor *bubble4, Actor *bubble5,
                 Actor *top) {
    BubbleTowerExtraData *extra;
    s32 i;

    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_BUBBLE_TOWER);
    extra = (BubbleTowerExtraData *) actor->extraData;
    extra->center = actor;
    extra->hub = hub;
    extra->spare = spare;
    if (spare != NULL) {
        DisableBombHold(spare);
    }
    extra->ring[0] = ring0;
    extra->ring[1] = ring1;
    extra->ring[2] = ring2;
    extra->ring[3] = ring3;
    extra->ring[4] = ring4;
    extra->ring[5] = ring5;
    extra->top = top;
    InitCtxSubtypeAndAllocExtraData(extra->hub, ACTOR_CODE_BUBBLE_TOWER_PART);
    ((BubbleTowerPartExtraData *) extra->hub->extraData)->part = -1;
    ((BubbleTowerPartExtraData *) extra->hub->extraData)->ring = extra;
    ((BubbleTowerPartExtraData *) extra->hub->extraData)->center = actor;
    extra->hub->flags &= ~0x100;
    for (i = 0; i < 6; i++) {
        BubbleTowerPartExtraData *part;

        extra->ring[i]->flags &= ~0x100;
        InitCtxSubtypeAndAllocExtraData(extra->ring[i], ACTOR_CODE_BUBBLE_TOWER_PART);
        part = (BubbleTowerPartExtraData *) extra->ring[i]->extraData;
        part->part = i;
        part->ring = extra;
        part->center = actor;
    }
    InitCtxSubtypeAndAllocExtraData(extra->top, ACTOR_CODE_BUBBLE_TOWER_PART);
    ((BubbleTowerPartExtraData *) extra->top->extraData)->part = -2;
    ((BubbleTowerPartExtraData *) extra->top->extraData)->ring = extra;
    ((BubbleTowerPartExtraData *) extra->top->extraData)->center = actor;
    extra->top->pos.x = extra->center->pos.x;
    extra->top->pos.y = 3.8f + extra->center->pos.y;
    extra->top->pos.z = extra->center->pos.z;
    extra->top->flags |= 0x140;
    extra->bubble[0] = bubble0;
    extra->bubble[1] = bubble1;
    extra->bubble[2] = bubble2;
    extra->bubble[3] = bubble3;
    extra->bubble[4] = bubble4;
    extra->bubble[5] = bubble5;
    for (i = 0; i < 6; i++) {
        Actor *bubble = extra->bubble[i];

        if (bubble != NULL) {
            InitCtxSubtypeAndAllocExtraData(bubble, ACTOR_CODE_BONUS_BUBBLE);
            InitBonusBubble(bubble);
            bubble->subtype = ACTOR_CODE_TOWER_BONUS_BUBBLE;
            bubble->unk1B_lo = 0xA;
            bubble->flags &= ~ACTOR_FLAG_SOLID;
            ((BonusBubbleExtraData *) bubble->extraData)->mode |= 0xD;
        }
    }
    extra->unkDA = 1;
    if (shapeSource != NULL) {
        extra->shadow = AllocMotionActor(actor, MOTION_KIND_TEXTURE_KEYFRAMES, MOTION_EASING_EASE_OUT);
        AddTextureKeyframe(extra->shadow);
        AppendTextureKeyframe(extra->shadow, actor->shapeIndex, 3.0f, 1);
        AppendTextureKeyframe(extra->shadow, shapeSource->shapeIndex, 6.0f, 0);
        ((MotionNodeState *) extra->shadow->extraData)->u.keys.flags = 1;
    }
    extra->emitter = SpawnSfxEmitterActor(0x112, extra->center, 20.0f);
    TurnBubbleTower(extra, 0.03f);
}

/**
 * @note Address: 0x80068DA4
 * @note Size: 0x1C
 * @note Match: 100%
 *
 * Sets g_bubbleTowerParams: [0] the spin speed, [1] the tilt angle and [4]
 * the spin time. Slots 2 and 3 are stored but nothing reads them.
 */
void SetBubbleTowerParams(f32 spinSpeed, f32 spinTime, f32 tilt, f32 unused2, f32 unused3) {
    g_bubbleTowerParams[0] = spinSpeed;
    g_bubbleTowerParams[1] = tilt;
    g_bubbleTowerParams[2] = unused2;
    g_bubbleTowerParams[3] = unused3;
    g_bubbleTowerParams[4] = spinTime;
}

/**
 * @note Address: 0x80068A20
 * @note Size: 0x384
 * @note Match: 100%
 *
 * Turns the orbit ring of `extra` by `angle`. The hub and the spare take the
 * centre position raised by 3.8f (the spare by 0.48f more) and
 * face along `angle`. Each of the six ring actors is put on a circle round the
 * centre, a sixth of a turn after the one before, and faced along `angle`; its
 * bubble, unless it is flagged 0x20000000, goes to the same spot (raised by
 * 0.48f) with a tilt of its own.
 */
void TurnBubbleTower(BubbleTowerExtraData *extra, f32 angle) {
    AlignedMtx44 orbit;
    AlignedMtx44 shift;
    AlignedMtx44 base;
    AlignedMtx44 turn;
    AlignedMtx44 tilt;
    Vec basis[3];
    Vec point;
    s32 i;

    RotYToMtx44(turn.m, angle);
    RotateVectors(turn.m, &extra->hub->rot[0], g_unitAxes, 3);
    extra->hub->flags |= ACTOR_FLAG_ROTATED;
    extra->hub->pos.x = extra->center->pos.x;
    extra->hub->pos.y = 3.8f + extra->center->pos.y;
    extra->hub->pos.z = extra->center->pos.z;
    if (extra->spare != NULL) {
        RotateVectors(turn.m, &extra->spare->rot[0], g_unitAxes, 3);
        extra->spare->flags |= ACTOR_FLAG_ROTATED;
        extra->spare->pos.x = extra->center->pos.x;
        extra->spare->pos.y = 0.48f + (3.8f + extra->center->pos.y);
        extra->spare->pos.z = extra->center->pos.z;
    }

    for (i = 0; i < 6; i++) {
        Mtx44Identity(shift.m);
        base = shift;
        shift.m[3][0] = -extra->center->pos.x;
        shift.m[3][1] = 3.8f - extra->center->pos.y;
        shift.m[3][2] = 2.364f - extra->center->pos.z;
        RotYToMtx44(turn.m, 1.0471976f * i + angle);
        base.m[3][0] = extra->center->pos.x;
        base.m[3][1] = extra->center->pos.y;
        base.m[3][2] = extra->center->pos.z;
        ConcatMtx44(orbit.m, shift.m, turn.m);
        ConcatMtx44(orbit.m, orbit.m, base.m);
        point.x = extra->center->pos.x;
        point.y = extra->center->pos.y;
        point.z = extra->center->pos.z;
        TransformPoint(&extra->ring[i]->pos, &point, orbit.m);
        RotYToMtx44(turn.m, angle);
        RotateVectors(turn.m, &extra->ring[i]->rot[0], g_unitAxes, 3);
        extra->ring[i]->flags |= ACTOR_FLAG_ROTATED;
        if (!(extra->bubble[i]->flags & 0x20000000)) {
            RotYToMtx44(tilt.m, 3.1415927f * (60.0f * i + 180.0f) / 180.0f);
            RotateVectors(tilt.m, basis, g_unitAxes, 3);
            TransformPoint(&extra->bubble[i]->pos, &point, orbit.m);
            extra->bubble[i]->pos.y += 0.48f;
            RotateVectors(turn.m, &extra->bubble[i]->rot[0], basis, 3);
            extra->bubble[i]->flags |= ACTOR_FLAG_ROTATED;
        }
    }
}

/**
 * @note Address: 0x800685AC
 * @note Size: 0x474
 * @note Match: 100%
 *
 * A state of the orbit ring while it turns up to speed: the ring angle
 * advances by dt * g_bubbleTowerParams[0] * (1 - the easing curve of the timer) and
 * the held actor is carried round the centre with it. Once the timer reaches
 * g_bubbleTowerParams[4], if the ring holds an actor it keeps the pose of that
 * actor and of the hub, works out the spin axis (the vertical crossed with
 * the way from the centre to the level player, then reversed), takes
 * the level player's pose in the held actor's place and ends the state
 * (to state 6 if flag 4 is set, otherwise to state 3 after running the
 * centre's event 2 and a sound). With nothing held it ends in state 1
 * instead once the level player has dropped below the hub.
 */
s32 StepBubbleTowerTurn(Scene *scene, Actor *actor, BubbleTowerExtraData *extra) {
    PlainMtx44 base;
    PlainMtx44 turn;
    PlainMtx44 shift;
    PlainMtx44 orbit;
    Actor *player = g_levelData->player;
    Actor *held;
    f32 ease;

    extra->timer += scene->frameDt;
    if (extra->timer >= g_bubbleTowerParams[4]) {
        held = extra->held;
        if (held != NULL) {
            Vec dir;

            extra->heldBasis[0] = held->rot[0];
            extra->heldBasis[1] = extra->held->rot[1];
            extra->heldBasis[2] = extra->held->rot[2];
            extra->heldPos = extra->held->pos;
            extra->hubBasis[0] = extra->hub->rot[0];
            extra->hubBasis[1] = extra->hub->rot[1];
            extra->hubBasis[2] = extra->hub->rot[2];
            extra->timer = 0.0f;
            if (extra->flags & 4) {
                extra->timer = 0.0f;
                extra->unkDA = 6;
            } else {
                if (extra->center->flags & 0x800000) {
                    StartKeroEvent(g_scene->vm, extra->center->eventIndex, extra->center, 2);
                }
                extra->unkDA = 3;
                ((MotionNodeState *) extra->shadow->extraData)->u.keys.index = 0;
                PlaySfxAtPositionB(0x113, &extra->hub->pos, 20.0f);
            }
            SubVecXZ(&dir, &player->pos, &extra->center->pos);
            NormalizeVec3(&dir);
            CrossVec(&g_unitAxes[1], &dir, &extra->axis);
            NormalizeVec3(&extra->axis);
            extra->axis.x = -extra->axis.x;
            extra->axis.y = -extra->axis.y;
            extra->axis.z = -extra->axis.z;
            extra->heldPos = player->pos;
            extra->heldBasis[0] = player->rot[0];
            extra->heldBasis[1] = player->rot[1];
            extra->heldBasis[2] = player->rot[2];
            return 1;
        }
        if (g_levelData->player->pos.y < (3.8f + extra->hub->pos.y) - 0.1f) {
            extra->unkDA = 1;
            return 1;
        }
    }
    ease = 1.0f - EvaluateEasingCurve(3, extra->timer, g_bubbleTowerParams[4]);
    extra->angle = scene->frameDt * (g_bubbleTowerParams[0] * ease) + extra->angle;
    TurnBubbleTower(extra, extra->angle);
    held = extra->held;
    if (held != NULL) {
        Mtx44Identity(shift.m);
        base = shift;
        shift.m[3][0] = -extra->center->pos.x;
        shift.m[3][1] = -extra->center->pos.y;
        shift.m[3][2] = -extra->center->pos.z;
        RotYToMtx44(turn.m, extra->angle - extra->baseAngle);
        base.m[3][0] = extra->center->pos.x;
        base.m[3][1] = extra->center->pos.y;
        base.m[3][2] = extra->center->pos.z;
        ConcatMtx44(orbit.m, shift.m, turn.m);
        ConcatMtx44(orbit.m, orbit.m, base.m);
        TransformPoint(&held->pos, &held->pos, orbit.m);
        RotateVectors(orbit.m, &held->rot[0], &held->rot[0], 3);
        held->flags |= ACTOR_FLAG_ROTATED;
    }
    return 0;
}

/**
 * @note Address: 0x800682EC
 * @note Size: 0x2C0
 * @note Match: 100%
 *
 * A state of the orbit ring in which it spins about `axis` while the held
 * actor is carried round with it: the angle grows with the state's timer
 * (up to g_bubbleTowerParams[1] at 0.2f seconds, where the state ends and
 * the ring goes to state 4). The ring, the hub, the bubbles and the spare are
 * moved by the matrix of that turn about the centre (lifted by 3.8f),
 * and so is the held actor, which takes the turned `heldPos` and `heldBasis`. Returns 1 when the state is over.
 */
s32 StepBubbleTowerSpin(Scene *scene, Actor *actor, BubbleTowerExtraData *extra) {
    AlignedMtx44 orbit;
    AlignedMtx44 shift;
    AlignedMtx44 base;
    AlignedMtx44 turn;
    Actor *held = extra->held;
    f32 ratio;
    f32 angle;
    s32 i;

    extra->timer += scene->frameDt;
    if (extra->timer >= 0.2f) {
        extra->timer = 0.0f;
        extra->unkDA = 4;
        return 1;
    }
    ratio = extra->timer / 0.2f;
    angle = g_bubbleTowerParams[1] * ((ratio > 1.0f) ? 1.0f : ratio);
    Mtx44Identity(shift.m);
    base = shift;
    shift.m[3][0] = -extra->center->pos.x;
    shift.m[3][1] = -(3.8f + extra->center->pos.y);
    shift.m[3][2] = -extra->center->pos.z;
    AxisAngleToMtx44(turn.m, &extra->axis, angle);
    base.m[3][0] = extra->center->pos.x;
    base.m[3][1] = 3.8f + extra->center->pos.y;
    base.m[3][2] = extra->center->pos.z;
    ConcatMtx44(orbit.m, shift.m, turn.m);
    ConcatMtx44(orbit.m, orbit.m, base.m);
    TurnBubbleTower(extra, extra->angle);
    RotateVectors(turn.m, &extra->hub->rot[0], extra->hubBasis, 3);
    for (i = 0; i < 6; i++) {
        TransformPoint(&extra->ring[i]->pos, &extra->ring[i]->pos, orbit.m);
        RotateVectors(turn.m, &extra->ring[i]->rot[0], &extra->ring[i]->rot[0], 3);
        if (!(extra->bubble[i]->flags & 0x20000000)) {
            TransformPoint(&extra->bubble[i]->pos, &extra->bubble[i]->pos, orbit.m);
        }
    }
    RotateVectors(orbit.m, &extra->spare->rot[0], &extra->spare->rot[0], 3);
    if (held != NULL) {
        f32 x = extra->center->pos.x;
        f32 y = 3.8f + extra->center->pos.y;
        f32 z = extra->center->pos.z;

        shift.m[3][0] = -x;
        shift.m[3][1] = -y;
        shift.m[3][2] = -z;
        base.m[3][0] = x;
        base.m[3][1] = y;
        base.m[3][2] = z;
        ConcatMtx44(orbit.m, shift.m, turn.m);
        ConcatMtx44(orbit.m, orbit.m, base.m);
        RotateVectors(orbit.m, &held->rot[0], extra->heldBasis, 3);
        TransformPoint(&held->pos, &extra->heldPos, orbit.m);
    }
    return 0;
}

/**
 * @note Address: 0x80067FB8
 * @note Size: 0x334
 * @note Match: 100%
 *
 * StepBubbleTowerSpin's counterpart in which the spin slows to a stop: the
 * angle falls from g_bubbleTowerParams[1] to 0 over 0.2f seconds (then the
 * state ends and the ring goes to state 8). Once it is down to 0.3f
 * the held actor is let go: its drop point is set to where it is
 * relative to the centre (flat), normalised, and ResetWalkerForLaunch
 * launches it. Then the ring and the held actor are turned as in
 * StepBubbleTowerSpin. Returns 1 when the state is over.
 */
s32 StepBubbleTowerSpinDown(Scene *scene, Actor *actor, BubbleTowerExtraData *extra) {
    AlignedMtx44 orbit;
    AlignedMtx44 shift;
    AlignedMtx44 base;
    AlignedMtx44 turn;
    Actor *held = extra->held;
    f32 ratio;
    f32 angle;
    s32 i;

    extra->timer += scene->frameDt;
    if (extra->timer >= 0.2f) {
        extra->timer = 0.0f;
        extra->unkDA = 8;
        return 1;
    }
    {
        f32 left = 1.0f - extra->timer / 0.2f;

        ratio = (left < 0.0f) ? 0.0f : left;
    }
    angle = g_bubbleTowerParams[1] * ratio;
    if (extra->held != NULL) {
        if (ratio <= 0.3f) {
            Vec *drop = &((RenderSlotExtraData *) held->extraData)->sweep->anchor;

            SubVecXZ(drop, &held->pos, &extra->center->pos);
            NormalizeVec3(drop);
            ResetWalkerForLaunch(held, 0, 4.2000003f, -1.0471976f);
            extra->held = NULL;
        }
    }
    Mtx44Identity(shift.m);
    base = shift;
    shift.m[3][0] = -extra->center->pos.x;
    shift.m[3][1] = -(3.8f + extra->center->pos.y);
    shift.m[3][2] = -extra->center->pos.z;
    AxisAngleToMtx44(turn.m, &extra->axis, angle);
    base.m[3][0] = extra->center->pos.x;
    base.m[3][1] = 3.8f + extra->center->pos.y;
    base.m[3][2] = extra->center->pos.z;
    ConcatMtx44(orbit.m, shift.m, turn.m);
    ConcatMtx44(orbit.m, orbit.m, base.m);
    TurnBubbleTower(extra, extra->angle);
    RotateVectors(turn.m, &extra->hub->rot[0], extra->hubBasis, 3);
    for (i = 0; i < 6; i++) {
        TransformPoint(&extra->ring[i]->pos, &extra->ring[i]->pos, orbit.m);
        RotateVectors(turn.m, &extra->ring[i]->rot[0], &extra->ring[i]->rot[0], 3);
        if (!(extra->bubble[i]->flags & 0x20000000)) {
            TransformPoint(&extra->bubble[i]->pos, &extra->bubble[i]->pos, orbit.m);
        }
    }
    RotateVectors(orbit.m, &extra->spare->rot[0], &extra->spare->rot[0], 3);
    if (held != NULL) {
        f32 x = extra->center->pos.x;
        f32 y = 3.8f + extra->center->pos.y;
        f32 z = extra->center->pos.z;

        shift.m[3][0] = -x;
        shift.m[3][1] = -y;
        shift.m[3][2] = -z;
        base.m[3][0] = x;
        base.m[3][1] = y;
        base.m[3][2] = z;
        ConcatMtx44(orbit.m, shift.m, turn.m);
        ConcatMtx44(orbit.m, orbit.m, base.m);
        RotateVectors(orbit.m, &held->rot[0], extra->heldBasis, 3);
        TransformPoint(&held->pos, &extra->heldPos, orbit.m);
    }
    return 0;
}

/**
 * @note Address: 0x80067A94
 * @note Size: 0x524
 * @note Match: 97.57% (fuzzy) 93 (objcmp) 93 (rawdiff)
 *
 * Tick callback of a code 0x22 actor, the orbit ring (see OrbitRing.h). First
 * it hits the six bubbles against the level player when the player is above
 * the hub and not in the state flagged 0x80: a bubble within its own radius of
 * the player runs HitBonusBubble. Then it runs the ring's state (`unkDA`):
 * 0 idles, turning the ring and, after 3.0f seconds, letting the top
 * actor be touched; 2, 3 and 5 are the StepOrbitRing states for turning up,
 * spinning and slowing; 4 waits; 6 ends the catch and puts the actor away;
 * 7 turns the ring while the level player is there; 8 turns it up while
 * carrying the held actor and runs events 5 at the end; 1 resets the ring.
 *
 * NonMatching: retail loads the top actor through the unadvanced extra data
 * pointer, and passes the player and its position to HitBonusBubble, which reads
 * only the bubble.
 */
static inline Actor *GetHeldActor(BubbleTowerExtraData *arg0) {
    return arg0->held;
}

/**
 * @note Match: 97.57% (fuzzy) 24 (objcmp) 24 (rawdiff)
 */
void TickBubbleTower(Scene *scene, Actor *actor) {
    BubbleTowerExtraData *extra = actor->extraData;
    Actor *player = g_levelData->player;
    f32 reach = extra->bubble[0]->extentMax.x * extra->bubble[0]->scale.x;
    f32 reachSquared = reach * reach;
    s32 i;
    BubbleTowerExtraData *walk = extra;
    if ((player != 0) && IsAboveRingTop(extra, player)) {
        if (!(((RenderSlotExtraData *)player->extraData)->flags & 0x80)) {
            for (i = 0; i < 6; i++) {
                if (SquareDistVec(&walk->bubble[0]->pos, &player->pos) < reachSquared) {
                    HitBonusBubble(walk->bubble[0], player, &player->pos);
                }
                walk = (BubbleTowerExtraData *)(((u8 *)walk) + 4);
            }
        }
    }
    switch (extra->unkDA) {
    case 0:
        extra->angle = (g_bubbleTowerParams[0] * scene->frameDt) + extra->angle;
        if (extra->angle > 6.2831855f) {
            extra->angle = (extra->baseAngle = extra->angle - 6.2831855f);
        }
        if (!(extra->top->flags & 0x100)) {
            extra->delay += scene->frameDt;
            if (extra->delay >= 3.0f) {
                extra->top->flags |= 0x100;
            }
        }
        TurnBubbleTower(extra, extra->angle);
        break;

    case 2:
        StepBubbleTowerTurn(scene, actor, extra);
        break;

    case 3:
        StepBubbleTowerSpin(scene, actor, extra);
        break;

    case 4:
        extra->timer += scene->frameDt;
        if (extra->timer >= 1.0f) {
            extra->timer = 0.0f;
            extra->unkDA = 5;
        }
        break;

    case 5:
        StepBubbleTowerSpinDown(scene, actor, extra);
        break;

    case 6:
        extra->timer += scene->frameDt;
        if (extra->flags & 4) {
            if (extra->spare != NULL) {
                StartHitReaction(extra->spare, extra->held);
            }
            extra->flags &= ~4;
        }
        if (((BombExtraData *)extra->spare->extraData)->target == NULL) {
            if (extra->center->flags & 0x800000) {
                StartKeroEvent(g_scene->vm, extra->center->eventIndex, extra->center, 3);
            }
            if (extra->center->flags & 0x800000) {
                StartKeroEvent(g_scene->vm, extra->center->eventIndex, extra->center, 5);
            }
            if (extra->spare != NULL) {
                RestoreActorScaleAndFlags(extra->spare);
            }
            extra->held = NULL;
            extra->unkDA = 1;
        }
        break;

    case 8:
        extra->timer += scene->frameDt;
        if (extra->timer >= 1.0f) {
            if (extra->center->flags & 0x800000) {
                StartKeroEvent(g_scene->vm, extra->center->eventIndex, extra->center, 5);
            }
            extra->unkDA = 1;
        } else {
            Actor *held;
            extra->angle = (scene->frameDt * (g_bubbleTowerParams[0] * EvaluateEasingCurve(3, extra->timer, 1.0f))) + extra->angle;
            TurnBubbleTower(extra, extra->angle);
            held = GetHeldActor(extra);
            if (held != NULL) {
                PlainMtx44 base;
                PlainMtx44 turn;
                PlainMtx44 shift;
                PlainMtx44 orbit;
                Mtx44Identity(shift.m);
                base = shift;
                shift.m[3][0] = -extra->center->pos.x;
                shift.m[3][1] = -extra->center->pos.y;
                shift.m[3][2] = -extra->center->pos.z;
                RotYToMtx44(turn.m, extra->angle - extra->baseAngle);
                base.m[3][0] = extra->center->pos.x;
                base.m[3][1] = extra->center->pos.y;
                base.m[3][2] = extra->center->pos.z;
                ConcatMtx44(orbit.m, shift.m, turn.m);
                ConcatMtx44(orbit.m, orbit.m, base.m);
                TransformPoint(&held->pos, &held->pos, orbit.m);
                RotateVectors(orbit.m, &held->rot[0], &held->rot[0], 3);
                held->flags |= ACTOR_FLAG_ROTATED;
            }
        }
        break;

    case 7:
        if (g_levelData->player == NULL) {
            extra->unkDA = 1;
        } else {
            extra->angle = (g_bubbleTowerParams[0] * scene->frameDt) + extra->angle;
            if (extra->angle > 6.2831855f) {
                extra->angle = (extra->baseAngle = extra->angle - 6.2831855f);
            }
            TurnBubbleTower(extra, extra->angle);
        }
        break;

    case 1:
        extra->timer = 0.0f;
        extra->unkDA = 0;
        extra->unk30 = 0.0f;
        extra->flags = 0;
        ((MotionNodeState *)extra->shadow->extraData)->u.keys.index = 0;
        extra->top->flags |= 4;
        break;
    }

    extra->baseAngle = extra->angle;
}

/**
 * @note Address: 0x800676A8
 * @note Size: 0x3EC
 * @note Match: 97.80% (fuzzy) 46 (objcmp) 46 (rawdiff)
 *
 * Hit handler of the actors that make up an orbit ring (code 0x24, see
 * BubbleTowerExtraData.h): `target` is the hub, a ring member or the top
 * actor and `mover` whatever touched it. Does nothing while `mover` is in
 * the state flagged 0x80, the level is in a state that stops input (0x820)
 * or the ring is neither idle (0) nor turning up (2), and only a mover in
 * the frog states 6, 14 or 9-21 counts. It has to be above the hub's
 * height and within the ring's reach of the centre and of the hub or of
 * one of the ring members; otherwise the ring's idle timer and the top
 * actor's 0x100 flag are cleared and 0 is returned. When it does touch, the
 * ring goes to state 2 holding `mover` (centre event 1), `mover` is put
 * just above the hub, turned to face along the ground towards it and
 * handed to GrabFrog, and the centre's event 7 runs (and
 * flag 4 is set) unless it is already close to a ring member, when event 6
 * runs instead. Returns 1.
 *
 * The pose test uses an IsInAirbornePose helper (as in Elevator.c), which
 * gives retail's branch shape.
 *
 * NonMatching: the ring loop has retail's shape (two counted passes of
 * three tests). Retail still keeps the extra-data base with 0x40 as each
 * load's displacement, re-reads the mover's position on each pass, and
 * carries a dead counter stepping by 2; the rest is register numbering.
 */
s32 HitBubbleTowerPart(Actor *target, Actor *mover, Vec *moverPos) {
    BubbleTowerExtraData *ring = ((BubbleTowerPartExtraData *) target->extraData)->ring;
    s32 closeToRing;
    s32 hit;
    RenderSlotExtraData *moverExtra = mover->extraData;
    Actor *center;
    f32 point[3]; /* an array, not a Vec: retail keeps it in its stack slot */
    s32 i;

    if (moverExtra->flags & 0x80) {
        return 0;
    }
    if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
        return 0;
    }
    if ((ring->unkDA == 0) || (ring->unkDA == 2)) {
        u8 pose = moverExtra->pose;

        closeToRing = 0;
        if (((pose == 0xE) || (pose == 6)) || IsInAirbornePose(mover)) {
            center = ring->center;
            point[0] = center->pos.x;
            point[1] = 3.8f + center->pos.y;
            point[2] = center->pos.z;
            if (mover->pos.y <= point[1]) {
                hit = 0;
            } else if (GroundDistanceSquared((Vec *) point, &mover->pos) < 14.244585f) {
                if (GroundDistanceSquared(&ring->hub->pos, &mover->pos) < 3.61f) {
                    hit = 1;
                } else {
                    /* Retail walks the six ring actors as two rows of three: a
                     * two-pass counted loop with the three tests unrolled. */
                    {
                        s32 j;
                        Vec *pos;

                        hit = 0;
                        for (i = 0; i < 2; i++) {
                            for (j = 0; j < 3; j++) {
                                pos = &mover->pos;
                                if (GroundDistanceSquared(&((Actor *(*)[3]) ring->ring)[i][j]->pos, pos) < 1.44f) {
                                    hit = 1;
                                    goto ring_done;
                                }
                            }
                        }
                    ring_done:;
                    }
                }
            } else {
                hit = 0;
            }
            if (!hit) {
                ring->delay = 0.0f;
                moverExtra->supportNode = NULL;
                ring->top->flags &= ~0x100;
                return 0;
            }
            if (center->flags & ACTOR_FLAG_HAS_EVENT) {
                StartKeroEvent(g_scene->vm, center->eventIndex, center, 1);
            }
            ring->flags |= 1;
            ring->unkDA = 2;
            mover->pos.y = 0.48f + ring->hub->pos.y;
            mover->rot[2].y = 0.0f;
            NormalizeVec3(&mover->rot[2]);
            mover->rot[1] = g_unitAxes[1];
            CrossVec(&mover->rot[1], &mover->rot[2], &mover->rot[0]);
            NormalizeVec3(&mover->rot[0]);
            GrabFrog(mover, 0, 1);
            ring->held = mover;
            for (i = 0; (i < 6) && (closeToRing == 0); i++) {
                if (GroundDistanceSquared(&ring->ring[i]->pos, &mover->pos) < 1.44f) {
                    closeToRing = 1;
                }
            }
            if (closeToRing == 0) {
                ring->flags |= 4;
                if (ring->center->flags & 0x800000) {
                    StartKeroEvent(g_scene->vm, ring->center->eventIndex, ring->center, 7);
                }
            } else {
                if (ring->center->flags & 0x800000) {
                    StartKeroEvent(g_scene->vm, ring->center->eventIndex, ring->center, 6);
                }
            }
            return 1;
        }
    }
    return 0;
}

/* Whether `player` is above the ring's top actor (with a little margin).
 * A plain static: retail pools its 0.24f here, ahead of HitBubbleTowerPart's
 * constants, although its only user is TickBubbleTower. */
static BOOL IsAboveRingTop(BubbleTowerExtraData *extra, Actor *player) {
    return 0.24f + extra->top->pos.y < player->pos.y;
}
