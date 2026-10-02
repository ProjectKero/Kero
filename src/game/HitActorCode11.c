#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ActorType17ExtraData.h"
#include "game/CarryExtraData.h"
#include "game/GameState.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/MTRandom.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/FireActorMovementEvent.h"
#include "game/StartActorEvent.h"
#include "game/fn_8004EA90.h"
#include "game/HitActorCode11.h"

extern const f32 lbl_8029D5C4; /* the squared range */
extern const f32 lbl_8029D5C8; /* 0.0f */
extern const f32 lbl_8029D5CC;

/**
 * @note Address: 0x8004ED54
 * @note Size: 0x25C
 * @note Match: 99.8% (fuzzy)
 *
 * Hit handler of a subtype 0x11 `target`. Takes the mover in (a kind-14
 * carriable within range on the ground plane, level flags 0x820 clear):
 * puts it in animation 8, makes the level's player its rider, notes which
 * side of the target's first basis row the player stands on (flag 1 or 2
 * and a random swing amount from lbl_80263AF0, negated for the second side),
 * runs the target's trigger event, marks it taken (state 1), enables both
 * parts, remembers where the mover was and its basis, and plays a sound.
 * Returns whether it took the mover. `moverPos` is dead.
 *
 * NonMatching: register numbering only (f1/f3 in the range test, as in
 * HitActorCode37).
 */
s32 HitActorCode11(Actor *target, Actor *mover, void *moverPos) {
    ActorType17ExtraData *extra = (ActorType17ExtraData *) target->extraData;
    Vec axis;
    f32 dx;
    f32 dz;
    f32 side;

    if (g_levelData->flags & 0x820) {
        return 0;
    }
    if (((CarriedExtraData *) mover->extraData)->kind == 0xE) {
        dx = target->pos.x - mover->pos.x;
        dz = target->pos.z - mover->pos.z;
        if (dz * dz + dx * dx < lbl_8029D5C4) {
            FireActorMovementEvent(mover, 8);
            extra->rider = g_levelData->player;
            extra->unk24 = lbl_8029D5C8;
            axis.x = target->rot[0].x;
            axis.y = target->rot[0].y;
            axis.z = target->rot[0].z;
            side = -DotVec(&axis, &target->pos) + DotVec(&axis, &extra->rider->pos);
            if (side < lbl_8029D5C8) {
                extra->sideFlags |= 1;
                extra->swing = lbl_80263AF0.unk00[MTRandomSmall() & 3];
            } else {
                extra->sideFlags |= 2;
                extra->swing = -lbl_80263AF0.unk00[MTRandomSmall() & 3];
            }
            if (target->flags & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, target->unk18, target, 1);
            }
            extra->state = 1;
            *(u16 *) ((u8 *) extra->partA->extraData + 0x2E) &= ~1;
            *(u16 *) ((u8 *) extra->partB->extraData + 0x2E) &= ~1;
            extra->riderStart.x = mover->pos.x;
            extra->riderStart.y = mover->pos.y;
            extra->riderStart.z = mover->pos.z;
            if (target->flags & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, target->unk18, target, 1);
            }
            PlaySfxAtPositionB(0x109, &target->pos, lbl_8029D5CC);
            extra->riderRot[0] = mover->rot[0];
            extra->riderRot[1] = mover->rot[1];
            extra->riderRot[2] = mover->rot[2];
            return 1;
        }
    }
    return 0;
}
