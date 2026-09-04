#include <dolphin/types.h>
#include <string.h>
#include "game/game.h"
#include "game/GameState.h"
#include "game/GameHeap.h"
#include "game/Message.h"
#include "game/SoundEngineState.h"

extern void MaybeResetActorManager(s32 a);
extern s32 fn_800B9B10(s32 a);
extern void fn_80136160(s32 a, s32 b);
extern void fn_800BB260(void);
extern void fn_800BC7EC(void);
extern s32 fn_800A4AD8(void *ctx, void *transitionParams);
extern void SetDvdReadMode(s32 mode);
/* Real signature confirmed via direct disasm of fn_800A1044's own body:
 * it saves arg2 into r30 (read for the compressed-size in/out and the
 * NULL check at the very end) but NEVER reads arg1 at all - arg1 is
 * immediately clobbered by fn_8012E70C()'s own return value. A genuine
 * dead first argument in retail itself, not an m2c artifact - kept
 * exactly as retail calls it (real DVD-table address computed and
 * passed, just never used by the callee). */
extern void *fn_800A1044(void *unusedTableEntry, s32 *sizeInOut);
extern void SetAsyncDvdRead(void);
/* fn_800A0C2C/fn_800A0BF0 are now IDENTIFIED (game/IsWorkerThreadRunning.c:
 * MaybeCreateWorkerThread/MaybeResumeWorkerThread) - real signatures are
 * `void *MaybeCreateWorkerThread(s32 arg)` and
 * `s32 MaybeResumeWorkerThread(void *ctx)`, not the `s32`/`void`-returning
 * shapes below; kept as raw fn_ externs here (matching this project's
 * convention elsewhere of not renaming a call site's own declaration when
 * the wider file isn't being retyped) but corrected to the confirmed
 * real parameter/return types - same bit pattern either way on this
 * platform (pointer and s32 are both one register-width scalar), so this
 * is a documentation-accuracy fix only, confirmed via raw_bytes_match
 * unchanged before/after. */
extern void *fn_800A0C2C(s32 arg);
extern s32 fn_800A0BF0(void *ctx);
extern void fn_801400A0(void *widget, s32 enable, s32 *rect0, s32 *rect1, s32 w, s32 h, s32 mode, s32 *rect2, f32 a, f32 b);

/* CONFIRMED via direct DOL byte read (.data:0x80167518, 7 consecutive
 * big-endian u32 words): {0x8014395c, 0x8014396c, 0x8014397c, 0x8014398c,
 * 0x8014399c, 0x0, 0x801439ac} - 6 real pointers into the same
 * 0x80143xxx code/data region as lbl_80143650/lbl_80143660's rects, plus
 * one NULL slot (index 5). g_levelAssetTable (lbl_80167448, read the same
 * way) is ALSO an array of pointers into that same address range - so
 * this is structurally the SAME kind of pointer table as its immediate
 * predecessor, just a smaller 7-entry extension covering the special-case
 * courses (0x1C/0x1D) plus one fallback slot (index 6), not a plain s32
 * value table. Real per-entry MEANING (what each pointer's target struct
 * represents) still isn't independently confirmed - fn_800A1044 itself
 * never dereferences the pointer it's given (confirmed dead 1st arg, see
 * this function's own comment), so behavior doesn't depend on it. */
extern s32 lbl_80167518[7];
extern u8 lbl_80262520[0xA0]; /* the shared progress-bar widget struct - see game/GameBoot.c's own use of it */
extern s32 lbl_8029C044;
extern s32 g_actorManager;
extern s8 lbl_8029C07E;
extern f32 lbl_8029C8C8;
extern f32 lbl_8029C8DC;
extern s32 lbl_80143650[4]; /* a real rect (matches the shape fn_801400A0 expects) */
extern s32 lbl_80143660[4]; /* a second real rect, same shape */

/**
 * @note Address: 0x8000D284
 * @note Size: 0x240
 *
 * Game state 2 (Champion mode)'s `init` - confirmed via disasm/m2c: does
 * generic per-level-entry cleanup (`ResetFontAtlases`, 2 still-unnamed
 * cleanup calls), allocates the 0x86B0-byte `g_levelData` blob and zeroes
 * it, copies 2 bytes out of `g_levelTransitionParams` (course/player
 * selection from the previous menu) into it, and resolves the selected
 * course's real state via `fn_800A4AD8`. Loads the course's DVD asset
 * via `fn_800A1044` - if the just-selected course index (offset 0x85F0)
 * is 0x1C or 0x1D, index 0 or 4 of `lbl_80167518`'s own sub-table is
 * used instead of the direct linear mapping (a real special-case, not a
 * guess - confirmed by the 2 `cmpwi`+`beq` checks in the raw disasm), and
 * if that load fails, falls back to `lbl_80167518[6]` unconditionally
 * (matches retail's real fallthrough, not modeled as a loop). Also sets
 * `SetDvdReadMode`/`SetAsyncDvdRead` around the load, and finishes by
 * setting up the shared progress-bar widget (`lbl_80262520`, the SAME
 * one `game/GameBoot.c`'s own boot sequence uses) via `fn_801400A0` with
 * 2 real rect constants (`lbl_80143650`/`lbl_80143660`) - retail copies
 * both rects onto its own stack first and passes those copies as the
 * 3rd/4th args (simplified here to pass the real globals directly,
 * behaviorally identical since they're read-only inputs, but a real
 * simplification worth knowing about if chasing byte-exactness later).
 * raw_bytes_match 78/154 (~49%) - every real call/global reference is
 * present in the correct order (confirmed via the relocation list, not
 * just plausible), the gap is retail's dynamic-stack-alignment prologue
 * (`clrlwi`/`subfic`/`stwux`, vs this compile's plain fixed-size
 * `stwu`) plus the un-reproduced rect stack-copies noted above - a
 * structural difference from this function's own local-variable shape,
 * not a logic error. Several still-unnamed callees remain
 * (`MaybeResetActorManager`/`fn_800B9B10`/`fn_80136160`/`fn_800A4AD8`) - fn_800A0C2C
 * and fn_800A0BF0 are now identified as MaybeCreateWorkerThread/
 * MaybeResumeWorkerThread (game/IsWorkerThreadRunning.c).
 */
void MaybeInitLevelState(void) {
    u8 *ctx;
    s32 courseIndex;
    s32 tableIndex;
    s32 sp10;

    MaybeResetActorManager(g_actorManager);
    fn_80136160(0, fn_800B9B10(1));
    ResetFontAtlases();
    fn_800BB260();
    fn_800BC7EC();

    ctx = (u8 *) GameHeapAlloc(0x86B0);
    g_levelData = ctx;
    memset(ctx, 0, 0x86B0);

    ctx[0] = 0;
    ctx[0x85F0] = g_levelTransitionParams[1];
    ctx[0x85F1] = g_levelTransitionParams[0];
    *(s32 *) (ctx + 0x85F4) = fn_800A4AD8(ctx + 0x10000, g_levelTransitionParams);

    if (ctx[0x85F1] == 1 && *(u8 *) ((u8 *) g_soundEngineState + 0x41) == 0) {
        ctx[0] = 8;
    } else {
        ctx[0] = 9;
    }

    SetDvdReadMode(1);

    if (ctx[0] == 8) {
        /* Real disasm re-reads g_levelData fresh here rather than reusing
         * the local `ctx` - the "don't cache a nested pointer field" tell
         * recurring elsewhere in this project. */
        courseIndex = ((u8 *) g_levelData)[0x85F0];
        if (courseIndex == 0x1D) {
            tableIndex = 0;
        } else if (courseIndex == 0x1C) {
            tableIndex = 4;
        } else {
            tableIndex = (courseIndex - 8) / 4;
        }

        sp10 = 0;
        *(u32 *) (ctx + 0x5F0) = (u32) fn_800A1044(&lbl_80167518[tableIndex], &sp10);
        if (*(u32 *) (ctx + 0x5F0) == 0) {
            ctx[0] = 9;
        }
    }

    if (ctx[0] == 9) {
        sp10 = 0;
        *(u32 *) (ctx + 0x5F0) = (u32) fn_800A1044(&lbl_80167518[6], &sp10);
    }

    SetAsyncDvdRead();
    *(s32 *) (ctx + 0x2B8) = (s32) fn_800A0C2C((s32) ctx);
    fn_800A0BF0(ctx);

    fn_801400A0(lbl_80262520, 1, lbl_80143650, lbl_80143660,
                lbl_80143660[2], lbl_80143660[1], lbl_80143660[0],
                lbl_80143660, lbl_8029C8DC, lbl_8029C8C8);

    lbl_8029C044 = 0;
    lbl_80262520[3] |= 1;
    lbl_8029C07E = 1;
}
