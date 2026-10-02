#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ActorType4ExtraData.h"
#include <dolphin/mtx.h>
#include "game/BuildRotationMatrices.h"
#include "game/EvaluateEasingCurve.h"
#include "game/GameState.h"
#include "game/Mtx44Identity.h"
#include "game/MtxRowConcat.h"
#include "game/RotateVectors.h"
#include "game/Scene.h"
#include "game/SharedConstants.h"
#include "game/SinPoly.h"
#include "game/TransformPoint.h"
#include "game/ResetWalkerForLaunch.h"
#include "game/TickActorType4Swing.h"
#include "game/fn_80053D78.h"
#include "game/TickActorType4SwingOut.h"
#include "game/StartActorEvent.h"

extern const f32 lbl_8029D9E8; /* -pi/4 */
extern const f32 lbl_8029D9EC;
extern const f32 lbl_8029D9F0;
extern const f32 lbl_8029D9F4;
extern const f32 lbl_8029D9F8; /* 1.0f */

/**
 * @note Address: 0x80053970
 * @note Size: 0x408
 * @note Match: 95.43% (fuzzy)
 *
 * Tick of the subtype 4 actor (the swing whose hit handler is HitActorCode04),
 * by the state in its extra data. State 1 is TickActorType4SwingOut (the swing out) and
 * state 4 fn_80053D78; the others are done here. State 2 swings the rider back
 * the other way until the settle time is up, then fires event 2 and goes to
 * state 3. State 3 lets the rider go (event 3, ResetWalkerForLaunch), then rocks the
 * actor with a fading oscillation until its time is up and goes to state 5.
 * State 5 turns the actor back to the basis it started with, fires event 4
 * and goes to state 0.
 *
 * NonMatching: in state 3 retail keeps only the fade across the SinPoly call
 * and this compile also holds the remaining time and its constant.
 */
void TickActorType4Swing(ActorTick *tick, Actor *actor) {
    ActorType4ExtraData *extra = actor->extraData;
    Actor *rider;
    Mtx44 both;
    Mtx44 posShift;
    Mtx44 negShift;
    Mtx44 turn;
    Mtx44 oscillation;
    Mtx44 back;

    switch (extra->state) {
    case 1:
        TickActorType4SwingOut(tick, actor, extra);
        return;
    case 4:
        fn_80053D78(tick, actor, extra);
        return;
    case 2:
        rider = extra->rider;
        extra->timer = extra->timer + tick->dt;
        if (extra->timer >= extra->settleDuration) {
            if (actor->flags & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, actor->unk18, actor, 2);
            }
            extra->riderStartRot[0].x = actor->rot[0].x;
            extra->riderStartRot[0].y = actor->rot[0].y;
            extra->riderStartRot[0].z = actor->rot[0].z;
            extra->riderStartRot[1].x = actor->rot[1].x;
            extra->riderStartRot[1].y = actor->rot[1].y;
            extra->riderStartRot[1].z = actor->rot[1].z;
            extra->riderStartRot[2].x = actor->rot[2].x;
            extra->riderStartRot[2].y = actor->rot[2].y;
            extra->riderStartRot[2].z = actor->rot[2].z;
            extra->timer = lbl_8029D9D0;
            extra->state = 3;
            return;
        }
        AxisAngleToMtx44(turn, &extra->axis, -extra->swingAngle * EvaluateEasingCurve(2, extra->timer, extra->settleDuration));
        RotateVectors(turn, actor->rot, extra->riderStartRot, 3);
        actor->flags |= 0x8000000;
        Mtx44Identity(negShift);
        Mtx44Identity(posShift);
        negShift[3][0] = -actor->pos.x;
        negShift[3][1] = -actor->pos.y;
        negShift[3][2] = -actor->pos.z;
        posShift[3][0] = actor->pos.x;
        posShift[3][1] = actor->pos.y;
        posShift[3][2] = actor->pos.z;
        ConcatMtx44(both, negShift, turn);
        ConcatMtx44(negShift, both, posShift);
        TransformPoint(&rider->pos, &extra->riderOffset, negShift);
        RotateVectors(turn, rider->rot, extra->riderRot, 3);
        rider->flags |= 0x8000000;
        return;
    case 3: {
        f32 remaining;
        f32 fade;
        f32 wave;

        rider = extra->rider;
        if (extra->flags & 1) {
            u8 *riderRecord;

            if (actor->flags & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, actor->unk18, actor, 3);
            }
            riderRecord = *(u8 **) ((u8 *) extra->rider->extraData + 0x110);
            *(f32 *) (riderRecord + 0x24) = rider->rot[2].x;
            *(f32 *) (riderRecord + 0x28) = lbl_8029D9D0;
            *(f32 *) (riderRecord + 0x2C) = rider->rot[2].z;
            ResetWalkerForLaunch(rider, 0, extra->unk38, lbl_8029D9E8);
            extra->flags &= 0xFFFE;
            extra->rider = NULL;
        }
        extra->timer = extra->timer + tick->dt;
        remaining = lbl_8029D9EC - extra->timer;
        if (remaining <= lbl_8029D9D0) {
            extra->timer = lbl_8029D9D0;
            extra->state = 5;
            return;
        }
        fade = remaining / lbl_8029D9EC;
        wave = SinPoly(lbl_8029D9F0 * extra->timer);
        AxisAngleToMtx44(oscillation, &extra->axis, -extra->swingAngle * (fade * wave));
        RotateVectors(oscillation, actor->rot, extra->riderStartRot, 3);
        actor->flags |= 0x8000000;
        return;
    }
    case 5:
        extra->timer = extra->timer + tick->dt;
        if (extra->timer >= lbl_8029D9F4) {
            actor->rot[0].x = extra->baseRot[0].x;
            actor->rot[0].y = extra->baseRot[0].y;
            actor->rot[0].z = extra->baseRot[0].z;
            actor->rot[1].x = extra->baseRot[1].x;
            actor->rot[1].y = extra->baseRot[1].y;
            actor->rot[1].z = extra->baseRot[1].z;
            actor->rot[2].x = extra->baseRot[2].x;
            actor->rot[2].y = extra->baseRot[2].y;
            actor->rot[2].z = extra->baseRot[2].z;
            extra->timer = lbl_8029D9D0;
            extra->state = 0;
            if (actor->flags & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, actor->unk18, actor, 4);
                return;
            }
        } else {
            RotYToMtx44(back, extra->turn * (lbl_8029D9F8 - extra->timer / lbl_8029D9F4));
            RotateVectors(back, actor->rot, extra->baseRot, 3);
            actor->flags |= 0x8000000;
            return;
        }
        break;
    }
}
