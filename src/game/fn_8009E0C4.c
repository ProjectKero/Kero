#include <dolphin/types.h>
#include <string.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/MaybeGetConfigField0x30.h"
#include "game/fn_8009D334.h"
#include "game/fn_800BC10C.h"
#include "game/fn_800BC618.h"

extern s32 strcmp(const char *a, const char *b);
extern char kRibbitKingSaveMagic[0xB]; /* "RibbitKing\0" - see game/fn_8009E96C.c's own top comment for the
                                         * full identification of this save-record validation magic string. */

extern void fn_8009C40C(void *ctx, s32 code); /* no shared header exists project-wide for this one yet - see
                                                * game/fn_8009E2E8.c's own comment for the real 2-arg
                                                * signature confirmation. */
extern s32 fn_80099F2C(s32 a, s32 b, s32 c); /* no shared header exists project-wide for this one yet - same
                                               * "open/start something, cache the handle" helper
                                               * game/fn_8009E2E8.c/game/fn_8009E868.c already use. */
extern void fn_800AEE90(s32 a, s32 b); /* no shared header exists project-wide for this one yet - real role
                                         * not confirmed, called with a constant 0 and a per-record s32 field
                                         * (state+index*0x5B40+0x5F60) - same "(0, fieldVal)" shape as this
                                         * cluster's fn_800AEDDC (game/fn_8009E96C.c), just 2-arg instead of
                                         * 3-arg (no trailing pointer here). */

/**
 * @note Address: 0x8009E0C4
 * @note Size: 0x224
 *
 * Save-screen state (GAME_STATE_SAVE_SCREEN)'s own sub-state handler - real caller:
 * MaybeUpdateSaveScreenState (game/MaybeUpdateSaveScreenState.c), entry 9 of its own
 * 15-entry `g_saveScreenStateHandlers` function-pointer dispatch table (indexed by
 * `state->unk0`, called `(state, pad, dt)` - `pad`/`dt` unused here, kept for
 * signature consistency with sibling entries per
 * kero_dispatch_table_signature_consistency). Unlike its siblings,
 * `state->unk2` here is a genuine 4-value sub-phase index (0-3), not just a
 * one-time-init boolean flag:
 *  - phase 0: scans up to `state->unk6B` records (stride 0x5B40) for one
 *    whose own `+0x5F64` string equals `kRibbitKingSaveMagic`
 *    ("RibbitKing\0", see game/fn_8009E96C.c's own top comment) - if none
 *    found, returns 1 immediately; on a match, opens/starts something via
 *    `fn_8009C40C(state, 3)`/`fn_80099F2C(0x1B3, 0x154, 1)` (the SAME
 *    "open" pair game/fn_8009E2E8.c/game/fn_8009E868.c already use, just
 *    different trailing constants), caches the handle into `state->unk14`,
 *    and advances to phase 1.
 *  - phase 1: polls `fn_8009D334(state, 0)` (same family as
 *    game/fn_8009ED88.c/game/fn_8009E03C.c/game/fn_8009E2E8.c/
 *    game/fn_8009E868.c); a result outside `[0,2)` sets the return value to
 *    1. If still unset, also polls `fn_800BC10C(state->unk14, &result)`: a
 *    nonzero poll result with a zero `result` advances `state->unk2` to the
 *    next phase, a nonzero `result` sets the return value to 0 and clears
 *    `state->unk71`. Closes the handle (same `+0x10/+0x20` bit-set +
 *    `fn_800BC618` + clear `+0x14` sequence as game/fn_8009E868.c) unless
 *    the return value is still unset AND the phase just advanced to 1
 *    (i.e. keeps the handle open only while transitioning phase 0->1 with
 *    nothing else to report yet).
 *  - phase 2: the SAME magic-string scan loop as phase 0 (a real retail
 *    code duplication, not a shared helper - see
 *    kero_branch_duplication_pattern memory) - not found sets the return
 *    value to 1; found calls `fn_800AEE90(0, *(record+0x5F60))` and
 *    advances `state->unk2` to the next phase.
 *  - phase 3: dispatches on `MaybeGetConfigField0x30()`'s result - -1
 *    leaves the return value unset, -5 sets it to 0xC (`state->unk72`=0xD),
 *    0 sets `state->unk72` to 0 and the return value to 1, anything else
 *    just sets the return value to 1.
 *  - any other `state->unk2` value (4+): no-op, returns -1 (unset).
 *
 * NonMatching: real logic 100% confirmed (every phase's own field write,
 * call, and return value cross-checked instruction-for-instruction against
 * ground-truth disasm). m2c's raw guess had the usual "illegal type"
 * pointer-arithmetic compile failure on both magic-string scan loops (fixed
 * with a `(u8 *)` cast, same as game/fn_8009E96C.c) plus one real bug:
 * `fn_8009D334`'s leading `state` argument was dropped again (r3 is never
 * reloaded between function entry and that specific `bl`, so it's still
 * live - same bug class game/fn_8009E2E8.c's own comment documents).
 * Remaining 3/137 real word diffs are the exact same confirmed
 * `add+lwz` vs `addi+lwzx` register/instruction-selection tie
 * game/fn_8009E96C.c's own top comment already documents for the matched-
 * record `+0x5F60` field read (phase 2's own `fn_800AEE90` call site here) -
 * not chased further.
 */
s32 fn_8009E0C4(void *state, PadSlot *pad, f32 dt) {
    s32 result;
    s32 pollResult;
    s32 pollResult2;
    s32 index;
    u8 *entry;

    result = -1;

    switch (*(u8 *) ((u8 *) state + 2)) {
    case 0: {
        entry = (u8 *) state;
        index = 0;
        while (index < *(u8 *) ((u8 *) state + 0x6B)) {
            if (strcmp((char *) (entry + 0x5F64), kRibbitKingSaveMagic) == 0) {
                break;
            }
            entry += 0x5B40;
            index += 1;
        }

        if (index >= *(u8 *) ((u8 *) state + 0x6B)) {
            return 1;
        }

        fn_8009C40C(state, 3);
        *(s32 *) ((u8 *) state + 0x14) = fn_80099F2C(0x1B3, 0x154, 1);
        *(u8 *) ((u8 *) state + 2) = 1;
        break;
    }

    case 1:
        pollResult = fn_8009D334(state, 0);
        if (pollResult >= 2 || pollResult < 0) {
            result = 1;
        }

        if (result == -1 && fn_800BC10C(*(void **) ((u8 *) state + 0x14), &pollResult2) != 0) {
            if (pollResult2 == 0) {
                *(u8 *) ((u8 *) state + 2) += 1;
            } else {
                result = 0;
                *(s8 *) ((u8 *) state + 0x71) = 0;
            }
        }

        if (result != -1 || *(u8 *) ((u8 *) state + 2) != 1) {
            void *rec = *(void **) ((u8 *) state + 0x10);
            *(u16 *) ((u8 *) rec + 0x20) |= 4;
            fn_800BC618(*(void **) ((u8 *) state + 0x14));
            *(s32 *) ((u8 *) state + 0x14) = 0;
        }
        break;

    case 2: {
        entry = (u8 *) state;
        index = 0;
        while (index < *(u8 *) ((u8 *) state + 0x6B)) {
            if (strcmp((char *) (entry + 0x5F64), kRibbitKingSaveMagic) == 0) {
                break;
            }
            entry += 0x5B40;
            index += 1;
        }

        if (index >= *(u8 *) ((u8 *) state + 0x6B)) {
            result = 1;
        } else {
            fn_800AEE90(0, *(s32 *) ((u8 *) state + index * 0x5B40 + 0x5F60));
            *(u8 *) ((u8 *) state + 2) += 1;
        }
        break;
    }

    case 3:
        switch (MaybeGetConfigField0x30()) {
        case -1:
            break;

        case 0:
            *(s16 *) ((u8 *) state + 0x72) = 0;
            /* fallthrough */
        default:
            result = 1;
            break;

        case -5:
            result = 0xC;
            *(s16 *) ((u8 *) state + 0x72) = 0xD;
            break;
        }
        break;

    default:
        break;
    }

    return result;
}
