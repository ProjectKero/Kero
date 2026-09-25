#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "game/ComputeNormalizedXZDelta.h"
#include "game/CopyActorManagerSlotWidget.h"
#include "game/ActivateActorManagerWidget.h"
#include "game/SetupVec3AddPairedSingle.h"
#include "game/fn_8012CEC0.h"
#include "game/SetActorReactionKindAndSwitchAnim.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern s32 g_renderSlotHandleTable[]; /* the shared 640-entry render-slot-handle array, see game/LevelStateUpdate.c's own extern comment */
extern u8 lbl_80166450[];  /* shared identity-matrix-shaped constant, row[1] (+0xC) - see game/DrawChampionAimRibbon.c's own doc comment */

extern f32 kRoundDataField0x3CZero; /* 0.0f */
extern f32 lbl_8029E9F0;
extern f32 lbl_8029E9F4;
extern f32 lbl_8029E9F8;

/**
 * @note Address: 0x80094F40
 * @note Size: 0x254
 * @note Match: 74.39% (fuzzy)
 *
 * `lbl_8016E77C[6]` - Attract Mode's own dispatch-table slot 6, called as
 * `(ctx, pad, dt)` like every sibling entry (only `ctx`/`dt` actually
 * read - `pad` unused, matching this cluster's own dead-2nd-arg shape).
 *
 * Real structure - a small sub-state machine on `ctx->2`:
 *  - State 0 (first entry): sets 2 flag bits on `ctx->4`
 *    (`0x10000000`/`0x800`), grabs a fresh render slot
 *    (`ActivateActorManagerWidget(actorManager, 1)`) and, if a fixed shared target slot
 *    (`g_renderSlotHandleTable[6]`) is populated, releases the active player's own
 *    "held" child actors' render-state bits (`0x20000000`/`0x40` OR'd
 *    onto each non-NULL child at `rec->4`/`8`/`0xC`/`0x10`, same 4-child
 *    pattern this cluster's own claim/aim blocks already use elsewhere)
 *    and un-parents them (`SetActorReactionKindAndSwitchAnim(child, 0)`), computes a normalized
 *    direction from `rec->0x10+0x38` toward the shared target's own
 *    `+0x38` via `ComputeNormalizedXZDelta`, blends that into a new
 *    render object's own `+0/+4/+8/+0xC` fields via a real Gekko paired-
 *    single `ps_madds0` block (hand-transcribed from disasm, m2c can't
 *    decode it), bumps that object's own `+4` field by `lbl_8029E9F4`,
 *    positions it via `SetupVec3AddPairedSingle`, sets its `+0x2F0` state byte to 4,
 *    and links it via `fn_8012CEC0`. Always advances to state 2
 *    afterward (not state 1 - state 1 is reached some other way, not from
 *    this state-0 block), and seeds `ctx->778`/`ctx->77C` (a hole-count
 *    comparison picking 1 or 2, then a fixed reset value).
 *  - State 1: waits for the active player's own actor-link chain
 *    (`(ctx+player*0xA0)->0x24->0x74->0x7A`) to reach a specific value
 *    (8), then advances to state 2 and resets `ctx->778`/`77C`.
 *  - States 2/3 only: accumulates elapsed time into `ctx->77C`. State 4
 *    and anything else (confirmed via disasm - NOT a blanket
 *    switch-default the way m2c's own raw output rendered it, which
 *    would have wrongly applied this same accumulation to state 4 and
 *    beyond) does nothing.
 *
 * Always returns -1 (stay in this dispatch slot) - confirmed via disasm,
 * not an m2c guess.
 *
 * Confirmed via m2c + full ground-truth disasm cross-check: fixed the
 * switch-default logic bug above, `g_renderSlotHandleTable`'s real array-index
 * access (`[6]`, not a struct `+0x18` field - matches this project's
 * already-established 640-entry `s32[]` type for this same global), and
 * hand-transcribed the 1 real paired-single block m2c couldn't decode.
 * `rec`'s own sub-struct shape kept as raw offset casts (real field
 * layout not independently confirmed), matching this cluster's
 * convention.
 *
 * NonMatching, 135 real word diffs (588 bytes vs retail's real 596) -
 * tried un-caching `childC`/`childD` into raw re-dereferences (matching
 * this cluster's own recurring "retail re-reads from memory, don't cache
 * in a local" gotcha, see game/UpdateAttractModeDialogPhase.c's own doc comment) - this
 * broke the function's own `stmw r27` contiguous-register-range prologue
 * shape entirely (4 separate `stw`s instead) and regressed to 612 bytes,
 * reverted. A real, not-fully-chased register-allocation gap on a
 * function this size, not pursued further this pass.
 */
s32 fn_80094F40(void *ctx_, void *pad, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    void *actorManager = g_actorManager;
    u8 state = ctx[2];

    switch (state) {
    case 0: {
        void *obj;
        void *target;

        *(s32 *) (ctx + 4) |= 0x10000000 | 0x800;
        CopyActorManagerSlotWidget(actorManager, 1, 0);
        obj = ActivateActorManagerWidget(actorManager, 1);
        target = (void *) g_renderSlotHandleTable[6];

        if (target != NULL) {
            u8 *rec = ctx + (ctx[0xE] * 0xA0) + 0x14;
            void *childA = *(void **) (rec + 4);
            void *childB = *(void **) (rec + 0x14);
            void *childC = *(void **) (rec + 8);
            void *childD = *(void **) (rec + 0xC);
            f32 delta[4];

            *(s32 *) ((u8 *) childA + 0x10) |= 0x20000000 | 0x40;
            *(s32 *) ((u8 *) childB + 0x10) |= 0x20000000 | 0x40;
            if (childC != NULL) {
                *(s32 *) ((u8 *) childC + 0x10) |= 0x20000000 | 0x40;
            }
            if (childD != NULL) {
                *(s32 *) ((u8 *) childD + 0x10) |= 0x20000000 | 0x40;
            }

            SetActorReactionKindAndSwitchAnim((s32) childA, 0);
            if (childC != NULL) {
                SetActorReactionKindAndSwitchAnim((s32) childC, 0);
            }
            if (childD != NULL) {
                SetActorReactionKindAndSwitchAnim((s32) childD, 0);
            }

            ComputeNormalizedXZDelta(delta, *(u8 **) (rec + 0x10) + 0x38, (u8 *) target + 0x38);

            /* Real Gekko paired-single blend, hand-transcribed from
             * disasm (m2c cannot decode ps_madds0): blends the just-
             * computed normalized delta (`delta[0..3]`) by `lbl_8029E9F0`
             * against the target's own `+0x38`/`+0x40` float pairs into
             * `obj`'s own `+0/+4/+8/+0xC` fields. */
            {
                register f32 ps_a0, ps_a1, ps_b0, ps_b1, ps_k;
                register f32 *pDelta = delta;
                register f32 *pTarget38 = (f32 *) ((u8 *) target + 0x38);
                register f32 *pTarget40 = (f32 *) ((u8 *) target + 0x40);
                register f32 *pObj = (f32 *) obj;
                ps_k = lbl_8029E9F0;
#ifdef __MWERKS__ // clang-format off
                ASM {
                    psq_l      ps_a0, 0(pDelta), 0, 0
                    psq_l      ps_b0, 0(pTarget38), 0, 0
                    psq_l      ps_a1, 8(pDelta), 1, 0
                    psq_l      ps_b1, 0(pTarget40), 1, 0
                    ps_madds0  ps_a0, ps_a0, ps_k, ps_b0
                    ps_madds0  ps_a1, ps_a1, ps_k, ps_b1
                    psq_st     ps_a0, 0(pObj), 0, 0
                    psq_st     ps_a1, 8(pObj), 1, 0
                }
#endif // clang-format on
            }

            *(f32 *) ((u8 *) obj + 4) = *(f32 *) ((u8 *) obj + 4) + lbl_8029E9F4;
            SetupVec3AddPairedSingle(obj, target, kRoundDataField0x3CZero, lbl_8029E9F8, kRoundDataField0x3CZero);
            *(u8 *) ((u8 *) obj + 0x2F0) = 4;
            fn_8012CEC0(obj, obj, (u8 *) obj + 0x304, lbl_80166450 + 0xC);
        }

        ctx[2] = 2;
        ctx[0x778] = (ctx[0xF] >= ctx[0xC]) ? 1 : 2;
        *(f32 *) (ctx + 0x77C) = lbl_8029E9F8;
        break;
    }

    case 1: {
        u8 *player = ctx + (ctx[0xE] * 0xA0);
        void *sub = *(void **) (player + 0x24);
        void *sub2 = *(void **) ((u8 *) sub + 0x74);

        if (*(u8 *) ((u8 *) sub2 + 0x7A) == 8) {
            ctx[2] = (u8) (state + 1);
            ctx[0x778] = 1;
            *(f32 *) (ctx + 0x77C) = kRoundDataField0x3CZero;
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
