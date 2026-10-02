#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorPairEffectExtraData.h"
#include "game/AlignedMtx44.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/BuildRotationMatrices.h"
#include "game/CalcProjectileRange.h"
#include "game/CollectSweepHits.h"
#include "game/FindGroundHeightForActor.h"
#include "game/FindGroundHeightFromActorPos.h"
#include "game/FireActorMovementEvent.h"
#include "game/GetCoursePlanetIndex.h"
#include "game/GetReflectionAngle.h"
#include "game/GetScrollSurfaceVelocity.h"
#include "game/GroundProbe.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/MTRandom.h"
#include "game/MTRandomFloat.h"
#include "game/MotionSweep.h"
#include "game/PoolNodeList.h"
#include "game/ProbeNodeGroundHeight.h"
#include "game/PsVec.h"
#include "game/RenderSlotAnim.h"
#include "game/RenderSlotExtraData.h"
#include "game/RotatePoint.h"
#include "game/SharedConstants.h"
#include "game/SimulateProjectileLanding.h"
#include "game/SpawnSfxEmitterActor.h"
#include "game/TransformAndNormalizeVectors.h"
#include "game/UpdateScrollSurfaceMovementState.h"
#include "game/Vec3NormalizeH.h"
#include "game/AbandonGroundMovement.h"
#include "game/fabsf.h"
#include "game/RefineActorGroundY.h"

/* Looks `reach` ahead of `actor` along its aim for a scrolling surface and, if
 * the ground there is one, puts in `velocity` how fast it carries that
 * point, in the world. */
static inline BOOL SampleScrollSurface(Actor *actor, RenderSlotExtraData *obj, f32 reach, Vec *velocity) {
    Vec pos;
    Actor *hit;
    Actor *holder;
    ActorPairEffectExtraData *link;
    GroundProbe probe;
    AlignedMtx44 mtx;
    Vec local;

    ScaleAddVec(&pos, &obj->unkF8, reach, &actor->pos);
    if (FindGroundHeightForActor(actor, obj, &pos.x, &hit) == 1 && (holder = hit->extraData) != NULL && holder->type == 8
        && (link = holder->extraData)->code == 0x18) {
        probe.node = hit;
        probe.pos = pos;
        if (ProbeNodeGroundHeight(&probe) != 0 && GetScrollSurfaceVelocity(hit, link, &probe.local, probe.faceIndex, &local) != 0) {
            BuildNodeLocalToWorldMtx(mtx.m, hit);
            RotatePoint(velocity, &local, mtx.m);
            return TRUE;
        }
    }
    return FALSE;
}

/**
 * @note Address: 0x80015C70
 * @note Size: 0x7F8
 * @note Match: 99.24% (fuzzy)
 *
 * A movement state for an actor standing on a texture-scrolling surface (a
 * conveyor): the surface carries it. The node it stands on (`groundNode`, found
 * again from its position when the probe misses it) is asked how fast its
 * surface moves under the actor (GetScrollSurfaceVelocity), the actor's basis
 * turns onto the surface's normal and the same is done for the ground a tenth
 * ahead of the actor and a tenth behind it, along its aim. When any of them
 * is a scrolling surface the actor is moved by the mean of their velocities
 * and turned toward it, the aim follows how it has moved and, if it has no
 * sound yet, a looping one starts on the course's two scrolling planets.
 * With no such ground it is launched along its aim like a walker leaving the
 * ground (a random speed, its arc simulated and event 10 fired) and, if that
 * fails, put to the state that comes next with the sound released.
 *
 * NonMatching: every instruction matches but for stack offsets and register
 * numbering (retail packs the probes, matrices and vectors by size, with the
 * sampling position shared by the two lookahead probes).
 */
void UpdateScrollSurfaceMovementState(Actor *actor, RenderSlotExtraData *obj, f32 dt) {
    Actor *ground = obj->groundNode;
    s32 count = 0;
    f32 cosine;
    Actor *holder;
    Vec total;
    Vec velocity;
    Vec dir;
    Vec axis;
    AlignedMtx44 turn;
    s32 launched;

    if (obj->flags & RENDER_SLOT_POSE_SET) {
        obj->flags &= ~RENDER_SLOT_POSE_SET;
        obj->stateTime = lbl_8029CAD4;
    }
    AdvanceAnimTimerAndEvaluate(actor, dt);
    total.x = lbl_8029CAD4;
    total.y = lbl_8029CAD4;
    total.z = lbl_8029CAD4;
    if (ground != NULL) {
        ActorPairEffectExtraData *link;

        holder = ground->extraData;
        if (holder != NULL && holder->type == 8 && (link = holder->extraData)->code == 0x18) {
            GroundProbe probe;
            s32 retried = 0;

            probe.node = ground;
            probe.pos = actor->pos;
            while (TRUE) {
                if (ProbeNodeGroundHeight(&probe) != 0) {
                    if (GetScrollSurfaceVelocity(ground, link, &probe.local, probe.faceIndex, &velocity) != 0) {
                        AlignedMtx44 mtx;

                        BuildNodeLocalToWorldMtx(mtx.m, ground);
                        RotatePoint(&total, &velocity, mtx.m);
                        RotatePoint(&probe.normal, &probe.normal, mtx.m);
                        cosine = DotVec(&actor->rot[1], &probe.normal);
                        if (cosine < lbl_8029CB58) {
                            CrossVec(&actor->rot[1], &probe.normal, &axis);
                            NormalizeVec3(&axis);
                            AxisAngleToMtx44(turn.m, &axis, GetReflectionAngle(cosine));
                            TransformAndNormalizeVectors(turn.m, actor->rot, actor->rot, 3);
                        }
                        count = 1;
                    }
                    break;
                }
                if (retried != 0) {
                    break;
                }
                retried = 1;
                if (FindGroundHeightFromActorPos(actor, obj, &cosine, &ground) == 1 && (holder = ground->extraData) != NULL
                    && holder->type == 8 && ground != obj->groundNode && (link = holder->extraData)->code == 0x18) {
                    obj->groundNode = ground;
                    continue;
                }
                obj->groundNode = NULL;
                break;
            }
        }
        if (SampleScrollSurface(actor, obj, lbl_8029CB40, &velocity)) {
            count++;
            AddVecInPlace(&total, &velocity);
        }
        if (SampleScrollSurface(actor, obj, lbl_8029CB5C, &velocity)) {
            count++;
            AddVecInPlace(&total, &velocity);
        }
        if (count > 0) {
            ScaleAddVec(&actor->pos, &total, dt / (f32) count, &actor->pos);
            NormalizeVec3(&total);
            cosine = DotVec(&actor->rot[2], &total);
            if (cosine < lbl_8029CB58) {
                CrossVec(&actor->rot[2], &total, &axis);
                NormalizeVec3(&axis);
                AxisAngleToMtx44(turn.m, &axis, GetReflectionAngle(cosine));
                TransformAndNormalizeVectors(turn.m, actor->rot, actor->rot, 3);
            }
            SubVecXZ(&dir, &actor->pos, &obj->unkEC);
            if (NormalizeVec3(&dir) > lbl_8029CB08) {
                if (DotVec(&dir, &actor->rot[2]) < lbl_8029CAD4 && obj->rootDelta.y < lbl_8029CAD4) {
                    obj->unkF8.x = -dir.x;
                    obj->unkF8.y = -dir.y;
                    obj->unkF8.z = -dir.z;
                } else {
                    obj->unkF8 = dir;
                }
            }
            RefineActorGroundY(actor, obj, &actor->pos.x, obj->rootPos.z);
            if (obj->sfxEmitter == NULL) {
                switch (GetCoursePlanetIndex()) {
                case 2:
                    obj->sfxEmitter = SpawnSfxEmitterActor(0x10A, actor, lbl_8029CB60);
                    break;
                case 3:
                    obj->sfxEmitter = SpawnSfxEmitterActor(0xEE, actor, lbl_8029CB60);
                    break;
                }
            }
            return;
        }
    }
    obj->groundNode = NULL;
    if (fabsf(lbl_8029CAD4) > lbl_8029CB08) {
        AlignedMtx44 yaw;

        RotYToMtx44(yaw.m, lbl_8029CAD4 * (MTRandomFloat() - lbl_8029CAE8));
        RotatePoint(&obj->unkF8, &obj->unkF8, yaw.m);
    }
    {
        f32 pace = MTRandomFloat();
        MotionSweep *sweep = obj->sweep;

        sweep->angle = lbl_8029CB38;
        sweep->speed = CalcProjectileSpeed(lbl_8029CAE4 * pace + lbl_8029CAD0, lbl_8029CB38, obj->scale);
        sweep->anchor = obj->unkF8;
        sweep->origin = actor->pos;
        sweep->sideAccel = lbl_8029CAD4;
        if (SimulateProjectileLanding(sweep, &sweep->landing, 0) != 0) {
            CollectSweepHits(sweep);
            launched = 1;
            sweep->unk7E = 0;
        } else {
            launched = 0;
        }
    }
    if (launched != 0) {
        FireActorMovementEvent(actor, 0xA);
        launched = 1;
    } else {
        launched = 0;
    }
    if (launched == 0) {
        AbandonGroundMovement(actor, obj);
        if (obj->sfxEmitter != NULL) {
            ReleasePoolNode(actor->poolBackLink, obj->sfxEmitter);
            obj->sfxEmitter = NULL;
        }
    }
}
