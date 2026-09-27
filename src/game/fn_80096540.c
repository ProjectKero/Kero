#include <dolphin/types.h>
#include "game/Scene.h"
#include "game/GameSystem.h"
#include "game/ActivateSceneView.h"
#include "game/MTRandomFloat.h"
#include "game/IndexedElementArray.h"
#include "game/sweep/fn_80010130.h"
#include "game/InitAspectRatioStructAndPlaySound.h"
#include "game/OrbitSceneViewCamera.h"

/* Real 2-arg (dst, src) signature confirmed via game/InitAspectRatioStructAndPlaySound.c's own
 * definition - m2c's own 3-arg guess at this call site wrongly kept a
 * live-but-dead 3rd register (the per-player record pointer, only
 * actually used for the immediately-preceding `->0x58` field read just
 * above this call, not passed to it). */

extern u8 lbl_8029BD80;    /* tick counter for NewGameSetup's own multi-tick sequence, -1 = idle - see game/NewGameSetup.c's own extern comment */
extern s16 lbl_8029C15C[6]; /* pre-shuffled course-table index buffer - see game/NewGameSetup.c's own extern comment */
extern u8 g_levelTable[40 * 0x2C]; /* the SAME 40-entry course table game/NewGameSetup.c reads - see that file's own extern comment */

extern const f32 lbl_8029E9F4; /* 1.0f, see game/SetupAimTurnState.c's own extern comment */
extern const f32 lbl_8029EA44;
extern const f32 lbl_8029EA70;
extern const f32 lbl_8029EA74;

/**
 * @note Address: 0x80096540
 * @note Size: 0x17C
 * @note Match: 87.16% (fuzzy)
 *
 * `lbl_8016E77C[2]` - Attract Mode's own dispatch-table slot 2, called as
 * `(ctx, pad, dt)` like every sibling entry (`dt` unused here, matching
 * `game/UpdateAttractModeRetryPhase.c`'s own dead-3rd-arg shape). Real structure:
 *
 * On the first call for this sub-state (`ctx->2 == 0`), sets up the same
 * aim-preview render state as game/SetupAimTurnState.c's own first-frame block
 * (`ActivateSceneView`/`OrbitSceneViewCamera`), sets a flag bit on `ctx->4`, frees and
 * clears `ctx->378` if allocated (`FreeIndexedElementArray`), copies
 * the active player's own `+0x58` field into `ctx->470`, forwards
 * `ctx->460`/`ctx->300` to `InitAspectRatioStructAndPlaySound` (the already-landed "aspect-ratio
 * struct init + UI sound" helper, game/InitAspectRatioStructAndPlaySound.c), and seeds
 * `ctx->710` from an oscillator (`MTRandomFloat`) scaled/offset by
 * `lbl_8029EA44`/`lbl_8029EA70`.
 *
 * With no active pad (`pad == NULL`, e.g. no player assigned), reads a
 * target time value from `NewGameSetup`'s own per-tick round-data table
 * (`g_levelTable[lbl_8029C15C[lbl_8029BD80]]->+0x28`, only when
 * `lbl_8029BD80` is currently in `[0, 4)` - i.e. a `StartNewGameSetup`
 * multi-tick sequence is actively running; NULL/out-of-range otherwise,
 * in which case `+0x28` is read off a NULL/garbage pointer - matches
 * retail's own real control flow, not a bug introduced here) and advances
 * to sub-state 3 (`fn_80010130`) once `ctx->468` reaches it minus
 * `lbl_8029EA74`.
 *
 * With a real pad, mirrors the SAME "any of 2 specific event bits"
 * pattern game/fn_80092000.c's own case-3/case-5 slots use: `pad->8 &
 * 0x200` returns 1 immediately; `pad->8 & 0x100` advances to sub-state 3
 * (`fn_80010130`), also snapping `ctx->468` to `lbl_8029E9F4` (1.0f) if
 * `pad->4 & 0x40`.
 *
 * Confirmed via m2c (clean output, no M2C_ERROR spots - no paired-single
 * or jump-table content in this function) plus ground-truth disasm
 * cross-check of the 2 call-argument corrections above.
 *
 * NonMatching, 30 real word diffs (380 bytes, same size as retail) -
 * mostly concentrated in the `pad == NULL` block's own 3-way branch merge
 * (`entry = NULL`/`NULL`/the real course-table lookup, all joining at the
 * same `lfs f2, 0x28(r3)` read). Tried splitting the combined `< 0 ||
 * >= 4` condition into 2 separate `if`s to match retail's own 2 distinct
 * branches more literally - regressed to 43 diffs / 388 bytes, reverted.
 * A register/branch-scheduling residual on an otherwise logic-confirmed
 * function, not chased further this pass.
 */
s32 fn_80096540(void *ctx_, PadSlot *pad, f32 dt) {
    u8 *ctx = (u8 *) ctx_;

    if (ctx[2] == 0) {
        OrbitSceneViewCamera(ActivateSceneView(g_scene, 0), (Vec *) (ctx + 0x324), 0);
        *(s32 *) (ctx + 4) = (*(s32 *) (ctx + 4) & 0xBFFFFFFF) | 0x80000000;

        if (*(void **) (ctx + 0x378) != NULL) {
            FreeIndexedElementArray(*(void **) (ctx + 0x378));
            *(void **) (ctx + 0x378) = NULL;
        }

        {
            u8 *player = ctx + (ctx[0xE] * 0xA0);
            *(f32 *) (ctx + 0x470) = *(f32 *) (player + 0x58);
        }

        InitAspectRatioStructAndPlaySound(ctx + 0x460, ctx + 0x300);
        *(f32 *) (ctx + 0x710) = (lbl_8029EA44 * MTRandomFloat()) + lbl_8029EA70;
        ctx[2] = (u8) (ctx[2] + 1);
    }

    if (pad == NULL) {
        u8 *entry;

        if ((s8) lbl_8029BD80 < 0 || (s8) lbl_8029BD80 >= 4) {
            entry = NULL;
        } else {
            entry = g_levelTable + lbl_8029C15C[(s8) lbl_8029BD80] * 0x2C;
        }

        {
            f32 target = *(f32 *) (entry + 0x28);

            if (*(f32 *) (ctx + 0x468) > (target - lbl_8029EA74)) {
                *(f32 *) (ctx + 0x468) = target;
                fn_80010130((s8 *) (ctx + 0x460));
                return 3;
            }
        }
        return -1;
    }

    if (pad->trg & 0x200) {
        return 1;
    }
    if (pad->trg & 0x100) {
        fn_80010130((s8 *) (ctx + 0x460));
        if (pad->held & 0x40) {
            *(f32 *) (ctx + 0x468) = lbl_8029E9F4;
        }
        return 3;
    }

    return -1;
}
