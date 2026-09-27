#include <dolphin/types.h>
#include "game/RunTypeDispatchTableLoop.h"

extern void (*lbl_802500C0[19])(void *, f32); /* real 19-entry function-pointer dispatch table, confirmed via game/sweep_data/sweep_data_8024B138.c's own top comment (found via this exact function's disasm before this function itself was landed) - same table game/RunPerPlayerTypeDispatchLoop.c's own dispatch loop uses. Callee signature's own 2nd (float) argument is inferred from this caller always loading `lbl_8029EE64` into f1 right before every call - not independently confirmed against any landed callee body yet. */
extern const f32 lbl_8029EE64; /* real backing storage - a shared sdata2 constant reloaded fresh each loop iteration below, unconfirmed real meaning. */

/**
 * @note Address: 0x800BDCAC
 * @note Size: 0x7C
 * @note Match: 100% (fuzzy)
 *
 * Calls `ctx`'s own `+0x2F0` "type"-byte-selected handler (from the
 * shared 19-entry lbl_802500C0 dispatch table) `a` times in a row,
 * passing `ctx` and the shared `lbl_8029EE64` constant each time (not
 * the incoming `c` argument, which - like `b` - is never read). Sole
 * callers game/SetupLevelStateTurn.c/game/SetupBallisticPowerTurnState.c both pass `a=0x3C`.
 */
void RunTypeDispatchTableLoop(void *ctx, s32 a, void *b, f32 c) {
    s32 i;

    for (i = 0; i < a; i++) {
        u8 type = *((u8 *) ctx + 0x2F0);

        lbl_802500C0[type]((u8 *) ctx, lbl_8029EE64);
    }
}
