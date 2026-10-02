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
 * that is below the gadget's height (lbl_8029E848 under it) or farther than
 * lbl_8029E84C away makes the gadget forget its timer and drop flag 0x100.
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
    if (mover->pos.y < target->pos.y - lbl_8029E848 || (SubVec(&delta, &target->pos, &mover->pos), ComputeDistance3D(&delta.x)) > lbl_8029E84C) {
        target->flags &= ~0x100;
        extra->unk24 = lbl_8029E850;
        return 0;
    }
    if (moverExtra->pose == 0xE || moverExtra->pose == 0xF || moverExtra->pose == 6 || IsInAirbornePose(mover)) {
        SubVec(&extra->offset, &mover->pos, &target->pos);
        extra->timer = lbl_8029E850;
        extra->state = 1;
        extra->gadgetBasis[0] = target->rot[0];
        extra->gadgetBasis[1] = target->rot[1];
        extra->gadgetBasis[2] = target->rot[2];
        SetActorStateAndForward(mover, 0, 1);
        extra->held = mover;
        mover->pos.y = target->pos.y;
        mover->rot[2].y = lbl_8029E850;
        NormalizeVec3(&mover->rot[2]);
        mover->rot[1] = g_unitAxes[1];
        CrossVec(&mover->rot[1], &mover->rot[2], &mover->rot[0]);
        NormalizeVec3(&mover->rot[0]);
        extra->heldBasis[0] = mover->rot[0];
        extra->heldBasis[1] = mover->rot[1];
        extra->heldBasis[2] = mover->rot[2];
        SubVec(&extra->offset, &mover->pos, &target->pos);
        if (target->flags & 0x800000) {
            StartActorEvent((s32) g_scene->eventRecords, target->unk18, target, 0);
        }
        return 1;
    }
    return 0;
}
