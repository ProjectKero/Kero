#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/AmbientSoundChannel.h"
#include "game/ShopMenuGrid.h"
#include "game/fn_800AD144.h"
#include "game/fn_8006E3DC.h"
#include "game/fn_8012C2B0.h"
#include "game/Mtx44ToMtx33.h"
#include "game/Mtx33ToMtx44Alt.h"
#include "game/BuildRotationMatrices.h"
#include "game/fn_8012BF64.h"
#include "game/fn_80026D7C.h"
#include <dolphin/pad.h>
#include "game/AdvanceGrowState.h"
#include "game/PlayUISound.h"
#include "game/Mtx44Identity.h"
#include "game/MtxRowConcat.h"

/**
 * @note Address: 0x80063F84
 * @note Size: 0x16FC
 *
 * The Shop screen's (game state 5) real per-frame update core - called
 * directly from `MaybeUpdateShopState` (game/ShopStateUpdate.c) as
 * `MaybeUpdateShopMenuGrid(lbl_8029C0D0, arg)`, the exact same
 * "state-block + caller's own arg" convention `MaybeUpdatePicwickState`
 * uses to forward to its own real update function (`fn_8005B4A8`) - see
 * game/PicwickState_2.c. CONFIRMED (not just guessed) once
 * MaybeUpdateShopState itself was decompiled this pass: its own real
 * disasm does exactly `r3 = r4 = lbl_8029C0D0; r4 = <own incoming arg>;
 * bl MaybeUpdateShopMenuGrid`, matching this file's signature verbatim.
 * NOT unclaimed/unreferenced: this was a completely unclaimed 0x16FC-byte
 * gap in splits.txt (no Object() at all) before this pass, found only by
 * disassembling the raw retail bytes directly and locating its own `bl`
 * from `MaybeUpdateShopState`.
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
 *     - PAD_BUTTON_B -> requests GAME_STATE_COURSE_SELECT (back out to
 *       the course/hub screen).
 *     - PAD_BUTTON_X -> requests GAME_STATE_PICWICK (the real, and only
 *       confirmed, entry point into game state 4 found this session -
 *       MaybeRequestPicwickTransition's own wrapper has zero real
 *       callers, see that file's own comment).
 *     - PAD_BUTTON_A -> attempts to buy the currently-selected grid item
 *       (checked against `g_soundEngineState+0x70`, a money/points
 *       total), advancing to mode 2 (a purchase-animation sequence) on
 *       success.
 *     - Otherwise, d-pad/phantom bits move the grid cursor
 *       (`ctx+0x1`=row, `ctx+0x2`=column-ish flag) with a real bought/
 *       cooldown gate (`ctx+0x3`) before allowing further movement.
 *  - Per-item cursor-highlight easing (`ctx+0xE4..0xE9` etc, scaled by
 *    `lbl_8029DD88`) and a real inline paired-single position-blend,
 *    hand-transcribed as an `asm{}` block (m2c can't decode ps_sub/
 *    ps_muls0/ps_add - kero_ps_math_asm_blocks memory; established
 *    convention, see game/HubTransitionUpdate.c's own
 *    ScaleBoxAboutCenterAndDraw / game/DrawText.c's scale-about-pivot
 *    transform) directly from disasm at 0x800655A4-0x800655F0, followed
 *    by a call into `fn_8012BF64` (confirmed via direct disasm to be a
 *    SEPARATE, genuinely 2-arg call - `ctx`/`lbl_8029DD88` - not part of
 *    the blend itself; see that function's own header for what's
 *    confirmed of its body). CONFIRMED REAL BUG found via this
 *    transcription: a prior scalar port blended a bogus 4TH field
 *    (renderCtx+0x44, sourced from target+0xC) that doesn't exist -
 *    retail's real Vec3 blend only ever touches renderCtx+0x38/+0x3C/
 *    +0x40 against `lbl_8016B738`'s own real 3-float (0xC-byte) per-tab
 *    record; `target+0xC` was actually reading/writing the NEXT tab's
 *    own first field. See the blend's own inline comment for the full
 *    writeup.
 *
 * NonMatching, honest first-cut: real control flow, field offsets, and
 * call arguments cross-checked against direct disasm
 * (build/GKREB2/asm/auto_01_80063A08_text.s) and 2 established real
 * signatures already confirmed elsewhere in this codebase
 * (fn_801402A8/Mtx44Identity - see game/DrawEngineFlush.c/game/AllocTask.c),
 * PLUS several more m2c argument-count misattributions found and fixed by
 * hand: fn_8006E3DC's 2 single-arg-looking call sites are both missing
 * their real 1st arg, `g_soundEngineState`, silently reused from far
 * earlier in the function (same class of bug as
 * game/OptionsLanguageSetting.c's documented fn_8012ED64 case);
 * fn_8012C2B0's call site guessed a bogus 5-arg signature (real signature
 * is 2-arg, `(ctx, mode)`, already independently confirmed by 4 other
 * callers project-wide - see include/game/fn_8012C2B0.h); fn_8012BF64's
 * call site guessed 2 more bogus args on top of a wrong 2nd-arg value.
 * `fn_80069B20`/`fn_80069B6C` are now `Mtx44ToMtx33`/`Mtx33ToMtx44Alt`
 * (`Alt` because game/Mtx33ToMtx44.c already owns the plain name for a
 * different real function at a different address - see
 * game/Mtx44Mtx33Convert.c); `fn_80142330` is now decompiled alongside
 * its retail-contiguous twin `fn_801421E8` in game/BuildRotationMatrices.c;
 * `fn_800AD144`/`fn_8006E3DC`/`fn_80026D7C`/`fn_8012C2B0` all have real,
 * project-wide-confirmed signatures via their own shared headers.
 * `fn_8012BF64` remains only signature-confirmed (its own body depends on
 * 3 more still-unclaimed keyframe-table helpers, fn_8012AD28/fn_8012A8F0/
 * fn_8012AB2C, not chased this pass).
 *
 * Re-verified pass: cases 2/3's "anchor" lookup (`&lbl_80262AD8 +
 * ctx[tab*8+8]*8` in a prior guess) was a genuine bug, not just a
 * coincidentally-fine scaling quirk - direct disasm at 0x800643ac and
 * 0x800644f8 shows the real address is `&lbl_80262AD8 + itemId*4 + 0x28`
 * (itemId = `ctx[tab*8+8]`, a byte already read the same way elsewhere in
 * this function). Since 0x28 bytes = 10 `s32` elements, and
 * `lbl_80262AD8` is the SAME 640-entry `s32[]` render-slot-handle array
 * ActorEventHandlerCluster_*.c files already established (see e.g.
 * game/ActorEventHandlerCluster_8002DC24.c's own comment) - not a
 * separate single-pointer "per-item render-slot table" as this file
 * previously declared it - the real expression is just
 * `lbl_80262AD8[itemId + 10]`, no `M2C_FIELD`/`+0x28` needed. Fixing the
 * extern's type from `void *` to `s32[]` also fixed a real codegen
 * side effect: MWCC was treating the old 4-byte `void *` declaration as
 * small-data-eligible and emitting an out-of-range `R_PPC_EMB_SDA21`
 * relocation for it (`&lbl_80262AD8` is ~0x40F68 bytes from both
 * _SDA_BASE_ and _SDA2_BASE_, far outside the +-32KB reach) instead of
 * retail's real `lis`/`addi` pair - fixed as a side effect of using the
 * project's own established array type. Raised this function's own fuzzy
 * match 51.52% -> 52.68% (no other function regressed). This also
 * reconciles part of the "2 usages not reconciled" open question noted in
 * game/LevelStateUpdate.c's own `lbl_80262AD8` comment - ShopState.c and
 * ShopStateUpdate.c still use the old `extern void *lbl_80262AD8` local
 * declaration and haven't been re-checked against the array type this
 * pass.
 *
 * UPDATED (byte-level pass via tools/elfutil.py diff_symbol/raw_bytes_match,
 * ground truth over fuzzy_match_percent throughout): 52.68% -> 58.10%
 * fuzzy, object size 0x1330 vs retail's real 0x16FC (still NonMatching,
 * this function is too large for one pass to close fully). 3 real,
 * confirmed fixes landed:
 *  1) The paired-single position-blend (see above) transcribed as a real
 *     `asm{}` block, which also fixed a genuine bogus-4th-field bug (see
 *     that block's own comment).
 *  2) `g_soundEngineState` was cached into one local (`soundState`) at
 *     function entry and reused everywhere - real retail disasm shows it
 *     reloaded fresh via `@sda21` at multiple points through the function
 *     instead (confirmed via relocation-count diff: retail has 8 distinct
 *     `g_soundEngineState` relocations, the cached-local version only had
 *     1). Removed the local, every use now references `g_soundEngineState`
 *     directly - same bug class as this project's other "redundant reload,
 *     not shared cache" fixes this session (game/ShopStateUpdate.c's
 *     `MaybeForwardSimpleEvent1` note). NOTE: this compile now reloads it
 *     18 times (more than retail's 8) - closer to retail's real
 *     non-cached shape than the single-cache version, but not yet an exact
 *     match; the remaining gap is register-allocation/scheduling policy
 *     (accepted residual, not chased further).
 *  3) The post-switch "item price/afford state" block was NOT the single
 *     `if (ctx->3 != 3) { <fn_8006E3DC-gated 3-way> } else { item->1=3; }`
 *     a prior guess assumed. Real disasm (0x80064b64-0x80064c2c) gates on
 *     `ctx->3 == 3` for the item->1=3 case, and its "else" side is itself
 *     split on `ctx->2` into 2 STATICALLY separate (byte-identical)
 *     `fn_8006E3DC(g_soundEngineState, item->0)`-then-threshold blocks -
 *     confirmed via `find_bl_callers`: this function has 5 real
 *     `fn_8006E3DC` call sites total, not 4 (the prior single-call-site
 *     version was missing one). `ctx->2` doesn't change the outcome (both
 *     branches compute the same result) but is reproduced verbatim since
 *     retail's own compiled code genuinely branches on it rather than
 *     folding the duplicate away.
 * Remaining gap is large-scale register-allocation/frame-layout
 * divergence present from the function's very first instruction (retail's
 * real prologue uses dynamic 16-byte stack realignment - `clrlwi/subfic/
 * stwux` - for a larger frame than this compile currently needs; not yet
 * root-caused) plus the `jumptable_8016BBCC` vs an anonymous
 * compiler-local jump-table symbol naming difference (same class of
 * objdiff-cli symbol-identity false-positive documented in
 * kero_worktree_process_safety_playbook's sibling verification-discipline
 * memory - the real jump table's own byte content, game/sweep_data/
 * sweep_data_8016A5F8.c's `jumptable_8016BBCC`, was independently
 * confirmed correct in an earlier pass and not re-chased here) - both out
 * of scope for a single pass on a function this size.
 */
void MaybeUpdateShopMenuGrid(void *arg0, s32 arg1) {
    extern s32 g_gameStateFlags;
    extern s16 g_nextGameStateIndex;
    extern s8 lbl_8029C0C4;
    extern void *g_soundEngineState;
    extern void *g_actorManager;
    extern PadSlot *g_padStatus;
    /* .bss render-slot-handle array (640 s32 entries, 0xA00 bytes total) -
     * the SAME array ActorEventHandlerCluster_*.c already established as
     * `extern s32 lbl_80262AD8[]` (see e.g. game/ActorEventHandlerCluster_8002DC24.c's
     * own comment: "a real .bss array, 0xA00 bytes = 640 s32 entries").
     * This function's own real disasm confirms it: `&lbl_80262AD8 +
     * itemId*4 + 0x28` is just `&lbl_80262AD8[itemId + 10]` (0x28/4 = 10)
     * - a flat index into the SAME array, not a separate "+0x28 field of
     * a per-item struct" as a prior guess in this file assumed. Slot
     * [itemId+10]'s value is itself a render-slot handle/pointer (cast to
     * `void *` below), later dereferenced for ITS OWN +0x3C field - see
     * `anchor` below. */
    extern s32 lbl_80262AD8[];
    extern void *lbl_80262520; /* shared progress-bar widget */
    extern u8 lbl_8016B738[0x24]; /* .data, 3 x 0xC-byte per-tab camera-target records */

    extern f32 lbl_8029DCD4, lbl_8029DCE0, lbl_8029DCE4, lbl_8029DCE8, lbl_8029DCEC;
    extern f32 lbl_8029DCF0, lbl_8029DCF4, lbl_8029DCF8, lbl_8029DCFC;
    extern f32 lbl_8029DD00, lbl_8029DD04, lbl_8029DD08, lbl_8029DD0C, lbl_8029DD10;
    extern f32 lbl_8029DD14, lbl_8029DD18, lbl_8029DD1C, lbl_8029DD20, lbl_8029DD24;
    extern f32 lbl_8029DD28, lbl_8029DD2C, lbl_8029DD30, lbl_8029DD34, lbl_8029DD38;
    extern f32 lbl_8029DD3C, lbl_8029DD40, lbl_8029DD44, lbl_8029DD48, lbl_8029DD4C;
    extern f32 lbl_8029DD50, lbl_8029DD54, lbl_8029DD58, lbl_8029DD5C, lbl_8029DD60;
    extern f32 lbl_8029DD64, lbl_8029DD68, lbl_8029DD6C, lbl_8029DD70, lbl_8029DD74;
    extern f32 lbl_8029DD78, lbl_8029DD7C, lbl_8029DD80, lbl_8029DD84, lbl_8029DD88;
    extern f32 lbl_8029DD8C, lbl_8029DD90;

    s32 playerIndex;
    void *ctx;
    void *pad;
    PadSlot *pad0;
    s32 inputBits;
    s32 x, y;
    u8 mode;
    s32 i;
    void *item;

    /* Local Mtx44/quaternion-ish scratch used only by mode 6's camera-pan
     * animation below - real per-field layout not independently resolved. */
    u8 tmp0[0x40];
    u8 tmp1[0x40];
    u8 tmp2[0x40];
    u8 tmp3[0x40];

    for (playerIndex = 0; playerIndex < arg1; playerIndex++) {
        if (playerIndex > 0) {
            pad0 = UpdatePadSystem(0);
        } else {
            pad0 = g_padStatus;
        }
        M2C_FIELD(arg0, void **, 0x20) = pad0;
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
        case 0: /* idle - awaiting input */
            if (inputBits & PAD_BUTTON_B) {
                MaybePlayUISound(0x17B);
                g_nextGameStateIndex = GAME_STATE_COURSE_SELECT;
                g_gameStateFlags |= 0x1000;
            } else if (inputBits & PAD_BUTTON_X) {
                MaybePlayUISound(0x187);
                lbl_8029C0C4 = 1;
                g_gameStateFlags |= 0x1000;
                g_nextGameStateIndex = GAME_STATE_PICWICK;
            } else if (inputBits & PAD_BUTTON_A) {
                item = (u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 1) * 8);
                if (M2C_FIELD(item, u8 *, 9) == 0) {
                    u16 price = M2C_FIELD(item, u16 *, 0xE);
                    M2C_FIELD(g_soundEngineState, u32 *, 0x70) = M2C_FIELD(g_soundEngineState, u32 *, 0x70) - price;
                    M2C_FIELD(arg0, u8 *, 0) = 2;
                    M2C_FIELD(arg0, f32 *, 0x30C) = lbl_8029DCE0;
                    M2C_FIELD(arg0, f32 *, 0x310) = lbl_8029DCE4;
                    fn_8012C2B0(M2C_FIELD(arg0, void **, 0x700), 3);
                } else {
                    MaybePlayUISound(0x17C);
                }
            } else {
                if (inputBits & PAD_BUTTON_UP) {
                    if (M2C_FIELD(arg0, u8 *, 2) != 0 && M2C_FIELD(arg0, u8 *, 3) == 0) {
                        M2C_FIELD(arg0, u8 *, 2) = 0;
                        MaybePlayUISound(0x184);
                    } else {
                        MaybePlayUISound(0x17C);
                    }
                }
                if (inputBits & PAD_BUTTON_DOWN) {
                    if (M2C_FIELD(arg0, u8 *, 2) == 0 && M2C_FIELD(arg0, u8 *, 3) == 0) {
                        M2C_FIELD(arg0, u8 *, 2) = 1;
                        MaybePlayUISound(0x184);
                    } else {
                        MaybePlayUISound(0x17C);
                    }
                }
                if (inputBits & PAD_BUTTON_LEFT) {
                    if (M2C_FIELD(arg0, u8 *, 1) != 0) {
                        M2C_FIELD(arg0, u8 *, 1) = M2C_FIELD(arg0, u8 *, 1) - 1;
                        MaybePlayUISound(0x184);
                    } else {
                        MaybePlayUISound(0x17C);
                    }
                }
                if (inputBits & PAD_BUTTON_RIGHT) {
                    if (M2C_FIELD(arg0, u8 *, 1) < 2) {
                        M2C_FIELD(arg0, u8 *, 1) = M2C_FIELD(arg0, u8 *, 1) + 1;
                        MaybePlayUISound(0x184);
                    } else {
                        MaybePlayUISound(0x17C);
                    }
                }
            }
            break;
        case 1:
            if (M2C_FIELD(arg0, f32 *, 0x30C) > lbl_8029DCE4) {
                M2C_FIELD(arg0, f32 *, 0x30C) = M2C_FIELD(arg0, f32 *, 0x30C) - lbl_8029DCE8;
            } else {
                u32 price = M2C_FIELD(g_soundEngineState, u32 *, 0x70);
                if (M2C_FIELD(arg0, u32 *, 4) > price) {
                    MaybePlayUISound(0x42);
                    M2C_FIELD(arg0, u32 *, 4) = M2C_FIELD(arg0, u32 *, 4) - 0x64;
                    M2C_FIELD(arg0, f32 *, 0x30C) = lbl_8029DCEC;
                } else {
                    M2C_FIELD(arg0, u32 *, 4) = price;
                    M2C_FIELD(arg0, f32 *, 0x30C) = lbl_8029DCE0;
                    M2C_FIELD(arg0, f32 *, 0x310) = lbl_8029DCE4;
                    M2C_FIELD(arg0, u8 *, 0) = 0;
                }
            }
            break;
        case 2: {
            u8 itemId = M2C_FIELD(arg0, u8 *, (M2C_FIELD(arg0, u8 *, 1) * 8) + 8);
            void *anchor = (void *) lbl_80262AD8[itemId + 10];
            if (M2C_FIELD(arg0, f32 *, 0x30C) > lbl_8029DCE4) {
                M2C_FIELD(arg0, f32 *, 0x30C) = M2C_FIELD(arg0, f32 *, 0x30C) - lbl_8029DCE8;
                if (M2C_FIELD(arg0, f32 *, 0x30C) <= lbl_8029DCE4) {
                    MaybePlayUISound(0x3F);
                }
            } else if (M2C_FIELD(arg0, f32 *, 0x310) < lbl_8029DCF0) {
                M2C_FIELD(arg0, f32 *, 0x310) = M2C_FIELD(arg0, f32 *, 0x310) + lbl_8029DCF4;
                M2C_FIELD(anchor, f32 *, 0x3C) = M2C_FIELD(anchor, f32 *, 0x3C) - lbl_8029DCF4;
            } else {
                M2C_FIELD(anchor, f32 *, 0x3C) = M2C_FIELD(anchor, f32 *, 0x3C) + (lbl_8029DCF0 - M2C_FIELD(arg0, f32 *, 0x310));
                M2C_FIELD(arg0, f32 *, 0x310) = lbl_8029DCF0;
                M2C_FIELD(arg0, f32 *, 0x30C) = lbl_8029DCF8;
                M2C_FIELD(arg0, u8 *, 0) = 3;
                M2C_FIELD(arg0, f32 *, 0x314) = lbl_8029DCE4;
                M2C_FIELD(arg0, f32 *, 0x2F0) = lbl_8029DCFC;
                M2C_FIELD(arg0, f32 *, 0x2F4) = lbl_8029DD00;
                M2C_FIELD(arg0, f32 *, 0x2F8) = lbl_8029DD04;
                M2C_FIELD(arg0, f32 *, 0x2FC) = lbl_8029DCD4;
                M2C_FIELD(arg0, f32 *, 0xAC) = lbl_8029DD08;
                M2C_FIELD(arg0, f32 *, 0xB4) = lbl_8029DD0C;
                M2C_FIELD(arg0, f32 *, 0xB0) = lbl_8029DCE4;
                M2C_FIELD(arg0, u8 *, 0xA5) = M2C_FIELD(arg0, u8 *, (M2C_FIELD(arg0, u8 *, 1) * 8) + 8);
            }
            break;
        }
        case 3: {
            void *anchor;
            M2C_FIELD(arg0, f32 *, 0xA8) = M2C_FIELD(arg0, f32 *, 0xA8) + lbl_8029DD10;
            if (M2C_FIELD(arg0, f32 *, 0xA8) > lbl_8029DD14) {
                M2C_FIELD(arg0, f32 *, 0xA8) = M2C_FIELD(arg0, f32 *, 0xA8) - lbl_8029DD14;
            }
            M2C_FIELD(arg0, f32 *, 0xAC) = M2C_FIELD(arg0, f32 *, 0xAC) + lbl_8029DD18;
            if (M2C_FIELD(arg0, f32 *, 0xAC) >= lbl_8029DD1C) {
                M2C_FIELD(arg0, f32 *, 0xAC) = lbl_8029DD1C;
            }
            {
                u8 itemId = M2C_FIELD(arg0, u8 *, (M2C_FIELD(arg0, u8 *, 1) * 8) + 8);
                anchor = (void *) lbl_80262AD8[itemId + 10];
            }
            if (M2C_FIELD(arg0, f32 *, 0x30C) > lbl_8029DCE4) {
                M2C_FIELD(arg0, f32 *, 0x30C) = M2C_FIELD(arg0, f32 *, 0x30C) - lbl_8029DCE8;
            } else if (M2C_FIELD(arg0, f32 *, 0x310) > lbl_8029DCE4) {
                M2C_FIELD(arg0, f32 *, 0x310) = M2C_FIELD(arg0, f32 *, 0x310) - lbl_8029DCF4;
                M2C_FIELD(anchor, f32 *, 0x3C) = M2C_FIELD(anchor, f32 *, 0x3C) + lbl_8029DCF4;
            } else {
                M2C_FIELD(anchor, f32 *, 0x3C) = M2C_FIELD(anchor, f32 *, 0x3C) - M2C_FIELD(arg0, f32 *, 0x310);
                M2C_FIELD(arg0, u8 *, 0) = 4;
                M2C_FIELD(arg0, f32 *, 0x310) = lbl_8029DCE4;
                MaybePlayUISound(0x46);
            }
            M2C_FIELD(arg0, f32 *, 0x314) = M2C_FIELD(arg0, f32 *, 0x314) + lbl_8029DD20;
            M2C_FIELD(arg0, f32 *, 0x2F4) = M2C_FIELD(arg0, f32 *, 0x2F4) + M2C_FIELD(arg0, f32 *, 0x314);
            if (M2C_FIELD(arg0, f32 *, 0x2F4) >= lbl_8029DD24) {
                M2C_FIELD(arg0, f32 *, 0x2F4) = lbl_8029DD24;
            }
            break;
        }
        case 4:
            M2C_FIELD(arg0, f32 *, 0xA8) = M2C_FIELD(arg0, f32 *, 0xA8) + lbl_8029DD10;
            if (M2C_FIELD(arg0, f32 *, 0xA8) > lbl_8029DD14) {
                M2C_FIELD(arg0, f32 *, 0xA8) = M2C_FIELD(arg0, f32 *, 0xA8) - lbl_8029DD14;
            }
            M2C_FIELD(arg0, f32 *, 0xAC) = M2C_FIELD(arg0, f32 *, 0xAC) + lbl_8029DD18;
            if (M2C_FIELD(arg0, f32 *, 0xAC) >= lbl_8029DD28) {
                M2C_FIELD(arg0, f32 *, 0xAC) = lbl_8029DD28;
                M2C_FIELD(arg0, f32 *, 0x30C) = lbl_8029DD2C;
                M2C_FIELD(arg0, u8 *, 0) = 5;
            }
            M2C_FIELD(arg0, f32 *, 0x314) = M2C_FIELD(arg0, f32 *, 0x314) + lbl_8029DD20;
            M2C_FIELD(arg0, f32 *, 0x2F4) = M2C_FIELD(arg0, f32 *, 0x2F4) + M2C_FIELD(arg0, f32 *, 0x314);
            if (M2C_FIELD(arg0, f32 *, 0x2F4) >= lbl_8029DD24) {
                M2C_FIELD(arg0, f32 *, 0x2F4) = lbl_8029DD24;
            }
            break;
        case 5:
            M2C_FIELD(arg0, f32 *, 0xB4) = (lbl_8029DD30 * (lbl_8029DD34 - M2C_FIELD(arg0, f32 *, 0xB4))) + M2C_FIELD(arg0, f32 *, 0xB4);
            M2C_FIELD(arg0, f32 *, 0xB0) = M2C_FIELD(arg0, f32 *, 0xB0) + lbl_8029DD38;
            M2C_FIELD(arg0, f32 *, 0xAC) = M2C_FIELD(arg0, f32 *, 0xAC) + M2C_FIELD(arg0, f32 *, 0xB0);
            M2C_FIELD(arg0, f32 *, 0xA8) = -((lbl_8029DD3C * (lbl_8029DD40 * M2C_FIELD(arg0, f32 *, 0xA8)) * lbl_8029DCE8) - M2C_FIELD(arg0, f32 *, 0xA8));
            if (M2C_FIELD(arg0, f32 *, 0xAC) >= lbl_8029DD44) {
                M2C_FIELD(arg0, f32 *, 0xAC) = lbl_8029DD44;
                M2C_FIELD(arg0, f32 *, 0x30C) = lbl_8029DD48;
                M2C_FIELD(arg0, u8 *, 0) = 6;
            }
            break;
        case 6:
            Mtx33ToMtx44Alt(tmp3, (u8 *) arg0 + 0x38);
            fn_80142330((f32 (*)[4]) tmp2, lbl_8029DD4C, lbl_8029DCE4, lbl_8029DCE4);
            fn_801402A8(tmp1, tmp3, tmp2);
            Mtx44ToMtx33(tmp1, (u8 *) arg0 + 0x38);
            M2C_FIELD(arg0, f32 *, 0x2F4) = M2C_FIELD(arg0, f32 *, 0x2F4) + lbl_8029DD50;
            M2C_FIELD(arg0, f32 *, 0x2F8) = M2C_FIELD(arg0, f32 *, 0x2F8) - lbl_8029DD54;
            M2C_FIELD(arg0, f32 *, 0x2FC) = M2C_FIELD(arg0, f32 *, 0x2FC) + lbl_8029DD58;
            M2C_FIELD(arg0, f32 *, 0x30C) = M2C_FIELD(arg0, f32 *, 0x30C) - lbl_8029DCE8;
            if (M2C_FIELD(arg0, f32 *, 0x30C) <= lbl_8029DCE4) {
                Mtx44Identity((f32 (*)[4]) tmp0);
                Mtx44ToMtx33(tmp0, (u8 *) arg0 + 0x38);
                M2C_FIELD(arg0, f32 *, 0x2F4) = lbl_8029DD5C;
                M2C_FIELD(arg0, f32 *, 0x2F8) = lbl_8029DD10;
                M2C_FIELD(arg0, f32 *, 0x30C) = lbl_8029DD48;
                M2C_FIELD(arg0, u8 *, 0) = 7;
            }
            break;
        case 7:
            M2C_FIELD(arg0, f32 *, 0x30C) = M2C_FIELD(arg0, f32 *, 0x30C) - lbl_8029DCE8;
            if (M2C_FIELD(arg0, f32 *, 0x30C) <= lbl_8029DCE4) {
                M2C_FIELD(arg0, f32 *, 0xAC) = lbl_8029DD60;
                if (M2C_FIELD(arg0, u8 *, 2) != 0) {
                    u8 tab = M2C_FIELD((u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 1) * 8), u8 *, 8);
                    s32 counterOff = tab + 0x1E;
                    void *slot = (u8 *) arg0 + tab * 4;
                    if (M2C_FIELD(g_soundEngineState, u8 *, counterOff) != 0) {
                        M2C_FIELD(arg0, u8 *, 0xA4) = tab;
                        M2C_FIELD(arg0, f32 *, 0x9C) = (f32) (tab * 0x61 + 0x4C);
                        M2C_FIELD(arg0, f32 *, 0xA0) = lbl_8029DD64;
                    }
                    M2C_FIELD(g_soundEngineState, u8 *, counterOff) = M2C_FIELD(g_soundEngineState, u8 *, counterOff) + 1;
                    M2C_FIELD(arg0, f32 *, 0x300) = (f32) (tab * 0x61 + 0x5A);
                    M2C_FIELD(arg0, f32 *, 0x304) = lbl_8029DD68;
                    M2C_FIELD(slot, f32 *, 0x70) = (f32) (0x1E0 - (tab * 0x61 + 0x4C));
                    M2C_FIELD(slot, f32 *, 0x90) = lbl_8029DD6C;
                } else {
                    s32 tab = -1;
                    if (M2C_FIELD(g_soundEngineState, u8 *, 0x19) == 0) {
                        tab = 0;
                    } else if (M2C_FIELD(g_soundEngineState, u8 *, 0x1A) == 0) {
                        tab = 1;
                    } else if (M2C_FIELD(g_soundEngineState, u8 *, 0x1B) == 0) {
                        tab = 2;
                    } else if (M2C_FIELD(g_soundEngineState, u8 *, 0x1C) == 0) {
                        tab = 3;
                    } else if (M2C_FIELD(g_soundEngineState, u8 *, 0x1D) == 0) {
                        tab = 4;
                    }
                    M2C_FIELD(arg0, s32 *, 0x308) = tab;
                    M2C_FIELD(g_soundEngineState, u8 *, tab + 0x19) = M2C_FIELD(arg0, u8 *, (M2C_FIELD(arg0, u8 *, 1) * 8) + 8) + 1;
                    M2C_FIELD(arg0, f32 *, 0x300) = (f32) (tab * 0x3D + 0x5A);
                    M2C_FIELD(arg0, f32 *, 0x304) = lbl_8029DD70;
                    M2C_FIELD((u8 *) arg0 + tab * 4, f32 *, 0x5C) = (f32) (0x1E0 - (tab * 0x3D + 0x42));
                    M2C_FIELD((u8 *) arg0 + tab * 4, f32 *, 0x7C) = lbl_8029DD74;
                }
                if (M2C_FIELD(g_soundEngineState, u16 *, 0x8A) < 0x32) {
                    M2C_FIELD(g_soundEngineState, u16 *, 0x8A) = M2C_FIELD(g_soundEngineState, u16 *, 0x8A) + 1;
                    if (M2C_FIELD(g_soundEngineState, u16 *, 0x8A) >= 0x32) {
                        fn_80026D7C(0x2F);
                    }
                }
                M2C_FIELD(arg0, f32 *, 0x310) = lbl_8029DCD4;
                M2C_FIELD(arg0, u8 *, 0) = 8;
            }
            break;
        case 8:
            M2C_FIELD(arg0, f32 *, 0x310) = M2C_FIELD(arg0, f32 *, 0x310) - lbl_8029DD78;
            M2C_FIELD(arg0, f32 *, 0x2F0) = ((lbl_8029DCFC - M2C_FIELD(arg0, f32 *, 0x300)) * M2C_FIELD(arg0, f32 *, 0x310)) + M2C_FIELD(arg0, f32 *, 0x300);
            M2C_FIELD(arg0, f32 *, 0x2F4) = ((lbl_8029DD5C - M2C_FIELD(arg0, f32 *, 0x304)) * M2C_FIELD(arg0, f32 *, 0x310)) + M2C_FIELD(arg0, f32 *, 0x304);
            M2C_FIELD(arg0, f32 *, 0x2F8) = (lbl_8029DD80 * M2C_FIELD(arg0, f32 *, 0x310)) + lbl_8029DD7C;
            M2C_FIELD(arg0, f32 *, 0x2FC) = (lbl_8029DD84 * M2C_FIELD(arg0, f32 *, 0x310)) + lbl_8029DCD4;
            if (M2C_FIELD(arg0, f32 *, 0x310) <= lbl_8029DCE4) {
                M2C_FIELD(arg0, f32 *, 0x310) = lbl_8029DCE4;
                if (M2C_FIELD(arg0, u8 *, 2) != 0) {
                    s32 off = (M2C_FIELD(arg0, u8 *, 1) * 8) + 8 + 0x31E;
                    M2C_FIELD(arg0, u8 *, off) = M2C_FIELD(arg0, u8 *, off) + 1;
                } else {
                    M2C_FIELD(arg0, u8 *, M2C_FIELD(arg0, s32 *, 0x308) + 0x318) = M2C_FIELD(arg0, u8 *, (M2C_FIELD(arg0, u8 *, 1) * 8) + 8);
                    M2C_FIELD(arg0, u8 *, 0x31D) = M2C_FIELD(arg0, u8 *, 0x31D) + 1;
                }
                M2C_FIELD(arg0, s8 *, 8) = 1;
                M2C_FIELD(arg0, s16 *, 0xE) = 0x3E8;
                M2C_FIELD(arg0, u8 *, 0xB) = M2C_FIELD(g_soundEngineState, u8 *, 0x1F);
                M2C_FIELD(arg0, s8 *, 0x10) = 0;
                M2C_FIELD(arg0, s16 *, 0x16) = 0x1F4;
                M2C_FIELD(arg0, u8 *, 0x13) = M2C_FIELD(g_soundEngineState, u8 *, 0x1E);
                M2C_FIELD(arg0, s8 *, 0x18) = 2;
                M2C_FIELD(arg0, s16 *, 0x1E) = 0x12C;
                M2C_FIELD(arg0, u8 *, 0x1B) = M2C_FIELD(g_soundEngineState, u8 *, 0x20);
                M2C_FIELD(arg0, u8 *, 3) = 0;
                if (M2C_FIELD(arg0, u8 *, 0x31D) >= 5) {
                    M2C_FIELD(arg0, u8 *, 3) = M2C_FIELD(arg0, u8 *, 3) | 1;
                    M2C_FIELD(arg0, u8 *, 2) = 1;
                }
                if (fn_8006E3DC(g_soundEngineState, 0) >= 0x63 && fn_8006E3DC(g_soundEngineState, 1) >= 0x63 && fn_8006E3DC(g_soundEngineState, 2) >= 0x63) {
                    M2C_FIELD(arg0, u8 *, 3) = M2C_FIELD(arg0, u8 *, 3) | 2;
                    M2C_FIELD(arg0, u8 *, 2) = 0;
                }
                M2C_FIELD(arg0, u8 *, 0) = 1;
            }
            break;
        }

        /* Real disasm at 0x80064b64-0x80064c2c: this is NOT a single
         * `if (ctx->3 != 3) { <call> } else { item->1 = 3; }` shape - the
         * real gate is `ctx->3 == 3` for the item->1=3 case, and the
         * "else" side is itself split on `ctx->2` into 2 STATICALLY
         * separate, byte-identical `fn_8006E3DC(g_soundEngineState,
         * item->0)`-then-threshold blocks (2 real, distinct `bl
         * fn_8006E3DC` call sites, not 1 - confirmed via
         * find_bl_callers: this function has 5 real call sites total, not
         * 4, the 4th/5th being exactly this duplicated pair). `ctx->2`
         * doesn't change the OUTCOME here (both branches compute the
         * exact same thing) - reproduced verbatim anyway since retail's
         * own compiled code genuinely does this, not simplified away. */
        item = (u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 1) * 8) + 8;
        if (M2C_FIELD(arg0, u8 *, 3) == 3) {
            M2C_FIELD(item, s8 *, 1) = 3;
        } else if (M2C_FIELD(arg0, u8 *, 2) != 0) {
            if (fn_8006E3DC(g_soundEngineState, M2C_FIELD(item, u8 *, 0)) >= 0x63) {
                M2C_FIELD(item, s8 *, 1) = 2;
            } else if (M2C_FIELD(g_soundEngineState, u32 *, 0x70) < M2C_FIELD(item, u16 *, 6)) {
                M2C_FIELD(item, s8 *, 1) = 1;
            } else {
                M2C_FIELD(item, s8 *, 1) = 0;
            }
        } else {
            if (fn_8006E3DC(g_soundEngineState, M2C_FIELD(item, u8 *, 0)) >= 0x63) {
                M2C_FIELD(item, s8 *, 1) = 2;
            } else if (M2C_FIELD(g_soundEngineState, u32 *, 0x70) < M2C_FIELD(item, u16 *, 6)) {
                M2C_FIELD(item, s8 *, 1) = 1;
            } else {
                M2C_FIELD(item, s8 *, 1) = 0;
            }
        }

        if (M2C_FIELD(arg0, u8 *, 0) == 0) {
            u8 *slot = arg0;
            s32 selected = M2C_FIELD((u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 1) * 8), u8 *, 9);

            for (i = 0; i < 4; i++) {
                if (i == selected) {
                    M2C_FIELD(slot, f32 *, 0xF0) = M2C_FIELD(slot, f32 *, 0xF0) + lbl_8029DCE0;
                    if (M2C_FIELD(slot, f32 *, 0xF0) > lbl_8029DCD4) {
                        M2C_FIELD(slot, f32 *, 0xF0) = lbl_8029DCD4;
                    }
                } else {
                    M2C_FIELD(slot, f32 *, 0xF0) = M2C_FIELD(slot, f32 *, 0xF0) - lbl_8029DCE0;
                    if (M2C_FIELD(slot, f32 *, 0xF0) < lbl_8029DCE4) {
                        M2C_FIELD(slot, f32 *, 0xF0) = lbl_8029DCE4;
                    }
                }
                M2C_FIELD(arg0, s8 *, i + 0xE4) = (s8) (lbl_8029DD88 * M2C_FIELD(slot, f32 *, 0xF0));
                slot += 4;
            }

            if (selected != 0) {
                M2C_FIELD(arg0, f32 *, 0x100) = M2C_FIELD(arg0, f32 *, 0x100) + lbl_8029DD2C;
                if (M2C_FIELD(arg0, f32 *, 0x100) > lbl_8029DCD4) {
                    M2C_FIELD(arg0, f32 *, 0x100) = lbl_8029DCD4;
                }
            } else {
                M2C_FIELD(arg0, f32 *, 0x100) = M2C_FIELD(arg0, f32 *, 0x100) - lbl_8029DD2C;
                if (M2C_FIELD(arg0, f32 *, 0x100) < lbl_8029DCE4) {
                    M2C_FIELD(arg0, f32 *, 0x100) = lbl_8029DCE4;
                }
            }
            M2C_FIELD(arg0, s8 *, 0xE8) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x100));
        }

        /* 4 pairs of highlight-ease fields (0x104/0x108/0x114/0x118),
         * direction driven by ctx+0x3's real 0-3 sub-mode. */
        switch (M2C_FIELD(arg0, u8 *, 3)) {
        case 0:
            if (M2C_FIELD(arg0, u8 *, 2) != 0) {
                M2C_FIELD(arg0, f32 *, 0x104) = M2C_FIELD(arg0, f32 *, 0x104) - lbl_8029DCF8;
                M2C_FIELD(arg0, f32 *, 0x108) = M2C_FIELD(arg0, f32 *, 0x108) + lbl_8029DD2C;
                M2C_FIELD(arg0, f32 *, 0x114) = M2C_FIELD(arg0, f32 *, 0x114) - lbl_8029DCF8;
                M2C_FIELD(arg0, f32 *, 0x118) = M2C_FIELD(arg0, f32 *, 0x118) + lbl_8029DD2C;
            } else {
                M2C_FIELD(arg0, f32 *, 0x104) = M2C_FIELD(arg0, f32 *, 0x104) + lbl_8029DD2C;
                M2C_FIELD(arg0, f32 *, 0x108) = M2C_FIELD(arg0, f32 *, 0x108) - lbl_8029DCF8;
                M2C_FIELD(arg0, f32 *, 0x114) = M2C_FIELD(arg0, f32 *, 0x114) + lbl_8029DD2C;
                M2C_FIELD(arg0, f32 *, 0x118) = M2C_FIELD(arg0, f32 *, 0x118) - lbl_8029DCF8;
            }
            M2C_FIELD(arg0, f32 *, 0x10C) = M2C_FIELD(arg0, f32 *, 0x10C) - lbl_8029DCF8;
            M2C_FIELD(arg0, f32 *, 0x110) = M2C_FIELD(arg0, f32 *, 0x110) - lbl_8029DCF8;
            break;
        case 1:
            M2C_FIELD(arg0, f32 *, 0x104) = M2C_FIELD(arg0, f32 *, 0x104) - lbl_8029DCF8;
            M2C_FIELD(arg0, f32 *, 0x108) = M2C_FIELD(arg0, f32 *, 0x108) + lbl_8029DD2C;
            M2C_FIELD(arg0, f32 *, 0x10C) = M2C_FIELD(arg0, f32 *, 0x10C) + lbl_8029DCE0;
            M2C_FIELD(arg0, f32 *, 0x110) = M2C_FIELD(arg0, f32 *, 0x110) - lbl_8029DCE0;
            M2C_FIELD(arg0, f32 *, 0x114) = M2C_FIELD(arg0, f32 *, 0x114) - lbl_8029DCF8;
            M2C_FIELD(arg0, f32 *, 0x118) = M2C_FIELD(arg0, f32 *, 0x118) + lbl_8029DD2C;
            break;
        case 2:
            M2C_FIELD(arg0, f32 *, 0x104) = M2C_FIELD(arg0, f32 *, 0x104) + lbl_8029DD2C;
            M2C_FIELD(arg0, f32 *, 0x108) = M2C_FIELD(arg0, f32 *, 0x108) - lbl_8029DCF8;
            M2C_FIELD(arg0, f32 *, 0x10C) = M2C_FIELD(arg0, f32 *, 0x10C) - lbl_8029DCE0;
            M2C_FIELD(arg0, f32 *, 0x110) = M2C_FIELD(arg0, f32 *, 0x110) + lbl_8029DCE0;
            M2C_FIELD(arg0, f32 *, 0x114) = M2C_FIELD(arg0, f32 *, 0x114) + lbl_8029DD2C;
            M2C_FIELD(arg0, f32 *, 0x118) = M2C_FIELD(arg0, f32 *, 0x118) - lbl_8029DCF8;
            break;
        case 3:
            M2C_FIELD(arg0, f32 *, 0x104) = M2C_FIELD(arg0, f32 *, 0x104) - lbl_8029DCF8;
            M2C_FIELD(arg0, f32 *, 0x108) = M2C_FIELD(arg0, f32 *, 0x108) - lbl_8029DCF8;
            M2C_FIELD(arg0, f32 *, 0x10C) = M2C_FIELD(arg0, f32 *, 0x10C) + lbl_8029DCE0;
            M2C_FIELD(arg0, f32 *, 0x110) = M2C_FIELD(arg0, f32 *, 0x110) + lbl_8029DCE0;
            M2C_FIELD(arg0, f32 *, 0x114) = M2C_FIELD(arg0, f32 *, 0x114) - lbl_8029DCEC;
            M2C_FIELD(arg0, f32 *, 0x118) = M2C_FIELD(arg0, f32 *, 0x118) - lbl_8029DCEC;
            break;
        }
        if (M2C_FIELD(arg0, f32 *, 0x104) < lbl_8029DCE4) M2C_FIELD(arg0, f32 *, 0x104) = lbl_8029DCE4;
        if (M2C_FIELD(arg0, f32 *, 0x104) > lbl_8029DCD4) M2C_FIELD(arg0, f32 *, 0x104) = lbl_8029DCD4;
        M2C_FIELD(arg0, s8 *, 0xE9) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x104));
        if (M2C_FIELD(arg0, f32 *, 0x108) < lbl_8029DCE4) M2C_FIELD(arg0, f32 *, 0x108) = lbl_8029DCE4;
        if (M2C_FIELD(arg0, f32 *, 0x108) > lbl_8029DCD4) M2C_FIELD(arg0, f32 *, 0x108) = lbl_8029DCD4;
        M2C_FIELD(arg0, s8 *, 0xEA) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x108));
        if (M2C_FIELD(arg0, f32 *, 0x10C) < lbl_8029DCE4) M2C_FIELD(arg0, f32 *, 0x10C) = lbl_8029DCE4;
        if (M2C_FIELD(arg0, f32 *, 0x10C) > lbl_8029DCD4) M2C_FIELD(arg0, f32 *, 0x10C) = lbl_8029DCD4;
        M2C_FIELD(arg0, s8 *, 0xEB) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x10C));
        if (M2C_FIELD(arg0, f32 *, 0x110) < lbl_8029DCE4) M2C_FIELD(arg0, f32 *, 0x110) = lbl_8029DCE4;
        if (M2C_FIELD(arg0, f32 *, 0x110) > lbl_8029DCD4) M2C_FIELD(arg0, f32 *, 0x110) = lbl_8029DCD4;
        M2C_FIELD(arg0, s8 *, 0xEC) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x110));
        if (M2C_FIELD(arg0, f32 *, 0x114) < lbl_8029DCE4) M2C_FIELD(arg0, f32 *, 0x114) = lbl_8029DCE4;
        if (M2C_FIELD(arg0, f32 *, 0x114) > lbl_8029DCD4) M2C_FIELD(arg0, f32 *, 0x114) = lbl_8029DCD4;
        M2C_FIELD(arg0, s8 *, 0xED) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x114));
        if (M2C_FIELD(arg0, f32 *, 0x118) < lbl_8029DCE4) M2C_FIELD(arg0, f32 *, 0x118) = lbl_8029DCE4;
        if (M2C_FIELD(arg0, f32 *, 0x118) > lbl_8029DCD4) M2C_FIELD(arg0, f32 *, 0x118) = lbl_8029DCD4;
        M2C_FIELD(arg0, s8 *, 0xEE) = (s8) (lbl_8029DD88 * M2C_FIELD(arg0, f32 *, 0x118));

        /* 7 near-identical "ease field toward 0" pairs, real per-field
         * meaning unconfirmed (likely per-tab icon wobble/settle). */
        {
            static const s32 offs[7] = {0x5C, 0x7C, 0x60, 0x80, 0x64, 0x84, 0x68};
            f32 factor = lbl_8029DD40;
            for (i = 0; i < 7; i++) {
                f32 v = M2C_FIELD(arg0, f32 *, offs[i]);
                M2C_FIELD(arg0, f32 *, offs[i]) = -((factor * v) - v);
            }
            M2C_FIELD(arg0, f32 *, 0x88) = -((factor * M2C_FIELD(arg0, f32 *, 0x88)) - M2C_FIELD(arg0, f32 *, 0x88));
            M2C_FIELD(arg0, f32 *, 0x6C) = -((factor * M2C_FIELD(arg0, f32 *, 0x6C)) - M2C_FIELD(arg0, f32 *, 0x6C));
            M2C_FIELD(arg0, f32 *, 0x8C) = -((factor * M2C_FIELD(arg0, f32 *, 0x8C)) - M2C_FIELD(arg0, f32 *, 0x8C));
            M2C_FIELD(arg0, f32 *, 0x70) = -((factor * M2C_FIELD(arg0, f32 *, 0x70)) - M2C_FIELD(arg0, f32 *, 0x70));
            M2C_FIELD(arg0, f32 *, 0x90) = -((factor * M2C_FIELD(arg0, f32 *, 0x90)) - M2C_FIELD(arg0, f32 *, 0x90));
            M2C_FIELD(arg0, f32 *, 0x74) = -((factor * M2C_FIELD(arg0, f32 *, 0x74)) - M2C_FIELD(arg0, f32 *, 0x74));
            M2C_FIELD(arg0, f32 *, 0x94) = -((factor * M2C_FIELD(arg0, f32 *, 0x94)) - M2C_FIELD(arg0, f32 *, 0x94));
            M2C_FIELD(arg0, f32 *, 0x78) = -((factor * M2C_FIELD(arg0, f32 *, 0x78)) - M2C_FIELD(arg0, f32 *, 0x78));
            M2C_FIELD(arg0, f32 *, 0x98) = -((factor * M2C_FIELD(arg0, f32 *, 0x98)) - M2C_FIELD(arg0, f32 *, 0x98));
        }

        /* Real inline paired-single position-blend - CONFIRMED via direct
         * disasm at 0x800655A4-0x800655F0 to be genuinely separate,
         * inline code in THIS function, not part of fn_8012BF64's own
         * body. Real Gekko paired-single (psq_l/ps_sub/ps_muls0/ps_add) -
         * m2c can't decode ps_* math (kero_ps_math_asm_blocks memory) -
         * hand-transcribed directly from disasm below, established
         * convention (game/HubTransitionUpdate.c's own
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
         * lbl_8016B738's own already-documented "3 x 0xC-byte per-tab
         * camera-target records" comment (3 f32 = 0xC bytes each, no 4th
         * field). */
        {
            void *renderCtx = M2C_FIELD(arg0, void **, 0x700);
            u8 *target = lbl_8016B738 + M2C_FIELD(arg0, u8 *, 1) * 0xC;

            {
                register u8 *rc = renderCtx;
                register u8 *tgt = target;
                register f32 factor = lbl_8029DD8C;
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
             * `lbl_8029DD88` itself (the same highlight-quantize scale
             * constant), NOT a delta/timestep value as a prior guess
             * assumed - see fn_8012BF64's own header for what little of
             * its body is confirmed. */
            fn_8012BF64(renderCtx, lbl_8029DD88);
        }

        M2C_FIELD(arg0, f32 *, 0xB8) = M2C_FIELD(arg0, f32 *, 0xB8) + lbl_8029DD90;
        while (M2C_FIELD(arg0, f32 *, 0xB8) > lbl_8029DCD4) {
            M2C_FIELD(arg0, f32 *, 0xB8) = M2C_FIELD(arg0, f32 *, 0xB8) - lbl_8029DCD4;
        }

        fn_800AD144((s32) g_actorManager, lbl_8029DCE8);
        MaybeAdvanceGrowState(&lbl_80262520, lbl_8029DCE8);
    }
}
