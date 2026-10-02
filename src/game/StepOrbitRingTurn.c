#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorCode22ExtraData.h"
#include "game/ActorTick.h"
#include "game/AlignedMtx44.h"
#include "game/BuildRotationMatrices.h"
#include "game/EvaluateEasingCurve.h"
#include "game/GameState.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/Mtx44Identity.h"
#include "game/MtxRowConcat.h"
#include "game/OrbitRing.h"
#include "game/PsVec.h"
#include "game/RotateVectors.h"
#include "game/Scene.h"
#include "game/StartActorEvent.h"
#include "game/StepOrbitRingTurn.h"
#include "game/TransformPoint.h"
#include "game/UnitAxes.h"
#include "game/Vec3NormalizeH.h"

/* A matrix on the stack without the 16-byte alignment. */
typedef struct PlainMtx44 {
    Mtx44 m;
} PlainMtx44;

extern f32 lbl_8016BC20[5]; /* real .data object, size 0x14 */
extern const f32 lbl_8029DDFC;
extern const f32 lbl_8029DE0C;
extern const f32 lbl_8029DE1C;
extern const f32 lbl_8029DE30;
extern const f32 lbl_8029DE34;

/**
 * @note Address: 0x800685AC
 * @note Size: 0x474
 *
 * A state of the orbit ring while it turns up to speed: the ring angle
 * advances by dt * lbl_8016BC20[0] * (1 - the easing curve of the timer) and
 * the held actor is carried round the centre with it. Once the timer reaches
 * lbl_8016BC20[4], if the ring holds an actor it keeps the pose of that
 * actor and of the hub, works out the spin axis (perpendicular to the way
 * from the centre to the level player and to the vertical, reversed), takes
 * the level player's pose in the held actor's place and ends the state
 * (to state 6 if flag 4 is set, otherwise to state 3 after running the
 * centre's event 2 and a sound). With nothing held it ends in state 1
 * instead once the level player has dropped below the hub.
 *
 * NonMatching: the cross product of the spin axis is scheduled differently.
 */
s32 StepOrbitRingTurn(ActorTick *tick, Actor *actor, ActorCode22ExtraData *extra) {
    PlainMtx44 base;
    PlainMtx44 turn;
    PlainMtx44 shift;
    PlainMtx44 orbit;
    Actor *player = g_levelData->player;
    Actor *held;
    f32 ease;

    extra->timer = extra->timer + tick->dt;
    if (extra->timer >= lbl_8016BC20[4]) {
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
                    StartActorEvent((s32) g_scene->eventRecords, extra->center->eventIndex, extra->center, 2);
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
    ease = lbl_8029DE1C - EvaluateEasingCurve(3, extra->timer, lbl_8016BC20[4]);
    extra->angle = tick->dt * (lbl_8016BC20[0] * ease) + extra->angle;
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
