#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/Actor.h"
#include "game/CarryExtraData.h"
#include "game/GameState.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/Scene.h"
#include "game/FireActorMovementEvent.h"
#include "game/StartActorEvent.h"
#include "game/HitActorCode37.h"

extern const f32 lbl_8029E618; /* the height band around the target */

/**
 * @note Address: 0x80087B0C
 * @note Size: 0x174
 * @note Match: 99.78% (fuzzy)
 *
 * Variant of TryPickUpItem for a `mover` of kind 6: `target` picks it up when
 * the level allows (flags 0x820 clear), it is not already carrying, `mover`
 * allows it and is within pickup range of the carrier's own target both on
 * the ground plane and in height. Runs the carrier's trigger event when it has
 * one, switches `mover` to animation 8, remembers it and plays the pickup
 * sound (a different one on courses 24-27). Returns whether it picked it up.
 * The third argument is dead.
 *
 * NonMatching: register numbering only (f1/f3 in the range test, as in
 * TryPickUpItem).
 */
BOOL HitActorCode37(Actor *target, Actor *mover, void *moverPos) {
    CarriedExtraData *moverExtra = (CarriedExtraData *) mover->extraData;
    CarrierExtraData *carrierExtra;
    Actor *anchor;
    f32 dx;
    f32 dz;
    f32 anchorY;
    f32 moverY;
    s32 course;

    if (moverExtra->flags & 0x80) {
        return FALSE;
    }
    if (g_levelData->flags & 0x820) {
        return FALSE;
    }
    if (moverExtra->kind == 6) {
        carrierExtra = (CarrierExtraData *) target->extraData;
        anchor = carrierExtra->target;
        dx = mover->pos.x - anchor->pos.x;
        dz = mover->pos.z - anchor->pos.z;
        if (dz * dz + dx * dx <= lbl_8029E610) {
            anchorY = anchor->pos.y;
            moverY = mover->pos.y;
            if (anchorY - lbl_8029E618 < moverY && moverY < lbl_8029E618 + anchorY && carrierExtra->holding == 0) {
                if (target->flags & 0x800000) {
                    StartActorEvent((s32) g_scene->eventRecords, target->unk18, target, 1);
                }
                FireActorMovementEvent(mover, 8);
                carrierExtra->carried = mover;
                carrierExtra->holding = 1;
                course = *(u8 *) ((u8 *) g_levelData + 0x85F0);
                if (course == 0x18 || (u32) (course - 0x19) <= 1 || course == 0x1B) {
                    PlaySfxAtPositionB(0xDF, &target->pos, lbl_8029E614);
                } else {
                    PlaySfxAtPositionB(0x110, &target->pos, lbl_8029E614);
                }
                return TRUE;
            }
        }
    }
    return FALSE;
}
