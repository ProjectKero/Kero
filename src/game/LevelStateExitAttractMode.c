#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "game/GameState.h"
#include "game/GameHeap.h"
#include "game/FreeIndexedElementArray.h"
#include "game/ConditionalHeapFree2.h"
#include "game/MaybeReleaseObjectPoolNodes.h"
#include "game/LevelExitDebugFlagAndSoundThunks.h"
#include "game/fn_800101E4.h"
#include "game/fn_8006D49C.h"
#include "game/fn_8008A5BC.h"
#include "game/MaybeResetActorManager.h"
#include "game/FreeAllWidgetRecords.h"
#include "game/fn_800BC7EC.h"
#include "game/fn_8013FC1C.h"
#include "game/StopAmbientTrack.h"
#include "game/ScaleRecord.h"

extern s32 lbl_8029C068;
extern s32 g_textClearColor;

/**
 * @note Address: 0x80097E0C
 * @note Size: 0x20C
 * @note Match: 91.28%
 *
 * Game state 0x10 (GAME_STATE_ATTRACT_MODE)'s `exit` - a near-verbatim
 * sibling of game/LevelStateExit.c's ExitLevelState, confirmed via
 * m2c + disasm cross-check. Copies each player's final position/rotation/
 * customization out of `g_levelData` into `g_levelTransitionParams`
 * (same field offsets Champion's own exit uses), tears the level down,
 * and clears `g_levelData`.
 *
 * 3 confirmed real differences from Champion's own exit:
 *  - No exit-reason-7 special case: always takes the "finisher list, then
 *    fallback loop" copy shape Champion only uses for every OTHER exit
 *    reason (this function never reads `g_levelTransitionParams[0]` at
 *    all).
 *  - No conditional `GameHeapFree` on `g_levelData+0x5F0`: Attract Mode's
 *    own init (game/LevelStateAttractMode.c) never allocates anything at
 *    that offset (it never calls `LoadDvdAssetEntry`/streams a DVD asset
 *    the way Champion's init does - see that file's own top comment), so
 *    there is nothing to free there.
 *  - The final ambient-sound-channel sweep only resets channels 7 down to
 *    4 (inclusive) - Champion's own equivalent sweep goes all the way
 *    down to channel 2. Confirmed via disasm (`do { StopAmbientTrack(i); }
 *    while (i-- >= 4)` shape, not a loop-bound guess).
 *  - Clears `g_textClearColor` to 0 on the way out (the same global this
 *    state's own init sets from a small fixed palette based on the
 *    selected course - see game/LevelStateAttractMode.c's own top
 *    comment) - Champion's own exit never touches this global at all.
 *
 * UPDATED 2026-09-10: first raw_bytes_match diff run (this file was never
 * checked before). Fixed the same fallback-loop bug as
 * game/LevelStateExitStrokePlay.c's own equivalent loop: the inner search
 * used a manual `for(;;){ if(match) break; remaining--; if(remaining==0)
 * break; }` double-break shape instead of a plain `for (remaining =
 * ctx[0xC]; remaining > 0; remaining--)`, which is what MWCC's -O4
 * recognizes as a fixed-trip-count loop and compiles to `mtctr`/`bdnz`
 * (matching retail) instead of a manual decrement-and-compare. fuzzy
 * 90.44% -> 91.28%. NonMatching, real residuals remain: register-number
 * swaps throughout, a redundant `remaining` GPR shadow-copy same as
 * LevelStateExitStrokePlay.c's own unclosed residual, and one genuine
 * unchased structural gap in the finisher-loop's field access - retail
 * computes `player = ctx + finisherIdx*0xA0 + 0x14` then reads `player[3]`
 * (field0x17) and `player[0x68]` (field0x7C) via that shared +0x14 base,
 * suggesting those 2 fields may belong to a real embedded sub-struct at
 * PlayerRecord+0x14 rather than being independent byte offsets - not
 * investigated this pass.
 */
void MaybeExitLevelStateAttractMode(void) {
    u8 *ctx = (u8 *) g_levelData;
    u8 *dst;
    s32 count;
    s32 j;

    fn_80042700();
    fn_8008A5BC((u8 *) g_levelData, (s32) g_actorManager);

    *(s8 *) ((u8 *) &g_levelTransitionParams + 0xAB) = -1;
    *(s8 *) ((u8 *) &g_levelTransitionParams + 0xAA) = -1;
    *(s8 *) ((u8 *) &g_levelTransitionParams + 0xA9) = -1;
    *(s8 *) ((u8 *) &g_levelTransitionParams + 0xA8) = -1;
    *(s32 *) ((u8 *) &g_levelTransitionParams + 0xA4) = 0;
    *(s32 *) ((u8 *) &g_levelTransitionParams + 0xA0) = 0;
    *(s32 *) ((u8 *) &g_levelTransitionParams + 0x9C) = 0;
    *(s32 *) ((u8 *) &g_levelTransitionParams + 0x98) = 0;

    dst = (u8 *) &g_levelTransitionParams;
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

    {
        u8 *rankOut;
        s32 *timeOut;

        count = 0;
        for (j = 0; j < (s32) ctx[0xD]; j++) {
            u8 finisherPlayerIndex = ctx[0x10 + j];
            PlayerRecord *player = (PlayerRecord *) (ctx + (s32) finisherPlayerIndex * 0xA0);

            ((u8 *) &g_levelTransitionParams)[0xA8 + count] = player->field0x17;
            *(s32 *) ((u8 *) &g_levelTransitionParams + 0x98 + count * 4) = player->field0x7C;
            count += 1;
        }

        rankOut = (u8 *) &g_levelTransitionParams + count;
        timeOut = (s32 *) ((u8 *) &g_levelTransitionParams + count * 4);
        for (; count < (s32) ctx[0xC]; count++) {
            /* Real disasm quirk, kept faithful (same idiom
             * game/LevelStateExit.c's own equivalent loop documents): this
             * inner loop re-reads PlayerRecord[0]'s own +0x16/+0x17/+0x7C
             * on every retry rather than advancing to the next player. */
            PlayerRecord *player0 = (PlayerRecord *) ctx;
            s32 remaining;

            for (remaining = ctx[0xC]; remaining > 0; remaining--) {
                if (player0->field0x16 == 0) {
                    rankOut[0xA8] = player0->field0x17;
                    *(s32 *) ((u8 *) timeOut + 0x98) = player0->field0x7C;
                    break;
                }
            }
            rankOut += 1;
            timeOut = (s32 *) ((u8 *) timeOut + 4);
        }
    }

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
    g_textClearColor = 0;
}
