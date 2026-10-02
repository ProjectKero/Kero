#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorType4ExtraData.h"
#include "game/AlignedMtx44.h"
#include "game/BuildRotationMatrices.h"
#include "game/EvaluateEasingCurve.h"
#include "game/Mtx44Identity.h"
#include "game/MtxRowConcat.h"
#include "game/PsVec.h"
#include "game/RotatePoint.h"
#include "game/RotateVectors.h"
#include "game/Scene.h"
#include "game/TransformPoint.h"
#include "game/StartActorEvent.h"
#include "game/TickActorType4SwingOut.h"


/**
 * @note Address: 0x80053FE0
 * @note Size: 0x28C
 * @note Match: 100.00% (fuzzy)
 *
 * Tick of the subtype 4 swing (see HitActorCode04): the actor turns its
 * `rider` about `extra->axis` and Y by the eased fraction of the swing's
 * total angles, the rider's own basis and position following. Once the
 * timer reaches the duration it runs the actor's event 2, turns the
 * actor's saved basis and axis a final time by the whole Y turn, copies
 * the rider's basis and moves the rider's offset about the actor by the same
 * turn, and sets state 4. Always returns 1.
 */
s32 TickActorType4SwingOut(ActorTick *tick, Actor *actor, ActorType4ExtraData *extra) {
    Actor *rider = extra->rider;
    AlignedMtx44 both;
    AlignedMtx44 turn;
    AlignedMtx44 shift;
    AlignedMtx44 axisMtx;
    AlignedMtx44 yMtx;
    Vec moved;
    Vec delta;
    f32 t;

    extra->timer = extra->timer + tick->dt;
    if (extra->timer >= extra->duration) {
        extra->timer = lbl_8029D9D0;
        if (actor->flags & 0x800000) {
            StartActorEvent((s32) g_scene->eventRecords, actor->unk18, actor, 2);
        }
        RotYToMtx44(turn.m, extra->turn);
        RotateVectors(turn.m, extra->riderStartRot, extra->baseRot, 3);
        extra->riderRot[0].x = rider->rot[0].x;
        extra->riderRot[0].y = rider->rot[0].y;
        extra->riderRot[0].z = rider->rot[0].z;
        extra->riderRot[1].x = rider->rot[1].x;
        extra->riderRot[1].y = rider->rot[1].y;
        extra->riderRot[1].z = rider->rot[1].z;
        extra->riderRot[2].x = rider->rot[2].x;
        extra->riderRot[2].y = rider->rot[2].y;
        extra->riderRot[2].z = rider->rot[2].z;
        RotYToMtx44(turn.m, extra->turn);
        RotatePoint(&extra->axis, &extra->axis, turn.m);
        Mtx44Identity(shift.m);
        shift.m[3][0] = -actor->pos.x;
        shift.m[3][1] = -actor->pos.y;
        shift.m[3][2] = -actor->pos.z;
        ConcatMtx44(turn.m, shift.m, turn.m);
        shift.m[3][0] = actor->pos.x;
        shift.m[3][1] = actor->pos.y;
        shift.m[3][2] = actor->pos.z;
        ConcatMtx44(turn.m, turn.m, shift.m);
        TransformPoint(&extra->riderOffset, &extra->riderOffset, turn.m);
        extra->state = 4;
        return 1;
    }
    t = EvaluateEasingCurve(1, extra->timer, extra->duration);
    AxisAngleToMtx44(axisMtx.m, &extra->axis, extra->swingAngle * t);
    RotYToMtx44(yMtx.m, extra->turn * t);
    ConcatMtx44(both.m, axisMtx.m, yMtx.m);
    RotateVectors(both.m, actor->rot, extra->riderStartRot, 3);
    actor->flags |= 0x8000000;
    SubVec(&delta, &extra->riderOffset, &actor->pos);
    TransformPoint(&moved, &delta, both.m);
    AddVec(&rider->pos, &actor->pos, &moved);
    RotateVectors(both.m, rider->rot, extra->riderRot, 3);
    rider->flags |= 0x8000000;
    return 1;
}
