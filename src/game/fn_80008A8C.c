#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "game/CopyActorManagerSlotWidget.h"
#include "game/fn_800ABF8C.h"
#include "game/MaybeSetUnlockFlag.h"


extern void *g_currentSaveSlot;
#include "game/LevelTransitionParams.h"
extern s32 g_renderSlotHandleTable[]; /* the shared 640-entry render-slot-handle array, see game/LevelStateUpdate.c's own extern comment */

extern f32 lbl_8029C8C8;
extern f32 lbl_8029C8D8;

/**
 * @note Address: 0x80008A8C
 * @note Size: 0x1D0
 * @note Match: 94.82%
 *
 * `lbl_80164760+0x14`'s own state 6 - Champion mode's OWN version of
 * game/fn_80094F40.c's own Attract Mode sibling (same overall shape:
 * state 0 releases the active player's own held-child render flags then
 * seeds `ctx->778`/`77C`; state 1 waits for the active actor's own link-
 * chain to reach a specific value; states 2/3 accumulate elapsed time;
 * state 4+ no-op). Called `(ctx, dt)` - no `pad`.
 *
 * The real Champion-mode-only addition: when the hole-count comparison
 * picks the "not yet at the last hole" path (`ctx->778 = 2`) AND the
 * current save slot's own mode byte (`g_levelTransitionParams[0] == 1`)
 * matches, bumps a per-save-slot counter (`g_currentSaveSlot->0xF6`,
 * capped at 10) and, once it reaches 10, fires a real unlock
 * (`MaybeSetUnlockFlag(3)`) - a genuine "do this N times" achievement
 * gate, real flag/threshold values confirmed via disasm.
 *
 * Confirmed via m2c (clean output, no M2C_ERROR spots) + full ground-
 * truth disasm cross-check - fixed the same switch-default logic bug
 * already documented in game/fn_80094F40.c's own top comment (m2c's raw
 * `default:` would wrongly apply the states-2/3 time-accumulation to
 * state 4+ too); `rec`'s own sub-struct shape kept as raw offset casts
 * (real field layout not independently confirmed), matching this
 * cluster's convention.
 *
 * NonMatching, 94.8% fuzzy match (our compile 460 bytes vs retail's real
 * 464) after fixing a real signed/unsigned compare (the `g_renderSlotHandleTable[6]`
 * non-NULL check needs a pointer/unsigned comparison, not `s32`'s own
 * default signed one) and un-caching `childC`/`childD` to match this
 * cluster's own recurring "retail re-reads from memory" gotcha (see
 * game/fn_80094F40.c's own doc comment for the same pattern). Remaining
 * gap is a pure `g_currentSaveSlot` register-role swap (r3 vs r4)
 * throughout the unlock-counter block - a register-allocation tie-break,
 * not chased further.
 */
s32 fn_80008A8C(void *ctx_, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    void *actorManager = g_actorManager;

    switch (ctx[2]) {
    case 0:
        *(s32 *) (ctx + 4) |= 0x10000000 | 0x800;
        CopyActorManagerSlotWidget(actorManager, 1, 0);
        fn_800ABF8C(actorManager, 1);

        if (*(void **) &g_renderSlotHandleTable[6] != NULL) {
            u8 *rec = ctx + (ctx[0xE] * 0xA0) + 0x14;
            void *childA = *(void **) (rec + 4);
            void *childB = *(void **) (rec + 0x14);

            *(s32 *) ((u8 *) childA + 0x10) |= 0x20000000 | 0x40;
            *(s32 *) ((u8 *) childB + 0x10) |= 0x20000000 | 0x40;
            if (*(void **) (rec + 8) != NULL) {
                *(s32 *) (*(u8 **) (rec + 8) + 0x10) |= 0x20000000 | 0x40;
            }
            if (*(void **) (rec + 0xC) != NULL) {
                *(s32 *) (*(u8 **) (rec + 0xC) + 0x10) |= 0x20000000 | 0x40;
            }
        }

        ctx[2] = 2;
        if (ctx[0xF] >= ctx[0xC]) {
            ctx[0x778] = 1;
        } else {
            ctx[0x778] = 2;

            if (g_levelTransitionParams.exitReason == 1) {
                if (*(u16 *) ((u8 *) g_currentSaveSlot + 0xF6) < 0xA) {
                    *(u16 *) ((u8 *) g_currentSaveSlot + 0xF6) =
                        (u16) (*(u16 *) ((u8 *) g_currentSaveSlot + 0xF6) + 1);
                    if (*(u16 *) ((u8 *) g_currentSaveSlot + 0xF6) >= 0xA) {
                        MaybeSetUnlockFlag(3);
                    }
                }
            }
        }
        *(f32 *) (ctx + 0x77C) = lbl_8029C8C8;
        break;

    case 1: {
        u8 *player = ctx + (ctx[0xE] * 0xA0);
        void *sub = *(void **) (player + 0x24);
        void *sub2 = *(void **) ((u8 *) sub + 0x74);

        if (*(u8 *) ((u8 *) sub2 + 0x7A) == 8) {
            ctx[2] = (u8) (ctx[2] + 1);
            ctx[0x778] = 1;
            *(f32 *) (ctx + 0x77C) = lbl_8029C8D8;
        }
        break;
    }

    case 2:
    case 3:
        *(f32 *) (ctx + 0x77C) = *(f32 *) (ctx + 0x77C) + dt;
        break;
    }

    return -1;
}
