#include <dolphin/types.h>
#include "game/RunPerPlayerTypeDispatchLoop.h"

extern void (*lbl_802500C0[19])(void *, f32); /* real 19-entry function-pointer dispatch table - see game/RunTypeDispatchTableLoop.c's own extern comment. */

/**
 * @note Address: 0x800BDD28
 * @note Size: 0x7C
 * @note Match: 100% (fuzzy)
 *
 * Iterates `actorManager`'s own 4 player-slot widget sub-records
 * (`+0x70`, stride 0x3A0 - the same layout game/InitActorManager.c's
 * own top comment establishes), dispatching each one's own `+0x2F0`
 * "type" byte through the shared lbl_802500C0 table (same table game/
 * RunTypeDispatchTableLoop.c uses), passing the sub-record and a shared float from
 * `actorManager`'s own `+4` field (loaded once, reused for all 4 calls).
 */
void RunPerPlayerTypeDispatchLoop(s32 actorManager) {
    u8 *record = (u8 *) actorManager + 0x70;
    s32 i;

    for (i = 0; i < 4; i++) {
        u8 type = *(record + 0x2F0);

        lbl_802500C0[type](record, *(f32 *) ((u8 *) actorManager + 4));
        record += 0x3A0;
    }
}
