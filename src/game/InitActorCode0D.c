#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/Actor.h"
#include "game/ActorCode13ExtraData.h"
#include "game/AllocActor.h"
#include "game/RenderSlotFlags.h"
#include "game/InitActorCode0D.h"

extern const f32 lbl_8029D448;

/* Adds a point to the polyline of `actor`, and the length up to it. The
 * point's coordinates are never set: retail stores whatever its float
 * register held. */
static inline void AppendPoint(Actor *actor) {
    ActorCode13ExtraData *extra = (ActorCode13ExtraData *) actor->extraData;
    f32 unset;

    extra->points[extra->pointCount].x = unset;
    extra->points[extra->pointCount].y = unset;
    extra->points[extra->pointCount].z = unset;
    if (extra->pointCount != 0) {
        if (extra->pointCount == 1) {
            extra->lengths[extra->pointCount] = lbl_8029D448;
        } else {
            extra->lengths[extra->pointCount] = lbl_8029D448 + extra->lengths[extra->pointCount - 1];
        }
    }
    extra->pointCount++;
}

/**
 * @note Address: 0x80049ED0
 * @note Size: 0x1A4
 * @note Match: 100% (fuzzy)
 *
 * Makes a type 3 actor for `source` (flagging `source` 0x08000000) with extra
 * data code 0xD: a polyline that starts with two points, remembering `target`
 * and `source`. Returns the actor. The points are added by AppendPoint,
 * which leaves their coordinates unset.
 */
Actor *InitActorCode0D(Actor *source, Actor *target) {
    Actor *actor = AllocActor(3, (u32) source, -1);
    ActorCode13ExtraData *extra;

    source->flags |= 0x08000000;
    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_0D);
    extra = (ActorCode13ExtraData *) actor->extraData;
    extra->unk25 = 0xFF;
    extra->unk21 = 0;
    extra->unk23 = 0;
    extra->unk1C = 0;
    extra->target = target;
    extra->source = source;
    extra->unk24 = 0;
    extra->unk20 = 0;
    AppendPoint(actor);
    AppendPoint(actor);
    return actor;
}
