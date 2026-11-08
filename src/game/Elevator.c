#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <stddef.h>

#include "game/AirbornePose.h"
#include "game/Actor.h"
#include "game/ElevatorExtraData.h"
#include "game/RenderPipeline.h"
#include "game/Vec3Math.h"
#include "game/GameState.h"
#include "game/Elevator.h"
#include "game/PsVec.h"
#include "game/ModelExtraData.h"
#include "game/Scene.h"
#include "game/FrogMovement.h"
#include "game/UnitAxes.h"
#include "game/CameraMatrices.h"
#include "game/SoundPlayback.h"
#include "game/NormalizeVec2InPlace.h"
#include "game/PlainMtx44.h"
#include "game/Mtx44.h"
#include "game/ActorCode.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/DispatchActorHit.h"
#include "game/ShapeRecord.h"
#include "game/MotionSweep.h"
#include "musyx/musyx.h"
#include "game/ActorEvent.h"
#include "game/ActorShape.h"
#include "game/SfxIds.h"
#include "game/MathConstants.h"
#include "game/ModelAnim.h"

/* Whether `actor` is a live actor in one of the airborne poses MOVEMENT_POSE_LAUNCH_LOCKED to MOVEMENT_POSE_HOP_OUT_RISE. */


/**
 * @note Address: 0x8008F370
 * @note Size: 0x158
 *
 * Makes `actor` an Elevator (ACTOR_CODE_ELEVATOR) that carries at `speed` and launches
 * at `launchSpeed`, turned by `launchAngle` degrees (a random 0-359 when
 * negative). Its own position is its first waypoint (the script appends the
 * second), its two face textures are those of its shape's first two
 * primitives, and BindElevatorFace draws the face. It starts in ELEVATOR_STATE_NEXT_WAYPOINT, so
 * its first tick puts it at its first waypoint. Returns `actor`.
 */
Actor *InitElevator(Actor *actor, s32 launchAngle, f32 launchSpeed, f32 speed) {
    ElevatorExtraData *extra;
    ShapeRecord *shape;
    ShapePrimitive *first;

    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_ELEVATOR);
    extra = actor->extraData;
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

/* TickElevator, ELEVATOR_STATE_BOARDED. */
static inline void TickElevatorBoarded(Scene *scene, Actor *actor, ElevatorExtraData *extra) {
    extra->timer += scene->frameDt;
    if (extra->timer >= 3.0f) {
        extra->voice = PlaySfx(SFX_ELEVATOR_RUN);
        extra->timer = 0.0f;
        extra->state = ELEVATOR_STATE_CARRYING;
    }
}

/* TickElevator, ELEVATOR_STATE_CARRYING. */
static inline void TickElevatorCarrying(Scene *scene, Actor *actor, ElevatorExtraData *extra) {
    PlainMtx44 turn;
    Vec offset;
    Actor *held = extra->held;

    extra->timer += scene->frameDt;
    if (extra->timer >= extra->segmentTime) {
        extra->timer = 0.0f;
        extra->state = ELEVATOR_STATE_ARRIVED;
        return;
    }
    LerpVec3(&actor->pos, &extra->waypoints[extra->cur], &extra->waypoints[extra->next], extra->timer / extra->segmentTime);
    RotYToMtx44(turn.m, DEG_TO_RAD(30.0f) * extra->timer);
    RotateVectors(turn.m, &actor->rot[0], &extra->startBasis[0], 3);
    RotatePoint(&offset, &extra->offset, turn.m);
    AddVec(&held->pos, &offset, &actor->pos);
    RotateVectors(turn.m, &held->rot[0], &extra->heldBasis[0], 3);
}

/* TickElevator, ELEVATOR_STATE_ARRIVED. */
static inline void TickElevatorArrived(Scene *scene, Actor *actor, ElevatorExtraData *extra) {
    StartActorEvent(actor, ELEVATOR_EVENT_ARRIVED);
    if (extra->voice != SND_ID_ERROR) {
        KeyOffSfxVoice(extra->voice);
    }
    PlaySfxAtPositionB(SFX_ELEVATOR_STOP, &actor->pos, 40.0f);
    extra->timer = 0.0f;
    extra->state = ELEVATOR_STATE_UNLOAD_WAIT;
}

/* TickElevator, ELEVATOR_STATE_UNLOAD_WAIT. */
static inline void TickElevatorUnloadWait(Scene *scene, Actor *actor, ElevatorExtraData *extra) {
    PlainMtx44 launch;

    extra->timer += scene->frameDt;
    if (extra->timer >= 1.0f) {
        Actor *held = extra->held;
        MotionSweep *part;

        part = ((ModelExtraData *) held->extraData)->sweep;

        RotYToMtx44(launch.m, DEG_TO_RAD(extra->launchAngle));
        RotatePoint(&part->anchor, &g_unitAxes[2], launch.m);
        LaunchFrog(held, 0, extra->launchSpeed, -DEG_TO_RAD(45.0f));
        extra->held = NULL;
        StartElevatorStep(actor, ELEVATOR_EVENT_THROWN, extra, ELEVATOR_STATE_UNLOADED);
    }
}

/* TickElevator, ELEVATOR_STATE_WAIT_PLAYER_GONE. */
static inline void TickElevatorWaitPlayerGone(Scene *scene, Actor *actor, ElevatorExtraData *extra) {
    if (g_levelData->player == NULL) {
        extra->cur = -1;
        extra->timer = 0.0f;
        extra->state = ELEVATOR_STATE_NEXT_WAYPOINT;
    }
}

/* TickElevator, ELEVATOR_STATE_NEXT_WAYPOINT. */
static inline void TickElevatorNextWaypoint(Scene *scene, Actor *actor, ElevatorExtraData *extra) {
    Vec delta;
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
}

/**
 * @note Address: 0x8008EEF4
 * @note Size: 0x444
 *
 * Tick of an Elevator, which carries the frog HitElevator took hold of
 * between its waypoints. Once
 * `age` passes 3.0f seconds it raises flag 0x100 on itself. BOARDED
 * waits 3.0f seconds, starts its motor sound (SFX_ELEVATOR_RUN) and goes to CARRYING.
 * CARRYING: the elevator moves from waypoint `cur` to `next` over
 * `segmentTime` seconds while it turns about the up axis by 30 degrees per
 * second and the held actor keeps its offset, turned the same way; at the end
 * ARRIVED runs ELEVATOR_EVENT_ARRIVED, keys the voice off and plays a sound (UNLOAD_WAIT).
 * UNLOAD_WAIT waits 1.0f seconds and then lets go of the held actor with a
 * launch whose direction is turned by `launchAngle` degrees about the up axis
 * (LaunchFrog at `launchSpeed`), runs ELEVATOR_EVENT_THROWN and goes to UNLOADED;
 * UNLOADED runs ELEVATOR_EVENT_UNLOADED (WAIT_PLAYER_GONE); WAIT_PLAYER_GONE waits for the level
 * player to be gone, then sets the waypoint back before the first
 * (NEXT_WAYPOINT); NEXT_WAYPOINT steps `cur` and `next` along
 * the waypoints (wrapping), works out the carry time from the distance, moves
 * the elevator to the waypoint and goes back to WAITING.
 */
void TickElevator(Scene *scene, Actor *actor) {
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
        TickElevatorBoarded(scene, actor, extra);
        break;
    case ELEVATOR_STATE_CARRYING:
        TickElevatorCarrying(scene, actor, extra);
        break;
    case ELEVATOR_STATE_ARRIVED:
        TickElevatorArrived(scene, actor, extra);
        break;
    case ELEVATOR_STATE_UNLOAD_WAIT:
        TickElevatorUnloadWait(scene, actor, extra);
        break;
    case ELEVATOR_STATE_UNLOADED:
        StartElevatorStep(actor, ELEVATOR_EVENT_UNLOADED, extra, ELEVATOR_STATE_WAIT_PLAYER_GONE);
        break;
    case ELEVATOR_STATE_WAIT_PLAYER_GONE:
        TickElevatorWaitPlayerGone(scene, actor, extra);
        break;
    case ELEVATOR_STATE_NEXT_WAYPOINT:
        TickElevatorNextWaypoint(scene, actor, extra);
        break;
    case ELEVATOR_STATE_UNUSED_8:
        break;
    }
}

/**
 * @note Address: 0x8008EBF0
 * @note Size: 0x304
 *
 * Hit handler of an Elevator: takes hold of the frog landing on it. Nothing
 * happens while the mover is MODEL_REWOUND, a round is
 * ending (LEVEL_FLAGS_ROUND_ENDING) or the elevator is busy. A mover
 * that is below the elevator's height (0.8f under it) or farther than
 * 2.54648f away makes the elevator forget its timer and drop flag 0x100.
 * Otherwise a mover that has landed or come to rest (MOVEMENT_POSE_LAND_PROBED,
 * LAND_PATH_END or RESTING), or is airborne (LAUNCH_LOCKED through
 * SWING_HOP_RISE), is taken: the elevator's basis and the mover's offset are noted, the
 * mover is held by GrabFrog, put level with the elevator and
 * turned to face along the ground, its new basis is noted too and ELEVATOR_EVENT_BOARDED
 * runs. Returns 1 when it took the mover.
 */
s32 HitElevator(Actor *target, Actor *mover, Vec *moverPos) {
    ModelExtraData *moverExtra = mover->extraData;
    ElevatorExtraData *extra;
    Vec delta;

    if (moverExtra->flags & MODEL_REWOUND) {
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
        GrabFrog(mover, FROG_ANIM_STAND, 1);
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
        StartActorEvent(target, ELEVATOR_EVENT_BOARDED);
        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x8008EBAC
 * @note Size: 0x44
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
