#include <dolphin/types.h>
#include "main.h"
#include "game/Scene.h"
#include "m2c_macros.h"
#include "game/ShopMenuGrid.h"
#include "game/Message.h"
#include "game/RenderPipelineState.h"
#include "game/DrawGradientQuad.h"
#include "game/DrawQuad.h"
#include "game/SinCosPoly.h"
#include "game/DrawChampionSceneFrame.h"
#include "game/ScreenFadeOverlay.h"
#include "game/FadeState.h"
#include "game/DrawShopGlowPanelsAndReadouts.h"
#include "game/ShopGridBadgeDraw.h"
#include "game/SetTevPresetA.h"
#include "game/DrawQuadAtCorners.h"
#include "game/DrawMultilineText.h"
#include "game/LanguageStringTables.h"
#include "game/DolphinRuntimeState.h"
#include "game/Actor.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/AmbientSoundChannel.h"
#include "game/TickChampionSceneFrame.h"
#include "game/GetItemPurchaseCount.h"
#include "game/RenderSlotAnim.h"
#include "game/Mtx44ToMtx33.h"
#include "game/Mtx33ToMtx44Alt.h"
#include "game/BuildRotationMatrices.h"
#include "game/UnlockBottleCap.h"
#include <dolphin/pad.h>
#include "game/PlayUISound.h"
#include "game/Mtx44Identity.h"
#include "game/MtxRowConcat.h"
#include "game/AlignedMtx44.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuadAtCorners.h"
#include "game/DrawColoredQuadAtCorners.h"
#include "game/SaveSlotState.h"
#include "game/StateAssetTable.h"
#include "game/StoreFontAtlasFieldGlobal.h"
#include "game/DvdReadMode.h"
#include <string.h>
#include "doom/z_zone.h"
#include "game/ReleaseObjectPoolNodes.h"
#include "game/ResetScene.h"
#include "game/InitObjectPoolNodes.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/GetTextureCacheSlot.h"
#include "game/game.h"
#include "game/UpdateSceneViewProjection.h"
#include "game/SetScreenFadeOverlayEasingType.h"
#include "game/LoadStateScene.h"
#include "game/SetVec3.h"
#include "game/FadeColors.h"
#include "game/Color4f.h"
#include "game/MathConstants.h"

/* Where the shop camera looks for each of the three tabs. */
Vec g_shopTabCameraTargets[3] = {
    { 0.303439975f, 0.710000038f, -0.0700000003f },
    { 0.473439962f, 0.75f, -0.0500000007f },
    { 0.613439918f, 0.710000038f, -0.150000006f },
};

/* TexturedRect[0x35]: REAL, independently confirmed via already-decompiled
 * project source - game/DrawShopGlowPanelsAndReadouts.c, game/ShopGridBadgeDraw.c and
 * game/ShopStateUpdate.c all declare
 * `extern TexturedRect lbl_8016B75C[0x35];` and index it directly
 * (`&lbl_8016B75C[i]`) as a shop-screen icon/digit atlas table. Not a
 * disasm re-derivation - this is the real, already-landed type.
 */
TexturedRect lbl_8016B75C[0x35] = {
    { 0, 0, 128, 64, 4352, 9472, 8448, 11520 },
    { 0, 0, 216, 48, 0, 0, 6912, 1536 },
    { 0, 0, 216, 48, 0, 1536, 6912, 3072 },
    { 0, 0, 216, 48, 6912, 0, 13824, 1536 },
    { 0, 0, 216, 48, 6912, 1536, 13824, 3072 },
    { 0, 0, 360, 72, 0, 4608, 11520, 6912 },
    { 0, 0, 360, 72, 0, 6912, 11520, 9216 },
    { 0, 0, 64, 72, 11520, 4608, 13568, 6912 },
    { 0, 0, 8, 72, 13568, 4608, 13824, 6912 },
    { 0, 0, 40, 72, 13824, 4608, 15104, 6912 },
    { 0, 0, 64, 72, 11520, 6912, 13568, 9216 },
    { 0, 0, 8, 72, 13568, 6912, 13824, 9216 },
    { 0, 0, 40, 72, 13824, 6912, 15104, 9216 },
    { 0, 0, 272, 40, 0, 11776, 8704, 13056 },
    { 0, 0, 32, 32, 13824, 2816, 14848, 3840 },
    { 0, 0, 128, 80, 0, 9216, 4096, 11776 },
    { 0, 0, 80, 40, 8704, 9216, 11264, 10496 },
    { 0, 0, 80, 40, 11264, 9216, 13824, 10496 },
    { 0, 0, 80, 40, 8704, 10496, 11264, 11776 },
    { 0, 0, 80, 40, 11264, 10496, 13824, 11776 },
    { 0, 0, 216, 48, 0, 3072, 6912, 4608 },
    { 0, 0, 216, 48, 6912, 3072, 13824, 4608 },
    { 0, 0, 32, 88, 13824, 0, 14848, 2816 },
    { 0, 0, 8, 88, 14848, 0, 15104, 2816 },
    { 0, 0, 32, 88, 15104, 0, 16128, 2816 },
    { 0, 0, 16, 24, 8704, 11776, 9216, 12544 },
    { 0, 0, 16, 24, 9216, 11776, 9728, 12544 },
    { 0, 0, 16, 24, 9728, 11776, 10240, 12544 },
    { 0, 0, 16, 24, 10240, 11776, 10752, 12544 },
    { 0, 0, 16, 24, 10752, 11776, 11264, 12544 },
    { 0, 0, 16, 24, 11264, 11776, 11776, 12544 },
    { 0, 0, 16, 24, 11776, 11776, 12288, 12544 },
    { 0, 0, 16, 24, 12288, 11776, 12800, 12544 },
    { 0, 0, 16, 24, 12800, 11776, 13312, 12544 },
    { 0, 0, 16, 24, 13312, 11776, 13824, 12544 },
    { 0, 0, 48, 48, 0, 13056, 1536, 14592 },
    { 0, 0, 48, 48, 1536, 13056, 3072, 14592 },
    { 0, 0, 48, 48, 3072, 13056, 4608, 14592 },
    { 0, 0, 48, 48, 4608, 13056, 6144, 14592 },
    { 0, 0, 48, 48, 6144, 13056, 7680, 14592 },
    { 0, 0, 48, 48, 7680, 13056, 9216, 14592 },
    { 0, 0, 48, 48, 9216, 13056, 10752, 14592 },
    { 0, 0, 48, 48, 10752, 13056, 12288, 14592 },
    { 0, 0, 48, 48, 12288, 13056, 13824, 14592 },
    { 0, 0, 48, 48, 0, 14592, 1536, 16128 },
    { 0, 0, 48, 48, 1536, 14592, 3072, 16128 },
    { 0, 0, 48, 48, 3072, 14592, 4608, 16128 },
    { 0, 0, 48, 48, 4608, 14592, 6144, 16128 },
    { 0, 0, 48, 48, 6144, 14592, 7680, 16128 },
    { 0, 0, 48, 48, 7680, 14592, 9216, 16128 },
    { 0, 0, 48, 48, 9216, 14592, 10752, 16128 },
    { 0, 0, 48, 48, 10752, 14592, 12288, 16128 },
    { 0, 0, 48, 48, 12288, 14592, 13824, 16128 },
};

/* TexturedRect[0x12]: REAL, independently confirmed via already-decompiled
 * project source - game/DrawShopGlowPanelsAndReadouts.c declares
 * `extern TexturedRect lbl_8016BAAC[0x12];` and indexes it directly
 * (`&lbl_8016BAAC[i]`) for the shop screen's panel/border quads.
 */
TexturedRect lbl_8016BAAC[0x12] = {
    { 0, 0, 32, 56, 0, 5120, 1024, 8704 },
    { 0, 0, 8, 56, 1024, 5120, 1280, 8704 },
    { 0, 0, 32, 56, 1280, 5120, 2304, 8704 },
    { 0, 0, 32, 80, 0, 0, 1024, 5120 },
    { 0, 0, 8, 80, 1024, 0, 1280, 5120 },
    { 0, 0, 32, 80, 1280, 0, 2304, 5120 },
    { 0, 0, 32, 96, 2304, 0, 3328, 6144 },
    { 0, 0, 8, 96, 3328, 0, 3584, 6144 },
    { 0, 0, 32, 96, 3584, 0, 4608, 6144 },
    { 0, 0, 32, 88, 4608, 0, 5632, 5632 },
    { 0, 0, 8, 88, 5632, 0, 5888, 5632 },
    { 0, 0, 32, 88, 5888, 0, 6912, 5632 },
    { 0, 0, 280, 48, 6912, 0, 15872, 3072 },
    { 0, 0, 40, 40, 5120, 6144, 6400, 8704 },
    { 0, 0, 80, 40, 6912, 3072, 9472, 5632 },
    { 0, 0, 80, 40, 9728, 3072, 12288, 5632 },
    { 0, 0, 80, 40, 12544, 3072, 15104, 5632 },
    { 0, 0, 80, 40, 2304, 6144, 4864, 8704 },
};

/**
 * @note Address: 0x80063D0C
 * @note Size: 0x278
 * @note Match: 99.02% (fuzzy)
 *
 * The Shop screen's (game state 5) real per-frame `update` entry point -
 * `g_gameStates[GAME_STATE_SHOP].update` (game/GameState.h). Was a
 * completely unclaimed gap (no splits.txt/configure.py entry at all)
 * before this pass; split into its own file (address non-contiguous with
 * InitShopState/ExitShopState, game/ShopState.c) - same
 * convention as game/PicwickState_2.c's own UpdatePicwickState.
 *
 * `arg` is forwarded UNCHANGED to `UpdateShopMenuGrid(lbl_8029C0D0,
 * arg)` (game/ShopMenuGrid.c/game/ShopMenuGrid.h) - confirmed via direct
 * disasm (`mr r4, r3` happens before anything else touches r3/r4), the
 * exact "state-block + caller's own arg" forwarding convention
 * UpdatePicwickState already uses for `UpdatePicwickScreenFrame`.
 *
 * After the grid update, if `g_frameUpdateSuspended` (a real, project-wide
 * "hide/suppress this frame's own draw" gate - purpose beyond that
 * unconfirmed) is zero, this function ALSO does the Shop screen's own
 * real per-frame DRAW: resets/binds text render state, paints a solid
 * fullscreen overlay quad (`DrawFullscreenGradientQuad` called with
 * the SAME color for both arguments, so not really a gradient here),
 * calls 2 further draw helpers, both taking just `ctx` - `DrawShopGlowPanelsAndReadouts`
 * (game/DrawShopGlowPanelsAndReadouts.c, a bundle of highlight-glow panels + 2 numeric HUD
 * readouts, left unnamed - see that file's own comment) and
 * `DrawShopGridBadges` (game/ShopGridBadgeDraw.c, per-tab/per-item
 * notification badges) - draws 2 text labels (`DrawMultilineText`),
 * rebinds a texture via
 * `EnableBlendingB`/
 * `BindTextTexture`, and finally spawns a rotating background quad via
 * `DrawQuadAtPointsF` (entry pointer + 8 SinCosPoly-rotated corner
 * coordinates + 1 depth float).
 *
 * NonMatching, control flow/field-offsets/call-args cross-checked against
 * direct disasm (build/GKREB2/asm/auto_01_80063A08_text.s). 2 real m2c
 * call-site misattributions found and fixed by hand in the honest-first-cut
 * pass: `SetFontAtlas` guessed a bogus 2nd arg (real signature is 1-arg,
 * `game/Message.h` - the 2nd register m2c grabbed is just a leftover live
 * value, never read by the real function); `EnableBlendingB` guessed 2
 * bogus args (real signature is 0-arg, TRUE 100% elsewhere - see
 * game/SetTevPresetA.c - the 2 registers m2c grabbed are only used to
 * compute `BindTextTexture`'s own real argument, unrelated to this call).
 * `AdvanceAnimTimerAndEvaluate`-class ps_sub/ps_muls0/ps_add paired-single math is NOT
 * present in this function (SinCosPoly + fctiwz-based float-to-int here
 * decode cleanly via m2c, unlike game/ShopMenuGrid.c's inline blend).
 *
 * Object size matches retail exactly (632 bytes both sides). 4 real
 * bugs found and fixed via ground-truth disasm, in order of impact:
 * (1) `DrawQuadAtPointsF`'s call site was missing an 8th int corner argument -
 * real disasm has exactly 8 `fctiwz` int conversions (the 8th spills to
 * the caller's own outgoing-arg stack slot at r1+0x8, since only 8 GPRs -
 * r3..r10 - cover the entry pointer + first 7), not 7; the missing 8th is
 * `cosScaled + tiltMinus`, the natural 4th corner pairing with the
 * existing `sumA + sinScaled`/`tiltMinus - cosScaled` combos already
 * present. The call's 3 trailing "extra" float args (`sinScaled`/
 * `sumA`/`tiltPlus`) were themselves an m2c misattribution of the SAME
 * class - real retail sets up NO float registers beyond `f1` (the
 * scale) before the `bl`, so those 3 were just live-but-unread leftover
 * registers, not real arguments. Net effect: same 11 total non-entry-
 * pointer args before and after, just a 7-int/4-float split corrected
 * to the real 8-int/1-float one.
 * (2) Retail scales `sinRaw`/`cosRaw` (SinCosPoly's own address-taken
 * outputs) IN PLACE (`stfs` back to the exact same stack slots) rather
 * than into separate `sinScaled`/`cosScaled` locals - the same
 * address-taken-local-reuse convention already established in
 * game/LevelState.c's own comment. Mutating `sinRaw`/`cosRaw` directly
 * also closed the whole-function stack-frame size gap (0x60 vs
 * retail's real 0x70) that the separate locals were hiding.
 * (3) The 2 `DrawMultilineText` calls do NOT share one cached
 * `tableEntry` pointer - retail reloads `g_activeStockedItemTable`
 * fresh and re-derives the index address independently for EACH call
 * (2 separate `lwz ...,g_activeStockedItemTable@sda21`, confirmed via
 * disasm). Recomputing the address inline at each call site instead of
 * caching it in a shared local reproduces that redundant-load shape.
 * (4) `g_fadeState` was declared as a lone `u8`, but its real symbol size
 * is 0x40 (config/GKREB2/symbols.txt) - the undersized declaration made
 * MWCC wrongly treat it as SDA-eligible (a single `lbz ...@sda21`) where
 * retail's real (non-SDA, too-big-for-sdata) symbol uses full `lis`/`lbzu`
 * addressing. Re-declaring it `u8[0x40]` fixed the addressing and
 * closed the function's own length mismatch.
 *
 * `g_activeStockedItemTable` is a real `StockedItemEntry *` (see
 * [[kero_exploded_struct_to_array_pattern]]), indexed as
 * `g_activeStockedItemTable[itemTabByte].name/.desc` rather than a raw
 * `M2C_FIELD((u8*)table + itemTabByte*8, void**, 0/4)` cast - real
 * struct-field indexing reproduces retail's `lwz table@sda21; lwzx`
 * shape better than raw offset math did, not just a cosmetic cleanup.
 *
 * The remaining gap is 2 SEPARATE, already-diagnosed residuals, both
 * the same 2 tie-break classes documented project-wide (see the
 * Register-tiebreak playbook) - none are logic/structure bugs:
 * (a) TWO remaining call sites (the `tab`/`itemTabByte` byte lookup near the
 * top, and the `shape`/`BindTextTexture` double-indirection near
 * `EnableBlendingB`) still derive a pointer as `base + scaledIndex` and then
 * dereference it at a small nonzero constant offset. Retail materializes a
 * real intermediate pointer (`add rX,base,idx`) and does a plain
 * immediate-offset load (`lwz`/`lbz`); this compile's -O4 instead folds
 * the constant offset into the index register and emits a combined
 * indexed load (`lwzx`/`lbzx`). Tried: introducing a real named
 * intermediate pointer local for each (matches source shape already used
 * for 2 of the 3) - MWCC still folds it once the pointer has no OTHER use
 * after the dereference, so this is a genuine value-forwarding
 * optimization tie-break, not a source-shape issue. NOT tried: passing
 * `item` as a real (if dead) 2nd arg to `SetFontAtlas` to force it to
 * survive to a real call boundary - this WOULD very likely close residual
 * (a)'s first instance (it's exactly why the 2nd-arg-guess existed before
 * being corrected to the real 1-arg signature), but would misrepresent
 * `SetFontAtlas`'s own real prototype for a byte-match; left as the
 * documented honesty/byte-match trade-off, not reverted.
 * (b) The `sinRaw`/`cosRaw` reload right after `SinCosPoly` returns lands
 * in `f0`/`f2` swapped from retail (`f2`/`f0`) despite identical stack
 * offsets and identical subsequent evaluation order - tried swapping the
 * local declaration order (fixed the STACK OFFSETS, a real, kept win) and
 * swapping the 2 scaling statements' order (changed the downstream
 * register shape for the worse, reverted) - a genuine register-allocation
 * tie-break, not chased further by hand.
 * A permuter run scoped to just this function is the reasonable next step
 * for (a)/(b), not further hand permutation.
 */
void UpdateShopState(s32 arg) {
    extern void *lbl_8029C0D0; /* shop state block, see game/ShopState.c */
    extern TexturedRect lbl_8016B75C[0x35]; /* .data, a real 0x35-entry TexturedRect atlas table (0x10-byte stride == sizeof(TexturedRect) exactly) - confirmed while landing game/DrawShopGlowPanelsAndReadouts.c/game/ShopGridBadgeDraw.c, which both index this same table; per-entry real meaning still otherwise unconfirmed */


    void *ctx = lbl_8029C0D0;
    f32 angleScale;
    f32 sumA, sumB;

    UpdateShopMenuGrid(ctx, arg);

    if (g_frameUpdateSuspended == 0) {
        f32 cosRaw, sinRaw;
        u8 tab;
        s32 itemTabByte;
        void *item;
        ShapeRecord *shape;

        ResetRenderState();
        SetTextRenderState();
        DrawFullscreenGradientQuad(0x5DA4FFFF, 0x5DA4FFFF);
        DrawShopGlowPanelsAndReadouts(ctx);
        DrawShopGridBadges(ctx);

        /* SetFontAtlas's own real signature is 1-arg (game/Message.h) -
         * `item` below is a real, but DEAD, 2nd argument at this call
         * site (confirmed via disasm: r4 is never read again after the
         * `bl`, and SetFontAtlas's own body never touches r4 either). */
        tab = M2C_FIELD(ctx, u8 *, 1);
        item = (u8 *) ctx + tab * 8;
        itemTabByte = M2C_FIELD(item, u8 *, 8);
        SetFontAtlas(0);

        /* Retail does NOT cache a single `tableEntry` pointer across both
         * calls below - it reloads `g_activeStockedItemTable` fresh and re-derives the
         * index address independently for EACH forward call (confirmed via
         * disasm: 2 separate `lwz ...,g_activeStockedItemTable@sda21` instructions, one
         * per call site). Recomputing the address inline at each call site
         * (instead of a shared local) reproduces that redundant-load shape. */
        DrawMultilineText(0x36, 0x170, 0x12, 0x14, 0,
                                  g_activeStockedItemTable[itemTabByte].name,
                                  0xE758A5FF);
        DrawMultilineText(0x36, 0x185, 0x12, 0x15, 1,
                                  g_activeStockedItemTable[itemTabByte].desc,
                                  0x5757FF);
        RestoreRenderState();
        DrawChampionSceneFrame(g_scene);
        SetTextRenderState();

        shape = g_scene->shapeTable->entries[(g_actorTable[4])->param2].shape;
        EnableBlendingB();
        BindTextTexture(shape->firstPrimitive.textureId);

        SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 1);
        SetTevPresetB(1);

        angleScale = (M2C_FIELD(ctx, u8 *, 0) < 5) ? 9999.0f : 1.0f;
        SinCosPoly(&sinRaw, &cosRaw, M2C_FIELD(ctx, f32 *, 0xA8));
        /* Retail scales sinRaw/cosRaw IN PLACE (stfs back to the exact same
         * stack slots SinCosPoly wrote its outputs to) rather than into
         * separate "scaled" locals - matches this project's established
         * address-taken-local-reuse convention (see game/LevelState.c's own
         * comment). */
        sinRaw *= 24.0f;
        cosRaw *= 24.0f;
        sumA = 498.0f + cosRaw; /* == cosScaled's "outer" corner */
        sumB = 498.0f - cosRaw; /* == cosScaled's "inner" corner */
        {
            f32 tilt = M2C_FIELD(ctx, f32 *, 0xAC);
            f32 tiltMinus = tilt - sinRaw;
            f32 tiltPlus = tilt + sinRaw;
            void *entry = &lbl_8016B75C[M2C_FIELD(ctx, u8 *, 0xA5) + 0x23]; /* see this file's own comment on lbl_8016B75C */

            DrawQuadAtPointsF(entry,
                        (s32) (sumB - sinRaw), (s32) (tiltPlus - cosRaw),
                        (s32) (sumA - sinRaw), (s32) (tiltMinus - cosRaw),
                        (s32) (sumB + sinRaw), (s32) (cosRaw + tiltPlus),
                        (s32) (sumA + sinRaw), (s32) (cosRaw + tiltMinus),
                        angleScale);
        }

        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            DrawScreenFadeOverlay(&g_screenFadeOverlay);
        }
        if (g_fadeState.phase != 0) {
            DrawFadeState(&g_fadeState);
        }
        RestoreRenderState();
        FinishFrameCopy();
    }
}

/**
 * @note Address: 0x80063F84
 * @note Size: 0x16FC
 * @note Match: 91.03% (fuzzy)
 *
 * The Shop screen's (game state 5) real per-frame update core - called
 * directly from `UpdateShopState` (game/ShopStateUpdate.c) as
 * `UpdateShopMenuGrid(lbl_8029C0D0, arg)`, the exact same
 * "state-block + caller's own arg" convention `UpdatePicwickState`
 * uses to forward to its own real update function (`UpdatePicwickScreenFrame`) - see
 * game/PicwickState_2.c. CONFIRMED (not just guessed) once
 * UpdateShopState itself was decompiled this pass: its own real
 * disasm does exactly `r3 = r4 = lbl_8029C0D0; r4 = <own incoming arg>;
 * bl UpdateShopMenuGrid`, matching this file's signature verbatim.
 * NOT unclaimed/unreferenced: this was a completely unclaimed 0x16FC-byte
 * gap in splits.txt (no Object() at all) before this pass, found only by
 * disassembling the raw retail bytes directly and locating its own `bl`
 * from `UpdateShopState`.
 *
 * `arg1` (the outer `for (playerIndex = 0; playerIndex < arg1; playerIndex++)`
 * bound) is a per-active-controller count: player 0 re-reads the cached
 * `g_padStatus` pointer (matching game/GameBoot.c's own convention: it's
 * refreshed once per real frame elsewhere, not here), every other slot
 * re-polls `UpdatePadSystem`. Per player, drives one `ctx` (`arg0`,
 * really an array of per-player shop-menu-state blocks, `arg0 + playerIndex*?`
 * - stride not resolved, only playerIndex==0 confirmed exercised by any
 * known caller) through:
 *
 *  - Stick-driven cursor scrolling: `ctx+0x30`/`ctx+0x34` (X/Y) accumulate
 *    `PadSlot.prevStickX`/`prevStickY` past a +-0x1E deadzone, clamped to
 *    +-0x1F4 - and *reuse the literal PAD_BUTTON_LEFT/RIGHT/DOWN/UP bit
 *    values* (1/2/4/8) as synthetic "phantom d-pad press" flags whenever
 *    an axis' accumulator crosses either threshold, on top of the real
 *    hardware bits already present in `PadSlot.trg`. This is what lets
 *    holding the stick scroll the grid continuously instead of requiring
 *    repeated taps - confirmed via dolphin/pad.h's real PAD_BUTTON_*
 *    values matching exactly.
 *  - A `ctx+0x0` byte mode dispatched through a real 9-entry jump table
 *    (`jumptable_8016BBCC`, cases 0-8: idle/input, several are a
 *    fixed-length open/close animation sequence for the shop UI panel -
 *    confirmed via the many `ctx+0x0 = <next mode>` transitions chained
 *    case-to-case). Case 0 (idle, awaiting input) is the real gate:
 *     - PAD_BUTTON_B -> requests GAME_STATE_WORLD_HUB (back out to
 *       the course/hub screen).
 *     - PAD_BUTTON_X -> requests GAME_STATE_PICWICK (the real, and only
 *       confirmed, entry point into game state 4 found this session -
 *       RequestPicwickTransition's own wrapper has zero real
 *       callers, see that file's own comment).
 *     - PAD_BUTTON_A -> attempts to buy the currently-selected grid item
 *       (checked against `g_currentSaveSlot+0x70`, a money/points
 *       total), advancing to mode 2 (a purchase-animation sequence) on
 *       success.
 *     - Otherwise, d-pad/phantom bits move the grid cursor
 *       (`ctx+0x1`=row, `ctx+0x2`=column-ish flag) with a real bought/
 *       cooldown gate (`ctx+0x3`) before allowing further movement.
 *  - Per-item cursor-highlight easing (`ctx+0xE4..0xE9` etc, scaled by
 *    `255.0f`) and a real inline paired-single position-blend,
 *    hand-transcribed as an `asm{}` block (m2c can't decode ps_sub/
 *    ps_muls0/ps_add - kero_ps_math_asm_blocks memory; established
 *    convention, see game/FrontEnd.c's own
 *    ScaleBoxAboutCenterAndDraw / game/DrawText.c's scale-about-pivot
 *    transform) directly from disasm at 0x800655A4-0x800655F0, followed
 *    by a call into `AdvanceAnimTimerAndEvaluate` (confirmed via direct disasm to be a
 *    SEPARATE, genuinely 2-arg call - `ctx`/`255.0f` - not part of
 *    the blend itself; see that function's own header for what's
 *    confirmed of its body). CONFIRMED REAL BUG found via this
 *    transcription: a prior scalar port blended a bogus 4TH field
 *    (renderCtx+0x44, sourced from target+0xC) that doesn't exist -
 *    retail's real Vec3 blend only ever touches renderCtx+0x38/+0x3C/
 *    +0x40 against `g_shopTabCameraTargets`'s own real 3-float (0xC-byte) per-tab
 *    record; `target+0xC` was actually reading/writing the NEXT tab's
 *    own first field. See the blend's own inline comment for the full
 *    writeup.
 *
 * NonMatching, honest first-cut: real control flow, field offsets, and
 * call arguments cross-checked against direct disasm
 * (build/GKREB2/asm/auto_01_80063A08_text.s) and 2 established real
 * signatures already confirmed elsewhere in this codebase
 * (ConcatMtx44/Mtx44Identity - see game/RenderPipeline.c/game/AllocTask.c),
 * PLUS several more m2c argument-count misattributions found and fixed by
 * hand: GetItemPurchaseCount's 2 single-arg-looking call sites are both missing
 * their real 1st arg, `g_currentSaveSlot`, silently reused from far
 * earlier in the function (same class of bug as
 * game/OptionsLanguageSetting.c's documented ConfigurePadRepeatState case);
 * SwitchAnimChannel's call site guessed a bogus 5-arg signature (real signature
 * is 2-arg, `(ctx, mode)`, already independently confirmed by 4 other
 * callers project-wide - see include/game/SwitchAnimChannel.h); AdvanceAnimTimerAndEvaluate's
 * call site guessed 2 more bogus args on top of a wrong 2nd-arg value.
 * `fn_80069B20`/`fn_80069B6C` are now `Mtx44ToMtx33`/`Mtx33ToMtx44Alt`
 * (`Alt` because game/Mtx33ToMtx44.c already owns the plain name for a
 * different real function at a different address - see
 * game/Mtx44Mtx33Convert.c); `RotYXZToMtx44` is now decompiled alongside
 * its retail-contiguous twin `RotZXYToMtx44` in game/BuildRotationMatrices.c;
 * `TickChampionSceneFrame`/`GetItemPurchaseCount`/`UnlockBottleCap`/`SwitchAnimChannel` all have real,
 * project-wide-confirmed signatures via their own shared headers.
 * `AdvanceAnimTimerAndEvaluate` remains only signature-confirmed (its own body depends on
 * 3 more still-unclaimed keyframe-table helpers, fn_8012AD28/fn_8012A8F0/
 * fn_8012AB2C, not chased this pass).
 *
 * Cases 2/3's "anchor" lookup is `g_actorTable[itemId + 10]`
 * (itemId = `ctx[tab*8+8]`), not the `&g_actorTable +
 * ctx[tab*8+8]*8` a prior guess assumed - confirmed via direct disasm
 * at 0x800643ac/0x800644f8: the real address is `&g_actorTable
 * + itemId*4 + 0x28`, and since 0x28 bytes = 10 `s32` elements and
 * `g_actorTable` is the SAME 640-entry `s32[]` render-slot-
 * handle array the `ActorEventHandlerCluster_*.c` files already
 * established (not a separate single-pointer "per-item render-slot
 * table"), no `M2C_FIELD`/`+0x28` cast is needed. Declaring the extern
 * as `s32[]` instead of `void *` also fixed MWCC wrongly treating the
 * old 4-byte declaration as small-data-eligible - `&g_actorTable`
 * is far outside SDA/SDA2's +-32KB reach, so it needs a real `lis`/
 * `addi` pair, not `R_PPC_EMB_SDA21`. (`ShopState.c`/`ShopStateUpdate.c`
 * still use the old `extern void *g_actorTable` local
 * declaration and haven't been re-checked against this array type.)
 *
 * NonMatching, object size 0x16A8 vs retail's real 0x16FC (still not
 * byte-exact - this function is too large for one pass to close fully).
 * Real, confirmed fixes landed via ground-truth disasm + a static
 * per-symbol usage-count audit (retail's relocation/load count vs
 * ours, not just a positional diff):
 *  - The paired-single position-blend (see above) transcribed as a real
 *    `asm{}` block, which also fixed the bogus-4th-field bug documented
 *    in that block's own comment.
 *  - `g_currentSaveSlot` is NOT cached into one function-top local -
 *    retail's disasm reloads it fresh via `@sda21` at multiple points
 *    (8 distinct relocations in retail; this compile now reloads it 18
 *    times, closer to retail's real non-cached shape than a single
 *    cache would be, though not yet an exact match - a
 *    register-allocation/scheduling residual, not chased further).
 *  - The post-switch "item price/afford state" block gates on
 *    `ctx->3 == 3`, and its `else` side is itself split on `ctx->2`
 *    into 2 STATICALLY separate (byte-identical)
 *    `GetItemPurchaseCount(g_currentSaveSlot, item->0)`-then-threshold blocks -
 *    this function has 5 real `GetItemPurchaseCount` call sites total, not 4.
 *    `ctx->2` doesn't change the outcome (both branches compute the
 *    same result) but is reproduced verbatim since retail's own
 *    compiled code genuinely branches on it rather than folding the
 *    duplicate away.
 *  - CONFIRMED REAL BRANCH-DUPLICATION BUG (the dominant remaining
 *    fix): the highlight-quantize `for(i<4)`/`selected!=0` pair AND the
 *    entire `switch(ctx->3)` 6-field highlight-ease block were each
 *    written as "compute all deltas, then ONE shared clamp+quantize-
 *    to-byte tail" - clean, DRY C, but structurally wrong. Retail
 *    inlines the clamp-then-quantize-then-store step INSIDE every
 *    branch/case, duplicated once per branch (case 0's if/else each
 *    get their own full copy of all 4 fields' clamp+quantize,
 *    converging on a shared tail ONLY for the 2 fields computed
 *    identically either way; cases 1/2/3 each inline all 6 fields with
 *    zero sharing - 24 quantize sites total, not 6). Rewrote both
 *    blocks to duplicate the clamp+quantize per-branch (see each
 *    block's own inline comment).
 *  - A SEPARATE branch-duplication+expression-form bug in the "16
 *    near-identical ease field toward 0" block: retail's real disasm is
 *    a 16x fully-unrolled sequence with NO loop and NO array at all - a
 *    `for`-over-array port compiles to a completely different shape
 *    (MWCC hoists the array's element values into extra callee-saved
 *    GPRs at function ENTRY, a bogus prologue insert). Also fixed the
 *    expression form itself: `-((factor*v) - v)` compiles to a separate
 *    fmuls+fsubs+fneg, while the algebraically-identical `v - factor*v`
 *    matches retail's real single fused `fnmsubs` instruction.
 *  - Retail's real prologue caches 3 heavily-reused `.sdata2` float
 *    constants (`one`/`easeFactor`/`wrapDelta`) into callee-saved FP
 *    registers ONCE, before the per-player loop even starts - confirmed
 *    via the real prologue saving 4 FP registers, not 1, and via the
 *    same 16-byte dynamic-stack-realignment prologue shape (`clrlwi/
 *    subfic/stwux`) caused by the local `tmp0`-`tmp3` Mtx44 scratch
 *    buffers needing `__attribute__((aligned(16)))` (this project's
 *    established convention). Declared `one`/`easeFactor`/`wrapDelta`
 *    as real function-top locals initialized before the loop, replacing
 *    ~23 scattered direct `lbl_XXX` references throughout. Tried the
 *    same caching for `g_currentSaveSlot` (retail's prologue DOES
 *    preload it once into r30) - this regresses (worse than the
 *    direct-reference version), since it's a `void *` GLOBAL/BSS
 *    pointer read repeatedly across widely-separated call sites
 *    (reloaded after intervening clobbers), unlike the 3 `.sdata2`
 *    CONSTANTS above which have no aliasing risk - the two cases only
 *    look analogous because both appear "preloaded at entry" in
 *    retail's own prologue.
 *  - 2 more redundant-reload bugs found via the same usage-count audit:
 *    case 2's `else if (ctx->0x310 < 0.03f) {...}` branch
 *    reloaded `0.02f` separately for its 2 stores (fixed with a
 *    local `delta`); more subtly, `0.03f` ITSELF was reloaded a
 *    3rd time in the final `else` branch's own 2 uses, even though
 *    retail loads it exactly ONCE for the `else if` condition test,
 *    with that register surviving untouched into the `else` branch.
 *    Fixed by restructuring into a nested `if { } else { threshold =
 *    ...; if { } else { } }` - the LIVE RANGE needed to span both the
 *    condition test and the final `else` branch, not just a plain
 *    local-cache-in-place fix. Case 3's sibling `else if` does NOT need
 *    the same treatment (its own `else` branch never references the
 *    loop's shared constant at all - a real structural difference).
 *  - The per-frame `pad0 = (playerIndex > 0) ? UpdatePadSystem(0) :
 *    g_padStatus;` followed by a single shared `arg0->0x20 = pad0;`
 *    store is clean C, but retail's disasm duplicates the store into
 *    each branch instead. Fixed by duplicating the store into both
 *    arms.
 *
 * Remaining gap: small residual one-sided disasm chunks (an
 * indexed-vs-immediate-offset addressing choice in case 8's counter-
 * increment block, and `selected` re-derived fresh vs reused from its own
 * cached local at one `if` check) - real register/addressing-mode
 * tie-breaks, not chased further. Plus the `jumptable_8016BBCC` vs an anonymous compiler-
 * local jump-table symbol naming difference (an objdiff-cli symbol-
 * identity false-positive - the real jump table's own byte content,
 * game/sweep_data/sweep_data_8016A5F8.c's `jumptable_8016BBCC`, is
 * independently confirmed correct).
 */
void UpdateShopMenuGrid(void *arg0, s32 arg1) {
    extern s8 lbl_8029C0C4;
    /* .bss render-slot-handle array (640 s32 entries, 0xA00 bytes total) -
     * the SAME array ActorEventHandlerCluster_*.c already established as
     * `extern s32 g_actorTable[]` (see e.g. game/ActorEventHandlerCluster_8002DC24.c's
     * own comment: "a real .bss array, 0xA00 bytes = 640 s32 entries").
     * This function's own real disasm confirms it: `&g_actorTable +
     * itemId*4 + 0x28` is just `&g_actorTable[itemId + 10]` (0x28/4 = 10)
     * - a flat index into the SAME array, not a separate "+0x28 field of
     * a per-item struct" as a prior guess in this file assumed. Slot
     * [itemId+10]'s value is itself a render-slot handle/pointer (cast to
     * `void *` below), later dereferenced for ITS OWN +0x3C field - see
     * `anchor` below. */


    s32 playerIndex;
    void *ctx;
    void *pad;
    PadSlot *pad0;
    s32 inputBits;
    s32 x, y;
    u8 mode;
    s32 i;
    void *item;
    f32 one, easeFactor, wrapDelta;

    /* Local Mtx44/quaternion-ish scratch used only by mode 6's camera-pan
     * animation below - real per-field layout not independently resolved. */
    AlignedMtx44 tmp0;
    AlignedMtx44 tmp1;
    AlignedMtx44 tmp2;
    AlignedMtx44 tmp3;

    /* These 3 constants are cached into callee-saved FP registers (f29/
     * f31/f28) ONCE here, before the per-player loop even starts, and
     * reused for the whole function - confirmed via direct disasm of the
     * real prologue (0x80063f84-0x80063fd0): retail loads `one`/
     * `easeFactor`/`wrapDelta` right after the register-save sequence,
     * not at each individual use site. `one` (1.0f) alone is referenced
     * ~20 times throughout this function (every clamp-to-max site), so
     * MWCC's real compile keeps it resident across the entire loop rather
     * than reloading it from .sdata2 at each site - this ALSO explains
     * why this function's real prologue saves 4 FP registers (f28-f31),
     * not the 1 (f31) a compile without this caching produces. */
    one = 1.0f;
    easeFactor = 0.2f;
    wrapDelta = 0.0078125f;

    for (playerIndex = 0; playerIndex < arg1; playerIndex++) {
        if (playerIndex > 0) {
            pad0 = UpdatePadSystem(0);
            M2C_FIELD(arg0, void **, 0x20) = pad0;
        } else {
            pad0 = g_padStatus;
            M2C_FIELD(arg0, void **, 0x20) = pad0;
        }
        M2C_FIELD(arg0, void **, 0x24) = UpdatePadSystem(1);
        M2C_FIELD(arg0, void **, 0x28) = UpdatePadSystem(2);
        M2C_FIELD(arg0, void **, 0x2C) = UpdatePadSystem(3);

        pad = M2C_FIELD(arg0, void **, 0x20);
        inputBits = M2C_FIELD(pad, s32 *, 8); /* PadSlot.trg */

        if ((s8) M2C_FIELD(pad, u8 *, 0xE) < -0x1E) { /* prevStickX */
            if (M2C_FIELD(arg0, s32 *, 0x30) == 0) {
                inputBits |= PAD_BUTTON_LEFT;
            }
            M2C_FIELD(arg0, s32 *, 0x30) = (s32) ((s8) M2C_FIELD(pad, u8 *, 0xE) + M2C_FIELD(arg0, s32 *, 0x30) + 0x1E);
        } else if ((s8) M2C_FIELD(pad, u8 *, 0xE) > 0x1E) {
            if (M2C_FIELD(arg0, s32 *, 0x30) == 0) {
                inputBits |= PAD_BUTTON_RIGHT;
            }
            M2C_FIELD(arg0, s32 *, 0x30) = (s32) (((s8) M2C_FIELD(pad, u8 *, 0xE) + M2C_FIELD(arg0, s32 *, 0x30)) - 0x1E);
        } else {
            M2C_FIELD(arg0, s32 *, 0x30) = 0;
        }

        if ((s8) M2C_FIELD(pad, u8 *, 0xF) < -0x1E) { /* prevStickY */
            if (M2C_FIELD(arg0, s32 *, 0x34) == 0) {
                inputBits |= PAD_BUTTON_DOWN;
            }
            M2C_FIELD(arg0, s32 *, 0x34) = (s32) ((s8) M2C_FIELD(pad, u8 *, 0xF) + M2C_FIELD(arg0, s32 *, 0x34) + 0x1E);
        } else if ((s8) M2C_FIELD(pad, u8 *, 0xF) > 0x1E) {
            if (M2C_FIELD(arg0, s32 *, 0x34) == 0) {
                inputBits |= PAD_BUTTON_UP;
            }
            M2C_FIELD(arg0, s32 *, 0x34) = (s32) (((s8) M2C_FIELD(pad, u8 *, 0xF) + M2C_FIELD(arg0, s32 *, 0x34)) - 0x1E);
        } else {
            M2C_FIELD(arg0, s32 *, 0x34) = 0;
        }

        x = M2C_FIELD(arg0, s32 *, 0x30);
        if (x < -0x1F4) {
            inputBits |= PAD_BUTTON_LEFT;
            M2C_FIELD(arg0, s32 *, 0x30) = x + 0xC8;
        } else if (x > 0x1F4) {
            inputBits |= PAD_BUTTON_RIGHT;
            M2C_FIELD(arg0, s32 *, 0x30) = x - 0xC8;
        }
        y = M2C_FIELD(arg0, s32 *, 0x34);
        if (y < -0x1F4) {
            inputBits |= PAD_BUTTON_DOWN;
            M2C_FIELD(arg0, s32 *, 0x34) = y + 0xC8;
        } else if (y > 0x1F4) {
            inputBits |= PAD_BUTTON_UP;
            M2C_FIELD(arg0, s32 *, 0x34) = y - 0xC8;
        }

        mode = M2C_FIELD(arg0, u8 *, 0);
        switch (mode) {
        case SHOP_GRID_MODE_IDLE: /* idle - awaiting input */
            if (inputBits & PAD_BUTTON_B) {
                PlayUISound(0x17B);
                g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
                g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            } else if (inputBits & PAD_BUTTON_X) {
                PlayUISound(0x187);
                lbl_8029C0C4 = 1;
                g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                g_nextGameStateIndex = GAME_STATE_PICWICK;
            } else if (inputBits & PAD_BUTTON_A) {
                item = (u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 1) * 8);
                if (M2C_FIELD(item, u8 *, 9) == 0) {
                    u16 price = M2C_FIELD(item, u16 *, 0xE);
                    M2C_FIELD(g_currentSaveSlot, u32 *, 0x70) = M2C_FIELD(g_currentSaveSlot, u32 *, 0x70) - price;
                    M2C_FIELD(arg0, u8 *, 0) = SHOP_GRID_MODE_UNKNOWN_2;
                    M2C_FIELD(arg0, f32 *, 0x30C) = 0.23333335f;
                    M2C_FIELD(arg0, f32 *, 0x310) = 0.0f;
                    SwitchAnimChannel(M2C_FIELD(arg0, void **, 0x700), 3);
                } else {
                    PlayUISound(0x17C);
                }
            } else {
                if (inputBits & PAD_BUTTON_UP) {
                    if (M2C_FIELD(arg0, u8 *, 2) != 0 && M2C_FIELD(arg0, u8 *, 3) == 0) {
                        M2C_FIELD(arg0, u8 *, 2) = 0;
                        PlayUISound(0x184);
                    } else {
                        PlayUISound(0x17C);
                    }
                }
                if (inputBits & PAD_BUTTON_DOWN) {
                    if (M2C_FIELD(arg0, u8 *, 2) == 0 && M2C_FIELD(arg0, u8 *, 3) == 0) {
                        M2C_FIELD(arg0, u8 *, 2) = 1;
                        PlayUISound(0x184);
                    } else {
                        PlayUISound(0x17C);
                    }
                }
                if (inputBits & PAD_BUTTON_LEFT) {
                    if (M2C_FIELD(arg0, u8 *, 1) != 0) {
                        M2C_FIELD(arg0, u8 *, 1) = M2C_FIELD(arg0, u8 *, 1) - 1;
                        PlayUISound(0x184);
                    } else {
                        PlayUISound(0x17C);
                    }
                }
                if (inputBits & PAD_BUTTON_RIGHT) {
                    if (M2C_FIELD(arg0, u8 *, 1) < 2) {
                        M2C_FIELD(arg0, u8 *, 1) = M2C_FIELD(arg0, u8 *, 1) + 1;
                        PlayUISound(0x184);
                    } else {
                        PlayUISound(0x17C);
                    }
                }
            }
            break;
        case SHOP_GRID_MODE_UNKNOWN_1:
            if (M2C_FIELD(arg0, f32 *, 0x30C) > 0.0f) {
                M2C_FIELD(arg0, f32 *, 0x30C) = M2C_FIELD(arg0, f32 *, 0x30C) - (1.0f / 30.0f);
            } else {
                u32 price = M2C_FIELD(g_currentSaveSlot, u32 *, 0x70);
                if (M2C_FIELD(arg0, u32 *, 4) > price) {
                    PlayUISound(0x42);
                    M2C_FIELD(arg0, u32 *, 4) = M2C_FIELD(arg0, u32 *, 4) - 0x64;
                    M2C_FIELD(arg0, f32 *, 0x30C) = (1.0f / 15.0f);
                } else {
                    M2C_FIELD(arg0, u32 *, 4) = price;
                    M2C_FIELD(arg0, f32 *, 0x30C) = 0.23333335f;
                    M2C_FIELD(arg0, f32 *, 0x310) = 0.0f;
                    M2C_FIELD(arg0, u8 *, 0) = SHOP_GRID_MODE_IDLE;
                }
            }
            break;
        case SHOP_GRID_MODE_UNKNOWN_2: {
            u8 itemId = M2C_FIELD(arg0, u8 *, (M2C_FIELD(arg0, u8 *, 1) * 8) + 8);
            Actor *anchor = g_actorTable[itemId + 10];
            if (M2C_FIELD(arg0, f32 *, 0x30C) > 0.0f) {
                M2C_FIELD(arg0, f32 *, 0x30C) = M2C_FIELD(arg0, f32 *, 0x30C) - (1.0f / 30.0f);
                if (M2C_FIELD(arg0, f32 *, 0x30C) <= 0.0f) {
                    PlayUISound(0x3F);
                }
            } else {
                /* retail loads 0.03f ONCE (for the `< threshold`
                 * test below) and reuses the SAME register in the final
                 * `else` branch's own 2 uses (disasm-confirmed - 1 lfs
                 * total across all of this if/else-if/else, not 3) -
                 * restructured as a nested if/else (instead of else-if)
                 * so `threshold`'s scope/live-range matches retail's real
                 * conditional-load timing (only evaluated when the first
                 * branch above is false, unlike a function-top cache). */
                f32 threshold = 0.03f;

                if (M2C_FIELD(arg0, f32 *, 0x310) < threshold) {
                    /* retail loads 0.02f ONCE and reuses the
                     * register for both stores (disasm-confirmed - 1 lfs,
                     * not 2). */
                    f32 delta = 0.02f;

                    M2C_FIELD(arg0, f32 *, 0x310) = M2C_FIELD(arg0, f32 *, 0x310) + delta;
                    M2C_FIELD(anchor, f32 *, 0x3C) = M2C_FIELD(anchor, f32 *, 0x3C) - delta;
                } else {
                    M2C_FIELD(anchor, f32 *, 0x3C) = M2C_FIELD(anchor, f32 *, 0x3C) + (threshold - M2C_FIELD(arg0, f32 *, 0x310));
                    M2C_FIELD(arg0, f32 *, 0x310) = threshold;
                    M2C_FIELD(arg0, f32 *, 0x30C) = 0.10000001f;
                    M2C_FIELD(arg0, u8 *, 0) = SHOP_GRID_MODE_UNKNOWN_3;
                    M2C_FIELD(arg0, f32 *, 0x314) = 0.0f;
                    M2C_FIELD(arg0, f32 *, 0x2F0) = 500.0f;
                    M2C_FIELD(arg0, f32 *, 0x2F4) = 250.0f;
                    M2C_FIELD(arg0, f32 *, 0x2F8) = 0.664f;
                    M2C_FIELD(arg0, f32 *, 0x2FC) = one;
                    M2C_FIELD(arg0, f32 *, 0xAC) = 200.0f;
                    M2C_FIELD(arg0, f32 *, 0xB4) = 8450.0f;
                    M2C_FIELD(arg0, f32 *, 0xB0) = 0.0f;
                    M2C_FIELD(arg0, u8 *, 0xA5) = M2C_FIELD(arg0, u8 *, (M2C_FIELD(arg0, u8 *, 1) * 8) + 8);
                }
            }
            break;
        }
        case SHOP_GRID_MODE_UNKNOWN_3: {
            void *anchor;
            M2C_FIELD(arg0, f32 *, 0xA8) = M2C_FIELD(arg0, f32 *, 0xA8) + 0.6f;
            if (M2C_FIELD(arg0, f32 *, 0xA8) > 6.281853f) {
                M2C_FIELD(arg0, f32 *, 0xA8) = M2C_FIELD(arg0, f32 *, 0xA8) - 6.281853f;
            }
            M2C_FIELD(arg0, f32 *, 0xAC) = M2C_FIELD(arg0, f32 *, 0xAC) + 20.000002f;
            if (M2C_FIELD(arg0, f32 *, 0xAC) >= 321.0f) {
                M2C_FIELD(arg0, f32 *, 0xAC) = 321.0f;
            }
            {
                u8 itemId = M2C_FIELD(arg0, u8 *, (M2C_FIELD(arg0, u8 *, 1) * 8) + 8);
                anchor = g_actorTable[itemId + 10];
            }
            if (M2C_FIELD(arg0, f32 *, 0x30C) > 0.0f) {
                M2C_FIELD(arg0, f32 *, 0x30C) = M2C_FIELD(arg0, f32 *, 0x30C) - (1.0f / 30.0f);
            } else if (M2C_FIELD(arg0, f32 *, 0x310) > 0.0f) {
                /* retail loads 0.02f ONCE and reuses the register
                 * for both stores (disasm-confirmed - 1 lfs, not 2). */
                f32 delta = 0.02f;

                M2C_FIELD(arg0, f32 *, 0x310) = M2C_FIELD(arg0, f32 *, 0x310) - delta;
                M2C_FIELD(anchor, f32 *, 0x3C) = M2C_FIELD(anchor, f32 *, 0x3C) + delta;
            } else {
                M2C_FIELD(anchor, f32 *, 0x3C) = M2C_FIELD(anchor, f32 *, 0x3C) - M2C_FIELD(arg0, f32 *, 0x310);
                M2C_FIELD(arg0, u8 *, 0) = SHOP_GRID_MODE_UNKNOWN_4;
                M2C_FIELD(arg0, f32 *, 0x310) = 0.0f;
                PlayUISound(0x46);
            }
            M2C_FIELD(arg0, f32 *, 0x314) = M2C_FIELD(arg0, f32 *, 0x314) + 1.2f;
            M2C_FIELD(arg0, f32 *, 0x2F4) = M2C_FIELD(arg0, f32 *, 0x2F4) + M2C_FIELD(arg0, f32 *, 0x314);
            if (M2C_FIELD(arg0, f32 *, 0x2F4) >= 365.0f) {
                M2C_FIELD(arg0, f32 *, 0x2F4) = 365.0f;
            }
            break;
        }
        case SHOP_GRID_MODE_UNKNOWN_4:
            M2C_FIELD(arg0, f32 *, 0xA8) = M2C_FIELD(arg0, f32 *, 0xA8) + 0.6f;
            if (M2C_FIELD(arg0, f32 *, 0xA8) > 6.281853f) {
                M2C_FIELD(arg0, f32 *, 0xA8) = M2C_FIELD(arg0, f32 *, 0xA8) - 6.281853f;
            }
            M2C_FIELD(arg0, f32 *, 0xAC) = M2C_FIELD(arg0, f32 *, 0xAC) + 20.000002f;
            if (M2C_FIELD(arg0, f32 *, 0xAC) >= 356.0f) {
                M2C_FIELD(arg0, f32 *, 0xAC) = 356.0f;
                M2C_FIELD(arg0, f32 *, 0x30C) = (1.0f / 6.0f);
                M2C_FIELD(arg0, u8 *, 0) = SHOP_GRID_MODE_UNKNOWN_5;
            }
            M2C_FIELD(arg0, f32 *, 0x314) = M2C_FIELD(arg0, f32 *, 0x314) + 1.2f;
            M2C_FIELD(arg0, f32 *, 0x2F4) = M2C_FIELD(arg0, f32 *, 0x2F4) + M2C_FIELD(arg0, f32 *, 0x314);
            if (M2C_FIELD(arg0, f32 *, 0x2F4) >= 365.0f) {
                M2C_FIELD(arg0, f32 *, 0x2F4) = 365.0f;
            }
            break;
        case SHOP_GRID_MODE_UNKNOWN_5:
            M2C_FIELD(arg0, f32 *, 0xB4) = (0.3f * (8400.0f - M2C_FIELD(arg0, f32 *, 0xB4))) + M2C_FIELD(arg0, f32 *, 0xB4);
            M2C_FIELD(arg0, f32 *, 0xB0) = M2C_FIELD(arg0, f32 *, 0xB0) + 0.8000001f;
            M2C_FIELD(arg0, f32 *, 0xAC) = M2C_FIELD(arg0, f32 *, 0xAC) + M2C_FIELD(arg0, f32 *, 0xB0);
            M2C_FIELD(arg0, f32 *, 0xA8) = -((60.0f * (easeFactor * M2C_FIELD(arg0, f32 *, 0xA8)) * (1.0f / 30.0f)) - M2C_FIELD(arg0, f32 *, 0xA8));
            if (M2C_FIELD(arg0, f32 *, 0xAC) >= 424.0f) {
                M2C_FIELD(arg0, f32 *, 0xAC) = 424.0f;
                M2C_FIELD(arg0, f32 *, 0x30C) = (1.0f / 3.0f);
                M2C_FIELD(arg0, u8 *, 0) = SHOP_GRID_MODE_CAMERA_PAN;
            }
            break;
        case SHOP_GRID_MODE_CAMERA_PAN:
            Mtx33ToMtx44Alt(tmp3.m, (f32 (*)[3]) ((u8 *) arg0 + 0x38));
            RotYXZToMtx44(tmp2.m, -DEG_TO_RAD(48.0f), 0.0f, 0.0f);
            ConcatMtx44(tmp1.m, tmp3.m, tmp2.m);
            Mtx44ToMtx33(tmp1.m, (f32 (*)[3]) ((u8 *) arg0 + 0x38));
            M2C_FIELD(arg0, f32 *, 0x2F4) = M2C_FIELD(arg0, f32 *, 0x2F4) + 3.5f;
            M2C_FIELD(arg0, f32 *, 0x2F8) = M2C_FIELD(arg0, f32 *, 0x2F8) - 0.0009f;
            M2C_FIELD(arg0, f32 *, 0x2FC) = M2C_FIELD(arg0, f32 *, 0x2FC) + 0.04f;
            M2C_FIELD(arg0, f32 *, 0x30C) = M2C_FIELD(arg0, f32 *, 0x30C) - (1.0f / 30.0f);
            if (M2C_FIELD(arg0, f32 *, 0x30C) <= 0.0f) {
                Mtx44Identity(tmp0.m);
                Mtx44ToMtx33(tmp0.m, (f32 (*)[3]) ((u8 *) arg0 + 0x38));
                M2C_FIELD(arg0, f32 *, 0x2F4) = 420.0f;
                M2C_FIELD(arg0, f32 *, 0x2F8) = 0.6f;
                M2C_FIELD(arg0, f32 *, 0x30C) = (1.0f / 3.0f);
                M2C_FIELD(arg0, u8 *, 0) = SHOP_GRID_MODE_UNKNOWN_7;
            }
            break;
        case SHOP_GRID_MODE_UNKNOWN_7:
            M2C_FIELD(arg0, f32 *, 0x30C) = M2C_FIELD(arg0, f32 *, 0x30C) - (1.0f / 30.0f);
            if (M2C_FIELD(arg0, f32 *, 0x30C) <= 0.0f) {
                M2C_FIELD(arg0, f32 *, 0xAC) = -100.0f;
                if (M2C_FIELD(arg0, u8 *, 2) != 0) {
                    u8 tab = M2C_FIELD((u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 1) * 8), u8 *, 8);
                    s32 counterOff = tab + 0x1E;
                    void *slot = (u8 *) arg0 + tab * 4;
                    if (M2C_FIELD(g_currentSaveSlot, u8 *, counterOff) != 0) {
                        M2C_FIELD(arg0, u8 *, 0xA4) = tab;
                        M2C_FIELD(arg0, f32 *, 0x9C) = (f32) (tab * 0x61 + 0x4C);
                        M2C_FIELD(arg0, f32 *, 0xA0) = 284.0f;
                    }
                    M2C_FIELD(g_currentSaveSlot, u8 *, counterOff) = M2C_FIELD(g_currentSaveSlot, u8 *, counterOff) + 1;
                    M2C_FIELD(arg0, f32 *, 0x300) = (f32) (tab * 0x61 + 0x5A);
                    M2C_FIELD(arg0, f32 *, 0x304) = 308.0f;
                    M2C_FIELD(slot, f32 *, 0x70) = (f32) (0x1E0 - (tab * 0x61 + 0x4C));
                    M2C_FIELD(slot, f32 *, 0x90) = 116.0f;
                } else {
                    s32 tab = -1;
                    if (M2C_FIELD(g_currentSaveSlot, u8 *, 0x19) == 0) {
                        tab = 0;
                    } else if (M2C_FIELD(g_currentSaveSlot, u8 *, 0x1A) == 0) {
                        tab = 1;
                    } else if (M2C_FIELD(g_currentSaveSlot, u8 *, 0x1B) == 0) {
                        tab = 2;
                    } else if (M2C_FIELD(g_currentSaveSlot, u8 *, 0x1C) == 0) {
                        tab = 3;
                    } else if (M2C_FIELD(g_currentSaveSlot, u8 *, 0x1D) == 0) {
                        tab = 4;
                    }
                    M2C_FIELD(arg0, s32 *, 0x308) = tab;
                    M2C_FIELD(g_currentSaveSlot, u8 *, tab + 0x19) = M2C_FIELD(arg0, u8 *, (M2C_FIELD(arg0, u8 *, 1) * 8) + 8) + 1;
                    M2C_FIELD(arg0, f32 *, 0x300) = (f32) (tab * 0x3D + 0x5A);
                    M2C_FIELD(arg0, f32 *, 0x304) = 234.0f;
                    M2C_FIELD((u8 *) arg0 + tab * 4, f32 *, 0x5C) = (f32) (0x1E0 - (tab * 0x3D + 0x42));
                    M2C_FIELD((u8 *) arg0 + tab * 4, f32 *, 0x7C) = 188.0f;
                }
                if (M2C_FIELD(g_currentSaveSlot, u16 *, 0x8A) < 0x32) {
                    M2C_FIELD(g_currentSaveSlot, u16 *, 0x8A) = M2C_FIELD(g_currentSaveSlot, u16 *, 0x8A) + 1;
                    if (M2C_FIELD(g_currentSaveSlot, u16 *, 0x8A) >= 0x32) {
                        UnlockBottleCap(0x2F);
                    }
                }
                M2C_FIELD(arg0, f32 *, 0x310) = one;
                M2C_FIELD(arg0, u8 *, 0) = SHOP_GRID_MODE_UNKNOWN_8;
            }
            break;
        case SHOP_GRID_MODE_UNKNOWN_8:
            M2C_FIELD(arg0, f32 *, 0x310) = M2C_FIELD(arg0, f32 *, 0x310) - 0.20000002f;
            M2C_FIELD(arg0, f32 *, 0x2F0) = ((500.0f - M2C_FIELD(arg0, f32 *, 0x300)) * M2C_FIELD(arg0, f32 *, 0x310)) + M2C_FIELD(arg0, f32 *, 0x300);
            M2C_FIELD(arg0, f32 *, 0x2F4) = ((420.0f - M2C_FIELD(arg0, f32 *, 0x304)) * M2C_FIELD(arg0, f32 *, 0x310)) + M2C_FIELD(arg0, f32 *, 0x304);
            M2C_FIELD(arg0, f32 *, 0x2F8) = (-0.181f * M2C_FIELD(arg0, f32 *, 0x310)) + 0.8f;
            M2C_FIELD(arg0, f32 *, 0x2FC) = (0.5f * M2C_FIELD(arg0, f32 *, 0x310)) + one;
            if (M2C_FIELD(arg0, f32 *, 0x310) <= 0.0f) {
                M2C_FIELD(arg0, f32 *, 0x310) = 0.0f;
                if (M2C_FIELD(arg0, u8 *, 2) != 0) {
                    s32 off = (M2C_FIELD(arg0, u8 *, 1) * 8) + 8 + 0x31E;
                    M2C_FIELD(arg0, u8 *, off) = M2C_FIELD(arg0, u8 *, off) + 1;
                } else {
                    M2C_FIELD(arg0, u8 *, M2C_FIELD(arg0, s32 *, 0x308) + 0x318) = M2C_FIELD(arg0, u8 *, (M2C_FIELD(arg0, u8 *, 1) * 8) + 8);
                    M2C_FIELD(arg0, u8 *, 0x31D) = M2C_FIELD(arg0, u8 *, 0x31D) + 1;
                }
                M2C_FIELD(arg0, s8 *, 8) = 1;
                M2C_FIELD(arg0, s16 *, 0xE) = 0x3E8;
                M2C_FIELD(arg0, u8 *, 0xB) = M2C_FIELD(g_currentSaveSlot, u8 *, 0x1F);
                M2C_FIELD(arg0, s8 *, 0x10) = 0;
                M2C_FIELD(arg0, s16 *, 0x16) = 0x1F4;
                M2C_FIELD(arg0, u8 *, 0x13) = M2C_FIELD(g_currentSaveSlot, u8 *, 0x1E);
                M2C_FIELD(arg0, s8 *, 0x18) = 2;
                M2C_FIELD(arg0, s16 *, 0x1E) = 0x12C;
                M2C_FIELD(arg0, u8 *, 0x1B) = M2C_FIELD(g_currentSaveSlot, u8 *, 0x20);
                M2C_FIELD(arg0, u8 *, 3) = 0;
                if (M2C_FIELD(arg0, u8 *, 0x31D) >= 5) {
                    M2C_FIELD(arg0, u8 *, 3) = M2C_FIELD(arg0, u8 *, 3) | 1;
                    M2C_FIELD(arg0, u8 *, 2) = 1;
                }
                if (GetItemPurchaseCount(g_currentSaveSlot, 0) >= 0x63 && GetItemPurchaseCount(g_currentSaveSlot, 1) >= 0x63 && GetItemPurchaseCount(g_currentSaveSlot, 2) >= 0x63) {
                    M2C_FIELD(arg0, u8 *, 3) = M2C_FIELD(arg0, u8 *, 3) | 2;
                    M2C_FIELD(arg0, u8 *, 2) = 0;
                }
                M2C_FIELD(arg0, u8 *, 0) = SHOP_GRID_MODE_UNKNOWN_1;
            }
            break;
        }

        /* Real disasm at 0x80064b64-0x80064c2c: this is NOT a single
         * `if (ctx->3 != 3) { <call> } else { item->1 = 3; }` shape - the
         * real gate is `ctx->3 == 3` for the item->1=3 case, and the
         * "else" side is itself split on `ctx->2` into 2 STATICALLY
         * separate, byte-identical `GetItemPurchaseCount(g_currentSaveSlot,
         * item->0)`-then-threshold blocks (2 real, distinct `bl
         * GetItemPurchaseCount` call sites, not 1 - confirmed via
         * find_bl_callers: this function has 5 real call sites total, not
         * 4, the 4th/5th being exactly this duplicated pair). `ctx->2`
         * doesn't change the OUTCOME here (both branches compute the
         * exact same thing) - reproduced verbatim anyway since retail's
         * own compiled code genuinely does this, not simplified away. */
        item = (u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 1) * 8) + 8;
        if (M2C_FIELD(arg0, u8 *, 3) == 3) {
            M2C_FIELD(item, s8 *, 1) = 3;
        } else if (M2C_FIELD(arg0, u8 *, 2) != 0) {
            if (GetItemPurchaseCount(g_currentSaveSlot, M2C_FIELD(item, u8 *, 0)) >= 0x63) {
                M2C_FIELD(item, s8 *, 1) = 2;
            } else if (M2C_FIELD(g_currentSaveSlot, u32 *, 0x70) < M2C_FIELD(item, u16 *, 6)) {
                M2C_FIELD(item, s8 *, 1) = 1;
            } else {
                M2C_FIELD(item, s8 *, 1) = 0;
            }
        } else {
            if (GetItemPurchaseCount(g_currentSaveSlot, M2C_FIELD(item, u8 *, 0)) >= 0x63) {
                M2C_FIELD(item, s8 *, 1) = 2;
            } else if (M2C_FIELD(g_currentSaveSlot, u32 *, 0x70) < M2C_FIELD(item, u16 *, 6)) {
                M2C_FIELD(item, s8 *, 1) = 1;
            } else {
                M2C_FIELD(item, s8 *, 1) = 0;
            }
        }

        if (M2C_FIELD(arg0, u8 *, 0) == 0) {
            u8 *slot = arg0;
            s32 selected = M2C_FIELD((u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 1) * 8), u8 *, 9);

            /* CONFIRMED REAL BRANCH-DUPLICATION BUG (see
             * kero_branch_duplication_pattern memory), direct disasm at
             * 0x800648c0-0x80064960: retail inlines the quantize-and-
             * store (`(s8)(255.0f * value)`) INSIDE each branch of
             * the if(i==selected)/else, then branches PAST the other
             * branch - it does NOT share one quantize step after the
             * if/else joins. Same for the selected!=0/else pair below. */
            for (i = 0; i < 4; i++) {
                if (i == selected) {
                    M2C_FIELD(slot, f32 *, 0xF0) = M2C_FIELD(slot, f32 *, 0xF0) + 0.23333335f;
                    if (M2C_FIELD(slot, f32 *, 0xF0) > one) {
                        M2C_FIELD(slot, f32 *, 0xF0) = one;
                    }
                    M2C_FIELD(arg0, s8 *, i + 0xE4) = (s8) (255.0f * M2C_FIELD(slot, f32 *, 0xF0));
                } else {
                    M2C_FIELD(slot, f32 *, 0xF0) = M2C_FIELD(slot, f32 *, 0xF0) - 0.23333335f;
                    if (M2C_FIELD(slot, f32 *, 0xF0) < 0.0f) {
                        M2C_FIELD(slot, f32 *, 0xF0) = 0.0f;
                    }
                    M2C_FIELD(arg0, s8 *, i + 0xE4) = (s8) (255.0f * M2C_FIELD(slot, f32 *, 0xF0));
                }
                slot += 4;
            }

            if (selected != 0) {
                M2C_FIELD(arg0, f32 *, 0x100) = M2C_FIELD(arg0, f32 *, 0x100) + (1.0f / 6.0f);
                if (M2C_FIELD(arg0, f32 *, 0x100) > one) {
                    M2C_FIELD(arg0, f32 *, 0x100) = one;
                }
                M2C_FIELD(arg0, s8 *, 0xE8) = (s8) (255.0f * M2C_FIELD(arg0, f32 *, 0x100));
            } else {
                M2C_FIELD(arg0, f32 *, 0x100) = M2C_FIELD(arg0, f32 *, 0x100) - (1.0f / 6.0f);
                if (M2C_FIELD(arg0, f32 *, 0x100) < 0.0f) {
                    M2C_FIELD(arg0, f32 *, 0x100) = 0.0f;
                }
                M2C_FIELD(arg0, s8 *, 0xE8) = (s8) (255.0f * M2C_FIELD(arg0, f32 *, 0x100));
            }
        }

        /* 4 pairs of highlight-ease fields (0x104/0x108/0x114/0x118),
         * direction driven by ctx+0x3's real 0-3 sub-mode.
         *
         * CONFIRMED REAL BRANCH-DUPLICATION BUG (see
         * kero_branch_duplication_pattern memory) via direct disasm at
         * 0x80063e3c-0x800648b4 (case 0's own `if(ctx->2)`/else) through
         * 0x800651d8 (end of case 3): retail does NOT compute all 6
         * deltas then defer to one shared post-switch clamp+quantize
         * block - it inlines the clamp-then-quantize-then-store
         * (`(s8)(255.0f * value)`, stored to the field's own
         * 0xE9-0xEE byte) INLINE right after each field's own delta,
         * DUPLICATED once per case (case 0's if/else each get their own
         * copy for 0x104/0x108/0x114/0x118, converging on a shared tail
         * for 0x10C/0x110 only - matching the fact those two are computed
         * identically either way; cases 1/2/3 each inline all 6 fields
         * with zero sharing). A single shared block after the switch
         * (this file's old shape) is semantically equivalent but
         * structurally wrong - real retail duplicates the quantize step
         * 24 times total (4 cases x 6 fields, case 0 counted twice for
         * its if/else), not 6. */
        switch (M2C_FIELD(arg0, u8 *, 3)) {
        case 0:
            if (M2C_FIELD(arg0, u8 *, 2) != 0) {
                M2C_FIELD(arg0, f32 *, 0x104) = M2C_FIELD(arg0, f32 *, 0x104) - 0.10000001f;
                if (M2C_FIELD(arg0, f32 *, 0x104) < 0.0f) M2C_FIELD(arg0, f32 *, 0x104) = 0.0f;
                M2C_FIELD(arg0, s8 *, 0xE9) = (s8) (255.0f * M2C_FIELD(arg0, f32 *, 0x104));
                M2C_FIELD(arg0, f32 *, 0x108) = M2C_FIELD(arg0, f32 *, 0x108) + (1.0f / 6.0f);
                if (M2C_FIELD(arg0, f32 *, 0x108) > one) M2C_FIELD(arg0, f32 *, 0x108) = one;
                M2C_FIELD(arg0, s8 *, 0xEA) = (s8) (255.0f * M2C_FIELD(arg0, f32 *, 0x108));
                M2C_FIELD(arg0, f32 *, 0x114) = M2C_FIELD(arg0, f32 *, 0x114) - 0.10000001f;
                if (M2C_FIELD(arg0, f32 *, 0x114) < 0.0f) M2C_FIELD(arg0, f32 *, 0x114) = 0.0f;
                M2C_FIELD(arg0, s8 *, 0xED) = (s8) (255.0f * M2C_FIELD(arg0, f32 *, 0x114));
                M2C_FIELD(arg0, f32 *, 0x118) = M2C_FIELD(arg0, f32 *, 0x118) + (1.0f / 6.0f);
                if (M2C_FIELD(arg0, f32 *, 0x118) > one) M2C_FIELD(arg0, f32 *, 0x118) = one;
                M2C_FIELD(arg0, s8 *, 0xEE) = (s8) (255.0f * M2C_FIELD(arg0, f32 *, 0x118));
            } else {
                M2C_FIELD(arg0, f32 *, 0x104) = M2C_FIELD(arg0, f32 *, 0x104) + (1.0f / 6.0f);
                if (M2C_FIELD(arg0, f32 *, 0x104) > one) M2C_FIELD(arg0, f32 *, 0x104) = one;
                M2C_FIELD(arg0, s8 *, 0xE9) = (s8) (255.0f * M2C_FIELD(arg0, f32 *, 0x104));
                M2C_FIELD(arg0, f32 *, 0x108) = M2C_FIELD(arg0, f32 *, 0x108) - 0.10000001f;
                if (M2C_FIELD(arg0, f32 *, 0x108) < 0.0f) M2C_FIELD(arg0, f32 *, 0x108) = 0.0f;
                M2C_FIELD(arg0, s8 *, 0xEA) = (s8) (255.0f * M2C_FIELD(arg0, f32 *, 0x108));
                M2C_FIELD(arg0, f32 *, 0x114) = M2C_FIELD(arg0, f32 *, 0x114) + (1.0f / 6.0f);
                if (M2C_FIELD(arg0, f32 *, 0x114) > one) M2C_FIELD(arg0, f32 *, 0x114) = one;
                M2C_FIELD(arg0, s8 *, 0xED) = (s8) (255.0f * M2C_FIELD(arg0, f32 *, 0x114));
                M2C_FIELD(arg0, f32 *, 0x118) = M2C_FIELD(arg0, f32 *, 0x118) - 0.10000001f;
                if (M2C_FIELD(arg0, f32 *, 0x118) < 0.0f) M2C_FIELD(arg0, f32 *, 0x118) = 0.0f;
                M2C_FIELD(arg0, s8 *, 0xEE) = (s8) (255.0f * M2C_FIELD(arg0, f32 *, 0x118));
            }
            /* shared tail: identical either way, retail converges here */
            M2C_FIELD(arg0, f32 *, 0x10C) = M2C_FIELD(arg0, f32 *, 0x10C) - 0.10000001f;
            if (M2C_FIELD(arg0, f32 *, 0x10C) < 0.0f) M2C_FIELD(arg0, f32 *, 0x10C) = 0.0f;
            M2C_FIELD(arg0, s8 *, 0xEB) = (s8) (255.0f * M2C_FIELD(arg0, f32 *, 0x10C));
            M2C_FIELD(arg0, f32 *, 0x110) = M2C_FIELD(arg0, f32 *, 0x110) - 0.10000001f;
            if (M2C_FIELD(arg0, f32 *, 0x110) < 0.0f) M2C_FIELD(arg0, f32 *, 0x110) = 0.0f;
            M2C_FIELD(arg0, s8 *, 0xEC) = (s8) (255.0f * M2C_FIELD(arg0, f32 *, 0x110));
            break;
        case 1:
            M2C_FIELD(arg0, f32 *, 0x104) = M2C_FIELD(arg0, f32 *, 0x104) - 0.10000001f;
            if (M2C_FIELD(arg0, f32 *, 0x104) < 0.0f) M2C_FIELD(arg0, f32 *, 0x104) = 0.0f;
            M2C_FIELD(arg0, s8 *, 0xE9) = (s8) (255.0f * M2C_FIELD(arg0, f32 *, 0x104));
            M2C_FIELD(arg0, f32 *, 0x108) = M2C_FIELD(arg0, f32 *, 0x108) + (1.0f / 6.0f);
            if (M2C_FIELD(arg0, f32 *, 0x108) > one) M2C_FIELD(arg0, f32 *, 0x108) = one;
            M2C_FIELD(arg0, s8 *, 0xEA) = (s8) (255.0f * M2C_FIELD(arg0, f32 *, 0x108));
            M2C_FIELD(arg0, f32 *, 0x10C) = M2C_FIELD(arg0, f32 *, 0x10C) + 0.23333335f;
            if (M2C_FIELD(arg0, f32 *, 0x10C) > one) M2C_FIELD(arg0, f32 *, 0x10C) = one;
            M2C_FIELD(arg0, s8 *, 0xEB) = (s8) (255.0f * M2C_FIELD(arg0, f32 *, 0x10C));
            M2C_FIELD(arg0, f32 *, 0x110) = M2C_FIELD(arg0, f32 *, 0x110) - 0.23333335f;
            if (M2C_FIELD(arg0, f32 *, 0x110) < 0.0f) M2C_FIELD(arg0, f32 *, 0x110) = 0.0f;
            M2C_FIELD(arg0, s8 *, 0xEC) = (s8) (255.0f * M2C_FIELD(arg0, f32 *, 0x110));
            M2C_FIELD(arg0, f32 *, 0x114) = M2C_FIELD(arg0, f32 *, 0x114) - 0.10000001f;
            if (M2C_FIELD(arg0, f32 *, 0x114) < 0.0f) M2C_FIELD(arg0, f32 *, 0x114) = 0.0f;
            M2C_FIELD(arg0, s8 *, 0xED) = (s8) (255.0f * M2C_FIELD(arg0, f32 *, 0x114));
            M2C_FIELD(arg0, f32 *, 0x118) = M2C_FIELD(arg0, f32 *, 0x118) + (1.0f / 6.0f);
            if (M2C_FIELD(arg0, f32 *, 0x118) > one) M2C_FIELD(arg0, f32 *, 0x118) = one;
            M2C_FIELD(arg0, s8 *, 0xEE) = (s8) (255.0f * M2C_FIELD(arg0, f32 *, 0x118));
            break;
        case 2:
            M2C_FIELD(arg0, f32 *, 0x104) = M2C_FIELD(arg0, f32 *, 0x104) + (1.0f / 6.0f);
            if (M2C_FIELD(arg0, f32 *, 0x104) > one) M2C_FIELD(arg0, f32 *, 0x104) = one;
            M2C_FIELD(arg0, s8 *, 0xE9) = (s8) (255.0f * M2C_FIELD(arg0, f32 *, 0x104));
            M2C_FIELD(arg0, f32 *, 0x108) = M2C_FIELD(arg0, f32 *, 0x108) - 0.10000001f;
            if (M2C_FIELD(arg0, f32 *, 0x108) < 0.0f) M2C_FIELD(arg0, f32 *, 0x108) = 0.0f;
            M2C_FIELD(arg0, s8 *, 0xEA) = (s8) (255.0f * M2C_FIELD(arg0, f32 *, 0x108));
            M2C_FIELD(arg0, f32 *, 0x10C) = M2C_FIELD(arg0, f32 *, 0x10C) - 0.23333335f;
            if (M2C_FIELD(arg0, f32 *, 0x10C) < 0.0f) M2C_FIELD(arg0, f32 *, 0x10C) = 0.0f;
            M2C_FIELD(arg0, s8 *, 0xEB) = (s8) (255.0f * M2C_FIELD(arg0, f32 *, 0x10C));
            M2C_FIELD(arg0, f32 *, 0x110) = M2C_FIELD(arg0, f32 *, 0x110) + 0.23333335f;
            if (M2C_FIELD(arg0, f32 *, 0x110) > one) M2C_FIELD(arg0, f32 *, 0x110) = one;
            M2C_FIELD(arg0, s8 *, 0xEC) = (s8) (255.0f * M2C_FIELD(arg0, f32 *, 0x110));
            M2C_FIELD(arg0, f32 *, 0x114) = M2C_FIELD(arg0, f32 *, 0x114) + (1.0f / 6.0f);
            if (M2C_FIELD(arg0, f32 *, 0x114) > one) M2C_FIELD(arg0, f32 *, 0x114) = one;
            M2C_FIELD(arg0, s8 *, 0xED) = (s8) (255.0f * M2C_FIELD(arg0, f32 *, 0x114));
            M2C_FIELD(arg0, f32 *, 0x118) = M2C_FIELD(arg0, f32 *, 0x118) - 0.10000001f;
            if (M2C_FIELD(arg0, f32 *, 0x118) < 0.0f) M2C_FIELD(arg0, f32 *, 0x118) = 0.0f;
            M2C_FIELD(arg0, s8 *, 0xEE) = (s8) (255.0f * M2C_FIELD(arg0, f32 *, 0x118));
            break;
        case 3:
            M2C_FIELD(arg0, f32 *, 0x104) = M2C_FIELD(arg0, f32 *, 0x104) - 0.10000001f;
            if (M2C_FIELD(arg0, f32 *, 0x104) < 0.0f) M2C_FIELD(arg0, f32 *, 0x104) = 0.0f;
            M2C_FIELD(arg0, s8 *, 0xE9) = (s8) (255.0f * M2C_FIELD(arg0, f32 *, 0x104));
            M2C_FIELD(arg0, f32 *, 0x108) = M2C_FIELD(arg0, f32 *, 0x108) - 0.10000001f;
            if (M2C_FIELD(arg0, f32 *, 0x108) < 0.0f) M2C_FIELD(arg0, f32 *, 0x108) = 0.0f;
            M2C_FIELD(arg0, s8 *, 0xEA) = (s8) (255.0f * M2C_FIELD(arg0, f32 *, 0x108));
            M2C_FIELD(arg0, f32 *, 0x10C) = M2C_FIELD(arg0, f32 *, 0x10C) + 0.23333335f;
            if (M2C_FIELD(arg0, f32 *, 0x10C) > one) M2C_FIELD(arg0, f32 *, 0x10C) = one;
            M2C_FIELD(arg0, s8 *, 0xEB) = (s8) (255.0f * M2C_FIELD(arg0, f32 *, 0x10C));
            M2C_FIELD(arg0, f32 *, 0x110) = M2C_FIELD(arg0, f32 *, 0x110) + 0.23333335f;
            if (M2C_FIELD(arg0, f32 *, 0x110) > one) M2C_FIELD(arg0, f32 *, 0x110) = one;
            M2C_FIELD(arg0, s8 *, 0xEC) = (s8) (255.0f * M2C_FIELD(arg0, f32 *, 0x110));
            M2C_FIELD(arg0, f32 *, 0x114) = M2C_FIELD(arg0, f32 *, 0x114) - (1.0f / 15.0f);
            if (M2C_FIELD(arg0, f32 *, 0x114) < 0.0f) M2C_FIELD(arg0, f32 *, 0x114) = 0.0f;
            M2C_FIELD(arg0, s8 *, 0xED) = (s8) (255.0f * M2C_FIELD(arg0, f32 *, 0x114));
            M2C_FIELD(arg0, f32 *, 0x118) = M2C_FIELD(arg0, f32 *, 0x118) - (1.0f / 15.0f);
            if (M2C_FIELD(arg0, f32 *, 0x118) < 0.0f) M2C_FIELD(arg0, f32 *, 0x118) = 0.0f;
            M2C_FIELD(arg0, s8 *, 0xEE) = (s8) (255.0f * M2C_FIELD(arg0, f32 *, 0x118));
            break;
        }

        /* 16 near-identical "ease field toward 0" statements, real
         * per-field meaning unconfirmed (likely per-tab icon wobble/
         * settle). CONFIRMED REAL BUG (not just a codegen tie-break) via
         * direct disasm at 0x80064adc-0x80064b74: retail is NOT a real
         * `for` loop over a `static const s32[]` offset table - it's 16
         * fully unrolled statements with no loop/array at all (one
         * `fnmsubs f0, f31, f0, f0` per field, back to back, zero branches
         * between them). A `for`-loop-over-array port compiles into a
         * completely different shape (MWCC hoists the array's element
         * values into extra callee-saved GPRs at function entry - visible
         * as a bogus `offs$267` prologue reference), so the fix is a real
         * structural unroll, not a register-tiebreak. Rewriting the
         * expression as `v - easeFactor * v` (algebraically identical to
         * the loop body's `-((easeFactor * v) - v)`, since
         * -(a*b-c)==c-a*b) also matches retail's single fused
         * `fnmsubs`/negate-multiply-subtract instruction, instead of a
         * separate fmuls+fsubs+fneg sequence. */
        M2C_FIELD(arg0, f32 *, 0x5C) = M2C_FIELD(arg0, f32 *, 0x5C) - easeFactor * M2C_FIELD(arg0, f32 *, 0x5C);
        M2C_FIELD(arg0, f32 *, 0x7C) = M2C_FIELD(arg0, f32 *, 0x7C) - easeFactor * M2C_FIELD(arg0, f32 *, 0x7C);
        M2C_FIELD(arg0, f32 *, 0x60) = M2C_FIELD(arg0, f32 *, 0x60) - easeFactor * M2C_FIELD(arg0, f32 *, 0x60);
        M2C_FIELD(arg0, f32 *, 0x80) = M2C_FIELD(arg0, f32 *, 0x80) - easeFactor * M2C_FIELD(arg0, f32 *, 0x80);
        M2C_FIELD(arg0, f32 *, 0x64) = M2C_FIELD(arg0, f32 *, 0x64) - easeFactor * M2C_FIELD(arg0, f32 *, 0x64);
        M2C_FIELD(arg0, f32 *, 0x84) = M2C_FIELD(arg0, f32 *, 0x84) - easeFactor * M2C_FIELD(arg0, f32 *, 0x84);
        M2C_FIELD(arg0, f32 *, 0x68) = M2C_FIELD(arg0, f32 *, 0x68) - easeFactor * M2C_FIELD(arg0, f32 *, 0x68);
        M2C_FIELD(arg0, f32 *, 0x88) = M2C_FIELD(arg0, f32 *, 0x88) - easeFactor * M2C_FIELD(arg0, f32 *, 0x88);
        M2C_FIELD(arg0, f32 *, 0x6C) = M2C_FIELD(arg0, f32 *, 0x6C) - easeFactor * M2C_FIELD(arg0, f32 *, 0x6C);
        M2C_FIELD(arg0, f32 *, 0x8C) = M2C_FIELD(arg0, f32 *, 0x8C) - easeFactor * M2C_FIELD(arg0, f32 *, 0x8C);
        M2C_FIELD(arg0, f32 *, 0x70) = M2C_FIELD(arg0, f32 *, 0x70) - easeFactor * M2C_FIELD(arg0, f32 *, 0x70);
        M2C_FIELD(arg0, f32 *, 0x90) = M2C_FIELD(arg0, f32 *, 0x90) - easeFactor * M2C_FIELD(arg0, f32 *, 0x90);
        M2C_FIELD(arg0, f32 *, 0x74) = M2C_FIELD(arg0, f32 *, 0x74) - easeFactor * M2C_FIELD(arg0, f32 *, 0x74);
        M2C_FIELD(arg0, f32 *, 0x94) = M2C_FIELD(arg0, f32 *, 0x94) - easeFactor * M2C_FIELD(arg0, f32 *, 0x94);
        M2C_FIELD(arg0, f32 *, 0x78) = M2C_FIELD(arg0, f32 *, 0x78) - easeFactor * M2C_FIELD(arg0, f32 *, 0x78);
        M2C_FIELD(arg0, f32 *, 0x98) = M2C_FIELD(arg0, f32 *, 0x98) - easeFactor * M2C_FIELD(arg0, f32 *, 0x98);

        /* Real inline paired-single position-blend - CONFIRMED via direct
         * disasm at 0x800655A4-0x800655F0 to be genuinely separate,
         * inline code in THIS function, not part of AdvanceAnimTimerAndEvaluate's own
         * body. Real Gekko paired-single (psq_l/ps_sub/ps_muls0/ps_add) -
         * m2c can't decode ps_* math (kero_ps_math_asm_blocks memory) -
         * hand-transcribed directly from disasm below, established
         * convention (game/FrontEnd.c's own
         * ScaleBoxAboutCenterAndDraw / game/DrawText.c's scale-about-pivot
         * transform). CONFIRMED REAL BUG fixed by this transcription: a
         * prior scalar port here blended a bogus 4TH field
         * (renderCtx+0x44, sourced from target+0xC) that doesn't exist -
         * retail's real disasm only ever touches renderCtx+0x38/+0x3C
         * (one paired-single vec2, `psq_l/psq_st ...(r3), 0, 0`) and
         * +0x40 (a lone scalar loaded/stored via the single-element `, 1,
         * 0` qs form) against target's own real 3-float (0xC-byte)
         * record - `target+0xC` doesn't exist (0xC is the record's own
         * full size), so the removed 4th line was actually reading/
         * writing the FIRST field of the NEXT tab's own record, not a
         * real 4th component of this one. This also matches
         * g_shopTabCameraTargets's own already-documented "3 x 0xC-byte per-tab
         * camera-target records" comment (3 f32 = 0xC bytes each, no 4th
         * field). */
        {
            void *renderCtx = M2C_FIELD(arg0, void **, 0x700);
            Vec *target = &g_shopTabCameraTargets[M2C_FIELD(arg0, u8 *, 1)];

            {
                register u8 *rc = renderCtx;
                register Vec *tgt = target;
                register f32 factor = 0.4f;
                register f32 p0, p1, d0, d1;
                asm {
                    psq_l p0, 0x38(rc), 0, 0
                    psq_l p1, 0x40(rc), 1, 0
                    psq_l d0, 0(tgt), 0, 0
                    psq_l d1, 8(tgt), 1, 0
                    ps_sub d0, d0, p0
                    ps_sub d1, d1, p1
                    ps_muls0 d0, d0, factor
                    ps_muls0 d1, d1, factor
                    ps_add p0, p0, d0
                    ps_add p1, p1, d1
                    psq_st p0, 0x38(rc), 0, 0
                    psq_st p1, 0x40(rc), 1, 0
                }
            }

            /* Real disasm shows NO fresh register load right before this
             * `bl` - f1 is still resident from the highlight-quantize
             * block above (last set for the 0xEE/dst+0x118 store), so
             * the real 2nd argument here is confirmed to be
             * `255.0f` itself (the same highlight-quantize scale
             * constant), NOT a delta/timestep value as a prior guess
             * assumed - see AdvanceAnimTimerAndEvaluate's own header for what little of
             * its body is confirmed. */
            AdvanceAnimTimerAndEvaluate(renderCtx, 255.0f);
        }

        M2C_FIELD(arg0, f32 *, 0xB8) = M2C_FIELD(arg0, f32 *, 0xB8) + wrapDelta;
        while (M2C_FIELD(arg0, f32 *, 0xB8) > one) {
            M2C_FIELD(arg0, f32 *, 0xB8) = M2C_FIELD(arg0, f32 *, 0xB8) - one;
        }

        TickChampionSceneFrame(g_scene, (1.0f / 30.0f));
        AdvanceScreenFadeOverlay(&g_screenFadeOverlay, (1.0f / 30.0f));
    }
}

/* Opaque-white overlay color whose alpha is a slot's cursor-highlight
 * easing byte (ctx+0xE4..; see UpdateShopMenuGrid). Retail repeats
 * this at every call site; as a macro its constants are pooled where it's
 * used, matching retail's pool order (a helper function pools them where
 * it is defined). */
#define SHOP_HIGHLIGHT_GLOW_COLOR(raw)     (((u32) (u8) (s32) (255.0f * ((1.0f / 255.0f) * (f32) (raw)))) | 0xFFFFFF00)

/**
 * @note Address: 0x80065680
 * @note Size: 0xC9C
 * @note Match: 98.39% (fuzzy)
 *
 * The Shop screen's (game state 5) second per-frame draw helper - called
 * from UpdateShopState (game/ShopStateUpdate.c) as `DrawShopGlowPanelsAndReadouts(ctx)`
 * right after the fullscreen gradient overlay and right before
 * DrawShopGridBadges (game/ShopGridBadgeDraw.c, was fn_8006631C), `ctx` being the same shop state
 * block (lbl_8029C0D0) used throughout this whole subsystem. Was a
 * completely unclaimed 0xC9C-byte gap before this pass. Real structure
 * confirmed via direct disasm (build/GKREB2/asm/auto_01_80065680_text.s)
 * plus m2c; left as `DrawShopGlowPanelsAndReadouts` rather than a single confident name
 * since it bundles several distinct-looking UI pieces, in order:
 *
 *  1. Binds the currently-selected item's texture (the exact same
 *     `g_actorTable[4]->0x14`-count-indexed `g_scene->0x4C` lookup
 *     UpdateShopState's own draw path just did - real mechanism
 *     confirmed identical, not guessed) then draws a scrolling 10x6 grid
 *     of the SAME small atlas quad (`lbl_8016B75C[0]`), whose screen
 *     position depends on both the grid cell AND `ctx->0xB8` (a float
 *     that appears to be a continuously-accumulating scroll offset,
 *     sliding the whole grid sideways over time) - real background tile
 *     pattern vs. some other visual purpose not confirmed.
 *  2. Binds a SECOND, different render-slot handle (`g_actorTable[5]`,
 *     same lookup mechanism but a different array slot than step 1/4) and
 *     draws a UI panel: 4 separate 3-piece bars (end-cap/stretched-middle/
 *     end-cap, the middle piece via game/DrawQuadAtCorners.c's own
 *     `DrawQuadAtCorners`) plus 2 standalone quads, all from
 *     `lbl_8016BAAC`'s own 18-entry atlas table, followed by 4
 *     `SHOP_HIGHLIGHT_GLOW_COLOR` overlays keyed to `ctx->0xE4..0xE7` - i.e.
 *     4 independent glow-highlighted UI elements (grid slots?
 *     stat rows? - exact real-world meaning not confirmed, but the
 *     highlight-easing MECHANISM is, per game/ShopMenuGrid.c's own
 *     comment on the same `ctx+0xE4..` field family).
 *  3. Re-binds the item texture from step 1 (SAME lookup, `g_actorTable[4]`
 *     again) and draws a second, similar bar/panel arrangement from
 *     `lbl_8016B75C`'s own atlas table (a different sub-range of entries
 *     than step 1's background quad), followed by 8 more
 *     `SHOP_HIGHLIGHT_GLOW_COLOR` overlays spanning `ctx->0xE4` through
 *     `ctx->0xEE` (11 consecutive bytes total across both panels - a
 *     plausible "up to 11 visible grid slots" highlight-easing array).
 *  4. Renders `ctx->unk4` (an s32, clamped to 999999) as a right-aligned
 *     decimal number using per-digit icon quads from `lbl_8016B75C`
 *     (index `digit+0x19`) - almost certainly a money/price HUD readout,
 *     consistent with game/ShopMenuGrid.c's own confirmed
 *     `g_currentSaveSlot+0x70` "money/points total" and its
 *     `ctx->unk4`-vs-`price` clamp logic (that file's own comment).
 *  5. Renders 3 MORE two-digit numbers, read directly from
 *     `g_currentSaveSlot[0x1E..0x20]` (3 raw bytes, each an independent
 *     0-99 value, NOT part of the 0x70 money total) - confirmed (see
 *     include/game/SaveSlotState.h's own comment) to be the first 3
 *     of a base+1-indexed array of per-category "items collected"
 *     counters, incremented by the level-side actor-event handlers in
 *     game/ActorEventHandlerCluster_8002A9B4.c and read back via
 *     `GetItemPurchaseCount(state, categoryId-1)`; game/ShopState.c/
 *     game/ShopMenuGrid.c copy these same 3 bytes into identical
 *     "counter widget" records (mode+target+duration) right alongside
 *     the money total, confirming this is a matching animated count-up
 *     readout, not a coincidence. The same 3 byte offsets are also
 *     reused as plain boolean "category has >=1" gates (not 2-digit
 *     numbers) by game/ShopGridBadgeDraw.c's own DrawShopGridBadges
 *     - see that file's own comment. Real-world label for what a
 *     "category" represents (materials? collectible sets?) is still not
 *     confirmed; only the counter mechanism is.
 *
 * NonMatching, first-cut: control flow/field-offsets/call-args cross-
 * checked against direct disasm and m2c; the per-slot int-to-float
 * conversions (retail uses a stack-spill "magic double" trick for both
 * loop counters and highlight bytes) are reproduced as plain `(f32)` casts
 * - semantically equivalent, not proven byte-identical, same accepted
 * class as this subsystem's other files (see game/ShopMenuGrid.c's own
 * comment on its inline position blend).
 */
void DrawShopGlowPanelsAndReadouts(void *ctx) {
    extern TexturedRect lbl_8016B75C[0x35];
    extern TexturedRect lbl_8016BAAC[0x12];

    f32 rowStep = 64.0f;
    f32 colStep = 128.0f;
    s32 row, col;
    ShapeRecord *shape;
    u32 colorEA;
    s32 amount;
    s32 digitCount;
    s32 xPos;
    s32 i;

    /* --- bind #1: the currently-selected item's texture (slot 4) --- */
    {
        Actor *countHolder = g_actorTable[4];
        u16 count = countHolder->param2;
        shape = g_scene->shapeTable->entries[count].shape;
    }
    EnableBlendingB();
    BindTextTexture(shape->firstPrimitive.textureId);
    SetTevPresetB(1);

    /* Scrolling 10x6 background grid, same small atlas quad every cell. */
    for (row = 0; row < 10; row++) {
        for (col = 0; col < 6; col++) {
            f32 colOffset = colStep * M2C_FIELD(ctx, f32 *, 0xB8);
            f32 colPos = colStep * (f32) col + colOffset;
            s32 dx = (s32) (colPos - colStep);
            s32 dy = (s32) (rowStep * (f32) row - colOffset);
            DrawQuadOffsetXY(&lbl_8016B75C[0], 1, dx, dy);
        }
    }

    /* --- bind #2: a second, different render-slot handle (slot 5) --- */
    {
        Actor *countHolder = g_actorTable[5];
        u16 count = countHolder->param2;
        shape = g_scene->shapeTable->entries[count].shape;
    }
    EnableBlendingB();
    BindTextTexture(shape->firstPrimitive.textureId);
    SetTevPresetB(1);

    /* First panel: 4 separate 3-piece bars + 2 standalone quads. */
    DrawQuadOffsetXY(&lbl_8016BAAC[0], 1, 0x12, 0x2B);
    DrawQuadAtCorners(&lbl_8016BAAC[1], 1, 0x32, 0x2B, 0xD2, 0x63);
    DrawQuadOffsetXY(&lbl_8016BAAC[2], 1, 0xD2, 0x2B);
    DrawQuadOffsetXY(&lbl_8016BAAC[0], 1, 0x12, 0x5B);
    DrawQuadAtCorners(&lbl_8016BAAC[1], 1, 0x32, 0x5B, 0xD2, 0x93);
    DrawQuadOffsetXY(&lbl_8016BAAC[2], 1, 0xD2, 0x5B);
    DrawQuadOffsetXY(&lbl_8016BAAC[3], 1, 0x10, 0xC4);
    DrawQuadAtCorners(&lbl_8016BAAC[4], 1, 0x30, 0xC4, 0x160, 0x114);
    DrawQuadOffsetXY(&lbl_8016BAAC[5], 1, 0x160, 0xC4);
    DrawQuadOffsetXY(&lbl_8016BAAC[3], 1, 0x10, 0x10D);
    DrawQuadAtCorners(&lbl_8016BAAC[4], 1, 0x30, 0x10D, 0x160, 0x15D);
    DrawQuadOffsetXY(&lbl_8016BAAC[5], 1, 0x160, 0x10D);
    DrawQuadOffsetXY(&lbl_8016BAAC[6], 1, 0x10, 0x160);
    DrawQuadAtCorners(&lbl_8016BAAC[7], 1, 0x30, 0x160, 0x160, 0x1C0);
    DrawQuadOffsetXY(&lbl_8016BAAC[8], 1, 0x160, 0x160);
    DrawQuadOffsetXY(&lbl_8016BAAC[9], 1, 0xF6, 0x2B);
    DrawQuadAtCorners(&lbl_8016BAAC[10], 1, 0x116, 0x2B, 0x15E, 0x83);
    DrawQuadOffsetXY(&lbl_8016BAAC[11], 1, 0x15E, 0x2B);
    DrawQuadOffsetXY(&lbl_8016BAAC[12], 1, 0x7A, 0x94);
    DrawQuadOffsetXY(&lbl_8016BAAC[13], 1, 0x11, 0x97);

    SetTevPresetA(1);

    DrawColoredQuadOffset(&lbl_8016BAAC[14], 1, SHOP_HIGHLIGHT_GLOW_COLOR(M2C_FIELD(ctx, u8 *, 0xE4)), 0x2F, 0x96);
    DrawColoredQuadOffset(&lbl_8016BAAC[15], 1, SHOP_HIGHLIGHT_GLOW_COLOR(M2C_FIELD(ctx, u8 *, 0xE5)), 0x2F, 0x96);
    DrawColoredQuadOffset(&lbl_8016BAAC[16], 1, SHOP_HIGHLIGHT_GLOW_COLOR(M2C_FIELD(ctx, u8 *, 0xE6)), 0x2F, 0x96);
    DrawColoredQuadOffset(&lbl_8016BAAC[17], 1, SHOP_HIGHLIGHT_GLOW_COLOR(M2C_FIELD(ctx, u8 *, 0xE7)), 0x2F, 0x96);

    /* --- bind #3: the item texture again (slot 4, same lookup as #1) --- */
    {
        Actor *countHolder = g_actorTable[4];
        u16 count = countHolder->param2;
        ShapeTableEntry *entry = &g_scene->shapeTable->entries[count];

        shape = entry->shape;
    }
    EnableBlendingB();
    BindTextTexture(shape->firstPrimitive.textureId);
    SetTevPresetB(1);

    /* Second panel: another bar/frame arrangement, this time from
     * lbl_8016B75C's own atlas entries. */
    DrawQuadOffsetXY(&lbl_8016B75C[1], 1, 0x14, 0x2D);
    DrawQuadOffsetXY(&lbl_8016B75C[3], 1, 0x14, 0x5D);
    DrawQuadOffsetXY(&lbl_8016B75C[0x16], 1, 0x12, 0x162);
    DrawQuadAtCorners(&lbl_8016B75C[0x17], 1, 0x32, 0x162, 0x15A, 0x1BA);
    DrawQuadOffsetXY(&lbl_8016B75C[0x18], 1, 0x15A, 0x162);
    DrawQuadOffsetXY(&lbl_8016B75C[0xD], 1, 0x7C, 0x96);
    DrawQuadOffsetXY(&lbl_8016B75C[0xE], 1, 0x13, 0x99);
    DrawQuadOffsetXY(&lbl_8016B75C[0xF], 1, 0xF8, 0x2D);
    DrawQuadOffsetXY(&lbl_8016B75C[5], 1, 0x12, 0xC6);
    DrawQuadOffsetXY(&lbl_8016B75C[7], 1, 0x12, 0x10F);
    DrawQuadAtCorners(&lbl_8016B75C[8], 1, 0x52, 0x10F, 0x152, 0x157);
    DrawQuadOffsetXY(&lbl_8016B75C[9], 1, 0x152, 0x10F);

    SetTevPresetA(1);

    DrawColoredQuadOffset(&lbl_8016B75C[0x10], 1, SHOP_HIGHLIGHT_GLOW_COLOR(M2C_FIELD(ctx, u8 *, 0xE4)), 0x2F, 0x96);
    DrawColoredQuadOffset(&lbl_8016B75C[0x11], 1, SHOP_HIGHLIGHT_GLOW_COLOR(M2C_FIELD(ctx, u8 *, 0xE5)), 0x2F, 0x96);
    DrawColoredQuadOffset(&lbl_8016B75C[0x12], 1, SHOP_HIGHLIGHT_GLOW_COLOR(M2C_FIELD(ctx, u8 *, 0xE6)), 0x2F, 0x96);
    DrawColoredQuadOffset(&lbl_8016B75C[0x13], 1, SHOP_HIGHLIGHT_GLOW_COLOR(M2C_FIELD(ctx, u8 *, 0xE7)), 0x2F, 0x96);
    DrawColoredQuadOffset(&lbl_8016B75C[6], 1, SHOP_HIGHLIGHT_GLOW_COLOR(M2C_FIELD(ctx, u8 *, 0xE9)), 0x12, 0xC6);

    colorEA = SHOP_HIGHLIGHT_GLOW_COLOR(M2C_FIELD(ctx, u8 *, 0xEA));
    DrawColoredQuadOffset(&lbl_8016B75C[0xA], 1, colorEA, 0x12, 0x10F);
    DrawColoredQuadAtCorners(&lbl_8016B75C[0xB], 1, colorEA, 0x52, 0x10F, 0x152, 0x157);
    DrawColoredQuadOffset(&lbl_8016B75C[0xC], 1, colorEA, 0x152, 0x10F);

    DrawColoredQuadOffset(&lbl_8016B75C[0x14], 1, SHOP_HIGHLIGHT_GLOW_COLOR(M2C_FIELD(ctx, u8 *, 0xEB)), 0x14, 0x2D);
    DrawColoredQuadOffset(&lbl_8016B75C[0x15], 1, SHOP_HIGHLIGHT_GLOW_COLOR(M2C_FIELD(ctx, u8 *, 0xEC)), 0x14, 0x5D);
    DrawColoredQuadOffset(&lbl_8016B75C[2], 1, SHOP_HIGHLIGHT_GLOW_COLOR(M2C_FIELD(ctx, u8 *, 0xED)), 0x14, 0x2D);
    DrawColoredQuadOffset(&lbl_8016B75C[4], 1, SHOP_HIGHLIGHT_GLOW_COLOR(M2C_FIELD(ctx, u8 *, 0xEE)), 0x14, 0x5D);

    SetTevPresetB(1);

    /* Money/price HUD readout: ctx->unk4, clamped to 999999, drawn
     * right-to-left as decimal digit icons. */
    amount = M2C_FIELD(ctx, s32 *, 4);
    if (amount > 1000000) {
        amount = 999999;
    }
    if (amount < 10) {
        digitCount = 1;
    } else if (amount < 100) {
        digitCount = 2;
    } else if (amount < 1000) {
        digitCount = 3;
    } else if (amount < 10000) {
        digitCount = 4;
    } else if (amount < 100000) {
        digitCount = 5;
    } else {
        digitCount = 6;
    }

    xPos = 0x149;
    for (i = 0; i < digitCount; i++) {
        DrawQuadOffsetXY(&lbl_8016B75C[(amount % 10) + 0x19], 1, xPos, 0x57);
        xPos -= 0xC;
        amount /= 10;
    }

    /* Second HUD readout: 3 independent 2-digit numbers taken directly
     * from g_currentSaveSlot[0x1E..0x20] - confirmed to be the first 3
     * of a per-category "items collected" counter array (0-99 each,
     * capped via GetItemPurchaseCount), NOT part of the money total; same 3
     * bytes are also used as plain nonzero gates for the tab badges in
     * game/ShopGridBadgeDraw.c. See include/game/SaveSlotState.h for
     * the full disasm-verified writer/reader mechanism; the real-world
     * "category" label itself is still unconfirmed. */
    xPos = 0x79;
    for (i = 0; i < 3; i++) {
        u8 raw = ((u8 *) g_currentSaveSlot)[0x1E + i];
        s32 tens = raw / 10;
        s32 ones = raw % 10;
        if (tens != 0) {
            DrawQuadOffsetXY(&lbl_8016B75C[tens + 0x19], 1, xPos, 0x12B);
            DrawQuadOffsetXY(&lbl_8016B75C[ones + 0x19], 1, xPos + 0xC, 0x12B);
        } else if (ones != 0) {
            DrawQuadOffsetXY(&lbl_8016B75C[ones + 0x19], 1, xPos + 0xC, 0x12B);
        }
        xPos += 0x61;
    }
}

/**
 * @note Address: 0x8006631C
 * @note Size: 0x1CC
 * @note Match: 85.14% (fuzzy)
 *
 * The Shop screen's (game state 5) third per-frame draw helper - called
 * from UpdateShopState (game/ShopStateUpdate.c) as
 * `DrawShopGridBadges(ctx)` right after DrawShopGlowPanelsAndReadouts (game/
 * DrawShopGlowPanelsAndReadouts.c). Was a completely unclaimed 0x1CC-byte gap before this
 * pass. Real structure confirmed via direct disasm
 * (build/GKREB2/asm/auto_01_80065680_text.s, tail end) plus m2c:
 *
 *  1. Binds the currently-selected item's texture - the SAME
 *     `g_actorTable[4]->0x14`-count-indexed `g_scene->0x4C` lookup
 *     game/DrawShopGlowPanelsAndReadouts.c's own "bind #1/#3" and UpdateShopState's own
 *     draw path all already use (real mechanism confirmed identical, not
 *     guessed), then draws one quad at `lbl_8016B75C[ctx->0xA4 + 0x23]`,
 *     positioned at `(ctx->0x9C, ctx->0xA0)` - likely a "current tab"
 *     indicator, since `ctx->0xA4` mirrors game/ShopStateUpdate.c's own
 *     `ctx->0xA5` field (same `+0x23` atlas-index pattern, used there for
 *     the rotating background quad's own tab lookup).
 *  2. Loops 3 times over `g_currentSaveSlot[0x1E..0x20]` (the SAME 3
 *     per-category "items collected" counters game/DrawShopGlowPanelsAndReadouts.c's own
 *     second HUD readout draws as 2-digit numbers - see that file's own
 *     comment and include/game/SaveSlotState.h for the confirmed
 *     writer/reader mechanism - here used purely as nonzero boolean
 *     gates instead), drawing a small marker quad from
 *     `lbl_8016B75C[i+0x23]` at a position taken from 2 parallel
 *     `f32[3]` arrays inside `ctx` (`+0x70`/`+0x90`) if the flag is set.
 *     Reads as "3 tab notification badges" (you have >=1 of this
 *     category) given the shop context, real-world category label still
 *     not confirmed.
 *  3. Loops 5 times over `g_currentSaveSlot[0x19..0x1D]` (5 more bytes,
 *     distinct from step 2's range), drawing a marker quad from
 *     `lbl_8016B75C[badge+0x22]` (the byte VALUE selects which icon
 *     variant, not just a boolean - so this isn't a plain flag) at a
 *     position from 2 more parallel `f32[5]` arrays inside `ctx`
 *     (`+0x5C`/`+0x7C`). Reads as "5 grid-item notification badges", same
 *     caveat as step 2.
 *
 * NonMatching, first-cut: control flow/field-offsets/call-args cross-
 * checked against direct disasm and m2c; the int-to-float loop-counter
 * conversions (retail uses a stack-spill "magic double" trick) are
 * reproduced as plain `(f32)` casts, same accepted class as game/
 * DrawShopGlowPanelsAndReadouts.c's own comment.
 */
void DrawShopGridBadges(void *ctx) {
    extern TexturedRect lbl_8016B75C[0x35];

    u8 tab;
    s32 i;

    {
        Actor *countHolder = g_actorTable[4];
        u16 count = countHolder->param2;
        ShapeTableEntry *entry = &g_scene->shapeTable->entries[count];
        ShapeRecord *shape = entry->shape;
        EnableBlendingB();
        BindTextTexture(shape->firstPrimitive.textureId);
    }
    SetTevPresetB(1);

    tab = M2C_FIELD(ctx, u8 *, 0xA4);
    DrawQuadOffsetXY(&lbl_8016B75C[tab + 0x23], 1,
                      (s32) M2C_FIELD(ctx, f32 *, 0x9C),
                      (s32) M2C_FIELD(ctx, f32 *, 0xA0));

    for (i = 0; i < 3; i++) {
        if (((u8 *) g_currentSaveSlot)[0x1E + i] != 0) {
            f32 yBaseline = (f32) (0x4C + i * 0x61);
            f32 itemX = ((f32 *) ((u8 *) ctx + 0x70))[i];
            f32 itemY = ((f32 *) ((u8 *) ctx + 0x90))[i];
            DrawQuadOffsetXY(&lbl_8016B75C[i + 0x23], 1,
                              (s32) (itemX + yBaseline),
                              (s32) (284.0f + itemY));
        }
    }

    for (i = 0; i < 5; i++) {
        u8 badge = ((u8 *) g_currentSaveSlot)[0x19 + i];
        if (badge != 0) {
            f32 yBaseline = (f32) (0x42 + i * 0x3D);
            f32 itemX = ((f32 *) ((u8 *) ctx + 0x5C))[i];
            f32 itemY = ((f32 *) ((u8 *) ctx + 0x7C))[i];
            DrawQuadOffsetXY(&lbl_8016B75C[badge + 0x22], 1,
                              (s32) (itemX + yBaseline),
                              (s32) (212.0f + itemY));
        }
    }
}

/**
 * @note Address: 0x80066540
 * @note Size: 0x5BC
 * @note Match: 76.48% (fuzzy)
 *
 * The Shop screen's (game state 5) real `init` entry point -
 * `g_gameStates[GAME_STATE_SHOP].init` (game/GameState.h). Was a
 * completely unclaimed gap before this pass. Takes NO real arguments
 * (confirmed via disasm: the huge `clrlwi/subfic/stwux` dynamic-size
 * prologue never reads r3/r4 before overwriting them), same convention
 * as InitPicwickState/InitLevelState.
 *
 * Allocates+zeroes the 0x77C0-byte shop state block (`lbl_8029C0D0`,
 * shared with game/ShopMenuGrid.c/game/ShopStateUpdate.c), resets the
 * scene and font atlases, switches to the async DVD-read+disc-
 * error-polling mode for its own asset load (`SetDvdReadMode(1)`/
 * `SetSyncDvdRead` - see game/DvdReadMode.c's own extern comment for the
 * confirmed polarity: this is NOT "sync mode", the old function names had
 * it backwards),
 * initializes a per-state object-node pool (`InitObjectPoolNodes`,
 * paired with `ExitShopState`'s own `ReleaseObjectPoolNodes`
 * call at the SAME `ctx+0x334` offset - see that function's own header),
 * configures the state's own animation-channel substruct
 * (`ctx->0x700->0x74`, via `SwitchAnimChannel(renderCtx, 2)` - real 2-arg
 * signature, see game/SwitchAnimChannel.h) and a shared 3D-text config
 * (`ConfigurePadRepeatState(1, 0xF, 8, 4)`), optionally preps a per-item text-cache
 * fade-in entry if `g_actorTable` (see game/ShopMenuGrid.c) is non-NULL,
 * copies a shared font-atlas 3x3-ish matrix block
 * (`StoreFontAtlasFieldGlobal`'s own real return value, `&g_fontBindingDesc`
 * - NOT void despite that file's own C-level `void` signature; see this
 * file's own local extern comment) into TWO places in the state block
 * (`ctx+0x2A8.. `/`ctx+0x2CC..`), copies a 20-byte block of `saveSlot`
 * fields into `ctx+0x31E..0x331` and a 5-byte "unlock streak" table from
 * `saveSlot+0x19..0x1D` into `ctx+0x318..0x31C` (counting non-zero
 * entries into `ctx+0x31D`), inits the camera-target 3x3 matrix at
 * `ctx+0x38` to identity, seeds `ctx->0x700`'s own camera-target fields
 * from `g_shopTabCameraTargets[1]` (the SAME per-tab table game/ShopMenuGrid.c's
 * own tail block blends toward every frame - this seeds tab 1's target
 * as the initial value, since `ctx->1` = 1 here), and finally starts a
 * fade from opaque to transparent black on g_screenFadeOverlay before
 * enabling ambient sound channel 5.
 *
 * NonMatching, honest first-cut: control flow/field-offsets/call-args
 * cross-checked against direct disasm
 * (build/GKREB2/asm/auto_01_80066540_text.s); one real m2c misattribution
 * found and fixed by hand - `SwitchAnimChannel`'s call site guessed a bogus
 * 5-arg signature (3 unrelated leftover live registers), same class of
 * bug already documented+fixed in game/ShopMenuGrid.c's own call to the
 * same function (real 2-arg signature independently confirmed by 4 other
 * project-wide callers).
 *
 * The `saveSlot`-to-`ctx` 20-byte copy is a real `for` loop over 2 local
 * `u8 *` pointers (MWCC fully unrolls it to 20 inline `lbz`/`stb`
 * pairs) rather than a `memcpy()` call - `bl memcpy` is the wrong shape
 * entirely.
 *
 * IMPORTANT: this memcpy->loop rewrite is a real `raw_bytes_match`
 * improvement that REGRESSES `fuzzy_match_percent` (confirmed by
 * isolating each fix independently - the alignment fix alone improves
 * both metrics). This is the objdiff-cli branch/instruction-alignment
 * display artifact documented in `tools/elfutil.py`'s own
 * `raw_bytes_match()` docstring: unrolling the loop shifts every later
 * relative branch offset, which the FUZZY diff mode (unlike
 * `raw_bytes_match`) doesn't correct for. Per this project's stated
 * verification policy (`raw_bytes_match` is ground truth,
 * `fuzzy_match_percent` is not), do NOT revert this pair back to
 * `memcpy()` just because the tracked percentage looks worse.
 *
 * The font-atlas 8-word double-destination copy is 2 independent
 * per-destination loops, not one shared loop - retail reloads
 * `fontGlobal` a 2nd, independent time for the 2nd destination.
 *
 * Remaining structural gap: retail's 20-byte copy above is NOT this
 * file's plain unrolled loop - it's a real `mtctr`/`bdnz`-counted loop
 * (outer trip count 2) with a 10x-unrolled body using register-indexed
 * `lbzx`/`stbx` off a loop-carried base register, i.e. retail's own
 * compile chose partial unrolling with runtime index arithmetic where
 * this compile chooses full static unrolling with immediate offsets for
 * the exact same 20-iteration `for` loop. Tried an explicit outer-2/
 * inner-10 nested loop hand-modeling retail's own partial-unroll shape,
 * and a `while (count-- > 0) *dst++ = *src++;` pointer-decrement form
 * hoping to hit MWCC's recognized-memcpy-loop codegen path - both fully
 * unroll anyway and regress further. Same class of not-fixable-by-
 * source-restructuring compiler-idiom plateau as
 * game/SetCurrentSlotFlag0x92.c's own documented indexed-store
 * residual - a permuter run scoped to just this loop's shape is the
 * next reasonable step, not further hand permutation.
 */
void InitShopState(void) {
    extern void *lbl_8029C0D0;

/* real 0-arg signature, TRUE 100% elsewhere - see game/DvdReadMode.c. This call site loads `1.0f` into f1 right before the `bl`, but the real function never reads it - same class of dead-argument m2c misattribution as elsewhere in this file. */
    /* real signature: game/StoreFontAtlasFieldGlobal.h */
/* still-unclaimed (0x1D8 bytes) - out of scope this pass */
/* TRUE 100% elsewhere, see game/SetScreenFadeOverlayEasingType.c */


    void *saveSlot = g_currentSaveSlot;
    Scene *scene = g_scene;
    void *ctx;
    void *renderCtx;
    s32 i;
    u8 unlockStreak;

    ctx = Z_Malloc(0x77C0);
    lbl_8029C0D0 = ctx;
    memset(ctx, 0, 0x77C0);

    ResetScene(scene);
    ResetFontAtlases();
    SetDvdReadMode(1);
    LoadStateScene(scene, &g_stateAssetTable[2], FALSE, NULL);
    InitObjectPoolNodes(scene, (u8 *) ctx + 0x334, 2);

    renderCtx = M2C_FIELD(ctx, void **, 0x700);
    {
        /* retail loads 0.7f ONCE and reuses the register for all
         * 3 stores (disasm-confirmed - 1 lfs, not 3). */
        f32 zero = 0.7f;

        M2C_FIELD(renderCtx, f32 *, 0x68) = zero;
        M2C_FIELD(renderCtx, f32 *, 0x6C) = zero;
        M2C_FIELD(renderCtx, f32 *, 0x70) = zero;
    }
    M2C_FIELD(renderCtx, s32 *, 0x10) = M2C_FIELD(renderCtx, s32 *, 0x10) & 0x9FFFFFBF; /* dead - immediately overwritten below, kept for honest byte-for-byte parity with retail */
    M2C_FIELD(renderCtx, s32 *, 0x10) = 0x18000000;
    *M2C_FIELD(renderCtx, s32 **, 0x74) |= 0x40000000;
    SwitchAnimChannel(renderCtx, 2);

    ConfigurePadRepeatState(1, 0xF, 8, 4);

    if (g_actorTable[0] != 0) {
        u16 count = M2C_FIELD(g_actorTable[0], u16 *, 0x14);
        ShapeTableEntry *entry = &g_scene->shapeTable->entries[count];
        ShapeRecord *shape = entry->shape;
        void *texBindingCache = g_renderState.texBindingCache;
        void *texCacheEntry = GetTextureCacheSlot(texBindingCache, shape->firstPrimitive.textureId);
        u8 alpha;

        M2C_FIELD(texCacheEntry, f32 *, 0x14) = 0.1f;
        alpha = (u8) (255.0f * (1.0f - M2C_FIELD(texCacheEntry, f32 *, 0x14)));
        M2C_FIELD(texCacheEntry, u8 *, 3) = alpha;
        M2C_FIELD(texCacheEntry, u8 *, 0xF) = alpha;
        M2C_FIELD(texCacheEntry, u16 *, 0x1C) = (u16) (M2C_FIELD(texCacheEntry, u16 *, 0x1C) | 0x10);
        M2C_FIELD(M2C_FIELD(texCacheEntry, void **, 0x20), u8 *, 4) = 3;
    }

    {
        /* real return value = &g_fontBindingDesc - NOT void despite that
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

    /* Two rows of 10 flag bytes; retail has the 10 copies unrolled inside
     * a 2-iteration counter loop. */
    for (i = 0; i < 2; i++) {
        s32 off = i * 10;

        M2C_FIELD(ctx, u8 *, 0x31E + off + 0) = M2C_FIELD(saveSlot, u8 *, 0x1E + off + 0);
        M2C_FIELD(ctx, u8 *, 0x31E + off + 1) = M2C_FIELD(saveSlot, u8 *, 0x1E + off + 1);
        M2C_FIELD(ctx, u8 *, 0x31E + off + 2) = M2C_FIELD(saveSlot, u8 *, 0x1E + off + 2);
        M2C_FIELD(ctx, u8 *, 0x31E + off + 3) = M2C_FIELD(saveSlot, u8 *, 0x1E + off + 3);
        M2C_FIELD(ctx, u8 *, 0x31E + off + 4) = M2C_FIELD(saveSlot, u8 *, 0x1E + off + 4);
        M2C_FIELD(ctx, u8 *, 0x31E + off + 5) = M2C_FIELD(saveSlot, u8 *, 0x1E + off + 5);
        M2C_FIELD(ctx, u8 *, 0x31E + off + 6) = M2C_FIELD(saveSlot, u8 *, 0x1E + off + 6);
        M2C_FIELD(ctx, u8 *, 0x31E + off + 7) = M2C_FIELD(saveSlot, u8 *, 0x1E + off + 7);
        M2C_FIELD(ctx, u8 *, 0x31E + off + 8) = M2C_FIELD(saveSlot, u8 *, 0x1E + off + 8);
        M2C_FIELD(ctx, u8 *, 0x31E + off + 9) = M2C_FIELD(saveSlot, u8 *, 0x1E + off + 9);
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
        /* retail loads 0.5f ONCE here and reuses the same register
         * for all 10 stores (confirmed via disasm - only 1 lfs, not 10);
         * a plain repeated `M2C_FIELD(...) = 0.5f;` per field
         * compiles as 10 independent reloads instead. */
        f32 zero = 0.5f;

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
        Mtx44ToMtx33(identity, (f32 (*)[3]) ((u8 *) ctx + 0x38));
    }

    M2C_FIELD(ctx, f32 *, 0x2F0) = 320.0f;
    M2C_FIELD(ctx, f32 *, 0x2F4) = 160.0f;
    M2C_FIELD(ctx, f32 *, 0x2F8) = 0.2f;
    M2C_FIELD(ctx, f32 *, 0x2FC) = 1.0f;
    M2C_FIELD(ctx, u8 *, 1) = 1;

    {
        u8 tab = M2C_FIELD(ctx, u8 *, 1);

        *(Vec *) ((u8 *) renderCtx + 0x38) = g_shopTabCameraTargets[tab];
    }

    M2C_FIELD(ctx, s32 *, 0x34) = 0;
    M2C_FIELD(ctx, s32 *, 0x30) = 0;
    {
        /* retail loads 8400.0f ONCE and reuses the register for all
         * 3 stores (disasm-confirmed - 1 lfs, not 3). */
        f32 v = 8400.0f;

        M2C_FIELD(ctx, f32 *, 0xAC) = v;
        M2C_FIELD(ctx, f32 *, 0xA0) = v;
        M2C_FIELD(ctx, f32 *, 0x9C) = v;
    }
    M2C_FIELD(ctx, f32 *, 0xB4) = -100.0f;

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
    if (GetItemPurchaseCount(saveSlot, 0) >= 0x63 && GetItemPurchaseCount(saveSlot, 1) >= 0x63 && GetItemPurchaseCount(saveSlot, 2) >= 0x63) {
        M2C_FIELD(ctx, u8 *, 3) = M2C_FIELD(ctx, u8 *, 3) | 2;
        M2C_FIELD(ctx, u8 *, 2) = 0;
    }

    {
        void *sub = g_scene->activeView;

        M2C_FIELD(sub, u8 *, 0x2F0) = 0;
        SetVec3(sub, 0.0f, 0.5f, -1.4f);
        M2C_FIELD(sub, f32 *, 0x164) = DEG_TO_RAD(55.0f);
        UpdateSceneViewProjection(sub);
        {
            /* retail reloads 1.0f/0.0f fresh here (the
             * SetVec3/UpdateSceneViewProjection calls above clobber volatile FP
             * regs, so the earlier args' registers can't survive across
             * them) but then caches each ONE load and reuses it for all 3
             * (1.0) / 6 (0.0) stores of this identity-matrix-shaped block
             * (disasm-confirmed - exactly 2 lfs here, not 9). */
            f32 zero = 0.0f;
            f32 one = 1.0f;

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
        AlignedColor4f colorStart;
        AlignedColor4f colorEnd;

        colorStart.c = lbl_8014A290;
        colorEnd.c = lbl_8014A2A0;

        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart.c, &colorEnd.c, 1.0f, 0.5f);
    }
    g_screenFadeOverlay.flags |= 1;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;
    SetAmbientSoundChannel(0, 5);
}

/**
 * @note Address: 0x800664E8
 * @note Size: 0x58
 * @note Match: 100.00% (fuzzy)
 *
 * Exit handler for game state 5 (shop). Tears down the same pool node
 * (`ctx+0x334`) InitShopState's own InitObjectPoolNodes call
 * sets up, resets the scene, and frees the shared state block.
 */
void ExitShopState(void) {
    extern void *lbl_8029C0D0;

    SetAmbientSoundChannel(0, 0);
    ClearPadSlotFlags(1U);
    ReleaseObjectPoolNodes(g_scene, (u8 *) lbl_8029C0D0 + 0x334);
    ResetScene(g_scene);
    Z_Free(lbl_8029C0D0);
    lbl_8029C0D0 = 0;
}
