#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/AppendActorHistoryEntry.h"
#include "game/ReleaseActorPoolNode.h"
#include "game/SetActorExtraDataShortField0x28.h"
#include "game/fn_80035498.h"
#include "game/fn_80036DFC.h"

extern const f32 lbl_8029D088; /* 0.0f */
extern const f32 lbl_8029D0A4; /* 1/6 */
extern const f32 lbl_8029D0A8; /* 1/3 */

/**
 * @note Address: 0x80035498
 * @note Size: 0xDC
 * @note Match: 100% (fuzzy)
 *
 * When the actor's state byte (extraData+0x1C) is not 0: sets it to 0x15,
 * drops the 0x40 flag of the actor at +0x80 and sets it on this one,
 * releases the actor at +0x84, gives that actor three history entries (ids
 * from +0x8C, +0x8A and +0x88 with kind 3 and times 1/6, 1/3 and 0),
 * installs fn_80036DFC as its callback with this actor as its owner
 * (extraData+0xC8/+0xCC) and sets its short field 0x28 to 1. Real struct
 * names past the offsets used here are unconfirmed - kept as raw offset
 * casts.
 */
void fn_80035498(Actor *actor) {
    u8 *extra = (u8 *) actor->extraData;

    if (extra[0x1C] != 0) {
        u8 *otherExtra;
        Actor *other = *(Actor **) (extra + 0x84);
        Actor *first = *(Actor **) (extra + 0x80);

        otherExtra = (u8 *) other->extraData;

        extra[0x1C] = 0x15;
        first->flags &= ~0x40;
        actor->flags |= 0x40;
        fn_8002F588(other);
        AppendActorHistoryEntry(other, *(u16 *) (extra + 0x8C), 3, lbl_8029D0A4);
        AppendActorHistoryEntry(other, *(u16 *) (extra + 0x8A), 3, lbl_8029D0A8);
        AppendActorHistoryEntry(other, *(u16 *) (extra + 0x88), 3, lbl_8029D088);
        *(void **) (otherExtra + 0xC8) = fn_80036DFC;
        *(Actor **) (otherExtra + 0xCC) = actor;
        SetActorExtraDataShortField0x28(other, 1);
    }
}
