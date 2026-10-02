#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorCode22ExtraData.h"
#include "game/ActorStateContext.h"
#include "game/ActorTick.h"
#include "game/AlignedMtx44.h"
#include "game/BuildRotationMatrices.h"
#include "game/Mtx44Identity.h"
#include "game/MtxRowConcat.h"
#include "game/OrbitRing.h"
#include "game/PsVec.h"
#include "game/ResetWalkerForLaunch.h"
#include "game/RotateVectors.h"
#include "game/StepOrbitRingSpinDown.h"
#include "game/TransformPoint.h"
#include "game/Vec3NormalizeH.h"

extern f32 lbl_8016BC20[5]; /* real .data object, size 0x14 */
extern const f32 lbl_8029DDFC;
extern const f32 lbl_8029DE0C;
extern const f32 lbl_8029DE1C;
extern const f32 lbl_8029DE20;
extern const f32 lbl_8029DE24;
extern const f32 lbl_8029DE28;
extern const f32 lbl_8029DE2C;

/**
 * @note Address: 0x80067FB8
 * @note Size: 0x334
 *
 * StepOrbitRingSpin's counterpart in which the spin slows to a stop: the
 * angle falls from lbl_8016BC20[1] to 0 over lbl_8029DE20 seconds (then the
 * state ends and the ring goes to state 8). Once it is down to lbl_8029DE24
 * the held actor is let go: its drop point is set to where it is
 * relative to the centre (flat), normalised, and ResetWalkerForLaunch
 * launches it. Then the ring and the held actor are turned as in
 * StepOrbitRingSpin. Returns 1 when the state is over.
 *
 * NonMatching first cut.
 */
s32 StepOrbitRingSpinDown(ActorTick *tick, Actor *actor, ActorCode22ExtraData *extra) {
    AlignedMtx44 orbit;
    AlignedMtx44 shift;
    AlignedMtx44 base;
    AlignedMtx44 turn;
    Actor *held = extra->held;
    f32 ratio;
    f32 angle;
    s32 i;

    extra->timer = extra->timer + tick->dt;
    if (extra->timer >= lbl_8029DE20) {
        extra->timer = lbl_8029DE0C;
        extra->unkDA = 8;
        return 1;
    }
    {
        f32 left = lbl_8029DE1C - extra->timer / lbl_8029DE20;

        ratio = (left < lbl_8029DE0C) ? lbl_8029DE0C : left;
    }
    angle = lbl_8016BC20[1] * ratio;
    if (extra->held != NULL) {
        if (ratio <= lbl_8029DE24) {
            Vec *drop = &((CarriedExtraData0x110 *) held->extraData)->part->dropPoint;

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
