#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "game/CopyActorManagerSlotWidget.h"
#include "game/ActivateActorManagerWidget.h"
#include "game/MaybeSetUnlockFlag.h"


extern void *g_currentSaveSlot;
#include "game/LevelTransitionParams.h"
extern s32 g_renderSlotHandleTable[]; /* the shared 640-entry render-slot-handle array, see game/LevelStateUpdate.c's own extern comment */

extern f32 lbl_8029C8C8;
extern f32 lbl_8029C8D8;


/**
 * @note Address: 0x80008A8C
 * @note Size: 0x1D0
 * @note Match: 100% (fuzzy)
 *
 * `lbl_80164760+0x14`'s own state 6 - Champion mode's OWN version of
 * game/fn_80094F40.c's own Attract Mode sibling (same overall shape: state 0
 * releases the active player's own held-child render flags then seeds
 * `ctx->778`/`77C`; state 1 waits for the active actor's own link- chain to
 * reach a specific value; states 2/3 accumulate elapsed time; state 4+
 * no-op). Called `(ctx, dt)` - no `pad`.
 *
 * The real Champion-mode-only addition: when the hole-count comparison picks
 * the "not yet at the last hole" path (`ctx->778 = 2`) AND the current save
 * slot's own mode byte (`g_levelTransitionParams[0] == 1`) matches, bumps a
 * per-save-slot counter (`g_currentSaveSlot->0xF6`, capped at 10) and, once
 * it reaches 10, fires a real unlock (`MaybeSetUnlockFlag(3)`) - a genuine
 * "do this N times" achievement gate.
 *
 * `rec`'s own sub-struct shape (case 0) and `player`'s own sub-struct shape
 * (case 1) are kept as raw offset casts - real field layout not independently
 * confirmed, matching this cluster's convention.
 *
 * The `playerBase = ctx; playerBase = playerBase + (...)` split (instead of a
 * single-statement `u8 *player = ctx + (...)`) is an artificial
 * register-allocator perturbation with no confirmed basis in retail's real
 * source - found, it forces MWCC to materialize the pointer with a real `add`
 * instead of folding the `+0x24` field offset into an indexed `lwzx` load,
 * matching retail's instruction shape exactly.
 */
s32 fn_80008A8C(void *ctx_, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    void *actorManager = g_actorManager;
    u8 *playerBase;

    switch (ctx[2]) {
    case 0:
        *(s32 *) (ctx + 4) |= 0x10000000 | 0x800;
        CopyActorManagerSlotWidget(actorManager, 1, 0);
        ActivateActorManagerWidget(actorManager, 1);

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
                void *save = g_currentSaveSlot;
                if (*(u16 *) ((u8 *) save + 0xF6) < 0xA) {
                    *(u16 *) ((u8 *) save + 0xF6) =
                        (u16) (*(u16 *) ((u8 *) save + 0xF6) + 1);
                    if (*(u16 *) ((u8 *) g_currentSaveSlot + 0xF6) >= 0xA) {
                        MaybeSetUnlockFlag(3);
                    }
                }
            }
        }
        *(f32 *) (ctx + 0x77C) = lbl_8029C8C8;
        break;

    case 1:
        playerBase = ctx;
        playerBase = playerBase + (ctx[0xE] * 0xA0);
        {
            u8 *player = playerBase;
            void *sub = *(void **) (player + 0x24);
            void *sub2 = *(void **) ((u8 *) sub + 0x74);

            if (*(u8 *) ((u8 *) sub2 + 0x7A) == 8) {
                f32 tmp;
                ctx[2] = (u8) (ctx[2] + 1);
                tmp = lbl_8029C8D8;
                ctx[0x778] = 1;
                *(f32 *) (ctx + 0x77C) = tmp;
            }
        }
        break;

    case 2:
    case 3:
        *(f32 *) (ctx + 0x77C) = *(f32 *) (ctx + 0x77C) + dt;
        break;

    case 4:
        break;
    }

    return -1;
}
