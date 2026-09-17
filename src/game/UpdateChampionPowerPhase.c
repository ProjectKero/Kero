#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "game/GameSystem.h"
#include "game/fn_800ABF8C.h"
#include "game/FreeIndexedElementArray.h"
#include "game/sweep/fn_80010130.h"
#include "game/InitAspectRatioStructAndPlaySound.h"
#include "game/fn_800BDAA8.h"



/**
 * @note Address: 0x8000AB0C
 * @note Size: 0x138
 * @note Match: 96%
 *
 * `lbl_80164760+0x14`'s own state 2 - Champion mode's real "POWER" phase:
 * this is the state that arms the throw-power meter the user described
 * (a bar that auto-moves and is stopped by a button press). Called as
 * `(ctx, pad)` - no `dt` arg, unlike the Attract Mode `lbl_8016E77C`
 * table's own 3-arg `(ctx, pad, dt)` shape.
 *
 * On the first call for this state (`ctx->2 == 0`): same first-frame
 * aim-preview render-state setup this whole aim/turn subsystem shares
 * (`fn_800ABF8C`/`fn_800BDAA8`, matching game/fn_80096540.c's own
 * identical call shape - `fn_800ABF8C`'s own return value is passed
 * straight through as `fn_800BDAA8`'s 1st arg, never stored), sets a flag
 * bit on `ctx->4`, frees/clears `ctx->378` if allocated, copies the
 * active player's own `+0x58` field into `ctx->470`, and - the real "arm
 * the meter" call - `InitAspectRatioStructAndPlaySound(ctx->460, ctx->300)` (the same already-
 * landed helper game/fn_80096540.c's own first-frame block also calls;
 * see include/game/GameState.h's own `GAME_STATE_ATTRACT_MODE` enum
 * comment for the full writeup on how this arms the real oscillating
 * meter at `g_levelData+0x468`, driven every frame by the already-landed
 * `UpdateSlotModeIntegrator`'s own `case 3`, independent of this state's own logic).
 *
 * With no active pad (`pad == NULL` - the AI/no-controller auto-stop
 * path): once the live meter value (`ctx->468`) reaches a per-round
 * threshold (`ctx->710`), stops it via `fn_80010130` and advances to
 * state 3. Otherwise stays (-1).
 *
 * With a real pad: remaps 2 raw trigger bits into the same synthesized
 * 0x100/0x200 "confirm"/"cancel" bits this aim/turn subsystem's sibling
 * states already use (only when the active player's own `+0x98` control-
 * scheme byte is 2), then: cancel bit -> back to state 1 (aim); confirm
 * bit -> THE REAL STOP-BUTTON PRESS - freezes the meter via
 * `fn_80010130` (whatever `ctx->468` currently holds becomes the final
 * captured power) and advances to state 3. Otherwise stays (-1).
 *
 * Confirmed via m2c + full ground-truth disasm cross-check: fixed the 1
 * `cror`-combined float comparison m2c rendered as `==` (real disasm
 * confirms `cror eq,gt,eq` synthesizes a `>=` test, the same idiom this
 * project has hit many times before), the 2 call-argument chains m2c's
 * own raw output dropped (both already cross-checked against this
 * project's own established real headers for these callees), and a real
 * "2 early returns share one epilogue instance" structural gap (an early
 * `return -1` inside the `pad == NULL` branch cost 2 extra instructions
 * vs. falling through to the function's own single trailing `return -1`
 * - closed 37 diffs -> 6 this way).
 *
 * NonMatching, 3 real word diffs remaining (byte-exact size, 312 bytes) -
 * retail computes the active player's own `+0x58` field address via a
 * plain constant-offset `lfs f0, 0x58(r5)`, our compile via an indexed
 * `lfsx` off a separately-computed `+0x58` pointer; tried inlining the
 * pointer arithmetic and a local-variable split, neither changed the
 * codegen. 2026-09-10 RE-TRIED: an explicit `u8 *player = ctx +
 * ctx[0xE]*0xA0;` pointer local (the technique that fixed similar gaps
 * elsewhere this session) and an array-subscript form
 * (`&ctx[ctx[0xE]*0xA0]`) both compiled byte-identical to the current
 * form - confirmed via rawdiff, not assumed. A pure instruction-
 * selection tie-break, not chased further.
 */
s32 UpdateChampionPowerPhase(void *ctx_, PadSlot *pad) {
    u8 *ctx = (u8 *) ctx_;

    if (ctx[2] == 0) {
        fn_800BDAA8(fn_800ABF8C((void *) g_actorManager, 0), ctx + 0x324, 0);
        *(s32 *) (ctx + 4) = (*(s32 *) (ctx + 4) & 0xBFFFFFFF) | 0x80000000;

        if (*(void **) (ctx + 0x378) != NULL) {
            MaybeFreeIndexedElementArray(*(void **) (ctx + 0x378));
            *(void **) (ctx + 0x378) = NULL;
        }

        *(f32 *) (ctx + 0x470) = *(f32 *) (ctx + (ctx[0xE] * 0xA0) + 0x58);

        InitAspectRatioStructAndPlaySound(ctx + 0x460, ctx + 0x300);
        ctx[2] = (u8) (ctx[2] + 1);
    }

    if (pad == NULL) {
        if (*(f32 *) (ctx + 0x468) >= *(f32 *) (ctx + 0x710)) {
            fn_80010130((s8 *) (ctx + 0x460));
            return 3;
        }
    } else {
        u32 mask = pad->trg;

        /* Left as a raw offset cast (not `->controlScheme`, see
         * include/game/GameState.h's own PlayerRecord.controlScheme
         * comment): every struct-cast/pointer-local form tried here
         * compiles to extra `addi`+indexed-load instructions retail
         * doesn't have (confirmed via rawdiff - the combined-expression
         * form below is the one that reproduces retail's real single
         * mulli/add/lbz immediate-offset addressing), same class of
         * plateau this function's own +0x58 access is already flagged
         * for above. */
        if (ctx[(ctx[0xE] * 0xA0) + 0x98] == 2) {
            if (mask & 0x40) {
                mask |= 0x100;
            }
            if (mask & 0x20) {
                mask |= 0x200;
            }
        }

        if (mask & 0x200) {
            return 1;
        }
        if (mask & 0x100) {
            fn_80010130((s8 *) (ctx + 0x460));
            return 3;
        }
    }

    return -1;
}
