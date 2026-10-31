#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <stddef.h>

#include "game/Actor.h"
#include "game/ElevatorExtraData.h"
#include "game/RenderPipeline.h"
#include "game/BindElevatorFace.h"
#include "game/Vec3Math.h"
#include "game/GameState.h"
#include "game/Elevator.h"
#include "game/PsVec.h"
#include "game/RenderSlotExtraData.h"
#include "game/Scene.h"
#include "game/ActorMovement.h"
#include "game/KeroVM.h"
#include "game/UnitAxes.h"
#include "game/ActorInitValueSecondHopTargets.h"
#include "game/CameraMatrices.h"
#include "game/SfxEmitters.h"
#include "game/InvokeMarkerCallbackE.h"
#include "game/NormalizeVec2InPlace.h"
#include "game/PlainMtx44.h"
#include "game/RotatePoint.h"
#include "game/TransformPoints.h"
#include "game/ActorCode.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/ShapeRecord.h"
#include "game/MotionSweep.h"
#include "musyx/musyx.h"
#include "game/ActorEvent.h"
#include "game/ActorShape.h"
#include "game/SfxIds.h"

/* Whether `actor` is a live actor in one of the airborne poses 9 to 0x15. */
static inline s32 IsInAirbornePose(Actor *actor) {
    s32 result;

    if (actor != NULL) {
        RenderSlotExtraData *extra = actor->extraData;

        result = 0;
        if ((s32) extra->pose >= MOVEMENT_POSE_LAUNCH_LOCKED && (s32) extra->pose <= MOVEMENT_POSE_SWING_HOP_RISE) {
            result = 1;
        }
    } else {
        result = 0;
    }
    return result;
}

/**
 * @note Address: 0x8008F370
 * @note Size: 0x158
 * @note Match: 100%
 *
 * Makes `actor` an Elevator (code 0x3A) that carries at `speed` and launches
 * at `launchSpeed`, turned by `launchAngle` degrees (a random 0-359 when
 * negative). Its own position is its first waypoint (the script appends the
 * second), its two face textures are those of its shape's first two
 * primitives, and BindElevatorFace draws the face. It starts in state 7, so
 * its first tick puts it at its first waypoint. Returns `actor`.
 */
Actor *InitElevator(Actor *actor, s32 launchAngle, f32 launchSpeed, f32 speed) {
    ElevatorExtraData *extra;
    ShapeRecord *shape;
    ShapePrimitive *first;

    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_ELEVATOR);
    extra = (ElevatorExtraData *) actor->extraData;
    actor->flags |= ACTOR_FLAG_ROTATED;
    actor->callback = BindElevatorFace;
    extra->state = ELEVATOR_STATE_NEXT_WAYPOINT;
    extra->unused2E = 0;
    extra->cur = -1;
    extra->segmentTime = 0.0f;
    extra->speed = speed;
    extra->launchSpeed = launchSpeed;
    if (launchAngle < 0) {
        extra->launchAngle = MTRandomSmall() % 360;
    } else {
        extra->launchAngle = launchAngle;
    }
    AppendElevatorWaypoint(actor, &actor->pos);
    shape = GetActorShape(actor);
    first = &shape->firstPrimitive;
    extra->texture0 = first->textureId;
    extra->texture1 = NextShapePrimitive(first)->textureId;
    return actor;
}

/**
 * @note Address: 0x8008F338
 * @note Size: 0x38
 * @note Match: 100%
 *
 * Adds `pos` as the elevator's next waypoint.
 */
void AppendElevatorWaypoint(Actor *actor, Vec *pos) {
    ElevatorExtraData *extra = actor->extraData;
    s8 index = extra->count;

    extra->count = index + 1;
    extra->waypoints[index] = *pos;
}

/* Moves on to state `next` with event `event`, the timer restarted. */
static inline void StartElevatorStep(Actor *actor, s32 event, ElevatorExtraData *extra, s32 next) {
    StartActorEvent(actor, event);
    extra->timer = 0.0f;
    extra->state = next;
}

/**
 * @note Address: 0x8008EEF4
 * @note Size: 0x444
 * @note Match: 100%
 *
 * Tick of an Elevator, which carries the frog HitElevator took hold of
 * between its waypoints. Once
 * `age` passes 3.0f seconds it raises flag 0x100 on itself. State 1
 * waits 3.0f seconds, starts its motor sound (SFX_ELEVATOR_RUN) and goes to 2.
 * State 2 carries: the elevator moves from waypoint `cur` to `next` over
 * `segmentTime` seconds while it turns about the up axis by 0.5235988f (30 degrees) per
 * second and the held actor keeps its offset, turned the same way; at the end
 * state 3 runs event 1, keys the voice off and plays a sound (state 4). State
 * 4 waits 1.0f seconds and then lets go of the held actor with a
 * launch whose direction is turned by `launchAngle` degrees about the up axis
 * (ResetWalkerForLaunch at `launchSpeed`), runs event 2 and goes to 5; 5 runs
 * event 3 (state 6); 6 waits for the level player to be gone, then sets the
 * waypoint back before the first (state 7); 7 steps `cur` and `next` along
 * the waypoints (wrapping), works out the carry time from the distance, moves
 * the elevator to the waypoint and goes back to state 0.
 */
void TickElevator(Scene *scene, Actor *actor) {
    PlainMtx44 turn;
    PlainMtx44 launch;
    Vec offset;
    Vec delta;
    ElevatorExtraData *extra = actor->extraData;

    if (!(actor->flags & ACTOR_FLAG_STEPPABLE)) {
        extra->age += scene->frameDt;
        if (extra->age >= 3.0f) {
            actor->flags |= ACTOR_FLAG_STEPPABLE;
        }
    }
    switch (extra->state) {
    case ELEVATOR_STATE_WAITING:
        break;
    case ELEVATOR_STATE_BOARDED:
        extra->timer += scene->frameDt;
        if (extra->timer >= 3.0f) {
            extra->voice = PlaySfx(SFX_ELEVATOR_RUN);
            extra->timer = 0.0f;
            extra->state = ELEVATOR_STATE_CARRYING;
        }
        break;
    case ELEVATOR_STATE_CARRYING: {
        Actor *held = extra->held;

        extra->timer += scene->frameDt;
        if (extra->timer >= extra->segmentTime) {
            extra->timer = 0.0f;
            extra->state = ELEVATOR_STATE_ARRIVED;
            break;
        }
        LerpVec3(&actor->pos, &extra->waypoints[extra->cur], &extra->waypoints[extra->next], extra->timer / extra->segmentTime);
        RotYToMtx44(turn.m, 0.5235988f * extra->timer);
        RotateVectors(turn.m, &actor->rot[0], &extra->startBasis[0], 3);
        RotatePoint(&offset, &extra->offset, turn.m);
        AddVec(&held->pos, &offset, &actor->pos);
        RotateVectors(turn.m, &held->rot[0], &extra->heldBasis[0], 3);
        break;
    }
    case ELEVATOR_STATE_ARRIVED:
        StartActorEvent(actor, 1);
        if (extra->voice != SND_ID_ERROR) {
            KeyOffSfxVoice(extra->voice);
        }
        PlaySfxAtPositionB(SFX_ELEVATOR_STOP, &actor->pos, 40.0f);
        extra->timer = 0.0f;
        extra->state = ELEVATOR_STATE_UNLOAD_WAIT;
        break;
    case ELEVATOR_STATE_UNLOAD_WAIT:
        extra->timer += scene->frameDt;
        if (extra->timer >= 1.0f) {
            MotionSweep *part;
            Actor *held = extra->held;

            part = ((RenderSlotExtraData *) held->extraData)->sweep;

            RotYToMtx44(launch.m, 3.1415927f * extra->launchAngle / 180.0f);
            RotatePoint(&part->anchor, &g_unitAxes[2], launch.m);
            ResetWalkerForLaunch(held, 0, extra->launchSpeed, -0.7853982f);
            extra->held = NULL;
            StartElevatorStep(actor, 2, extra, ELEVATOR_STATE_UNLOADED);
        }
        break;
    case ELEVATOR_STATE_UNLOADED:
        StartElevatorStep(actor, 3, extra, ELEVATOR_STATE_WAIT_PLAYER_GONE);
        break;
    case ELEVATOR_STATE_WAIT_PLAYER_GONE:
        if (g_levelData->player == NULL) {
            extra->cur = -1;
            extra->timer = 0.0f;
            extra->state = ELEVATOR_STATE_NEXT_WAYPOINT;
        }
        break;
    case ELEVATOR_STATE_NEXT_WAYPOINT: {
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
        extra->timer = 0.0f;
        extra->state = ELEVATOR_STATE_WAITING;
        break;
    }
    case ELEVATOR_STATE_UNUSED_8:
        break;
    }
}

/**
 * @note Address: 0x8008EBF0
 * @note Size: 0x304
 * @note Match: 100%
 *
 * Hit handler of an Elevator: takes hold of the frog landing on it. Nothing
 * happens while the mover is in state 0x80, a round is
 * ending (level flags 0x820) or the elevator is busy. A mover
 * that is below the elevator's height (0.8f under it) or farther than
 * 2.54648f away makes the elevator forget its timer and drop flag 0x100.
 * Otherwise a mover in pose 0xE, 0xF or 6, or in an airborne pose (9 to
 * 0x15), is taken: the elevator's basis and the mover's offset are noted, the
 * mover is held by GrabFrog, put level with the elevator and
 * turned to face along the ground, its new basis is noted too and event 0
 * runs. Returns 1 when it took the mover.
 */
s32 HitElevator(Actor *target, Actor *mover, Vec *moverPos) {
    RenderSlotExtraData *moverExtra = mover->extraData;
    ElevatorExtraData *extra;
    Vec delta;

    if (moverExtra->flags & RENDER_SLOT_REWOUND) {
        return 0;
    }
    if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
        return 0;
    }
    extra = target->extraData;
    if (extra->state != ELEVATOR_STATE_WAITING) {
        return 0;
    }
    if (mover->pos.y < target->pos.y - 0.8f || (SubVec(&delta, &target->pos, &mover->pos), ComputeDistance3D(&delta.x)) > 2.54648f) {
        target->flags &= ~ACTOR_FLAG_STEPPABLE;
        extra->age = 0.0f;
        return 0;
    }
    if (moverExtra->pose == MOVEMENT_POSE_LAND_PROBED || moverExtra->pose == MOVEMENT_POSE_LAND_PATH_END || moverExtra->pose == MOVEMENT_POSE_RESTING || IsInAirbornePose(mover)) {
        SubVec(&extra->offset, &mover->pos, &target->pos);
        extra->timer = 0.0f;
        extra->state = ELEVATOR_STATE_BOARDED;
        extra->startBasis[0] = target->rot[0];
        extra->startBasis[1] = target->rot[1];
        extra->startBasis[2] = target->rot[2];
        GrabFrog(mover, 0, 1);
        extra->held = mover;
        mover->pos.y = target->pos.y;
        mover->rot[2].y = 0.0f;
        NormalizeVec3(&mover->rot[2]);
        mover->rot[1] = g_unitAxes[1];
        CrossVec(&mover->rot[1], &mover->rot[2], &mover->rot[0]);
        NormalizeVec3(&mover->rot[0]);
        extra->heldBasis[0] = mover->rot[0];
        extra->heldBasis[1] = mover->rot[1];
        extra->heldBasis[2] = mover->rot[2];
        SubVec(&extra->offset, &mover->pos, &target->pos);
        StartActorEvent(target, 0);
        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x8008EBAC
 * @note Size: 0x44
 * @note Match: 100%
 *
 * Draw callback of an Elevator: binds its waiting face (texture0) in state
 * 0 and its busy face (texture1) otherwise. Always returns 1.
 */
BOOL BindElevatorFace(Actor *node, void *item) {
    ElevatorExtraData *slot = node->extraData;

    if (slot->state == ELEVATOR_STATE_WAITING) {
        BindTexture(slot->texture0);
    } else {
        BindTexture(slot->texture1);
    }
    return 1;
}
