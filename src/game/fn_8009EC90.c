#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/MaybeGetConfigField0x30.h"

extern void fn_800AF118(s32 a, void *b); /* no shared header exists project-wide for this one yet - real
                                           * role not confirmed, always called with a constant 0 and a
                                           * pointer to state+0x2D49E0, same shape as the sibling call in
                                           * src/game/sweep/sweep_8009CDCC.c's own fn_8009CDCC (that file's
                                           * own comment notes the +0x2D49E0/+0x520/+0x4A0 offsets look
                                           * like per-entry indices into one large, still-undecoded shared
                                           * per-phase config blob). */

/**
 * @note Address: 0x8009EC90
 * @note Size: 0xF8
 *
 * Save-screen state (GAME_STATE_SAVE_SCREEN)'s own sub-state handler - real caller:
 * MaybeUpdateSaveScreenState (game/MaybeUpdateSaveScreenState.c), entry 5 of its own
 * 15-entry `g_saveScreenStateHandlers` function-pointer dispatch table (indexed by
 * `state->unk0`, called `(state, pad, dt)` - `pad`/`dt` unused here, kept for
 * signature consistency with sibling entries per
 * kero_dispatch_table_signature_consistency). One-time init (guarded by the
 * byte flag at `state->unk2`) calls `fn_800AF118(0, state+0x2D49E0)`, then
 * every tick dispatches on `MaybeGetConfigField0x30()`'s result to pick the
 * next sub-state (`state->unk72`, or `state->unk6C` for the 0 case) and a
 * return status code - the SAME shape as `src/game/sweep/sweep_8009CDCC.c`'s
 * own `fn_8009CDCC` (an unrelated entry of a different 13-entry table at
 * .data:0x8016F000), just with a different return-code table.
 *
 * Matching: TRUE 100% (0 real word diffs).
 */
s32 fn_8009EC90(void *state, PadSlot *pad, f32 dt) {
    s32 result;

    if (*(u8 *) ((u8 *) state + 2) == 0) {
        fn_800AF118(0, (u8 *) state + 0x2D49E0);
        *(u8 *) ((u8 *) state + 2) = 1;
    }

    result = MaybeGetConfigField0x30();
    switch (result) {
    case 0:
        *(s8 *) ((u8 *) state + 0x6C) = 1;
        return 6;

    case -13:
    case -6:
        *(s16 *) ((u8 *) state + 0x72) = 2;
        return 0xA;

    case -3:
        *(s16 *) ((u8 *) state + 0x72) = 1;
        return 0xC;

    case -2:
        *(s16 *) ((u8 *) state + 0x72) = 5;
        return 0xC;

    case -5:
    case -128:
        *(s16 *) ((u8 *) state + 0x72) = 4;
        return 0xC;

    default:
        return -1;
    }
}
