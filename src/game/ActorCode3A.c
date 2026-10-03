#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorCode3AExtraData.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/GameState.h"
#include "game/HitActorCode3A.h"
#include "game/PsVec.h"
#include "game/RenderSlotExtraData.h"
#include "game/Scene.h"
#include "game/SetActorStateAndForward.h"
#include "game/SharedConstants.h"
#include "game/StartActorEvent.h"
#include "game/UnitAxes.h"
#include "game/Vec3NormalizeH.h"
#include "game/ActorInitValueSecondHopTargets.h"
#include "game/ActorStateContext.h"
#include "game/ActorTick.h"
#include "game/BuildRotationMatrices.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/InvokeMarkerCallbackE.h"
#include "game/LerpVec3.h"
#include "game/PlainMtx44.h"
#include "game/ResetWalkerForLaunch.h"
#include "game/RotatePoint.h"
#include "game/RotateVectors.h"
#include "game/TickActorCode3A.h"
#include "game/PositionHistoryExtraData.h"
#include "game/AppendPositionHistory.h"
#include "game/ActorCode.h"
#include "game/ActorType58ExtraData.h"
#include "game/BindStateTexture.h"
#include "game/MTRandom.h"
#include "game/RenderSlotFlags.h"
#include "game/ShapeRecord.h"
#include "game/InitActorCode3A.h"




/* Whether `actor` is a live actor in one of the airborne poses 9 to 0x15. */
static inline s32 IsInAirbornePose(Actor *actor) {
    s32 result;

    if (actor != NULL) {
        RenderSlotExtraData *extra = actor->extraData;

        result = 0;
        if ((s32) extra->pose >= 9 && (s32) extra->pose <= 0x15) {
            result = 1;
        }
    } else {
        result = 0;
    }
    return result;
}

/**
 * @note Address: 0x8008EBF0
 * @note Size: 0x304
 *
 * Hit handler of a code 0x3A actor, a gadget that takes hold of the actor
 * touching it. Nothing happens while the mover is in state 0x80, a round is
 * ending (level flags 0x820) or the gadget already holds something. A mover
 * that is below the gadget's height (0.8f under it) or farther than
 * 2.54648f away makes the gadget forget its timer and drop flag 0x100.
 * Otherwise a mover in pose 0xE, 0xF or 6, or in an airborne pose (9 to
 * 0x15), is taken: the gadget's basis and the mover's offset are noted, the
 * mover is held by SetActorStateAndForward, put level with the gadget and
 * turned to face along the ground, its new basis is noted too and event 0
 * runs. Returns 1 when it took the mover.
 */
s32 HitActorCode3A(Actor *target, Actor *mover, Vec *moverPos) {
    RenderSlotExtraData *moverExtra = mover->extraData;
    ActorCode3AExtraData *extra;
    Vec delta;

    if (moverExtra->flags & 0x80) {
        return 0;
    }
    if (g_levelData->flags & 0x820) {
        return 0;
    }
    extra = target->extraData;
    if (extra->state != 0) {
        return 0;
    }
    if (mover->pos.y < target->pos.y - 0.8f || (SubVec(&delta, &target->pos, &mover->pos), ComputeDistance3D(&delta.x)) > 2.54648f) {
        target->flags &= ~0x100;
        extra->age = 0.0f;
        return 0;
    }
    if (moverExtra->pose == 0xE || moverExtra->pose == 0xF || moverExtra->pose == 6 || IsInAirbornePose(mover)) {
        SubVec(&extra->offset, &mover->pos, &target->pos);
        extra->timer = 0.0f;
        extra->state = 1;
        extra->gadgetBasis[0] = target->rot[0];
        extra->gadgetBasis[1] = target->rot[1];
        extra->gadgetBasis[2] = target->rot[2];
        SetActorStateAndForward(mover, 0, 1);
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
        if (target->flags & 0x800000) {
            StartActorEvent(g_scene->eventRecords, target->unk18, target, 0);
        }
        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x8008EEF4
 * @note Size: 0x444
 *
 * Tick callback of a code 0x3A actor, a gadget that takes hold of the actor
 * touching it (HitActorCode3A) and carries it between its two waypoints. Once
 * `age` passes 3.0f seconds it raises flag 0x100 on itself. State 1
 * waits 3.0f seconds, starts a sound (its voice kept) and goes to 2.
 * State 2 carries: the gadget moves from waypoint `cur` to `next` over
 * `segmentTime` seconds while it turns about the up axis by 0.5235988f per
 * second and the held actor keeps its offset, turned the same way; at the end
 * state 3 runs event 1, keys the voice off and plays a sound (state 4). State
 * 4 waits 1.0f seconds and then lets go of the held actor with a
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
        if (extra->age >= 3.0f) {
            actor->flags |= 0x100;
        }
    }
    switch (extra->state) {
    case 0:
        break;
    case 1:
        extra->timer = extra->timer + tick->dt;
        if (extra->timer >= 3.0f) {
            extra->voice = PlaySfx(0xD9);
            extra->timer = 0.0f;
            extra->state = 2;
        }
        break;
    case 2: {
        Actor *held = extra->held;

        extra->timer = extra->timer + tick->dt;
        if (extra->timer >= extra->segmentTime) {
            extra->timer = 0.0f;
            extra->state = 3;
            break;
        }
        LerpVec3(&actor->pos, &extra->waypoints[extra->cur], &extra->waypoints[extra->next], extra->timer / extra->segmentTime);
        RotYToMtx44(turn.m, 0.5235988f * extra->timer);
        RotateVectors(turn.m, &actor->rot[0], &extra->gadgetBasis[0], 3);
        RotatePoint(&offset, &extra->offset, turn.m);
        AddVec(&held->pos, &offset, &actor->pos);
        RotateVectors(turn.m, &held->rot[0], &extra->heldBasis[0], 3);
        break;
    }
    case 3:
        if (actor->flags & 0x800000) {
            StartActorEvent(g_scene->eventRecords, actor->unk18, actor, 1);
        }
        if (extra->voice != SND_ID_ERROR) {
            ForwardToThunk800CD3A8(extra->voice);
        }
        PlaySfxAtPositionB(0xDE, &actor->pos, 40.0f);
        extra->timer = 0.0f;
        extra->state = 4;
        break;
    case 4:
        extra->timer = extra->timer + tick->dt;
        if (extra->timer >= 1.0f) {
            CarriedPart *part;
            Actor *held = extra->held;

            part = ((CarriedExtraData0x110 *) held->extraData)->part;

            RotYToMtx44(launch.m, 3.1415927f * (f32) extra->launchAngle / 180.0f);
            RotatePoint(&part->dropPoint, &g_unitAxes[2], launch.m);
            ResetWalkerForLaunch(held, 0, extra->launchSpeed, -0.7853982f);
            extra->held = NULL;
            if (actor->flags & 0x800000) {
                StartActorEvent(g_scene->eventRecords, actor->unk18, actor, 2);
            }
            extra->timer = 0.0f;
            extra->state = 5;
        }
        break;
    case 5:
        if (actor->flags & 0x800000) {
            StartActorEvent(g_scene->eventRecords, actor->unk18, actor, 3);
        }
        extra->timer = 0.0f;
        extra->state = 6;
        break;
    case 6:
        if (g_levelData->player == NULL) {
            extra->cur = -1;
            extra->timer = 0.0f;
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
        extra->timer = 0.0f;
        extra->state = 0;
        break;
    }
    case 8:
        break;
    }
}

/**
 * @note Address: 0x8008F338
 * @note Size: 0x38
 * @note Match: 100% (TRUE)
 *
 * Appends `pos` to the ring of positions in `actor`'s extra data and counts
 * it. Same class as AppendActorHistoryEntry (a different counter and ring).
 */
void AppendPositionHistory(Actor *actor, Vec *pos) {
    PositionHistoryExtraData *extra = actor->extraData;
    s8 index = extra->count;

    extra->count = index + 1;
    extra->ring[index] = *pos;
}

/**
 * @note Address: 0x8008F370
 * @note Size: 0x158
 * @note Match: 97.27% (fuzzy)
 *
 * Sets up a type 0x3A actor: allocates its extra data, makes BindStateTexture
 * its callback and flags it (0x08000000). Stores `c` and `d` and an angle
 * (`angle`, or a random one of 0-359 when it is negative), records the actor's
 * position as its first point and keeps the texture ids of the first two
 * primitives of its shape. Returns the actor.
 *
 * NonMatching: register numbering and the placement of one address add.
 */
Actor *InitActorCode3A(Actor *actor, s32 angle, f32 c, f32 d) {
    ActorType58ExtraData *extra;
    ActorType58ExtraData *trail;
    ShapeRecord *shape;
    ShapePrimitive *first;
    s32 n;

    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_3A);
    extra = (ActorType58ExtraData *) actor->extraData;
    actor->flags |= 0x08000000;
    actor->callback = BindStateTexture;
    extra->unk28 = 7;
    extra->unk2E = 0;
    extra->unk29 = -1;
    extra->unk34 = 0.0f;
    extra->unk38 = d;
    extra->unk30 = c;
    if (angle < 0) {
        extra->angle = MTRandomSmall() % 360;
    } else {
        extra->angle = angle;
    }
    trail = (ActorType58ExtraData *) actor->extraData;
    n = trail->pointCount++;
    trail->points[n] = actor->pos;
    shape = g_scene->shapeTable->entries[actor->param2].shape;
    first = &shape->firstPrimitive;
    extra->texture0 = first->textureId;
    extra->texture1 = NextShapePrimitive(first)->textureId;
    return actor;
}
