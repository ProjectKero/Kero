#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorCode22ExtraData.h"
#include "game/ActorTick.h"
#include "game/AlignedMtx44.h"
#include "game/BuildRotationMatrices.h"
#include "game/Mtx44Identity.h"
#include "game/MtxRowConcat.h"
#include "game/OrbitRing.h"
#include "game/RotateVectors.h"
#include "game/StepOrbitRingSpin.h"
#include "game/TransformPoint.h"

extern f32 lbl_8016BC20[5]; /* real .data object, size 0x14 */
extern const f32 lbl_8029DDFC;
extern const f32 lbl_8029DE0C;
extern const f32 lbl_8029DE1C;
extern const f32 lbl_8029DE20;

/**
 * @note Address: 0x800682EC
 * @note Size: 0x2C0
 *
 * A state of the orbit ring in which it spins about `axis` while the held
 * actor is carried round with it: the angle grows with the state's timer
 * (up to lbl_8016BC20[1] at lbl_8029DE20 seconds, where the state ends and
 * the ring goes to state 4). The ring, the hub, the sparks and the spare are
 * moved by the matrix of that turn about the centre (lifted by lbl_8029DDFC),
 * and so is the held actor, whose position and orientation are kept in
 * `heldPos` and `heldBasis`. Returns 1 when the state is over.
 *
 * NonMatching: retail reads lbl_8016BC20[1] before the matrix setup, this build after it.
 */
s32 StepOrbitRingSpin(ActorTick *tick, Actor *actor, ActorCode22ExtraData *extra) {
    AlignedMtx44 shift;
    AlignedMtx44 base;
    AlignedMtx44 turn;
    AlignedMtx44 orbit;
    Actor *held = extra->held;
    f32 ratio;
    f32 angle;
    s32 i;

    extra->timer = extra->timer + tick->dt;
    if (extra->timer >= lbl_8029DE20) {
        extra->timer = lbl_8029DE0C;
        extra->unkDA = 4;
        return 1;
    }
    ratio = extra->timer / lbl_8029DE20;
    angle = lbl_8016BC20[1] * ((ratio > lbl_8029DE1C) ? lbl_8029DE1C : ratio);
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
        TransformPoint(&extra->heldPos, &held->pos, orbit.m);
    }
    return 0;
}
