#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/ShopMenuGrid.h"
#include "game/Message.h"
#include "game/RenderPipelineState.h"
#include "game/DrawGradientQuad.h"
#include "game/DrawQuad.h"
#include "game/SinCosPoly.h"
#include "game/fn_800ACD78.h"
#include "game/MaybeDrawColorFadeWidget.h"
#include "game/fn_8013F0F0.h"
#include "game/fn_80065680.h"
#include "game/ShopGridBadgeDraw.h"
#include "game/SetTevPresetA.h"
#include "game/fn_800A4DDC.h"
#include "game/ForwardSimpleEvent1.h"
#include "game/LanguageStringTables.h"

/**
 * @note Address: 0x80063D0C
 * @note Size: 0x278
 *
 * The Shop screen's (game state 5) real per-frame `update` entry point -
 * `g_gameStates[GAME_STATE_SHOP].update` (game/GameState.h). Was a
 * completely unclaimed gap (no splits.txt/configure.py entry at all)
 * before this pass; split into its own file (address non-contiguous with
 * MaybeInitShopState/MaybeExitShopState, game/ShopState.c) - same
 * convention as game/PicwickState_2.c's own UpdatePicwickState.
 *
 * `arg` is forwarded UNCHANGED to `MaybeUpdateShopMenuGrid(lbl_8029C0D0,
 * arg)` (game/ShopMenuGrid.c/game/ShopMenuGrid.h) - confirmed via direct
 * disasm (`mr r4, r3` happens before anything else touches r3/r4), the
 * exact "state-block + caller's own arg" forwarding convention
 * UpdatePicwickState already uses for `fn_8005B4A8`.
 *
 * After the grid update, if `g_frameUpdateSuspended` (a real, project-wide
 * "hide/suppress this frame's own draw" gate - purpose beyond that
 * unconfirmed) is zero, this function ALSO does the Shop screen's own
 * real per-frame DRAW: resets/binds text render state, paints a solid
 * fullscreen overlay quad (`MaybeDrawFullscreenGradientQuad` called with
 * the SAME color for both arguments, so not really a gradient here),
 * calls 2 further draw helpers, both taking just `ctx` - `fn_80065680`
 * (game/fn_80065680.c, a bundle of highlight-glow panels + 2 numeric HUD
 * readouts, left unnamed - see that file's own comment) and
 * `MaybeDrawShopGridBadges` (game/ShopGridBadgeDraw.c, per-tab/per-item
 * notification badges) - forwards 2 UI text/icon events
 * (`MaybeForwardSimpleEvent1`, now a real plain-C 7-arg function - see
 * game/ForwardSimpleEvent1.c's own top comment), rebinds a texture via
 * `Thunk_800A52D8`/
 * `BindTextTexture`, and finally spawns a rotating background quad via
 * the still-unclaimed `fn_800A4DDC` (real 10-arg signature - entry pointer
 * + 8 SinCosPoly-rotated corner coordinates + 1 scale float - see that
 * file's own header for the correction from an earlier "11-arg" guess).
 *
 * NonMatching, control flow/field-offsets/call-args cross-checked against
 * direct disasm (build/GKREB2/asm/auto_01_80063A08_text.s). 2 real m2c
 * call-site misattributions found and fixed by hand in the honest-first-cut
 * pass: `SetFontAtlas` guessed a bogus 2nd arg (real signature is 1-arg,
 * `game/Message.h` - the 2nd register m2c grabbed is just a leftover live
 * value, never read by the real function); `Thunk_800A52D8` guessed 2
 * bogus args (real signature is 0-arg, TRUE 100% elsewhere - see
 * game/SetTevPresetA.c - the 2 registers m2c grabbed are only used to
 * compute `BindTextTexture`'s own real argument, unrelated to this call).
 * `fn_8012BF64`-class ps_sub/ps_muls0/ps_add paired-single math is NOT
 * present in this function (SinCosPoly + fctiwz-based float-to-int here
 * decode cleanly via m2c, unlike game/ShopMenuGrid.c's inline blend).
 *
 * UPDATED 2026-09-05, pushed toward byte-exactness (raw_bytes_match went
 * from 127 to 26 real word-diffs; object size now matches retail exactly,
 * 632 bytes both sides - it no longer reports a length mismatch). 4 real
 * bugs found and fixed, in order of impact:
 * (1) `fn_800A4DDC`'s call site was missing an 8th int corner argument -
 * real disasm has exactly 8 `fctiwz` int conversions (the 8th spills to
 * the caller's own outgoing-arg stack slot at r1+0x8, since only 8 GPRs -
 * r3..r10 - cover the entry pointer + first 7), not 7; the missing 8th is
 * `cosScaled + tiltMinus`, the natural 4th corner pairing with the
 * existing `sumA + sinScaled`/`tiltMinus - cosScaled` combos already
 * present. The call's 3 trailing "extra" float args (a prior pass's
 * `sinScaled`/`sumA`/`tiltPlus`) were themselves a 3rd, previously
 * undocumented m2c misattribution of the SAME class as the 2 above - real
 * retail sets up NO float registers beyond `f1` (the scale) before the
 * `bl`, so those 3 were just live-but-unread leftover registers, not real
 * arguments. Net effect: same 11 total non-entry-pointer args before and
 * after, just a 7-int/4-float split corrected to the real 8-int/1-float
 * one.
 * (2) Retail scales `sinRaw`/`cosRaw` (SinCosPoly's own address-taken
 * outputs) IN PLACE (`stfs` back to the exact same stack slots) rather
 * than into separate `sinScaled`/`cosScaled` locals - the same
 * address-taken-local-reuse convention already established in
 * game/LevelState.c's own comment. Removing the separate locals and
 * mutating `sinRaw`/`cosRaw` directly reproduces this exactly, and also
 * closed the whole-function stack-frame size gap (0x60 vs retail's real
 * 0x70) that this reuse was hiding.
 * (3) The 2 `MaybeForwardSimpleEvent1` calls do NOT share one cached
 * `tableEntry` pointer - retail reloads `g_activeStockedItemTable` fresh and
 * re-derives the index address independently for EACH call (2 separate
 * `lwz ...,g_activeStockedItemTable@sda21`, confirmed via disasm). Recomputing the
 * address inline at each call site instead of caching it in a shared local
 * reproduces that redundant-load shape - this alone closed the bulk of the
 * remaining gap (127 -> 41 word-diffs).
 * (4) `g_fadeStateWidget` was declared as a lone `u8`, but its real symbol size
 * is 0x40 (config/GKREB2/symbols.txt) - the undersized declaration made
 * MWCC wrongly treat it as SDA-eligible (a single `lbz ...@sda21`) where
 * retail's real (non-SDA, too-big-for-sdata) symbol uses full `lis`/`lbzu`
 * addressing. Re-declaring it `u8[0x40]` fixed the addressing AND closed
 * the function's remaining 4-byte length mismatch in one step (41 -> 26
 * word-diffs).
 *
 * UPDATED 2026-09-11: retyping `g_activeStockedItemTable` as a real
 * `StockedItemEntry *` (see [[kero_exploded_struct_to_array_pattern]]) and
 * indexing it as `g_activeStockedItemTable[itemTabByte].name/.desc` instead
 * of the old raw `M2C_FIELD((u8*)table + itemTabByte*8, void**, 0/4)` cast
 * closed the 2nd `MaybeForwardSimpleEvent1` call site's own indexed-load
 * residual entirely (26 -> 20 word-diffs) - real struct-field indexing
 * reproduces retail's `lwz table@sda21; lwzx` shape better than raw offset
 * math did, not just a cosmetic cleanup.
 *
 * The remaining 20-word gap is 2 SEPARATE, already-diagnosed residuals, both
 * the same 2 tie-break classes documented project-wide (see the
 * Register-tiebreak playbook) - none are logic/structure bugs:
 * (a) TWO remaining call sites (the `tab`/`itemTabByte` byte lookup near the
 * top, and the `itemField8`/`BindTextTexture` double-indirection near
 * `Thunk_800A52D8`) still derive a pointer as `base + scaledIndex` and then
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
void MaybeUpdateShopState(s32 arg) {
    extern void *lbl_8029C0D0; /* shop state block, see game/ShopState.c */
    extern s32 g_frameUpdateSuspended;   /* real, project-wide "suppress this frame's draw" gate - purpose beyond that unconfirmed */
    extern void *g_actorManager;
    extern s32 lbl_80262AD8[]; /* real .bss render-slot-handle array (640 s32 entries) - see game/ShopMenuGrid.c's own comment, which re-typed this from a bogus single `void *` */
    extern StockedItemEntry *g_activeStockedItemTable; /* CONFIRMED (2026-09): the language-selected pointer set by MaybeSetLanguageStringTables (0x800CE0F0) to one of g_stockedItemTableEnglish (English)/g_stockedItemTableSpanish (Spanish)/g_stockedItemTableFrench (French)/g_stockedItemTableGerman (German)/g_stockedItemTableItalian (Italian) in game/sweep_data/sweep_data_8024B138.c - the real "STOCKED" item name+description table for the VS Mode GET READY screen's item-loadout picker (18 real items + 2 frog-character bios; see that table's own top comment for the full identity list). Indexed here by a per-item "tab" byte to draw the currently-highlighted item's name/description on this (Shop) screen - same table, different UI consumer. */
    extern TexturedRect lbl_8016B75C[0x35]; /* .data, a real 0x35-entry TexturedRect atlas table (0x10-byte stride == sizeof(TexturedRect) exactly) - confirmed while landing game/fn_80065680.c/game/ShopGridBadgeDraw.c, which both index this same table; per-entry real meaning still otherwise unconfirmed */

    extern u8 g_colorFadeWidget[0xA0]; /* shared progress-bar widget, see game/ShopMenuGrid.c's own comment */
    extern u8 g_fadeStateWidget[0x40]; /* real symbol size is 0x40 (config/GKREB2/symbols.txt), NOT a lone byte - the undersized `u8` declaration this pass replaced made MWCC wrongly treat it as SDA-eligible (a single `lbz ...@sda21`) where retail's real (non-SDA, too-big) symbol uses full lis/lbzu addressing */

    extern f32 lbl_8029DCD0, lbl_8029DCD4, lbl_8029DCD8, lbl_8029DCDC;

    void *ctx = lbl_8029C0D0;
    f32 angleScale;
    f32 sumA, sumB;

    MaybeUpdateShopMenuGrid(ctx, arg);

    if (g_frameUpdateSuspended == 0) {
        f32 cosRaw, sinRaw;
        u8 tab, itemTabByte;
        void *item;
        void *itemField8;

        MaybeResetTextWindows();
        MaybeSetTextRenderState();
        MaybeDrawFullscreenGradientQuad(0x5DA4FFFF, 0x5DA4FFFF);
        fn_80065680(ctx);
        MaybeDrawShopGridBadges(ctx);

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
        MaybeForwardSimpleEvent1(0x36, 0x170, 0x12, 0x14, 0,
                                  (void *) g_activeStockedItemTable[itemTabByte].name,
                                  0xE758A5FF);
        MaybeForwardSimpleEvent1(0x36, 0x185, 0x12, 0x15, 1,
                                  (void *) g_activeStockedItemTable[itemTabByte].desc,
                                  0x5757FF);
        MaybeRestoreRenderState();
        fn_800ACD78((s32) g_actorManager);
        MaybeSetTextRenderState();

        /* Real access is a double indirection: lbl_80262AD8[4] (0x10/4 -
         * a render-slot handle) is itself a pointer, and ITS +0x14 field
         * (a u16 count) indexes g_actorManager's own +0x4C array. */
        {
            void *countHolder = (void *) lbl_80262AD8[4];
            u16 count = M2C_FIELD(countHolder, u16 *, 0x14);

            item = (u8 *) M2C_FIELD(g_actorManager, u8 **, 0x4C) + count * 8;
        }
        itemField8 = M2C_FIELD(item, void **, 8);
        Thunk_800A52D8();
        BindTextTexture((s32) M2C_FIELD(itemField8, u16 *, 0x2E));

        SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 1);
        MaybeSetTevPresetB(1);

        angleScale = (M2C_FIELD(ctx, u8 *, 0) < 5) ? lbl_8029DCD0 : lbl_8029DCD4;
        SinCosPoly(&sinRaw, &cosRaw, M2C_FIELD(ctx, f32 *, 0xA8));
        /* Retail scales sinRaw/cosRaw IN PLACE (stfs back to the exact same
         * stack slots SinCosPoly wrote its outputs to) rather than into
         * separate "scaled" locals - matches this project's established
         * address-taken-local-reuse convention (see game/LevelState.c's own
         * comment). */
        sinRaw *= lbl_8029DCD8;
        cosRaw *= lbl_8029DCD8;
        sumA = lbl_8029DCDC + cosRaw; /* == cosScaled's "outer" corner */
        sumB = lbl_8029DCDC - cosRaw; /* == cosScaled's "inner" corner */
        {
            f32 tilt = M2C_FIELD(ctx, f32 *, 0xAC);
            f32 tiltMinus = tilt - sinRaw;
            f32 tiltPlus = tilt + sinRaw;
            void *entry = &lbl_8016B75C[M2C_FIELD(ctx, u8 *, 0xA5) + 0x23]; /* see this file's own comment on lbl_8016B75C */

            fn_800A4DDC(entry,
                        (s32) (sumB - sinRaw), (s32) (tiltPlus - cosRaw),
                        (s32) (sumA - sinRaw), (s32) (tiltMinus - cosRaw),
                        (s32) (sumB + sinRaw), (s32) (cosRaw + tiltPlus),
                        (s32) (sumA + sinRaw), (s32) (cosRaw + tiltMinus),
                        angleScale);
        }

        if (g_colorFadeWidget[0] != 0) {
            MaybeDrawColorFadeWidget(g_colorFadeWidget);
        }
        if (g_fadeStateWidget[0] != 0) {
            fn_8013F0F0();
        }
        MaybeRestoreRenderState();
        MaybeFinishFrameCopy();
    }
}
