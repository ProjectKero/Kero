#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "game/GameState.h"
#include "game/GameHeap.h"
#include "game/FreeIndexedElementArray.h"
#include "game/ConditionalHeapFree2.h"
#include "game/MaybeReleaseObjectPoolNodes.h"
#include "game/LevelExitDebugFlagAndSoundThunks.h"
#include "game/ResetLevelExitGlobals.h"
#include "game/MaybeResetActorManager.h"
#include "game/fn_800101E4.h"
#include "game/fn_8006D49C.h"
#include "game/fn_8008A5BC.h"
#include "game/FreeAllWidgetRecords.h"
#include "game/fn_800BC7EC.h"
#include "game/fn_8013FC1C.h"
#include "game/StopAmbientTrack.h"
#include "game/ScaleRecord.h"

extern s32 lbl_8029C068;

/**
 * @note Address: 0x800943F0
 * @note Size: 0x1CC
 * @note Match: 94.42%
 *
 * Game state 0x11 (GAME_STATE_STROKE_PLAY)'s `exit` - confirmed via
 * ground-truth disasm (build/GKREB2/asm/auto_01_800901FC_text.s,
 * 0x800943F0-0x800945BC). Copies each player's final position/rotation
 * (`+0xA4/+0xA8/+0xAC/+0xAE/+0xB0`, the SAME past-stride fields
 * game/GameState.h's own `PlayerRecord` comment flags) into
 * `g_levelTransitionParams`, tears the level down, and clears
 * `g_levelData` - same teardown sequence (`Thunk_800CC500`,
 * `MaybeConditionalHeapFree2`, `fn_8006D49C`, the 3 conditional frees,
 * `fn_800101E4`, `fn_8013FC1C`, `MaybeReleaseObjectPoolNodes`,
 * `MaybeResetActorManager`, the ambient-channel-7..4 sweep, `GameHeapFree`)
 * as Champion's own `ExitLevelState` and Attract Mode's own
 * `MaybeExitLevelStateAttractMode`.
 *
 * ONE confirmed real structural difference from BOTH of those siblings:
 * this function has NO finisher-list-driven rank copy at all. Champion's
 * own exit (exit-reason-7 aside) and Attract Mode's own exit both first
 * walk a real finisher order (`ctx[0xD]` entries, `ctx[0x10+j]` giving each
 * finisher's own player index) before falling back to the "same address
 * every retry" idiom for any remaining un-finished players. THIS exit skips
 * the finisher-order walk entirely and goes straight to the fallback loop,
 * bounded by the plain player count (`ctx[0xC]`) instead of a finisher
 * count - confirmed via disasm (only ONE loop over player records exists in
 * this function at all, immediately followed by the position/rotation copy
 * loop; no read of `ctx[0xD]` or `ctx[0x10+...]` anywhere). Real-world
 * effect: every player's own rank/score byte+word (`g_levelTransitionParams
 * +0xA8+j`/`+0x98+j*4`) is populated ONLY via the fallback "first
 * `field0x16==0` player found, starting over from player 0 each retry"
 * idiom - i.e. whatever real per-hole win/rank bookkeeping might exist for
 * this mode, it does NOT live in this exit function's own finisher-copy
 * logic (there isn't any here to hold it). This is the same conclusion
 * already reached for Attract Mode's own exit (a pure copy-out, no
 * comparison logic) but even more stripped down - StrokePlay's exit is
 * LESS structured than Attract Mode's, despite StrokePlay's `update` being
 * structurally closer to Champion's own.
 *
 * Also confirmed: no `g_textClearColor` write anywhere in this function
 * (Attract Mode's own exit clears it; Champion's own exit never touches it
 * either - StrokePlay matches Champion here, consistent with StrokePlay's
 * init never setting a course-based background color either, see
 * game/LevelStateStrokePlay.c's own top comment).
 *
 * UPDATED 2026-09-10: first raw_bytes_match diff run (this file was never
 * checked before). Fixed 2 real structural gaps: (1) the fallback rank/
 * time loop's inner search used a manual `for(;;){ if(match) break;
 * remaining--; if(remaining==0) break; }` double-break shape instead of a
 * plain `for (remaining = ctx[0xC]; remaining > 0; remaining--)` - the
 * plain form is what MWCC's -O4 recognizes as a fixed-trip-count loop and
 * compiles to `mtctr`/`bdnz` (matching retail) instead of a manual
 * decrement-and-compare; (2) `rankOut`/`timeOut` were computed fresh from
 * the global `g_levelTransitionParams` after the position-copy loop
 * already finished, causing a redundant 2nd `lis`/`addi` address
 * materialization - introduced a shared `base` local (assigned once,
 * reused by both `dst` for the position loop and `rankOut`/`timeOut` for
 * the fallback loop) so MWCC keeps one register live across both loops,
 * matching retail's real register reuse. raw_bytes_match: went from
 * undiffed to 90 real diffs, 32 -> 29 disasm-line mismatches (123 -> 119
 * instructions - retail is 123). NonMatching, residual is register-number
 * swaps throughout (which of r3/r4/r5/r6 holds `count`/`rankOut`/
 * `timeOut`) plus one redundant GPR shadow-copy of `remaining` that
 * MWCC's mtctr conversion doesn't fully eliminate even though the
 * variable is otherwise dead after the loop - not chased further this
 * pass (tried alternate loop/pointer shapes, none closed it further).
 */
void ExitLevelStateStrokePlay(void) {
    u8 *ctx = (u8 *) g_levelData;
    u8 *base;
    u8 *dst;
    s32 count;
    s32 j;

    fn_80042700();
    fn_8008A5BC((u8 *) g_levelData, (s32) g_actorManager);

    base = (u8 *) &g_levelTransitionParams;
    dst = base;
    for (j = 0; j < (s32) ctx[0xC]; j++) {
        PlayerRecord *player = (PlayerRecord *) (ctx + j * 0xA0);

        *(s32 *) (dst + 0x10) = player->field0x7C;
        *(f32 *) (dst + 0x18) = *(f32 *) ((u8 *) player + 0xA4);
        *(f32 *) (dst + 0x1C) = *(f32 *) ((u8 *) player + 0xA8);
        *(s16 *) (dst + 0x20) = *(s16 *) ((u8 *) player + 0xAC);
        *(s16 *) (dst + 0x22) = *(s16 *) ((u8 *) player + 0xAE);
        *(s16 *) (dst + 0x24) = *(s16 *) ((u8 *) player + 0xB0);

        dst += 0x24;
    }

    /* Fallback rank/score copy - the SAME "same address every retry" idiom
     * Champion's own exit and Attract Mode's own exit both use for
     * un-finished players, but here it is the ONLY copy loop (no preceding
     * finisher-order walk, see this function's own top comment). */
    {
        s32 *timeOut = (s32 *) (base + 0x98);
        u8 *rankOut = base + 0xA8;

        for (count = 0; count < (s32) ctx[0xC]; count++) {
            PlayerRecord *player0 = (PlayerRecord *) ctx;
            s32 remaining;

            for (remaining = ctx[0xC]; remaining > 0; remaining--) {
                if (player0->field0x16 == 0) {
                    rankOut[0] = player0->field0x17;
                    *timeOut = player0->field0x7C;
                    break;
                }
            }

            rankOut += 1;
            timeOut = (s32 *) ((u8 *) timeOut + 4);
        }
    }

    *(s8 *) ((u8 *) &g_levelTransitionParams + 0xAB) = -1;
    *(s8 *) ((u8 *) &g_levelTransitionParams + 0xAA) = -1;
    *(s8 *) ((u8 *) &g_levelTransitionParams + 0xA9) = -1;
    *(s8 *) ((u8 *) &g_levelTransitionParams + 0xA8) = -1;
    *(s32 *) ((u8 *) &g_levelTransitionParams + 0xA4) = 0;
    *(s32 *) ((u8 *) &g_levelTransitionParams + 0xA0) = 0;
    *(s32 *) ((u8 *) &g_levelTransitionParams + 0x9C) = 0;
    *(s32 *) ((u8 *) &g_levelTransitionParams + 0x98) = 0;
    *(s32 *) ((u8 *) &g_levelTransitionParams + 0x7C) = 0;
    *(s32 *) ((u8 *) &g_levelTransitionParams + 0x58) = 0;
    *(s32 *) ((u8 *) &g_levelTransitionParams + 0x34) = 0;
    *(s32 *) ((u8 *) &g_levelTransitionParams + 0x10) = 0;

    Thunk_800CC500();
    MaybeConditionalHeapFree2(*(ScaleRecord **) (ctx + 0x85F4));
    fn_8006D49C(ctx + 0x808);

    if (*(void **) (ctx + 0x7B0) != NULL) {
        GameHeapFree(*(void **) (ctx + 0x7B0));
    }
    if (*(void **) (ctx + 0x480) != NULL) {
        MaybeFreeIndexedElementArray(*(void **) (ctx + 0x480));
    }
    if (*(void **) (ctx + 0x378) != NULL) {
        MaybeFreeIndexedElementArray(*(void **) (ctx + 0x378));
    }

    fn_800101E4(ctx);

    fn_8013FC1C(lbl_8029C068);
    FreeAllWidgetRecords();
    fn_800BC7EC();
    MaybeReleaseObjectPoolNodes(g_actorManager, ctx + 0x1164);
    MaybeResetActorManager(g_actorManager);

    for (j = 7; j >= 4; j--) {
        StopAmbientTrack(j);
    }

    GameHeapFree(ctx);
    g_levelData = NULL;
}
