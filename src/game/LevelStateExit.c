#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/GameHeap.h"
#include "game/FreeIndexedElementArray.h"

extern s32 g_actorManager;

extern void fn_80042700(void);
extern void fn_8008A5BC(void *ctx, s32 actorManager);
extern void Thunk_800CC500(void);
extern void MaybeConditionalHeapFree2(void *ptr);
extern void fn_8006D49C(void *ctx);
extern void fn_800101E4(void *ctx);
extern void fn_8013FC1C(s32 a);
extern void fn_800BB260(void);
extern void fn_800BC7EC(void);
extern void MaybeReleaseObjectPoolNodes(s32 actorManager, void *node);
extern void MaybeResetActorManager(s32 actorManager);

/* Real signature confirmed via direct disasm - takes the loop index (7
 * down to 2) as its 1 argument. game/AmbientSoundChannel_2.c's own extern
 * for the same function ("fn_800CC804(void)") is a K&R-style leftover
 * that predates this discovery and disagrees with it - not fixed here
 * (out of scope for this function), flagged for a future cleanup pass. */
extern void fn_800CC804(s32 channelIndex);

extern s32 lbl_8029C044;
extern s32 lbl_8029C068;

/**
 * @note Address: 0x8000CDA8
 * @note Size: 0x2A8
 *
 * Game state 2 (Champion mode)'s `exit`, called with no live arguments
 * read (matches the sibling `MaybeInitLevelState`'s own `void` signature).
 *
 * First saves each player's final placement into the persistent
 * `g_levelTransitionParams` block (see `include/game/GameState.h`'s own
 * comment on that global) via 3 different copy shapes depending on WHY
 * the level ended:
 *  - Unconditionally (before the reason check): a per-player 0x24-byte
 *    record array starting at `g_levelTransitionParams+0`, copying each
 *    `PlayerRecord`'s own `+0x7C` (s32), `+0xA4`/`+0xA8` (f32 x2),
 *    `+0xAC`/`+0xAE`/`+0xB0` (s16 x3), and `+0x85..+0x89` (u8 x5) fields -
 *    real field offsets confirmed via disasm, not yet added to
 *    `PlayerRecord` itself.
 *  - If the exit-reason byte (`g_levelTransitionParams[0]`) is 7: walks
 *    players in slot order, writing each one's `+0x17`/`+0x7C` fields into
 *    a 2nd, smaller per-player array at `g_levelTransitionParams+0xA8`
 *    (u8) / `+0x98` (s32).
 *  - Otherwise: first walks an explicit index list at
 *    `g_levelData+0x10..` (one byte per finisher, indexing into the
 *    `PlayerRecord` array to pull `+3`/`+0x68`), THEN - for any players
 *    NOT covered by that list - an inner `ctr`-bounded loop that re-reads
 *    `g_levelData+0x16`/`+0x17`/`+0x7C` (the SAME address every retry, no
 *    per-player advance inside the inner loop) until it either finds a
 *    match or exhausts the counter - kept exactly as disassembled since
 *    this looks like a genuine retail quirk, not an m2c artifact
 *    (confirmed via direct disasm: the inner loop body never increments
 *    its own base pointer).
 *
 * Then tears the level down: `Thunk_800CC500`, frees the resolved-course
 * handle (`g_levelData+0x85F4`) via `MaybeConditionalHeapFree2` (real
 * confirmed 1-arg signature - `include/... ConditionalHeapFree2.c`),
 * `fn_8006D49C(g_levelData+0x808)`, then conditionally frees 3 more
 * sub-allocations (`+0x7B0`, `+0x480`, `+0x378`) via `GameHeapFree`/
 * `MaybeFreeIndexedElementArray` (only when each pointer is non-NULL -
 * m2c mis-rendered these 3 calls as 0-arg due to the same "wrong call
 * argument" class this project has hit before: the pointer is loaded
 * once for the `cmplwi`/`beq` guard and stays live in r3 across the
 * branch, so it IS the real argument, not a dropped one - confirmed via
 * direct disasm), `fn_800101E4(g_levelData)`, one more conditional
 * `GameHeapFree` (`+0x5F0`), `fn_8013FC1C(lbl_8029C068)`,
 * `fn_800BB260`/`fn_800BC7EC` (the same pair `MaybeInitLevelState` calls
 * at entry), `MaybeReleaseObjectPoolNodes(g_actorManager,
 * g_levelData+0x1164)`, `MaybeResetActorManager(g_actorManager)` (also mirrors
 * `MaybeInitLevelState`), a `fn_800CC804` sweep from channel 7 down to 2
 * (real 1-arg signature confirmed via direct disasm of `fn_800CC804`
 * itself - it indexes `g_ambientSoundChannelState` by that argument;
 * disagrees with `game/AmbientSoundChannel_2.c`'s own stale 0-arg
 * extern, not fixed there), and finally frees `g_levelData` itself and
 * clears `g_levelData`/`lbl_8029C044`.
 *
 * NonMatching, verified via `tools/elfutil.py rawdiff` (obj/ retail vs
 * src/ ours): 148 real word-level differences out of 168 words (0x2A0
 * bytes compiled vs retail's real 0x2A8) as of 2026-09-03 - one genuine
 * bug found and fixed this pass (the `fn_8008A5BC` call was reusing the
 * cached `ctx` pointer for its 1st argument instead of re-reading
 * `g_levelData` fresh, the same "don't cache a pointer field" pattern
 * documented elsewhere in this project - fixing it closed the first 0x40
 * bytes to an exact match). The remaining gap starts at the per-player
 * copy loop (a `mr`-vs-direct-reuse register-allocation difference
 * between the loop's `dst`/`player` pointers and the values already live
 * from the preceding `-1`/`0` literal stores) and was not closed further
 * this pass - a real register-scheduling residual, not a logic error
 * (every call/global reference is still present in the same order).
 * `PlayerRecord`'s `+0x15`/`+0x16`/`+0x17`/`+0x24`/`+0x7C`/`+0x85..+0x89`/
 * `+0x91` fields are now added to the shared struct in
 * `include/game/GameState.h` (cross-confirmed against
 * `game/LevelStateUpdate.c`'s own use of several of the same offsets);
 * `+0xA4`/`+0xA8`/`+0xAC`/`+0xAE`/`+0xB0` are deliberately NOT added
 * (they read past the struct's own confirmed 0xA0-byte stride - see the
 * struct's own header comment). Several still-unnamed callees remain as
 * `fn_` extern placeholders.
 */
void MaybeExitLevelState(void) {
    u8 *ctx = (u8 *) g_levelData;
    u8 *dst;
    s32 count;
    s32 j;

    fn_80042700();
    fn_8008A5BC((u8 *) g_levelData, g_actorManager);

    *(s8 *) (g_levelTransitionParams + 0xAB) = -1;
    *(s8 *) (g_levelTransitionParams + 0xAA) = -1;
    *(s8 *) (g_levelTransitionParams + 0xA9) = -1;
    *(s8 *) (g_levelTransitionParams + 0xA8) = -1;
    *(s32 *) (g_levelTransitionParams + 0xA4) = 0;
    *(s32 *) (g_levelTransitionParams + 0xA0) = 0;
    *(s32 *) (g_levelTransitionParams + 0x9C) = 0;
    *(s32 *) (g_levelTransitionParams + 0x98) = 0;

    dst = g_levelTransitionParams;
    for (j = 0; j < (s32) ctx[0xC]; j++) {
        PlayerRecord *player = (PlayerRecord *) (ctx + j * 0xA0);

        /* +0xA4/+0xA8 (f32 x2) and +0xAC/+0xAE/+0xB0 (s16 x3) below are past
         * PlayerRecord's own confirmed 0xA0-byte stride - see the struct's
         * own header comment for why these stay raw offset casts off
         * `player` rather than struct member accesses. */
        *(s32 *) (dst + 0x10) = player->field0x7C;
        *(f32 *) (dst + 0x18) = *(f32 *) ((u8 *) player + 0xA4);
        *(f32 *) (dst + 0x1C) = *(f32 *) ((u8 *) player + 0xA8);
        *(s16 *) (dst + 0x20) = *(s16 *) ((u8 *) player + 0xAC);
        *(s16 *) (dst + 0x22) = *(s16 *) ((u8 *) player + 0xAE);
        *(s16 *) (dst + 0x24) = *(s16 *) ((u8 *) player + 0xB0);
        dst[7] = player->field0x85;
        dst[8] = player->field0x86;
        dst[9] = player->field0x87;
        dst[0xA] = player->field0x88;
        dst[0xB] = player->field0x89;

        dst += 0x24;
    }

    if (g_levelTransitionParams[0] == 7) {
        u8 *rankOut = g_levelTransitionParams;
        s32 *timeOut = (s32 *) g_levelTransitionParams;

        for (j = 0; j < (s32) ctx[0xC]; j++) {
            PlayerRecord *player = (PlayerRecord *) (ctx + j * 0xA0);

            rankOut[0xA8] = player->field0x17;
            rankOut += 1;
            *(s32 *) ((u8 *) timeOut + 0x98) = player->field0x7C;
            timeOut = (s32 *) ((u8 *) timeOut + 4);
        }
    } else {
        u8 *rankOut;
        s32 *timeOut;

        count = 0;
        for (j = 0; j < (s32) ctx[0xD]; j++) {
            u8 finisherPlayerIndex = ctx[0x10 + j];
            PlayerRecord *player = (PlayerRecord *) (ctx + (s32) finisherPlayerIndex * 0xA0);

            g_levelTransitionParams[0xA8 + count] = player->field0x17;
            *(s32 *) (g_levelTransitionParams + 0x98 + count * 4) = player->field0x7C;
            count += 1;
        }

        rankOut = g_levelTransitionParams + count;
        timeOut = (s32 *) (g_levelTransitionParams + count * 4);
        for (; count < (s32) ctx[0xC]; count++) {
            /* Real disasm quirk (kept faithful, not an m2c artifact): this
             * inner loop re-reads PlayerRecord[0]'s own +0x16/+0x17/+0x7C
             * (`ctx` itself, i.e. `(PlayerRecord *) ctx`) on every retry
             * rather than advancing to the next player - see this
             * function's own top comment. */
            PlayerRecord *player0 = (PlayerRecord *) ctx;
            s32 remaining = ctx[0xC];
            if (remaining > 0) {
                for (;;) {
                    if (player0->field0x16 == 0) {
                        rankOut[0xA8] = player0->field0x17;
                        *(s32 *) ((u8 *) timeOut + 0x98) = player0->field0x7C;
                        break;
                    }
                    remaining -= 1;
                    if (remaining == 0) {
                        break;
                    }
                }
            }
            rankOut += 1;
            timeOut = (s32 *) ((u8 *) timeOut + 4);
        }
    }

    Thunk_800CC500();
    MaybeConditionalHeapFree2(*(void **) (ctx + 0x85F4));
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

    if (*(void **) (ctx + 0x5F0) != NULL) {
        GameHeapFree(*(void **) (ctx + 0x5F0));
    }

    fn_8013FC1C(lbl_8029C068);
    fn_800BB260();
    fn_800BC7EC();
    MaybeReleaseObjectPoolNodes(g_actorManager, ctx + 0x1164);
    MaybeResetActorManager(g_actorManager);

    for (j = 7; j >= 2; j--) {
        fn_800CC804(j);
    }

    GameHeapFree(ctx);
    g_levelData = NULL;
    lbl_8029C044 = 0;
}
