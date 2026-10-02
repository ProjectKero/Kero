#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/Actor.h"
#include "game/ActorType58ExtraData.h"
#include "game/BindStateTexture.h"
#include "game/MTRandom.h"
#include "game/RenderSlotFlags.h"
#include "game/Scene.h"
#include "game/ShapeRecord.h"
#include "game/InitActorCode3A.h"

extern const f32 lbl_8029E850;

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
    extra->unk34 = lbl_8029E850;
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
