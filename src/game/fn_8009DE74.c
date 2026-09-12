#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/fn_8009D334.h"
#include "game/fn_800BC10C.h"
#include "game/fn_800BC618.h"
#include "game/MaybeShowSaveScreenMessage.h"
extern s32 fn_80099F2C(s32 a, s32 b, s32 c); /* no shared header exists project-wide for this one yet - same
                                               * call shape as game/fn_8009E2E8.c/game/fn_8009E868.c's own
                                               * fn_80099F2C(0x1B3, 0x154, ...) "open" call. */

/**
 * @note Address: 0x8009DE74
 * @note Size: 0x104
 * @note Match: 100%
 *
 * Save-screen state (GAME_STATE_SAVE_SCREEN)'s own sub-state handler -
 * real caller: MaybeUpdateSaveScreenState (game/MaybeUpdateSaveScreenState.c),
 * entry 14 of its own 15-entry `g_saveScreenStateHandlers`
 * function-pointer dispatch table (indexed by `state->unk0`, called
 * `(state, pad, dt)` - `pad`/`dt` unused here). One-time init calling
 * `MaybeShowSaveScreenMessage(state, 0xF)` / `fn_80099F2C(0x1B3, 0x154, 0)`,
 * then polls `fn_8009D334(state, 0)` (case 3 additionally sets +0x72),
 * then `fn_800BC10C` (translating its poll result to 0xB/0/-1), and on
 * completion sets bit 4 of `state->0x10`'s own +0x20 field and closes
 * via `fn_800BC618`.
 */
s32 fn_8009DE74(void *state, PadSlot *pad, f32 dt) {
    s32 result;
    s32 pollResult;

    result = -1;

    if (*(u8 *) ((u8 *) state + 2) == 0) {
        MaybeShowSaveScreenMessage(state, 0xF);
        *(s32 *) ((u8 *) state + 0x14) = fn_80099F2C(0x1B3, 0x154, 0);
        *(u8 *) ((u8 *) state + 2) = 1;
    }

    switch (fn_8009D334(state, 0)) {
    case 0:
    case 1:
        break;

    case 3:
        *(s16 *) ((u8 *) state + 0x72) = 1;
        /* fallthrough */
    default:
        result = 1;
        break;
    }

    if (result == -1 && fn_800BC10C(*(void **) ((u8 *) state + 0x14), &pollResult) != 0) {
        if (pollResult == 0) {
            result = 0xB;
        } else {
            result = 0;
            *(s8 *) ((u8 *) state + 0x71) = 0;
        }
    }

    if (result != -1) {
        void *rec = *(void **) ((u8 *) state + 0x10);
        *(u16 *) ((u8 *) rec + 0x20) |= 4;
        fn_800BC618(*(void **) ((u8 *) state + 0x14));
        *(s32 *) ((u8 *) state + 0x14) = 0;
    }

    return result;
}
