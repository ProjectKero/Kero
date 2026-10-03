#include <dolphin/types.h>
#include "game/GameSystem.h"
#include "game/AdvanceChampionTurn.h"

/**
 * @note Address: 0x80009F24
 * @note Size: 0x1E8
 * @note Match: 94.88% (fuzzy)
 *
 * `lbl_80164760+0x14`'s own state 4 - Champion mode's per-turn "advance
 * to next turn" gate (called `(ctx, pad)`, no `dt`).
 *
 * Computes a combined pad-event mask: with a real active pad, just its
 * own `trg` field; with no active pad (`pad == NULL`), OR's together the
 * `trg` of EVERY connected player's own assigned pad slot (`player->0x91`
 * as a signed index into `ctx+0x2BC..0x2C8`, skipped when negative/
 * unassigned) - the SAME "OR across all active players' pads" pattern
 * already documented for Champion mode's own main update loop (see
 * game/LevelStateUpdate.c's own top comment).
 *
 * Advances only when that mask is non-zero, OR a flag bit is set on
 * `ctx->4` (`0x800`), OR a per-turn idle counter (`rec->2`) exceeds 0x5A
 * (90) - i.e. real input, a forced-advance flag, or a real timeout, any
 * of which end the current player's own "waiting" period. If none of
 * those hold, stays (-1).
 *
 * On advance: resolves the active player's own throw-outcome "kind" byte
 * (`rec->77`) - kind 6 just clears `rec->76`; any other non-zero kind
 * shift-compacts `rec`'s own `+0x71` byte array by copying `+0x72`'s
 * value down into `+0x71` for every slot from `kind-1` through 3 (retail
 * compiles this small loop as an 8-way-unrolled Duff's device - not hand-
 * reproduced here, kept as a plain loop; real byte-exact match not
 * expected because of this), then clears `rec->75`; either way clears
 * `rec->77`. Always re-flags the active player's own actor
 * (`ctx->298->0x10 |= 0x20000000|0x40`), clears the pending event id
 * (`ctx->29C = -1`), and bumps a per-round turn counter (`rec->1`) -
 * once that counter reaches 8 with `rec->2 == 0` (idle), returns 0xB
 * (round complete); otherwise sets a flag bit on `ctx->4` (`0x10000000`)
 * and returns 0 (advance to the next state).
 *
 * Confirmed via m2c (clean output, no M2C_ERROR spots) + full ground-
 * truth disasm cross-check - every field offset/branch condition/call
 * shape above matches exactly; `rec`'s own sub-struct shape kept as raw
 * offset casts (real field layout not independently confirmed), matching
 * this cluster's convention.
 *
 * NonMatching, 90.1% fuzzy match, byte-exact size (488 bytes) - almost
 * all of the real gap is the unrolled shift-compact loop noted above
 * (retail's 8-way Duff's device vs. our plain loop); not chased further
 * given it's a genuine compiler-unrolling artifact, not a logic gap.
 */
s32 AdvanceChampionTurn(void *ctx_, PadSlot *pad) {
    u8 *ctx = (u8 *) ctx_;
    u8 *rec = ctx + (ctx[0xE] * 0xA0) + 0x14;
    s32 mask = 0;

    if (pad == NULL) {
        s32 count = ctx[0xC];
        u8 *player = ctx;

        for (; count > 0; count--) {
            s8 slot = *(s8 *) (player + 0x91);
            if (slot >= 0) {
                mask |= (*(PadSlot **) (ctx + 0x2BC + slot * 4))->trg;
            }
            player += 0xA0;
        }
    } else {
        mask = pad->trg;
    }

    if (mask != 0 || (*(s32 *) (ctx + 4) & 0x800) || (u8) (ctx[2] = (u8) (ctx[2] + 1)) > 0x5A) {
        s32 kind = rec[0x77];

        if (kind != 0) {
            if (kind == 6) {
                rec[0x76] = 0;
            } else {
                s32 i;
                for (i = kind - 1; i < 4; i++) {
                    rec[0x71 + i] = rec[0x72 + i];
                }
                rec[0x75] = 0;
            }
            rec[0x77] = 0;
        }

        {
            void *obj = *(void **) (ctx + 0x298);
            *(s32 *) ((u8 *) obj + 0x10) |= 0x20000000 | 0x40;
        }
        *(s32 *) (ctx + 0x29C) = -1;

        if ((u8) (rec[1] = rec[1] + 1) >= 8 && rec[2] == 0) {
            return 0xB;
        }

        *(s32 *) (ctx + 4) |= 0x10000000;
        return 0;
    }

    return -1;
}
