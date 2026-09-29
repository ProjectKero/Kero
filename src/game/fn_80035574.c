#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/AppendActorHistoryEntry.h"
#include "game/ReleaseActorPoolNode.h"
#include "game/SetActorExtraDataShortField0x28.h"
#include "game/fn_80035574.h"
#include "game/fn_80036E50.h"

extern const f32 lbl_8029D088; /* 0.0f */
extern const f32 lbl_8029D0A4; /* 1/6 */
extern const f32 lbl_8029D0A8; /* 1/3 */

/**
 * @note Address: 0x80035574
 * @note Size: 0xDC
 * @note Match: 100% (fuzzy)
 *
 * fn_80035498's twin for the other state (byte extraData+0x1C not 7): the
 * same hand-over with the history entries in the opposite order (ids from
 * +0x88, +0x8A and +0x8C with times 1/3, 1/6 and 0) and fn_80036E50 as the
 * callback.
 */
void fn_80035574(Actor *actor) {
    u8 *extra = (u8 *) actor->extraData;

    if (extra[0x1C] != 7) {
        u8 *otherExtra;
        Actor *other = *(Actor **) (extra + 0x84);
        Actor *first = *(Actor **) (extra + 0x80);

        otherExtra = (u8 *) other->extraData;

        extra[0x1C] = 0x15;
        first->flags &= ~0x40;
        actor->flags |= 0x40;
        fn_8002F588(other);
        AppendActorHistoryEntry(other, *(u16 *) (extra + 0x88), 3, lbl_8029D0A8);
        AppendActorHistoryEntry(other, *(u16 *) (extra + 0x8A), 3, lbl_8029D0A4);
        AppendActorHistoryEntry(other, *(u16 *) (extra + 0x8C), 3, lbl_8029D088);
        *(void **) (otherExtra + 0xC8) = fn_80036E50;
        *(Actor **) (otherExtra + 0xCC) = actor;
        SetActorExtraDataShortField0x28(other, 1);
    }
}
