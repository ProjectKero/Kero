#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/Actor.h"
#include "game/ActorCode22ExtraData.h"
#include "game/GameState.h"
#include "game/NormalizeVec3Into.h"
#include "game/PsVec.h"
#include "game/RenderSlotExtraData.h"
#include "game/Scene.h"
#include "game/SetActorStateAndForward.h"
#include "game/SharedConstants.h"
#include "game/StartActorEvent.h"
#include "game/Vec3NormalizeH.h"
#include "game/UnitAxes.h"
#include <dolphin/mtx.h>
#include "game/AlignedMtx44.h"
#include "game/BuildRotationMatrices.h"
#include "game/EvaluateEasingCurve.h"
#include "game/Mtx44Identity.h"
#include "game/MtxRowConcat.h"
#include "game/MathConstants.h"
#include "game/OrbitRing.h"
#include "game/HitActorCode24.h"
#include "game/TickActorCode22.h"
#include "game/StepOrbitRingSpinDown.h"
#include "game/StepOrbitRingSpin.h"
#include "game/StepOrbitRingTurn.h"
#include "game/PlainMtx44.h"
#include "game/RestoreActorScaleAndFlags.h"
#include "game/RotateVectors.h"
#include "game/StartHitReaction.h"
#include "game/TransformPoint.h"
#include "game/HitComboTarget.h"
#include "game/ActorStateContext.h"
#include "game/ResetWalkerForLaunch.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/ActorCode1FExtraData.h"
#include "game/AllocActorWithBytes.h"
#include "game/AppendTextureKeyframe.h"
#include "game/ClearActorExtraDataFlag0x2At0x22.h"
#include "game/InitActorExtraDataForCode1F.h"
#include "game/RenderSlotFlags.h"
#include "game/SpawnSfxEmitterActor.h"
#include "game/AddTextureKeyframe.h"

/* How far apart a and b are on the ground, squared. */
static inline f32 GroundDistanceSquared(Vec *a, Vec *b) {
    f32 dx = a->x - b->x;
    f32 dz = a->z - b->z;

    return dz * dz + dx * dx;
}

/**
 * @note Address: 0x800676A8
 * @note Size: 0x3EC
 * @note Match: 85.18% (fuzzy)
 *
 * Hit handler of the actors that make up an orbit ring (code 0x24, see
 * ActorCode22ExtraData.h): `target` is the hub, a ring member or the top
 * actor and `mover` whatever touched it. Does nothing while `mover` is in
 * the state flagged 0x80, the level is in a state that stops input (0x820)
 * or the ring is neither idle (0) nor turning up (2), and only a mover in
 * the frog states 6, 14 or 9-21 counts. It has to be above the hub's
 * height and within the ring's reach of the centre and of the hub or of
 * one of the ring members; otherwise the ring's idle timer and the top
 * actor's 0x100 flag are cleared and 0 is returned. When it does touch, the
 * ring goes to state 2 holding `mover` (centre event 1), `mover` is put
 * just above the hub, turned to face along the ground towards it and
 * handed to SetActorStateAndForward, and the centre's event 7 runs (and
 * flag 4 is set) unless it is already close to a ring member, when event 6
 * runs instead. Returns 1.
 *
 * NonMatching: retail keeps the centre point on the stack and unrolls the ring
 * member loop three at a time with a count register.
 */
s32 HitActorCode24(Actor *target, Actor *mover, Vec *moverPos) {
    RenderSlotExtraData *moverExtra = mover->extraData;
    ActorCode22ExtraData *ring = ((ActorCode24ExtraData *) target->extraData)->ring;
    s32 closeToRing;
    s32 hit;
    Actor *center;
    Vec point;
    s32 i;

    if (moverExtra->flags & 0x80) {
        return 0;
    }
    if (g_levelData->flags & 0x820) {
        return 0;
    }
    if (ring->unkDA == 0 || ring->unkDA == 2) {
        u8 pose = moverExtra->pose;
        s32 eligible = 1;

        closeToRing = 0;
        if (pose != 0xE && pose != 6) {
            if (mover != NULL) {
                eligible = 0;
                if ((s32) pose >= 9 && (s32) pose <= 0x15) {
                    eligible = 1;
                }
            } else {
                eligible = 0;
            }
        }
        if (eligible) {
            center = ring->center;
            point.x = center->pos.x;
            point.y = lbl_8029DDFC + center->pos.y;
            point.z = center->pos.z;
            if (mover->pos.y <= point.y) {
                hit = 0;
            } else if (GroundDistanceSquared(&point, &mover->pos) < lbl_8029DE00) {
                if (GroundDistanceSquared(&ring->hub->pos, &mover->pos) < lbl_8029DE04) {
                    hit = 1;
                } else {
                    for (i = hit = 0; i < 6; i++) {
                        if (GroundDistanceSquared(&ring->ring[i]->pos, &mover->pos) < lbl_8029DE08) {
                            hit = 1;
                            break;
                        }
                    }
                }
            } else {
                hit = 0;
            }
            if (!hit) {
                ring->delay = lbl_8029DE0C;
                *(u32 *) ((u8 *) moverExtra + 4) = 0;
                ring->top->flags &= ~0x100;
                return 0;
            }
            if (center->flags & 0x800000) {
                StartActorEvent(g_scene->eventRecords, center->eventIndex, center, 1);
            }
            ring->flags |= 1;
            ring->unkDA = 2;
            mover->pos.y = lbl_8029DE10 + ring->hub->pos.y;
            mover->rot[2].y = lbl_8029DE0C;
            NormalizeVec3(&mover->rot[2]);
            mover->rot[1] = g_unitAxes[1];
            CrossVec(&mover->rot[1], &mover->rot[2], &mover->rot[0]);
            NormalizeVec3(&mover->rot[0]);
            SetActorStateAndForward(mover, 0, 1);
            ring->held = mover;
            for (i = 0; i < 6 && closeToRing == 0; i++) {
                if (GroundDistanceSquared(&ring->ring[i]->pos, &mover->pos) < lbl_8029DE08) {
                    closeToRing = 1;
                }
            }
            if (closeToRing == 0) {
                ring->flags |= 4;
                if (ring->center->flags & 0x800000) {
                    StartActorEvent(g_scene->eventRecords, ring->center->eventIndex, ring->center, 7);
                }
            } else {
                if (ring->center->flags & 0x800000) {
                    StartActorEvent(g_scene->eventRecords, ring->center->eventIndex, ring->center, 6);
                }
            }
            return 1;
        }
    }
    return 0;
}

/* The orbit ring's tuning: [0] the angle it turns at, per second, [1] the
 * spin angle StepOrbitRingSpin reaches, [4] how long StepOrbitRingTurn
 * runs; the rest are not read. */
f32 g_orbitRingParams[5] = {DEG_TO_RAD(35.0f), -DEG_TO_RAD(20.0f), 4.5f, 1.5f, 3.5f};

/**
 * @note Address: 0x80067A94
 * @note Size: 0x524
 *
 * Tick callback of a code 0x22 actor, the orbit ring (see OrbitRing.h). First
 * it hits the six sparks against the level player when the player is above
 * the hub and not in the state flagged 0x80: a spark within its own radius of
 * the player runs HitComboTarget. Then it runs the ring's state (`unkDA`):
 * 0 idles, turning the ring and, after lbl_8029DE18 seconds, letting the top
 * actor be touched; 2, 3 and 5 are the StepOrbitRing states for turning up,
 * spinning and slowing; 4 waits; 6 ends the catch and puts the actor away;
 * 7 turns the ring while the level player is there; 8 turns it up while
 * carrying the held actor and runs events 5 at the end; 1 resets the ring.
 *
 * NonMatching: retail loads the top actor through the unadvanced extra data
 * pointer, and passes the player and its position to HitComboTarget, which reads
 * only the spark.
 */
void TickActorCode22(Scene *scene, Actor *actor) {
    ActorCode22ExtraData *extra = actor->extraData;
    Actor *player = g_levelData->player;
    f32 reach = extra->spark[0]->vecB.x * extra->spark[0]->scale.x;
    f32 reachSquared = reach * reach;
    ActorCode22ExtraData *walk = extra;
    s32 i;

    if (player != NULL && lbl_8029DDF8 + extra->top->pos.y < player->pos.y) {
        if (!(((RenderSlotExtraData *) player->extraData)->flags & 0x80)) {
            for (i = 0; i < 6; i++) {
                if (SquareDistVec(&walk->spark[0]->pos, &player->pos) < reachSquared) {
                    HitComboTarget(walk->spark[0], player, &player->pos);
                }
                walk = (ActorCode22ExtraData *) ((u8 *) walk + 4);
            }
        }
    }
    switch (extra->unkDA) {
    case 0:
        extra->angle = g_orbitRingParams[0] * scene->frameDt + extra->angle;
        if (extra->angle > lbl_8029DE14) {
            extra->angle = extra->baseAngle = extra->angle - lbl_8029DE14;
        }
        if (!(extra->top->flags & 0x100)) {
            extra->delay = extra->delay + scene->frameDt;
            if (extra->delay >= lbl_8029DE18) {
                extra->top->flags |= 0x100;
            }
        }
        TurnOrbitRing(extra, extra->angle);
        break;
    case 2:
        StepOrbitRingTurn(scene, actor, extra);
        break;
    case 3:
        StepOrbitRingSpin(scene, actor, extra);
        break;
    case 4:
        extra->timer = extra->timer + scene->frameDt;
        if (extra->timer >= lbl_8029DE1C) {
            extra->timer = lbl_8029DE0C;
            extra->unkDA = 5;
        }
        break;
    case 5:
        StepOrbitRingSpinDown(scene, actor, extra);
        break;
    case 6:
        extra->timer = extra->timer + scene->frameDt;
        if (extra->flags & 4) {
            if (extra->spare != NULL) {
                StartHitReaction(extra->spare, extra->held);
            }
            extra->flags &= ~4;
        }
        if (*(u32 *) ((u8 *) extra->spare->extraData + 0x1C) == 0) {
            if (extra->center->flags & 0x800000) {
                StartActorEvent(g_scene->eventRecords, extra->center->eventIndex, extra->center, 3);
            }
            if (extra->center->flags & 0x800000) {
                StartActorEvent(g_scene->eventRecords, extra->center->eventIndex, extra->center, 5);
            }
            if (extra->spare != NULL) {
                RestoreActorScaleAndFlags(extra->spare);
            }
            extra->held = NULL;
            extra->unkDA = 1;
        }
        break;
    case 8:
        extra->timer = extra->timer + scene->frameDt;
        if (extra->timer >= lbl_8029DE1C) {
            if (extra->center->flags & 0x800000) {
                StartActorEvent(g_scene->eventRecords, extra->center->eventIndex, extra->center, 5);
            }
            extra->unkDA = 1;
        } else {
            Actor *held;

            extra->angle = scene->frameDt * (g_orbitRingParams[0] * EvaluateEasingCurve(3, extra->timer, lbl_8029DE1C)) + extra->angle;
            TurnOrbitRing(extra, extra->angle);
            held = extra->held;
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
            extra->angle = g_orbitRingParams[0] * scene->frameDt + extra->angle;
            if (extra->angle > lbl_8029DE14) {
                extra->angle = extra->baseAngle = extra->angle - lbl_8029DE14;
            }
            TurnOrbitRing(extra, extra->angle);
        }
        break;
    case 1:
        extra->timer = lbl_8029DE0C;
        extra->unkDA = 0;
        extra->unk30 = lbl_8029DE0C;
        extra->flags = 0;
        *(s16 *) ((u8 *) extra->shadow->extraData + 0x36) = 0;
        extra->top->flags |= 4;
        break;
    }
    extra->baseAngle = extra->angle;
}


/**
 * @note Address: 0x80067FB8
 * @note Size: 0x334
 *
 * StepOrbitRingSpin's counterpart in which the spin slows to a stop: the
 * angle falls from g_orbitRingParams[1] to 0 over lbl_8029DE20 seconds (then the
 * state ends and the ring goes to state 8). Once it is down to lbl_8029DE24
 * the held actor is let go: its drop point is set to where it is
 * relative to the centre (flat), normalised, and ResetWalkerForLaunch
 * launches it. Then the ring and the held actor are turned as in
 * StepOrbitRingSpin. Returns 1 when the state is over.
 *
 * NonMatching first cut.
 */
s32 StepOrbitRingSpinDown(Scene *scene, Actor *actor, ActorCode22ExtraData *extra) {
    AlignedMtx44 orbit;
    AlignedMtx44 shift;
    AlignedMtx44 base;
    AlignedMtx44 turn;
    Actor *held = extra->held;
    f32 ratio;
    f32 angle;
    s32 i;

    extra->timer = extra->timer + scene->frameDt;
    if (extra->timer >= lbl_8029DE20) {
        extra->timer = lbl_8029DE0C;
        extra->unkDA = 8;
        return 1;
    }
    {
        f32 left = lbl_8029DE1C - extra->timer / lbl_8029DE20;

        ratio = (left < lbl_8029DE0C) ? lbl_8029DE0C : left;
    }
    angle = g_orbitRingParams[1] * ratio;
    if (extra->held != NULL) {
        if (ratio <= lbl_8029DE24) {
            Vec *drop = &((RenderSlotExtraData *) held->extraData)->sweep->anchor;

            SubVecXZ(drop, &held->pos, &extra->center->pos);
            NormalizeVec3(drop);
            ResetWalkerForLaunch(held, 0, lbl_8029DE28, lbl_8029DE2C);
            extra->held = NULL;
        }
    }
    Mtx44Identity(shift.m);
    base = shift;
    shift.m[3][0] = -extra->center->pos.x;
    shift.m[3][1] = -(lbl_8029DDFC + extra->center->pos.y);
    shift.m[3][2] = -extra->center->pos.z;
    AxisAngleToMtx44(turn.m, &extra->axis, angle);
    base.m[3][0] = extra->center->pos.x;
    base.m[3][1] = lbl_8029DDFC + extra->center->pos.y;
    base.m[3][2] = extra->center->pos.z;
    ConcatMtx44(orbit.m, shift.m, turn.m);
    ConcatMtx44(orbit.m, orbit.m, base.m);
    TurnOrbitRing(extra, extra->angle);
    RotateVectors(turn.m, &extra->hub->rot[0], extra->hubBasis, 3);
    for (i = 0; i < 6; i++) {
        TransformPoint(&extra->ring[i]->pos, &extra->ring[i]->pos, orbit.m);
        RotateVectors(turn.m, &extra->ring[i]->rot[0], &extra->ring[i]->rot[0], 3);
        if (!(extra->spark[i]->flags & 0x20000000)) {
            TransformPoint(&extra->spark[i]->pos, &extra->spark[i]->pos, orbit.m);
        }
    }
    RotateVectors(orbit.m, &extra->spare->rot[0], &extra->spare->rot[0], 3);
    if (held != NULL) {
        f32 x = extra->center->pos.x;
        f32 y = lbl_8029DDFC + extra->center->pos.y;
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
 * @note Address: 0x800682EC
 * @note Size: 0x2C0
 *
 * A state of the orbit ring in which it spins about `axis` while the held
 * actor is carried round with it: the angle grows with the state's timer
 * (up to g_orbitRingParams[1] at lbl_8029DE20 seconds, where the state ends and
 * the ring goes to state 4). The ring, the hub, the sparks and the spare are
 * moved by the matrix of that turn about the centre (lifted by lbl_8029DDFC),
 * and so is the held actor, which takes the turned `heldPos` and `heldBasis`. Returns 1 when the state is over.
 *
 * NonMatching: retail reads g_orbitRingParams[1] before the matrix setup, this build after it.
 */
s32 StepOrbitRingSpin(Scene *scene, Actor *actor, ActorCode22ExtraData *extra) {
    AlignedMtx44 orbit;
    AlignedMtx44 shift;
    AlignedMtx44 base;
    AlignedMtx44 turn;
    Actor *held = extra->held;
    f32 ratio;
    f32 angle;
    s32 i;

    extra->timer = extra->timer + scene->frameDt;
    if (extra->timer >= lbl_8029DE20) {
        extra->timer = lbl_8029DE0C;
        extra->unkDA = 4;
        return 1;
    }
    ratio = extra->timer / lbl_8029DE20;
    angle = g_orbitRingParams[1] * ((ratio > lbl_8029DE1C) ? lbl_8029DE1C : ratio);
    Mtx44Identity(shift.m);
    base = shift;
    shift.m[3][0] = -extra->center->pos.x;
    shift.m[3][1] = -(lbl_8029DDFC + extra->center->pos.y);
    shift.m[3][2] = -extra->center->pos.z;
    AxisAngleToMtx44(turn.m, &extra->axis, angle);
    base.m[3][0] = extra->center->pos.x;
    base.m[3][1] = lbl_8029DDFC + extra->center->pos.y;
    base.m[3][2] = extra->center->pos.z;
    ConcatMtx44(orbit.m, shift.m, turn.m);
    ConcatMtx44(orbit.m, orbit.m, base.m);
    TurnOrbitRing(extra, extra->angle);
    RotateVectors(turn.m, &extra->hub->rot[0], extra->hubBasis, 3);
    for (i = 0; i < 6; i++) {
        TransformPoint(&extra->ring[i]->pos, &extra->ring[i]->pos, orbit.m);
        RotateVectors(turn.m, &extra->ring[i]->rot[0], &extra->ring[i]->rot[0], 3);
        if (!(extra->spark[i]->flags & 0x20000000)) {
            TransformPoint(&extra->spark[i]->pos, &extra->spark[i]->pos, orbit.m);
        }
    }
    RotateVectors(orbit.m, &extra->spare->rot[0], &extra->spare->rot[0], 3);
    if (held != NULL) {
        f32 x = extra->center->pos.x;
        f32 y = lbl_8029DDFC + extra->center->pos.y;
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
 * @note Address: 0x800685AC
 * @note Size: 0x474
 *
 * A state of the orbit ring while it turns up to speed: the ring angle
 * advances by dt * g_orbitRingParams[0] * (1 - the easing curve of the timer) and
 * the held actor is carried round the centre with it. Once the timer reaches
 * g_orbitRingParams[4], if the ring holds an actor it keeps the pose of that
 * actor and of the hub, works out the spin axis (perpendicular to the way
 * from the centre to the level player and to the vertical, reversed), takes
 * the level player's pose in the held actor's place and ends the state
 * (to state 6 if flag 4 is set, otherwise to state 3 after running the
 * centre's event 2 and a sound). With nothing held it ends in state 1
 * instead once the level player has dropped below the hub.
 *
 * NonMatching: the cross product of the spin axis is scheduled differently.
 */
s32 StepOrbitRingTurn(Scene *scene, Actor *actor, ActorCode22ExtraData *extra) {
    PlainMtx44 base;
    PlainMtx44 turn;
    PlainMtx44 shift;
    PlainMtx44 orbit;
    Actor *player = g_levelData->player;
    Actor *held;
    f32 ease;

    extra->timer = extra->timer + scene->frameDt;
    if (extra->timer >= g_orbitRingParams[4]) {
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
            extra->timer = lbl_8029DE0C;
            if (extra->flags & 4) {
                extra->timer = lbl_8029DE0C;
                extra->unkDA = 6;
            } else {
                if (extra->center->flags & 0x800000) {
                    StartActorEvent(g_scene->eventRecords, extra->center->eventIndex, extra->center, 2);
                }
                extra->unkDA = 3;
                *(s16 *) ((u8 *) extra->shadow->extraData + 0x36) = 0;
                PlaySfxAtPositionB(0x113, &extra->hub->pos, lbl_8029DE30);
            }
            SubVecXZ(&dir, &player->pos, &extra->center->pos);
            NormalizeVec3(&dir);
            CrossVec(&dir, &g_unitAxes[1], &extra->axis);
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
        if (g_levelData->player->pos.y < (lbl_8029DDFC + extra->hub->pos.y) - lbl_8029DE34) {
            extra->unkDA = 1;
            return 1;
        }
    }
    ease = lbl_8029DE1C - EvaluateEasingCurve(3, extra->timer, g_orbitRingParams[4]);
    extra->angle = scene->frameDt * (g_orbitRingParams[0] * ease) + extra->angle;
    TurnOrbitRing(extra, extra->angle);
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
 * @note Address: 0x80068A20
 * @note Size: 0x384
 * @note Match: 99.82% (fuzzy)
 *
 * Turns the orbit ring of `extra` by `angle`. The hub and the spare take the
 * centre position raised by lbl_8029DDFC (the spare by lbl_8029DE10 more) and
 * face along `angle`. Each of the six ring actors is put on a circle round the
 * centre, a sixth of a turn after the one before, and faced along `angle`; its
 * spark, unless it is flagged 0x20000000, goes to the same spot (raised by
 * lbl_8029DE10) with a tilt of its own.
 *
 * NonMatching: float register numbering in the tilt angle, and the int-to-double
 * bias constant of the unit's .sdata2 pool.
 */
void TurnOrbitRing(ActorCode22ExtraData *extra, f32 angle) {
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
    extra->hub->pos.y = lbl_8029DDFC + extra->center->pos.y;
    extra->hub->pos.z = extra->center->pos.z;
    if (extra->spare != NULL) {
        RotateVectors(turn.m, &extra->spare->rot[0], g_unitAxes, 3);
        extra->spare->flags |= ACTOR_FLAG_ROTATED;
        extra->spare->pos.x = extra->center->pos.x;
        extra->spare->pos.y = lbl_8029DE10 + (lbl_8029DDFC + extra->center->pos.y);
        extra->spare->pos.z = extra->center->pos.z;
    }

    for (i = 0; i < 6; i++) {
        Mtx44Identity(shift.m);
        base = shift;
        shift.m[3][0] = -extra->center->pos.x;
        shift.m[3][1] = lbl_8029DDFC - extra->center->pos.y;
        shift.m[3][2] = lbl_8029DE38 - extra->center->pos.z;
        RotYToMtx44(turn.m, lbl_8029DE3C * (f32) i + angle);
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
        if (!(extra->spark[i]->flags & 0x20000000)) {
            RotYToMtx44(tilt.m, lbl_8029DE40 * (lbl_8029DE48 * (f32) i + lbl_8029DE44) / lbl_8029DE44);
            RotateVectors(tilt.m, basis, g_unitAxes, 3);
            TransformPoint(&extra->spark[i]->pos, &point, orbit.m);
            extra->spark[i]->pos.y += lbl_8029DE10;
            RotateVectors(turn.m, &extra->spark[i]->rot[0], basis, 3);
            extra->spark[i]->flags |= ACTOR_FLAG_ROTATED;
        }
    }
}

/**
 * @note Address: 0x80068DA4
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Stores the 5 float arguments into the real .data global g_orbitRingParams, in a
 * disasm-confirmed non-sequential order: [0]=a, [1]=c, [2]=d, [3]=e, [4]=b.
 * Real per-field meaning unconfirmed - no other consumer of this global found
 * yet.
 */
void SetFiveFloatGlobalFields(f32 a, f32 b, f32 c, f32 d, f32 e) {
    g_orbitRingParams[0] = a;
    g_orbitRingParams[1] = c;
    g_orbitRingParams[2] = d;
    g_orbitRingParams[3] = e;
    g_orbitRingParams[4] = b;
}

/**
 * @note Address: 0x80068DC0
 * @note Size: 0x2C4
 * @note Match: 100% (TRUE)
 *
 * Sets up the orbit ring on `actor` (extra data code 0x22). The hub, the six
 * ring actors and the top actor get extra data code 0x24 that says which part
 * of the ring they are; the sparks get code 0x1F. With a `shapeSource` a
 * shadow actor is made that shows the textures of `actor` and `shapeSource`.
 * Finally a sound emitter is started on `actor` and the ring is placed.
 */
void InitOrbitRing(Actor *actor, Actor *shapeSource, Actor *hub, Actor *spare, Actor *ring0, Actor *ring1, Actor *ring2, Actor *ring3,
                 Actor *ring4, Actor *ring5, Actor *spark0, Actor *spark1, Actor *spark2, Actor *spark3, Actor *spark4, Actor *spark5,
                 Actor *top) {
    ActorCode22ExtraData *extra;
    s32 i;

    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_22);
    extra = (ActorCode22ExtraData *) actor->extraData;
    extra->center = actor;
    extra->hub = hub;
    extra->spare = spare;
    if (spare != NULL) {
        ClearActorExtraDataFlag0x2At0x22(spare);
    }
    extra->ring[0] = ring0;
    extra->ring[1] = ring1;
    extra->ring[2] = ring2;
    extra->ring[3] = ring3;
    extra->ring[4] = ring4;
    extra->ring[5] = ring5;
    extra->top = top;
    InitCtxSubtypeAndAllocExtraData(extra->hub, ACTOR_CODE_24);
    ((ActorCode24ExtraData *) extra->hub->extraData)->part = -1;
    ((ActorCode24ExtraData *) extra->hub->extraData)->ring = extra;
    ((ActorCode24ExtraData *) extra->hub->extraData)->center = actor;
    extra->hub->flags &= ~0x100;
    for (i = 0; i < 6; i++) {
        ActorCode24ExtraData *part;

        extra->ring[i]->flags &= ~0x100;
        InitCtxSubtypeAndAllocExtraData(extra->ring[i], ACTOR_CODE_24);
        part = (ActorCode24ExtraData *) extra->ring[i]->extraData;
        part->part = i;
        part->ring = extra;
        part->center = actor;
    }
    InitCtxSubtypeAndAllocExtraData(extra->top, ACTOR_CODE_24);
    ((ActorCode24ExtraData *) extra->top->extraData)->part = -2;
    ((ActorCode24ExtraData *) extra->top->extraData)->ring = extra;
    ((ActorCode24ExtraData *) extra->top->extraData)->center = actor;
    extra->top->pos.x = extra->center->pos.x;
    extra->top->pos.y = lbl_8029DDFC + extra->center->pos.y;
    extra->top->pos.z = extra->center->pos.z;
    extra->top->flags |= 0x140;
    extra->spark[0] = spark0;
    extra->spark[1] = spark1;
    extra->spark[2] = spark2;
    extra->spark[3] = spark3;
    extra->spark[4] = spark4;
    extra->spark[5] = spark5;
    for (i = 0; i < 6; i++) {
        Actor *spark = extra->spark[i];

        if (spark != NULL) {
            InitCtxSubtypeAndAllocExtraData(spark, ACTOR_CODE_1F);
            InitActorExtraDataForCode1F(spark);
            spark->subtype = 0x25;
            spark->unk1B_lo = 0xA;
            spark->flags &= ~4;
            ((ActorCode1FExtraData *) spark->extraData)->mode |= 0xD;
        }
    }
    extra->unkDA = 1;
    if (shapeSource != NULL) {
        extra->shadow = AllocActorWithBytes(actor, 0x11, 2);
        AddTextureKeyframe(extra->shadow);
        AppendTextureKeyframe(extra->shadow, actor->param2, lbl_8029DE18, 1);
        AppendTextureKeyframe(extra->shadow, shapeSource->param2, lbl_8029DE58, 0);
        *(u16 *) ((u8 *) extra->shadow->extraData + 0x2E) = 1;
    }
    extra->emitter = SpawnSfxEmitterActor(0x112, extra->center, lbl_8029DE30);
    TurnOrbitRing(extra, lbl_8029DE5C);
}
