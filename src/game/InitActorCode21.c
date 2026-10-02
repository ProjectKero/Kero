#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorCode33ExtraData.h"
#include "game/AllocActor.h"
#include "game/PsVec.h"
#include "game/RenderSlotFlags.h"
#include "game/UnitAxes.h"
#include "game/Vec3NormalizeH.h"
#include "game/fn_8004281C.h"
#include "game/InitActorCode21.h"


/**
 * @note Address: 0x8006312C
 * @note Size: 0x204
 * @note Match: 100% (fuzzy)
 *
 * Makes a type 3 actor for `source` with extra data code 0x21: it keeps
 * the three vectors `from`, `to` and `toEnd`, a timer setup, and the
 * unit direction from `from` to `toEnd` crossed with Y (its
 * basis is built from that), and lays `source`'s own basis out the same
 * way: rot[0] that direction, rot[1] up, rot[2] their normalized cross
 * product. Returns the new actor.
 */
Actor *InitActorCode21(Actor *source, Vec *from, Vec *to, Vec *toEnd) {
    Actor *actor = AllocActor(3, (u32) source, -1);
    ActorCode33ExtraData *extra;
    Vec dir;
    Vec delta;

    InitCtxSubtypeAndAllocExtraData(actor, 0x21);
    extra = (ActorCode33ExtraData *) actor->extraData;
    extra->source = source;
    extra->to = *to;
    extra->from = *from;
    extra->toEnd = *toEnd;
    extra->unk26 = 0;
    extra->unk20 = lbl_8029DC6C;
    extra->unk24 = 5;
    SubVec(&delta, &extra->toEnd, &extra->from);
    CrossVec(&delta, &g_unitAxes[1], &dir);
    NormalizeVec3(&dir);
    BuildBasisFromDirection(&dir, &extra->basis);
    extra->toCopy.x = extra->to.x;
    extra->toCopy.y = extra->to.y;
    extra->toCopy.z = extra->to.z;
    source->rot[0] = dir;
    source->rot[1] = g_unitAxes[1];
    CrossVec(&source->rot[1], &source->rot[0], &source->rot[2]);
    NormalizeVec3(&source->rot[2]);
    *(s32 *) &extra->zero.x = 0;
    *(s32 *) &extra->zero.y = 0;
    *(s32 *) &extra->zero.z = 0;
    return actor;
}
