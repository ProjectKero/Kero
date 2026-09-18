#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "game/fn_80139C24.h"
#include "game/UpdateSlotModeIntegrator.h"

extern void *g_levelData;
extern f32 lbl_8029C9AC; /* upper clamp bound (also the "reached target" sentinel) */
extern f32 lbl_8029C9BC;
extern f32 lbl_8029C9D8; /* fixed rate for states 1/2 and the +0x18 timer */
extern f32 lbl_8029CA20; /* lower clamp bound / +0x18 timer reset value */
extern f32 lbl_8029CA5C; /* state-3 rate scale, also an fn_80139C24 arg */
extern f32 lbl_8029CA70; /* state-3 "pendingId==8" rate scale */

/**
 * @note Address: 0x8000FF20
 * @note Size: 0x210
 * @note Match: 86.78% (fuzzy)
 *
 * Called once per frame from `UpdateLevelState` as `UpdateSlotModeIntegrator(ctx +
 * 0x460, lbl_8029C9A0)` (a fixed per-frame delta-time constant). Runs a
 * small state machine on `ctx`'s own `+0x1D` byte:
 *
 * - state 3: integrates `ctx`'s own `+0x8` value by a per-frame `rate`
 *   read from `ctx`'s own `+0xC` field, scaled up via `fn_80139C24` when
 *   `g_levelData`'s pending-event-id (`+0x29C`, or -1 if its own `+4`
 *   word has bit `0x08000000` set - same expression already established
 *   in game/ActorEventHandlerCluster_80027300.c) is `4` or its `+4` word
 *   has bit `0x00200000` set, or scaled down by a fixed constant when
 *   the pending-event-id is `8`. Integrates upward (clamped to
 *   `lbl_8029C9AC`, resetting `+0x1C`'s direction flag to 0) when
 *   `ctx`'s own `+0x1C` byte is nonzero, else downward (clamped to
 *   `lbl_8029CA20`, setting the flag to 1).
 * - state 1: integrates `ctx`'s own `+0x14` value upward by a fixed
 *   `lbl_8029C9D8 * dt` rate, clamped to `lbl_8029C9AC` (resetting
 *   `+0x1D` to 0, i.e. back to the no-op state).
 * - state 2: same as state 1 but downward, clamped to `lbl_8029CA20`.
 * - states 0/4 (and any other value): no-op.
 *
 * Independently of the above, integrates `ctx`'s own `+0x18` timer
 * upward by `lbl_8029C9D8 * (lbl_8029C9D8 * dt)` while it's still below
 * `lbl_8029C9AC`, clamping at that bound. Finally, whenever the active
 * player index changes (`ctx`'s own `+0x1E` mirror vs a fresh read of
 * `g_levelData`'s own `+0xE` field), saves the old index to `+0x1F`,
 * updates the `+0x1E` mirror, and resets the `+0x18` timer to
 * `lbl_8029CA20` - i.e. a per-player animation timer that restarts on
 * player switch.
 *
 * Every `fcmpo`+`cror(eq,gt,eq)`/`cror(eq,lt,eq)` clamp compare in
 * retail (which m2c can't decode, emitting `M2C_ERROR`) is a plain
 * `>=`/`<=` float comparison - confirmed via ground-truth disasm, not a
 * guess.
 */
void UpdateSlotModeIntegrator(void *ctx, f32 dt) {
    u8 *c = (u8 *) ctx;
    u8 state = c[0x1D];

    switch (state) {
    case 3: {
        f32 rate = *(f32 *) (c + 0xC);
        u32 flags = *(u32 *) ((u8 *) g_levelData + 4);
        s32 pendingId = (flags & 0x08000000) ? -1 : *(s32 *) ((u8 *) g_levelData + 0x29C);

        if (pendingId == 4 || (flags & 0x00200000)) {
            rate = (lbl_8029CA5C * rate)
                + (rate * fn_80139C24(g_actorManager, g_actorManager->field0x00, lbl_8029CA20, lbl_8029CA5C, lbl_8029C9BC));
        } else if (pendingId == 8) {
            rate *= lbl_8029CA70;
        }

        if ((s8) c[0x1C] != 0) {
            *(f32 *) (c + 8) += rate;
            if (*(f32 *) (c + 8) >= lbl_8029C9AC) {
                *(f32 *) (c + 8) = lbl_8029C9AC;
                c[0x1C] = 0;
            }
        } else {
            *(f32 *) (c + 8) -= rate;
            if (*(f32 *) (c + 8) <= lbl_8029CA20) {
                *(f32 *) (c + 8) = lbl_8029CA20;
                c[0x1C] = 1;
            }
        }
        break;
    }
    case 1:
        *(f32 *) (c + 0x14) += lbl_8029C9D8 * dt;
        if (*(f32 *) (c + 0x14) >= lbl_8029C9AC) {
            *(f32 *) (c + 0x14) = lbl_8029C9AC;
            c[0x1D] = 0;
        }
        break;
    case 2:
        *(f32 *) (c + 0x14) -= lbl_8029C9D8 * dt;
        if (*(f32 *) (c + 0x14) <= lbl_8029CA20) {
            *(f32 *) (c + 0x14) = lbl_8029CA20;
            c[0x1D] = 0;
        }
        break;
    case 4:
    case 0:
    default:
        break;
    }

    if (*(f32 *) (c + 0x18) < lbl_8029C9AC) {
        *(f32 *) (c + 0x18) = lbl_8029C9D8 * (lbl_8029C9D8 * dt) + *(f32 *) (c + 0x18);
        if (*(f32 *) (c + 0x18) >= lbl_8029C9AC) {
            *(f32 *) (c + 0x18) = lbl_8029C9AC;
        }
    }

    if (c[0x1E] != ((u8 *) g_levelData)[0xE]) {
        c[0x1F] = c[0x1E];
        c[0x1E] = ((u8 *) g_levelData)[0xE];
        *(f32 *) (c + 0x18) = lbl_8029CA20;
    }
}
