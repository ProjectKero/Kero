#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorCode3AExtraData.h"
#include "game/ActorInitValueSecondHopTargets.h"
#include "game/ActorStateContext.h"
#include "game/ActorTick.h"
#include "game/BuildRotationMatrices.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/GameState.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/InvokeMarkerCallbackE.h"
#include "game/LerpVec3.h"
#include "game/PlainMtx44.h"
#include "game/PsVec.h"
#include "game/ResetWalkerForLaunch.h"
#include "game/RotatePoint.h"
#include "game/RotateVectors.h"
#include "game/Scene.h"
#include "game/SharedConstants.h"
#include "game/StartActorEvent.h"
#include "game/TickActorCode3A.h"
#include "game/UnitAxes.h"

/**
 * @note Address: 0x8008EEF4
 * @note Size: 0x444
 *
 * Tick callback of a code 0x3A actor, a gadget that takes hold of the actor
 * touching it (HitActorCode3A) and carries it between its two waypoints. Once
 * `age` passes lbl_8029E854 seconds it raises flag 0x100 on itself. State 1
 * waits lbl_8029E854 seconds, starts a sound (its voice kept) and goes to 2.
 * State 2 carries: the gadget moves from waypoint `cur` to `next` over
 * `segmentTime` seconds while it turns about the up axis by lbl_8029E858 per
 * second and the held actor keeps its offset, turned the same way; at the end
 * state 3 runs event 1, keys the voice off and plays a sound (state 4). State
 * 4 waits lbl_8029E860 seconds and then lets go of the held actor with a
 * launch whose direction is turned by `launchAngle` degrees about the up axis
 * (ResetWalkerForLaunch at `launchSpeed`), runs event 2 and goes to 5; 5 runs
 * event 3 (state 6); 6 waits for the level player to be gone, then sets the
 * waypoint back before the first (state 7); 7 steps `cur` and `next` along
 * the waypoints (wrapping), works out the carry time from the distance, moves
 * the gadget to the waypoint and goes back to state 0.
 *
 * NonMatching: only its jump table (jumptable_8016E480, retail's data in sweep_data) and the (f32) int conversion constant (lbl_8029E870, in the unit's shared pool) differ; the code is byte-identical.
 */
void TickActorCode3A(ActorTick *tick, Actor *actor) {
    PlainMtx44 turn;
    PlainMtx44 launch;
    Vec offset;
    Vec delta;
    ActorCode3AExtraData *extra = actor->extraData;

    if (!(actor->flags & 0x100)) {
        extra->age = extra->age + tick->dt;
        if (extra->age >= lbl_8029E854) {
            actor->flags |= 0x100;
        }
    }
    switch (extra->state) {
    case 0:
        break;
    case 1:
        extra->timer = extra->timer + tick->dt;
        if (extra->timer >= lbl_8029E854) {
            extra->voice = PlaySfx(0xD9);
            extra->timer = lbl_8029E850;
            extra->state = 2;
        }
        break;
    case 2: {
        Actor *held = extra->held;

        extra->timer = extra->timer + tick->dt;
        if (extra->timer >= extra->segmentTime) {
            extra->timer = lbl_8029E850;
            extra->state = 3;
            break;
        }
        LerpVec3(&actor->pos, &extra->waypoints[extra->cur], &extra->waypoints[extra->next], extra->timer / extra->segmentTime);
        RotYToMtx44(turn.m, lbl_8029E858 * extra->timer);
        RotateVectors(turn.m, &actor->rot[0], &extra->gadgetBasis[0], 3);
        RotatePoint(&offset, &extra->offset, turn.m);
        AddVec(&held->pos, &offset, &actor->pos);
        RotateVectors(turn.m, &held->rot[0], &extra->heldBasis[0], 3);
        break;
    }
    case 3:
        if (actor->flags & 0x800000) {
            StartActorEvent((s32) g_scene->eventRecords, actor->unk18, actor, 1);
        }
        if (extra->voice != SND_ID_ERROR) {
            ForwardToThunk800CD3A8(extra->voice);
        }
        PlaySfxAtPositionB(0xDE, &actor->pos, lbl_8029E85C);
        extra->timer = lbl_8029E850;
        extra->state = 4;
        break;
    case 4:
        extra->timer = extra->timer + tick->dt;
        if (extra->timer >= lbl_8029E860) {
            CarriedPart *part;
            Actor *held = extra->held;

            part = ((CarriedExtraData0x110 *) held->extraData)->part;

            RotYToMtx44(launch.m, lbl_8029E864 * (f32) extra->launchAngle / lbl_8029E868);
            RotatePoint(&part->dropPoint, &g_unitAxes[2], launch.m);
            ResetWalkerForLaunch(held, 0, extra->launchSpeed, lbl_8029E86C);
            extra->held = NULL;
            if (actor->flags & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, actor->unk18, actor, 2);
            }
            extra->timer = lbl_8029E850;
            extra->state = 5;
        }
        break;
    case 5:
        if (actor->flags & 0x800000) {
            StartActorEvent((s32) g_scene->eventRecords, actor->unk18, actor, 3);
        }
        extra->timer = lbl_8029E850;
        extra->state = 6;
        break;
    case 6:
        if (g_levelData->player == NULL) {
            extra->cur = -1;
            extra->timer = lbl_8029E850;
            extra->state = 7;
        }
        break;
    case 7: {
        s8 step = extra->cur + 1;

        extra->cur = step;
        if (step > extra->count) {
            extra->cur = 0;
        }
        extra->next = extra->cur + 1;
        if (extra->next >= extra->count) {
            extra->next = 0;
        }
        SubVec(&delta, &extra->waypoints[extra->cur], &extra->waypoints[extra->next]);
        extra->segmentTime = ComputeDistance3D(&delta.x) / extra->speed;
        actor->pos = extra->waypoints[extra->cur];
        extra->timer = lbl_8029E850;
        extra->state = 0;
        break;
    }
    case 8:
        break;
    }
}
