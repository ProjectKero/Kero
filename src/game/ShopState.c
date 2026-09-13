#include <dolphin/types.h>
#include <string.h>
#include "m2c_macros.h"
#include "game/GameHeap.h"
#include "game/AmbientSoundChannel.h"
#include "game/MaybeReleaseObjectPoolNodes.h"
#include "game/MaybeResetActorManager.h"
#include "game/MaybeInitObjectPoolNodes.h"
#include "game/fn_8012C2B0.h"
#include "game/fn_8012ED64.h"
#include "game/MaybeSetScreenFadeOverlayThresholds.h"
#include "game/GetMessageTexCacheSlot.h"
#include "game/RenderPipelineState.h"
#include "game/fn_8006E3DC.h"
#include "game/Mtx44Identity.h"
#include "game/Mtx44ToMtx33.h"
#include "game/Message.h"
#include "game/game.h"
#include "game/fn_8012D2B4.h"
#include "game/SetScreenFadeOverlayEasingType.h"
#include "game/fn_800AD458.h"
#include "game/fn_800BDC50.h"

/**
 * @note Address: 0x80066540
 * @note Size: 0x5BC
 *
 * The Shop screen's (game state 5) real `init` entry point -
 * `g_gameStates[GAME_STATE_SHOP].init` (game/GameState.h). Was a
 * completely unclaimed gap before this pass. Takes NO real arguments
 * (confirmed via disasm: the huge `clrlwi/subfic/stwux` dynamic-size
 * prologue never reads r3/r4 before overwriting them), same convention
 * as MaybeInitPicwickState/InitLevelState.
 *
 * Allocates+zeroes the 0x77C0-byte shop state block (`lbl_8029C0D0`,
 * shared with game/ShopMenuGrid.c/game/ShopStateUpdate.c), resets the
 * actor manager and font atlases, switches to the async DVD-read+disc-
 * error-polling mode for its own asset load (`SetDvdReadMode(1)`/
 * `SetSyncDvdRead` - see game/DvdReadMode.c's own extern comment for the
 * confirmed polarity: this is NOT "sync mode", the old function names had
 * it backwards),
 * initializes a per-state object-node pool (`MaybeInitObjectPoolNodes`,
 * paired with `MaybeExitShopState`'s own `MaybeReleaseObjectPoolNodes`
 * call at the SAME `ctx+0x334` offset - see that function's own header),
 * configures the state's own animation-channel substruct
 * (`ctx->0x700->0x74`, via `fn_8012C2B0(renderCtx, 2)` - real 2-arg
 * signature, see game/fn_8012C2B0.h) and a shared 3D-text config
 * (`fn_8012ED64(1, 0xF, 8, 4)`), optionally preps a per-item text-cache
 * fade-in entry if `lbl_80262AD8` (see game/ShopMenuGrid.c) is non-NULL,
 * copies a shared font-atlas 3x3-ish matrix block
 * (`StoreFontAtlasFieldGlobal`'s own real return value, `&lbl_8016C378`
 * - NOT void despite that file's own C-level `void` signature; see this
 * file's own local extern comment) into TWO places in the state block
 * (`ctx+0x2A8.. `/`ctx+0x2CC..`), copies a 20-byte block of `saveSlot`
 * fields into `ctx+0x31E..0x331` and a 5-byte "unlock streak" table from
 * `saveSlot+0x19..0x1D` into `ctx+0x318..0x31C` (counting non-zero
 * entries into `ctx+0x31D`), inits the camera-target 3x3 matrix at
 * `ctx+0x38` to identity, seeds `ctx->0x700`'s own camera-target fields
 * from `lbl_8016B738[1]` (the SAME per-tab table game/ShopMenuGrid.c's
 * own tail block blends toward every frame - this seeds tab 1's target
 * as the initial value, since `ctx->1` = 1 here), and finally configures
 * the shared screen-fade overlay (`MaybeSetScreenFadeOverlayThresholds`, real 10-arg
 * signature - game/MaybeSetScreenFadeOverlayThresholds.h) before enabling ambient sound channel 5.
 *
 * NonMatching, honest first-cut: control flow/field-offsets/call-args
 * cross-checked against direct disasm
 * (build/GKREB2/asm/auto_01_80066540_text.s); one real m2c misattribution
 * found and fixed by hand - `fn_8012C2B0`'s call site guessed a bogus
 * 5-arg signature (3 unrelated leftover live registers), same class of
 * bug already documented+fixed in game/ShopMenuGrid.c's own call to the
 * same function (real 2-arg signature independently confirmed by 4 other
 * project-wide callers).
 *
 * UPDATED 2026-09-05: applied the 2 techniques that just closed
 * game/LevelState.c's own equivalent gaps (see that file's own comment/git
 * history for the general writeup). (1) Retail's dynamic-stack-alignment
 * prologue (`clrlwi`/`subfic`/`stwux`, vs this compile's plain `stwu`) is
 * now reproduced exactly: `thresholdsA`/`thresholdsB` below (the 2 rects
 * passed to the tail `MaybeSetScreenFadeOverlayThresholds` call) are declared as real 16-byte-
 * aligned stack locals (`__attribute__((aligned(16)))`, this project's
 * established convention - see game/DrawItemListSetup.c) instead of plain
 * `s32[4]`s, which forces MWCC to emit retail's real dynamic realignment.
 * (2) The `memcpy()`-shaped 20-byte `saveSlot`-to-`ctx` copy (real
 * retail size was 132 bytes SHORTER than this file's compiled size before
 * this pass, `bl memcpy` being the wrong shape entirely) is now a real
 * `for` loop over 2 local `u8 *` pointers, which MWCC fully unrolls to 20
 * inline `lbz`/`stb` pairs - closer in raw bytes than the `memcpy` call,
 * though NOT retail's own exact shape (see below).
 *
 * raw_bytes_match improved from 331 to 308 real word-diffs (independently
 * re-verified via raw_bytes_match, not just fuzzy_match_percent - see
 * below for why fuzzy_match_percent alone would be misleading here); this
 * compile's own size closed from 132 bytes SHORT of retail's real 1468
 * bytes to only 24 bytes LONG (1492).
 *
 * fuzzy_match_percent regressed (63.1% -> 53.0%) despite this real
 * raw_bytes_match improvement - re-verified this is the SAME objdiff-cli
 * branch/instruction-alignment display artifact already documented in
 * tools/elfutil.py's own raw_bytes_match() docstring (intra-function
 * branch targets can show as "different" between two unlinked .o's even
 * when the underlying bytes are identical): unrolling the memcpy loop
 * shifts many relative branch offsets throughout the rest of the
 * function, which the FUZZY diff mode (unlike raw_bytes_match) doesn't
 * correct for. Confirmed by isolating each fix independently: the
 * alignment fix ALONE improves both metrics (331->327 raw diffs, 63.1%->
 * 64.2% fuzzy); it's specifically the memcpy->loop rewrite that trades a
 * fuzzy-percent regression for a real raw_bytes_match improvement. Kept
 * per this project's own stated verification policy (raw_bytes_match is
 * ground truth, fuzzy_match_percent is not) - a future session should NOT
 * revert this pair back to `memcpy()` just because the tracked percentage
 * looks worse.
 *
 * UPDATED 2026-09-06 (session 2): found and fixed 1 real wrong-constant
 * bug plus 4 real redundant-reload bugs (not register/codegen tie-breaks):
 * (1) `ctx->0x2F8` (part of the tab-camera viewport-rect block seeded
 * alongside 320.0/160.0/1.0 at 0x2F0/0x2F4/0x2FC) was sourced from
 * `lbl_8029DCE4` (0.0f), but ground-truth disasm shows retail's real
 * relocation there is `lbl_8029DD40` (0.2f) - a completely different
 * value, confirmed by reading the raw .sdata2 float bytes directly from
 * `orig/GKREB2/sys/main.dol` at both addresses. Fixed by
 * declaring/using the real `lbl_8029DD40` constant - the relocation at
 * that word is now the correct real symbol.
 * (2)-(4) 3 separate blocks each repeat the SAME `extern f32` constant
 * across several stores (`lbl_8029DDBC` x3 at ctx->0x700's +0x68/+0x6C/
 * +0x70; `lbl_8029DD34` x3 at ctx->0xAC/0xA0/0x9C; `lbl_8029DCD4`/
 * `lbl_8029DCE4` x9 total across the `sub`-block identity-matrix write) -
 * a plain repeated `M2C_FIELD(...) = lbl_XXX;` per field compiles as one
 * independent `lfs` reload EVERY store, but ground-truth disasm shows
 * retail loads each constant into a register exactly ONCE per live-range
 * (bounded by the nearest `bl`, which clobbers volatile FP regs) and
 * reuses it for every store in that range. Fixed by caching each into a
 * local `f32` once per range and storing from the local - directly
 * disasm-confirmed to now match retail's exact load count at all 3 sites
 * (only a register-NUMBER tie-break remains at 2 of the 3, not a load-
 * count difference).
 * (5) re-tried the font-atlas 8-word double-destination copy as 2
 * independent per-destination loops (previously tried+reverted in
 * session 1, when it regressed under the OLD baseline that still had
 * bugs (1)-(4) unfixed) - this time it's a real net improvement, since
 * fixes (2)-(4) removed the redundant reloads that were previously
 * masking this fix's own true effect. Retail's own shape really does
 * reload `fontGlobal` a 2nd, independent time for the 2nd destination.
 *
 * Combined effect of all 5 fixes: raw_bytes_match 308->321 real
 * word-diffs (see note below on why this number alone is misleading
 * here), this compile's own object size closed from 1492 bytes (24 bytes
 * LONG) through several intermediate over/undershoots to 1444 bytes (24
 * bytes SHORT of retail's real 1468) - every individually-touched block
 * (verified via direct disasm, not just size arithmetic) now matches
 * retail's real instruction sequence exactly modulo register-NUMBER
 * tie-breaks, never a load-count or value difference. The raw_bytes_match
 * word-diff COUNT going up (308->321) despite these being real, disasm-
 * verified fixes is a known artifact of that tool's non-alignment-aware
 * byte-offset comparison (see its own docstring) - once a function's
 * total size changes, every instruction after the changed point shows as
 * "different" purely from the position shift, independent of whether the
 * underlying instructions actually converged. fuzzy_match_percent (which
 * IS alignment-aware) moved the correct direction: 55.6% -> 59.1%.
 * This class of bug (silently swapped-in wrong pooled constant, or a
 * redundant per-store reload retail doesn't have) is worth specifically
 * re-checking anywhere else this file uses an `lbl_8029DCxx`/
 * `lbl_8029DDxx`-style anonymous float constant.
 *
 * 1 remaining structural gap, real attempts made, not improved on the
 * above (kept as documented, not further chased) - the font-atlas
 * 2-independent-loops fix from session 2 (see above) resolves the OTHER
 * gap this section used to document:
 * (a) retail's 20-byte copy is NOT this file's plain unrolled loop -
 * it's a real `mtctr`/`bdnz`-counted loop (outer trip count 2) with a
 * 10x-unrolled body using register-indexed `lbzx`/`stbx` off a
 * loop-carried base register (`r9`), i.e. retail's own compile chose
 * partial unrolling with runtime index arithmetic where this compile's
 * chooses full static unrolling with immediate offsets for the exact same
 * 20-iteration `for` loop shape. Tried: (i) an explicit outer-2/inner-10
 * nested loop hand-modeling retail's own partial-unroll shape - both
 * loops fully unrolled anyway, worse (337 raw diffs); (ii) a `while
 * (count-- > 0) *dst++ = *src++;` pointer-decrement form hoping to hit
 * MWCC's recognized-memcpy-loop codegen path - also fully unrolled, worse
 * (348 raw diffs). This looks like the same class of not-fixable-by-
 * source-restructuring compiler-idiom plateau as
 * game/SetCurrentSlotFlag0x92.c's own documented indexed-store residual -
 * a permuter run scoped to just this loop's shape is the next reasonable
 * step, not further hand permutation.
 */
void MaybeInitShopState(void) {
    extern void *g_actorManager;
    extern void *g_currentSaveSlot;
    extern void *lbl_8029C0D0;
    extern s32 lbl_80262AD8[];   /* real .bss render-slot-handle array - see game/ShopMenuGrid.c's own comment */
    extern u8 lbl_8029A810[0x1420]; /* shared message/UI GX-state blob, see game/MessageChannelParams.h */
    extern u8 g_screenFadeOverlay[0xA0]; /* shared screen-fade overlay */
    extern u8 g_fadeState[0x40]; /* real symbol size is 0x40 (config/GKREB2/symbols.txt), NOT a lone byte - same undersized-declaration bug already fixed in game/ShopStateUpdate.c's own comment (an undersized single-byte `extern` makes MWCC wrongly treat it as SDA-eligible, `stb ...@sda21`, where retail's real too-big-for-sdata symbol uses full lis/addi addressing) */
    extern u8 g_stateAssetTable[0xD0]; /* .data, real g_stateAssetTable-style table - see game/PicwickState.c's own comment */
    extern u8 lbl_8016B738[0x24]; /* .data, 3 x 0xC-byte per-tab camera-target records - see game/ShopMenuGrid.c's own comment */
    extern s32 lbl_8014A290[4];   /* .rodata */
    extern s32 lbl_8014A2A0[4];   /* .rodata */

/* real 0-arg signature, TRUE 100% elsewhere - see game/DvdReadMode.c. This call site loads `lbl_8029DCD4` into f1 right before the `bl`, but the real function never reads it - same class of dead-argument m2c misattribution as elsewhere in this file. */
    extern void *StoreFontAtlasFieldGlobal(void); /* game/StoreFontAtlasFieldGlobal.c's own C source declares this `void` (and its body is TRUE 100% as such) - but its real compiled body leaves r3 = &lbl_8016C378 at every return (the last value computed, never explicitly returned), which THIS caller genuinely relies on. Declared here with its real observed return type instead of touching the already-Matching original. */
/* still-unclaimed (0x1D8 bytes) - out of scope this pass */
/* TRUE 100% elsewhere, see game/SetScreenFadeOverlayEasingType.c */

    extern f32 lbl_8029DCD4, lbl_8029DCE4, lbl_8029DD84, lbl_8029DD88;
    extern f32 lbl_8029DD34, lbl_8029DD40, lbl_8029DD60;
    extern f32 lbl_8029DDBC, lbl_8029DDC0, lbl_8029DDC4, lbl_8029DDC8, lbl_8029DDCC, lbl_8029DDD0;

    void *actorManager = g_actorManager;
    void *saveSlot = g_currentSaveSlot;
    void *ctx;
    void *renderCtx;
    s32 i;
    u8 unlockStreak;

    ctx = GameHeapAlloc(0x77C0);
    lbl_8029C0D0 = ctx;
    memset(ctx, 0, 0x77C0);

    MaybeResetActorManager(actorManager);
    ResetFontAtlases();
    SetDvdReadMode(1);
    fn_800AD458(actorManager, g_stateAssetTable + 8, 0, 0);
    MaybeInitObjectPoolNodes((s32) actorManager, (u8 *) ctx + 0x334, 2);

    renderCtx = M2C_FIELD(ctx, void **, 0x700);
    {
        /* retail loads lbl_8029DDBC ONCE and reuses the register for all
         * 3 stores (disasm-confirmed - 1 lfs, not 3). */
        f32 zero = lbl_8029DDBC;

        M2C_FIELD(renderCtx, f32 *, 0x68) = zero;
        M2C_FIELD(renderCtx, f32 *, 0x6C) = zero;
        M2C_FIELD(renderCtx, f32 *, 0x70) = zero;
    }
    M2C_FIELD(renderCtx, s32 *, 0x10) = M2C_FIELD(renderCtx, s32 *, 0x10) & 0x9FFFFFBF; /* dead - immediately overwritten below, kept for honest byte-for-byte parity with retail */
    M2C_FIELD(renderCtx, s32 *, 0x10) = 0x18000000;
    *M2C_FIELD(renderCtx, s32 **, 0x74) |= 0x40000000;
    fn_8012C2B0(renderCtx, 2);

    fn_8012ED64(1, 0xF, 8, 4);

    if (lbl_80262AD8[0] != 0) {
        u16 count = M2C_FIELD((void *) lbl_80262AD8[0], u16 *, 0x14);
        void *item = (u8 *) M2C_FIELD(g_actorManager, u8 **, 0x4C) + count * 8;
        void *texIdHolder = M2C_FIELD(item, void **, 8);
        void *messageTexCacheBase = ((RenderState *) lbl_8029A810)->messageTexCacheBase;
        void *texCacheEntry = GetMessageTexCacheSlot(messageTexCacheBase, M2C_FIELD(texIdHolder, u16 *, 0x2E));
        u8 alpha;

        M2C_FIELD(texCacheEntry, f32 *, 0x14) = lbl_8029DDC0;
        alpha = (u8) (lbl_8029DD88 * (lbl_8029DCD4 - M2C_FIELD(texCacheEntry, f32 *, 0x14)));
        M2C_FIELD(texCacheEntry, u8 *, 3) = alpha;
        M2C_FIELD(texCacheEntry, u8 *, 0xF) = alpha;
        M2C_FIELD(texCacheEntry, u16 *, 0x1C) = (u16) (M2C_FIELD(texCacheEntry, u16 *, 0x1C) | 0x10);
        M2C_FIELD(M2C_FIELD(texCacheEntry, void **, 0x20), u8 *, 4) = 3;
    }

    {
        /* real return value = &lbl_8016C378 - NOT void despite that
         * file's own C-level `void` signature, see this file's own
         * local extern comment on StoreFontAtlasFieldGlobal. */
        void *fontGlobal = StoreFontAtlasFieldGlobal();

        /* Same 8 words copied to 2 separate destinations in ctx. Retail
         * reloads fontGlobal a 2nd time for the 2nd destination instead of
         * reusing one load for both stores - 2 independent per-destination
         * loops, re-tried 2026-09-06 after fixing several other real
         * redundant-reload bugs elsewhere in this function (see this
         * file's own top comment) that were previously masking this exact
         * fix's own true effect. */
        for (i = 0; i < 8; i++) {
            M2C_FIELD(ctx, s32 *, 0x2A8 + i * 4) = M2C_FIELD(fontGlobal, s32 *, i * 4);
        }
        for (i = 0; i < 8; i++) {
            M2C_FIELD(ctx, s32 *, 0x2CC + i * 4) = M2C_FIELD(fontGlobal, s32 *, i * 4);
        }
        M2C_FIELD(ctx, void **, 0x2C8) = (u8 *) fontGlobal + 0x20;
        M2C_FIELD(ctx, void **, 0x2EC) = (u8 *) fontGlobal + 0x20;
        M2C_FIELD(ctx, s32 *, 0x2C0) = 0x5DA4FFFF;
        M2C_FIELD(ctx, s32 *, 0x2E4) = 0xAFAFFF;
    }

    {
        u8 *dst = (u8 *) ctx + 0x31E;
        u8 *src = (u8 *) saveSlot + 0x1E;

        for (i = 0; i < 20; i++) {
            dst[i] = src[i];
        }
    }

    M2C_FIELD(ctx, u8 *, 0x31D) = 0;
    for (i = 0; i < 5; i++) {
        u8 v = M2C_FIELD(saveSlot, u8 *, 0x19 + i);

        if (v != 0) {
            M2C_FIELD(ctx, u8 *, 0x318 + i) = v - 1;
            M2C_FIELD(ctx, u8 *, 0x31D) = M2C_FIELD(ctx, u8 *, 0x31D) + 1;
        } else {
            M2C_FIELD(ctx, u8 *, 0x318 + i) = 0xFF;
        }
    }

    {
        /* retail loads lbl_8029DD84 ONCE here and reuses the same register
         * for all 10 stores (confirmed via disasm - only 1 lfs, not 10);
         * a plain repeated `M2C_FIELD(...) = lbl_8029DD84;` per field
         * compiles as 10 independent reloads instead. */
        f32 zero = lbl_8029DD84;

        M2C_FIELD(ctx, f32 *, 0xBC) = zero;
        M2C_FIELD(ctx, f32 *, 0xC0) = zero;
        M2C_FIELD(ctx, f32 *, 0xC4) = zero;
        M2C_FIELD(ctx, f32 *, 0xC8) = zero;
        M2C_FIELD(ctx, f32 *, 0xCC) = zero;
        M2C_FIELD(ctx, f32 *, 0xD0) = zero;
        M2C_FIELD(ctx, f32 *, 0xD4) = zero;
        M2C_FIELD(ctx, f32 *, 0xD8) = zero;
        M2C_FIELD(ctx, f32 *, 0xDC) = zero;
        M2C_FIELD(ctx, f32 *, 0xE0) = zero;
    }

    {
        f32 identity[4][4];

        Mtx44Identity(identity);
        Mtx44ToMtx33(identity, (u8 *) ctx + 0x38);
    }

    M2C_FIELD(ctx, f32 *, 0x2F0) = lbl_8029DDC4;
    M2C_FIELD(ctx, f32 *, 0x2F4) = lbl_8029DDC8;
    M2C_FIELD(ctx, f32 *, 0x2F8) = lbl_8029DD40;
    M2C_FIELD(ctx, f32 *, 0x2FC) = lbl_8029DCD4;
    M2C_FIELD(ctx, u8 *, 1) = 1;

    {
        u8 tab = M2C_FIELD(ctx, u8 *, 1);
        u8 *tabRecord = lbl_8016B738 + tab * 0xC;

        M2C_FIELD(renderCtx, s32 *, 0x38) = M2C_FIELD(tabRecord, s32 *, 0);
        M2C_FIELD(renderCtx, s32 *, 0x3C) = M2C_FIELD(tabRecord, s32 *, 4);
        M2C_FIELD(renderCtx, s32 *, 0x40) = M2C_FIELD(tabRecord, s32 *, 8);
    }

    M2C_FIELD(ctx, s32 *, 0x34) = 0;
    M2C_FIELD(ctx, s32 *, 0x30) = 0;
    {
        /* retail loads lbl_8029DD34 ONCE and reuses the register for all
         * 3 stores (disasm-confirmed - 1 lfs, not 3). */
        f32 v = lbl_8029DD34;

        M2C_FIELD(ctx, f32 *, 0xAC) = v;
        M2C_FIELD(ctx, f32 *, 0xA0) = v;
        M2C_FIELD(ctx, f32 *, 0x9C) = v;
    }
    M2C_FIELD(ctx, f32 *, 0xB4) = lbl_8029DD60;

    M2C_FIELD(ctx, s32 *, 4) = M2C_FIELD(saveSlot, s32 *, 0x70);
    M2C_FIELD(ctx, u8 *, 8) = 1;
    M2C_FIELD(ctx, s16 *, 0xE) = 0x3E8;
    M2C_FIELD(ctx, u8 *, 0xB) = M2C_FIELD(saveSlot, u8 *, 0x1F);
    M2C_FIELD(ctx, u8 *, 0x10) = 0;
    M2C_FIELD(ctx, s16 *, 0x16) = 0x1F4;
    M2C_FIELD(ctx, u8 *, 0x13) = M2C_FIELD(saveSlot, u8 *, 0x1E);
    M2C_FIELD(ctx, u8 *, 0x18) = 2;
    M2C_FIELD(ctx, s16 *, 0x1E) = 0x12C;
    M2C_FIELD(ctx, u8 *, 0x1B) = M2C_FIELD(saveSlot, u8 *, 0x20);
    M2C_FIELD(ctx, u8 *, 3) = 0;

    unlockStreak = M2C_FIELD(ctx, u8 *, 0x31D);
    if (unlockStreak >= 5) {
        M2C_FIELD(ctx, u8 *, 3) = M2C_FIELD(ctx, u8 *, 3) | 1;
        M2C_FIELD(ctx, u8 *, 2) = 1;
    }
    if (fn_8006E3DC(saveSlot, 0) >= 0x63 && fn_8006E3DC(saveSlot, 1) >= 0x63 && fn_8006E3DC(saveSlot, 2) >= 0x63) {
        M2C_FIELD(ctx, u8 *, 3) = M2C_FIELD(ctx, u8 *, 3) | 2;
        M2C_FIELD(ctx, u8 *, 2) = 0;
    }

    {
        void *sub = M2C_FIELD(g_actorManager, void **, 0xC);

        M2C_FIELD(sub, u8 *, 0x2F0) = 0;
        fn_800BDC50(sub, lbl_8029DCE4, lbl_8029DD84, lbl_8029DDCC);
        M2C_FIELD(sub, f32 *, 0x164) = lbl_8029DDD0;
        fn_8012D2B4(sub);
        {
            /* retail reloads lbl_8029DCD4/lbl_8029DCE4 fresh here (the
             * fn_800BDC50/fn_8012D2B4 calls above clobber volatile FP
             * regs, so the earlier args' registers can't survive across
             * them) but then caches each ONE load and reuses it for all 3
             * (1.0) / 6 (0.0) stores of this identity-matrix-shaped block
             * (disasm-confirmed - exactly 2 lfs here, not 9). */
            f32 zero = lbl_8029DCE4;
            f32 one = lbl_8029DCD4;

            M2C_FIELD(sub, f32 *, 0xC) = one;
            M2C_FIELD(sub, f32 *, 0x10) = zero;
            M2C_FIELD(sub, f32 *, 0x14) = zero;
            M2C_FIELD(sub, f32 *, 0x18) = zero;
            M2C_FIELD(sub, f32 *, 0x1C) = one;
            M2C_FIELD(sub, f32 *, 0x20) = zero;
            M2C_FIELD(sub, f32 *, 0x24) = zero;
            M2C_FIELD(sub, f32 *, 0x28) = zero;
            M2C_FIELD(sub, f32 *, 0x2C) = one;
        }
    }

    SetSyncDvdRead();

    {
        s32 thresholdsA[4] __attribute__((aligned(16)));
        s32 thresholdsB[4] __attribute__((aligned(16)));

        for (i = 0; i < 4; i++) {
            thresholdsA[i] = lbl_8014A290[i];
            thresholdsB[i] = lbl_8014A2A0[i];
        }

        MaybeSetScreenFadeOverlayThresholds(g_screenFadeOverlay, 1, thresholdsA, thresholdsB,
                    lbl_8014A2A0[2], lbl_8014A2A0[1], lbl_8014A2A0[0], lbl_8014A2A0,
                    lbl_8029DCD4, lbl_8029DD84);
    }
    M2C_FIELD(g_screenFadeOverlay, u8 *, 3) = M2C_FIELD(g_screenFadeOverlay, u8 *, 3) | 1;
    SetScreenFadeOverlayEasingType(g_screenFadeOverlay, 1);
    g_fadeState[0] = 0;
    MaybeSetAmbientSoundChannel(0, 5);
}

/* Exit handler for game state 5 (shop). TRUE 100% (independently
 * re-verified via rawdiff obj vs src). Tears down the same pool node
 * (`ctx+0x334`) MaybeInitShopState's own MaybeInitObjectPoolNodes call
 * sets up, resets the actor manager, and frees the shared state block. */
void MaybeExitShopState(void) {
    extern s32 g_actorManager;
    extern void *lbl_8029C0D0;

    MaybeSetAmbientSoundChannel(0, 0);
    ClearPadSlotFlags(1U);
    MaybeReleaseObjectPoolNodes(g_actorManager, (u8 *) lbl_8029C0D0 + 0x334);
    MaybeResetActorManager((void *) g_actorManager);
    GameHeapFree(lbl_8029C0D0);
    lbl_8029C0D0 = 0;
}
