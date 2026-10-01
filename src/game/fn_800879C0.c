#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/CarryExtraData.h"
#include "game/GameState.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/Scene.h"
#include "game/fn_800224DC.h"
#include "game/fn_80134D70.h"
#include "game/fn_800879C0.h"

extern const f32 lbl_8029E610; /* the squared pickup range */
extern const f32 lbl_8029E614;

/**
 * @note Address: 0x800879C0
 * @note Size: 0x14C
 * @note Match: 99.64% (fuzzy)
 *
 * Has `carrier` pick `item` up when it is not already holding something,
 * `item` allows it, and `item` is within pickup range of the carrier's
 * target (measured on the ground plane). Runs the carrier's trigger
 * event when it has one, switches `item` to animation 8, links the two
 * and plays the pickup sound (a different one on courses 24-27).
 * Returns whether it picked the item up.
 *
 * NonMatching: register numbering only (f1/f3 in the range test).
 */
BOOL fn_800879C0(Actor *carrier, Actor *item) {
    CarrierExtraData *carrierExtra;
    CarriedExtraData *itemExtra;
    Actor *target;
    f32 dz;
    f32 dx;
    s32 course;

    if (carrier == NULL || item == NULL) {
        return FALSE;
    }
    itemExtra = (CarriedExtraData *) item->extraData;
    if (itemExtra->flags & 0x80) {
        return FALSE;
    }
    carrierExtra = (CarrierExtraData *) carrier->extraData;
    if (carrierExtra->holding == 0) {
        target = carrierExtra->target;
        dx = item->pos.x - target->pos.x;
        dz = item->pos.z - target->pos.z;
        if (dz * dz + dx * dx <= lbl_8029E610) {
            if (carrier->flags & 0x800000) {
                fn_80134D70((s32) g_scene->eventRecords, carrier->unk18, carrier, 1);
            }
            fn_800224DC(item, 8);
            itemExtra->carrier = carrier;
            carrierExtra->carried = item;
            carrierExtra->holding = 1;
            course = *(u8 *) ((u8 *) g_levelData + 0x85F0);
            if (course == 0x18 || (u32) (course - 0x19) <= 1 || course == 0x1B) {
                PlaySfxAtPositionB(0xDF, &carrier->pos, lbl_8029E614);
            } else {
                PlaySfxAtPositionB(0x110, &carrier->pos, lbl_8029E614);
            }
            return TRUE;
        }
    }
    return FALSE;
}
