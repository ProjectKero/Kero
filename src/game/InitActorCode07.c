#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/Actor.h"
#include "game/ActorCode7ExtraData.h"
#include "game/ActorType8ExtraData.h"
#include "game/AppendActorHistoryEntry.h"
#include "game/AllocChildActorWithShapeRecordBuffer.h"
#include "game/FastSqrt.h"
#include "game/FlagAncestorGroups.h"
#include "game/InitActorCode07.h"
#include "game/MTRandomFloat.h"
#include "game/OctreeCollision.h"
#include "game/ReleaseActorPoolNode.h"
#include "game/RenderSlotFlags.h"
#include "game/Scene.h"
#include "game/SetActorExtraDataShortField0x28.h"

/**
 * @note Address: 0x80037AC4
 * @note Size: 0x290
 *
 * Makes `actor` a code 7 actor: it is dropped on the ground, resized to
 * 1, flagged and given a child with a shape record buffer, linked into the
 * list after `link` (the direction from `link` to it is kept, or its own
 * facing when it is first) and its child is given seven history entries
 * with the shape indices `shapeA` to `shapeG`. `event` is the event index it
 * starts at each phase and `childKind` a byte of the child's extra data.
 */
Actor *InitActorCode07(Actor *actor, Actor *link, s32 event, s32 childKind, s32 shapeA, s32 shapeB, s32 shapeC,
                       s32 shapeD, s32 shapeE, s32 shapeF, s32 shapeG) {
    f32 groundY;
    Actor *child;
    ActorCode7Body *body;
    ActorType8Kind12Data *childExtra;

    FindNearestNodeAndStoreResult(g_scene->field0x1C, &actor->pos, &groundY);
    actor->pos.y = groundY;
    actor->unk1B_lo = 0;
    actor->scale.z = 1.0f;
    actor->scale.y = 1.0f;
    actor->scale.x = 1.0f;
    actor->flags = (actor->flags & 0x9FFFFFBF) | 0x18100000;
    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_07);
    child = AllocChildActorWithShapeRecordBuffer((s32) actor);
    body = (ActorCode7Body *) ((u8 *) actor->extraData + 0x1C);
    childExtra = (ActorType8Kind12Data *) child->extraData;
    body->unk24 = 0.0f;
    FlagAncestorGroups(actor, 4);
    body->child = child;
    body->prev = link;
    if (link != NULL) {
        ActorCode7Body *linkBody = (ActorCode7Body *) ((u8 *) link->extraData + 0x1C);
        f32 dz;
        f32 dx;
        f32 inv;

        if (linkBody->next != NULL) {
            linkBody->prev = actor;
        }
        body->next = linkBody->next;
        linkBody->next = actor;
        dz = actor->pos.z - link->pos.z;
        dx = actor->pos.x - link->pos.x;
        inv = FastInvSqrt(dx * dx + dz * dz);
        body->dirX = dx * inv;
        body->dirZ = dz * inv;
    } else {
        body->dirX = actor->rot[2].x;
        body->dirZ = actor->rot[2].z;
    }
    body->unk34 = 2.0f;
    body->unk38 = -0.6f;
    body->unk44 = 0.0f;
    body->unk40 = 0.0f;
    body->unk3C = 0.0f;
    body->state = 0;
    body->unk15 = 0;
    body->used = 0;
    body->event = event;
    body->unk28 = 120.0f * MTRandomFloat();
    fn_8002F588(child);
    AppendActorHistoryEntry(child, shapeA, 3, 0.23333333f);
    AppendActorHistoryEntry(child, shapeB, 3, 0.3f);
    AppendActorHistoryEntry(child, shapeC, 3, 0.2f);
    AppendActorHistoryEntry(child, shapeD, 3, 0.2f);
    AppendActorHistoryEntry(child, shapeE, 3, 0.23333333f);
    AppendActorHistoryEntry(child, shapeF, 3, 0.36666667f);
    AppendActorHistoryEntry(child, shapeG, 3, 0.23333333f);
    SetActorExtraDataShortField0x28(child, -1);
    childExtra->callbackArg = actor;
    childExtra->unkC4 = 0.0f;
    ((u8 *) childExtra)[0x24] = (u8) childKind;
    return actor;
}
