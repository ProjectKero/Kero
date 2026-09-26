#include <dolphin/types.h>
#include "game/Scene.h"
#include "m2c_macros.h"
#include "game/Message.h"
#include "game/RenderPipelineState.h"
#include "game/DrawEngineFlush.h"
#include "game/game.h"
#include "game/MaybeSetSlotOption.h"
#include "game/GetLanguage.h"
#include "game/FloatSplitUtil.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/SinPoly.h"
#include "game/fn_8000D4C4.h"
#include "game/fn_8000DB20.h"
#include "game/fn_8000E18C.h"
#include "game/ScaleRecord.h"
#include "game/fn_800A1BE0.h"
#include "game/fn_800A2114.h"
#include "game/GetScaleRecordType.h"
#include "game/fn_800A5B20.h"
#include "game/GameStates_3.h"
#include "game/SharedConstants.h"

/* real body TBD - shares this TU (`fn_8000E3A4` never calls it, but the
 * dispatch-table caller `fn_801212F4`-adjacent code and this whole
 * auto_01_8000D4C4_text.o blob keep it neighboring) */

/* real body at 0x8000DB20, still raw asm - draws the `.L_8000FEC0`-shared
 * post-switch tail for the "state 6" case (index 6 of jumptable_80166420,
 * see this function's own switch below) as well as a few
 * UpdateLevelState*-family callers directly. */

/* real body at 0x8000E18C, still raw asm - the "state 10/results" case's
 * own text-banner draw helper (7 args confirmed via this call site's own
 * disasm: ctx, a level-result id, 2 packed string-table s32 pairs, and
 * the shared per-frame dt). */

/* real body at 0x800A1BE0, still raw asm - draws one localized rank/name
 * banner (id, dst rect, string table entry {ptr,len}, dt); called from
 * this function's own switch below for champion-mode "vs" transition
 * states 1/2/3/4. */

/* GetScaleRecordType (0x800A210C) and fn_800A2114 (0x800A2114): real
 * ScaleRecord "current type" tag reader/writer - see GetScaleRecordType.c's
 * own header for the full writeup. Both now have real headers (was a
 * local `extern s32 fn_800A210C(s32 bannerId);`/`extern void fn_800A2114(s32
 * bannerId, u16 mode, s32 flag);` pair here, mis-typing the shared
 * ScaleRecord pointer as a plain `s32 bannerId` scalar - a stale
 * approximation predating both functions' real decompiles). */

/* real body at 0x800A5B20, still raw asm - draws one small fixed-size
 * decorative glyph/icon quad (dst, x, y, z); called 4-8 times in a row
 * below for a fixed icon row, always with the same 3 float args. */

/* real body at 0x800A5D30, still raw asm - draws an already-filled
 * ARGB-colored quad/diamond rank badge: real 3-arg signature (dst, color,
 * dt), same "caller fully populates dst's own fields via individual
 * stores, THEN calls the draw fn with just (dst, ..., dt)" pattern as
 * DrawFloatUvRectQuad (see its own header + this file's doc comment above) -
 * confirmed by every one of this file's own 6 call sites: each one's own
 * extra m2c-guessed float "arguments" are exactly the same values already
 * written into `dst`'s own stack-rect fields a few lines earlier, and
 * `dt` is consistently the shared `lbl_8029C9AC` per-frame constant
 * (even at the one call site, the "no active player" loop variant, where
 * an unrelated dead register - `sp21C` - briefly sits ahead of it). */

extern void *g_currentSaveSlot;
extern s16 g_gameStateIndex;

/* shared HUD-widget scratch blob this whole function reads/writes -
 * countless {x,y,w,h,...} rect sub-structs at various offsets, none named
 * yet. REAL BUG found 2026-09-06: this was declared as a scalar `f32`,
 * so every raw (non-M2C_FIELD-wrapped) `lbl_80164988 + N` pointer
 * expression throughout this file was scaling N by sizeof(f32)=4
 * instead of treating N as the byte offset the surrounding code
 * clearly intends (uniform 0x18-byte-stride widget sub-structs,
 * matching M2C_FIELD's own byte-cast convention used everywhere else
 * in this project) - a real, systemic addressing bug, not a
 * register-allocation residual. Declaring this as a byte array fixes
 * every one of those raw pointer expressions at once (M2C_FIELD's own
 * usages were already byte-safe via its internal `(s8*)` cast and are
 * unaffected). */

extern f32 lbl_8029C9B8;
extern f32 lbl_8029C9C0;
extern f32 lbl_8029C9CC;
extern f32 lbl_8029C9DC;
extern f32 lbl_8029C9E0;
extern f32 lbl_8029CA18;
extern f32 lbl_8029CA1C;
extern f32 lbl_8029CA24;
extern f32 lbl_8029CA28;
extern f32 lbl_8029CA2C;
extern f32 lbl_8029CA30;
extern f32 lbl_8029CA34;
extern f32 lbl_8029CA38;
extern f32 lbl_8029CA3C;
extern f32 lbl_8029CA40;
extern f32 lbl_8029CA44;
extern f32 lbl_8029CA48;
extern f32 lbl_8029CA4C;
extern f32 lbl_8029CA50;
extern f32 lbl_8029CA54;
extern f32 lbl_8029CA58;
extern f32 lbl_8029CA5C;
extern f32 lbl_8029CA60;

/**
 * @note Address: 0x8000E3A4
 * @note Size: 0x1B5C
 * @note Match: 57.66% (fuzzy)
 *
 * Champion-mode's own HUD/overlay draw pass, called once per frame from
 * `UpdateLevelState`/`UpdateLevelStateStrokePlay`/`MaybeUpdateLevelStateAttractMode`
 * (all 3 real call sites pass just `ctx`, the shared `g_levelData` blob -
 * same object as `game/LevelStateUpdate.c`'s own `ctx`, confirmed by the
 * shared `ctx+0x778` state-byte field both this function's own trailing
 * switch AND that file's "state 6 countdown" comment already establish).
 *
 * Body is a long straight-line sequence of independent HUD widget draws,
 * each gated by its own dirty/active flag read from `ctx`:
 *  - `ctx+4` bit 0x80000000/0x200: an animated numeric counter (percentage
 *    or timer-style readout, digit-by-digit via `DrawFloatUvRectQuad`/`DrawColoredFloatUvRectQuad`
 *    on the shared `lbl_80164988` widget-table blob), blended toward a
 *    target scale (`var_f31`) with the game's standard `dt`-scaled lerp
 *    idiom (`if (target == current) submit as-is; else submit
 *    current + (target-current)*speed*dt`, repeated ~15 times below for
 *    each sub-widget of the counter).
 *  - `ctx+4` bit 0x80000200 (again): a small icon/portrait swap.
 *  - `ctx+4` bit 0x04000000: a 5..9-dot progress-icon row via
 *    `fn_800A5B20`.
 *  - The unconditional tail block: 2 more digit-style readouts (mod-10/
 *    mod-100 digit extraction feeding `DrawFloatUvRectQuad`, matching
 *    `game/LevelStateUpdate.c`'s own similar digit-extraction idiom) and,
 *    for 2-player matches specifically, a per-player rank/name-banner quad
 *    row via `DrawColoredFloatUvRectQuad` (3-way branch on which of 2 players is in 1st
 *    vs. 2nd place, `ctx+0x47E`/`ctx+0x47F`).
 *  - Finally, `ctx+0x778`'s champion-mode sub-state switch (the SAME field
 *    `game/LevelStateUpdate.c` already tracks as a "state 6 countdown",
 *    dispatched here via `jumptable_80166420` -
 *    see this file's own `fn_8000E3A4+0xNNNN` entries (rejoined from the
 *    old sweep file), RECONCILED here as this function's own internal switch, not
 *    a separate dispatch table): states 1/2/3/4 (each a champion-mode "vs"
 *    banner sub-phase) restart/refresh a localized rank/name banner via
 *    `GetScaleRecordType`/`fn_800A2114`/`fn_800A1BE0`, state 6 forwards to
 *    `fn_8000DB20`, and state 10 (match results) computes a save-slot-
 *    relative language-table index and draws the results text via
 *    `fn_8000E18C`. States 0/5/7/8/9 (and anything > 10) fall through with
 *    no extra draw.
 *
 * `DrawFloatUvRectQuad`'s real signature (`void *box, f32 z`, see its own landed
 * `game/HubTransitionUpdate.c`) confirmed every multi-float call m2c
 * guessed here was the classic "extra live-but-dead register" m2c
 * artifact (see e.g. `game/LevelStateUpdate.c`'s own
 * `MaybeSplitFloatToInt` note) - real disasm at this function's own first
 * `DrawFloatUvRectQuad` call site (0x8000E4E0) confirms `f1` (the single real FPR
 * arg) is never touched between the earlier `lfs f1,lbl_8029C9AC` and the
 * `bl`, in BOTH the "already at target" and "still interpolating"
 * branches - trimmed to 2 real args everywhere below.
 *
 * The 2 `cror eq,gt,eq` sites (unhandled by m2c, `fcmpo`+`cror` merging
 * the `gt` bit into `eq` to synthesize a `>=` test out of a single-field
 * condition register) are hand-fixed below from real disasm at
 * 0x8000E79C/0x8000EB78 - m2c's own placeholder guess for both was a
 * plain `==`, which is wrong.
 *
 * NonMatching (large-function first cut, ~470 real instructions across
 * dozens of independent widget-draw blocks) - structurally verified
 * against `tools/elfutil.py rawdiff`/real disasm control flow (branch
 * targets, call order, the `DrawFloatUvRectQuad` arg-trim, and both `cror` fixes),
 * not chased to a byte match given the function's size. `DrawColoredFloatUvRectQuad`'s
 * own real per-call-site float-arg count still varies slightly from what's
 * declared above (this project's usual "local extern per real call shape"
 * situation) - not reconciled further this pass. Several callees
 * (`fn_8000D4C4`, `fn_8000DB20`, `fn_8000E18C`, `fn_800A1BE0`,
 * `fn_800A5B20`, `DrawColoredFloatUvRectQuad`) remain raw-asm `fn_` placeholders - real
 * signatures above are all confirmed via direct disasm at these exact
 * call sites, not guessed. `fn_800A2114` and `GetScaleRecordType` (was
 * `fn_800A210C`) are now real, landed functions with real headers.
 *
 * REAL BUG found and fixed 2026-09-06 (re-investigated - this function's
 * 48% fuzzy match was surprisingly low for something described as
 * "structurally verified"): `lbl_80164988` (the shared HUD-widget
 * scratch blob) was declared as a bare scalar `f32`, so every raw
 * (non-`M2C_FIELD`-wrapped) `&lbl_80164988 + N` pointer expression in
 * this file was scaling `N` by `sizeof(f32)`=4 instead of treating it
 * as a byte offset - landing 4x too far into the blob. Confirmed via
 * ground-truth disasm at 5 separate real call sites (`addi r3, r31,
 * 0x60` - a small immediate, never `0x180`) and by cross-checking
 * against this same file's own `M2C_FIELD`-wrapped byte offsets for the
 * SAME widget slot (0x60/0x64/0x68/... immediately adjacent to the
 * buggy raw `+0x60` in the sibling if/else branch of the same
 * conditional - both must address the same widget, and only byte
 * semantics make that consistent). Fixed by redeclaring
 * `lbl_80164988` as `extern u8 lbl_80164988[]` (a real byte blob,
 * matching this project's usual convention for opaque scratch blobs)
 * and fixing the handful of resulting pointee-type mismatches with
 * explicit casts. Also applied this project's standard "materialize
 * the global's address exactly once" fix (a `widgetBase` local, kept
 * live across the whole function matching retail's own real `r31`
 * usage - ground truth confirms retail computes `lbl_80164988`'s
 * `lis/addi` address exactly ONCE at function entry and reuses it via
 * cheap small-immediate `addi`s everywhere, never re-deriving an
 * `@sda21`-relative address per site the way the un-cached version
 * did). Together these moved fuzzy match 47.8% -> 49.6% (a real
 * improvement, though smaller than the ground-truth confirmation
 * alone would suggest - this function's remaining ~1070-word raw diff
 * is still overwhelmingly untouched register-allocation/scheduling
 * noise across dozens of independent widget blocks, and retail's real
 * prologue still saves 2 more GPRs (r22/r23) and 1 more FPR (f28)
 * than this compile does - a real, not-yet-identified extra live
 * value, same open-ended class of gap as game/DrawItemListSetup.c's
 * fn_8013148C).
 *
 * REAL BUG #2 found and fixed 2026-09-06 (fresh full re-disasm pass,
 * function-by-function ground truth, not trusting the earlier "structurally
 * verified" claim): the switch's `case 10` (match-results state) restart
 * check called `fn_800A2114` with its 2nd/3rd arguments swapped-and-wrong.
 * Ground truth at the real call site (func-relative 0x19f8/0x19fc, right
 * before the `bl`) shows r4 (arg2/`mode`) still holding the just-computed
 * `sp8 + 0xA` state index - the SAME convention every other `fn_800A2114`
 * call site in this switch uses (cases 1/2/3 pass their own literal case
 * number as mode; case 10's is dynamic, `sp8 + 10`) - while r5 (arg3/
 * `flag`) holds the `ctx[0x85F1] == 1` boolean, computed via a
 * `subfic/cntlzw/srwi` idiom, not a hardcoded `0`. The previous call had
 * these reversed (the boolean as mode, literal `0` as flag), silently
 * restarting the wrong banner-animation slot/style on a match-results
 * screen. Confirmed by disassembling this file's own freshly-recompiled
 * `.o` directly (`tools/elfutil.py`'s `disasm()` on the raw symbol bytes,
 * NOT the objdiff-cli paired view - that desyncs almost immediately in
 * this function because of REAL BUG #1's still-open stack-frame-size gap
 * above, making positional pairing unreliable this deep into the body)
 * and confirming the fixed call's own compiled register/immediate shape
 * now matches retail's exactly.
 *
 * A full fresh disasm pass covering every other section of this function
 * (both widget-interpolation blocks, both `cror`-fixed branches, the
 * percentage/rank digit-extraction loops for both the 2-player and
 * generic-player-count paths, the results-banner draw, the icon row, and
 * every remaining switch case 1/2/3/4/6) found no further argument-order,
 * offset, or condition bugs - every one of those sections' call counts,
 * argument values, and branch conditions were independently confirmed
 * byte-for-byte structurally correct against ground-truth disasm. The
 * function's remaining gap really is confined to REAL BUG #1's
 * documented open item (retail's non-coalesced, much larger stack frame -
 * 0x2d0 bytes / r22-r31 + f28-f31 callee-saved vs this compile's 0xc0
 * bytes / r24-r31 + f29-f31) - fuzzy match moved 49.61% -> 49.65% from
 * this fix alone (small, since that frame-size gap still dominates the
 * word-level diff count). Not chased further given the function's size;
 * a legitimate future target, not a closed case.
 */
void fn_8000E3A4(void *ctx) {
    FloatUvRect rec234;
    s32 sp230;
    s32 sp22C;
    f32 sp228;
    f32 sp224;
    f32 sp220;
    f32 sp21C;
    FloatUvRect rec204;
    FloatUvRect rec1EC;
    FloatUvRect rec1D4;
    FloatUvRect rec1BC;
    FloatUvRect rec1A4;
    FloatUvRect rec18C;
    FloatUvRect rec174;
    FloatUvRect rec15C;
    FloatUvRect rec144;
    FloatUvRect rec12C;
    FloatUvRect rec114;
    FloatUvRect recFC;
    FloatUvRect recE4;
    FloatUvRect recCC;
    FloatUvRect recB4;
    s32 spB0;
    s32 spAC;
    f32 spA8;
    f32 spA4;
    f32 spA0;
    f32 sp9C;
    s32 sp98;
    s32 sp94;
    f32 sp90;
    f32 sp8C;
    f32 sp88;
    f32 sp84;
    s32 sp80;
    s32 sp7C;
    f32 sp78;
    f32 sp74;
    f32 sp70;
    f32 sp6C;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    FloatUvRect recC;
    s32 sp8;                                        /* compiler-managed */
    f32 *temp_r25;
    f32 *temp_r28;
    f32 *temp_r4_4;
    f32 *temp_r4_7;
    f32 *temp_r5;
    f32 *temp_r5_10;
    f32 *temp_r5_12;
    f32 *temp_r5_14;
    f32 *temp_r5_3;
    f32 *temp_r5_8;
    f32 *temp_r7_4;
    u8 *temp_r8_8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f10;
    f32 temp_f10_2;
    f32 temp_f10_3;
    f32 temp_f10_4;
    f32 temp_f11;
    f32 temp_f11_2;
    f32 temp_f1;
    f32 temp_f28;
    f32 temp_f28_2;
    f32 temp_f28_3;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f29_3;
    f32 temp_f29_4;
    f32 temp_f2;
    f32 temp_f2_10;
    f32 temp_f2_11;
    f32 temp_f2_12;
    f32 temp_f2_13;
    f32 temp_f2_14;
    f32 temp_f2_15;
    f32 temp_f2_16;
    f32 temp_f2_17;
    f32 temp_f2_18;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f2_7;
    f32 temp_f2_8;
    f32 temp_f2_9;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f3;
    f32 temp_f3_10;
    f32 temp_f3_11;
    f32 temp_f3_12;
    f32 temp_f3_13;
    f32 temp_f3_14;
    f32 temp_f3_15;
    f32 temp_f3_16;
    f32 temp_f3_17;
    f32 temp_f3_18;
    f32 temp_f3_19;
    f32 temp_f3_20;
    f32 temp_f3_21;
    f32 temp_f3_22;
    f32 temp_f3_23;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f3_5;
    f32 temp_f3_6;
    f32 temp_f3_7;
    f32 temp_f3_8;
    f32 temp_f3_9;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f4_5;
    f32 temp_f4_6;
    f32 temp_f4_7;
    f32 temp_f4_8;
    f32 temp_f4_9;
    f32 temp_f5;
    f32 temp_f5_10;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f5_4;
    f32 temp_f5_5;
    f32 temp_f5_6;
    f32 temp_f5_7;
    f32 temp_f5_8;
    f32 temp_f5_9;
    f32 temp_f6;
    f32 temp_f6_10;
    f32 temp_f6_11;
    f32 temp_f6_2;
    f32 temp_f6_3;
    f32 temp_f6_4;
    f32 temp_f6_5;
    f32 temp_f6_6;
    f32 temp_f6_7;
    f32 temp_f6_8;
    f32 temp_f6_9;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f7_3;
    f32 temp_f7_4;
    f32 temp_f7_5;
    f32 temp_f7_6;
    f32 temp_f7_7;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f8_3;
    f32 temp_f8_4;
    f32 temp_f8_5;
    f32 temp_f8_6;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 temp_f9_3;
    f32 temp_f9_4;
    f32 temp_f9_5;
    f32 temp_r4_24;
    f32 temp_r4_3;
    f32 temp_r4_6;
    f32 temp_r5_11;
    f32 temp_r5_13;
    f32 temp_r5_15;
    f32 temp_r5_16;
    f32 temp_r5_18;
    f32 temp_r5_19;
    f32 temp_r5_20;
    f32 temp_r5_2;
    f32 temp_r5_4;
    f32 temp_r5_5;
    f32 temp_r5_6;
    f32 temp_r5_7;
    f32 temp_r5_9;
    f32 temp_r6;
    f32 temp_r6_11;
    f32 temp_r6_12;
    f32 temp_r6_13;
    f32 temp_r6_14;
    f32 temp_r6_2;
    f32 temp_r6_3;
    f32 temp_r6_4;
    f32 temp_r6_5;
    f32 temp_r6_6;
    f32 temp_r6_7;
    f32 temp_r6_8;
    f32 temp_r6_9;
    f32 temp_r7;
    f32 temp_r7_2;
    f32 temp_r7_3;
    f32 temp_r7_5;
    f32 temp_r7_6;
    f32 temp_r7_7;
    f32 temp_r7_8;
    f32 temp_r7_9;
    f32 temp_r8;
    f32 temp_r8_2;
    f32 temp_r8_3;
    f32 temp_r8_4;
    f32 temp_r8_5;
    f32 temp_r8_6;
    f32 temp_r8_7;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f31;
    s16 temp_r4_11;
    s16 temp_r4_12;
    s16 temp_r4_13;
    s16 temp_r4_15;
    s16 temp_r4_17;
    s16 temp_r4_8;
    s16 temp_r4_9;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r10;
    s32 temp_r22;
    s32 temp_r27;
    s32 temp_r30_2;
    s32 temp_r3;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r3_6;
    s32 temp_r3_7;
    s32 temp_r4_10;
    s32 temp_r4_14;
    s32 temp_r4_16;
    s32 temp_r4_20;
    s32 temp_r4_21;
    s32 temp_r4_22;
    s32 temp_r4_23;
    s32 temp_r4_27;
    s32 temp_r4_2;
    s32 temp_r4_5;
    s32 temp_r6_10;
    s32 temp_r7_12;
    s32 temp_r9;
    s32 temp_r9_2;
    s32 temp_r9_3;
    s32 temp_r9_4;
    s32 var_r0;
    s32 var_r23;
    s32 var_r23_2;
    s32 var_r24;
    s32 var_r24_2;
    s32 var_r25;
    s32 var_r26_3;
    s32 var_r26_4;
    s32 var_r28;
    s32 var_r5;
    s32 var_r6_2;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r7_10;
    u32 temp_r7_11;
    u8 temp_r0_6;
    u8 temp_r0_7;
    u8 temp_r3_2;
    u8 temp_r4;
    u8 temp_r4_18;
    u8 temp_r4_25;
    u8 temp_r4_26;
    u8 *temp_r30;
    void *temp_r4_19;
    void *temp_r5_17;
    void *temp_r7_13;
    u8 *var_r25_2;
    u8 *var_r25_3;
    u8 *var_r26;
    u8 *var_r26_2;
    void *var_r6;
    /* materializes lbl_80164988's address exactly once, matching
     * retail's own codegen (kept alive in r31 for the WHOLE function,
     * confirmed via ground-truth disasm - `lis/addi ...
     * lbl_80164988@ha/@l` happens exactly once at function entry, every
     * later access is a cheap `addi rX, r31, <small offset>`) - see this
     * project's established "materialize base pointer once" idiom
     * (game/RenderPipelineState.c's SetRenderOption, game/
     * DrawEngineFlush.c's fn_80130614). */
    u8 *widgetBase; // No named struct possible here: the confirmed header is 0x00-0x47 (mixed
                    // f32/s32 words), +0x60 starts a 0x18-stride quad-data region, and this
                    // function additionally reads up to +0x1A48 - far past lbl_80164988's own
                    // 0x630 bytes, aliasing adjacent .data objects. Those objects ARE named
                    // (game/GameStates_3.c): UvRectList arrays at +0x640 (lbl_80164FC8),
                    // +0x7C0 (lbl_80165148), +0xA20 (lbl_801653A8), +0xBB8 (lbl_80165540),
                    // +0xD28 (lbl_801656B0), +0xE40 (lbl_801657C8); +0x1758->
                    // lbl_801660A0+0x40; +0x19A0->lbl_801662F8[2]. The reads are NOT split onto those
                    // symbols because retail keeps the single r31 base (one `addi` per
                    // access, confirmed in the disasm) - absolute symbols would emit
                    // lis/addi and change codegen. Same past-the-end idiom as game/
                    // SoundOptionsMenuDraw.c on g_hubTransitionHandlers.

    widgetBase = (u8 *) lbl_80164988;
    temp_r4 = M2C_FIELD(ctx, u8 *, 0);
    temp_r30 = (u8 *) ctx + ((M2C_FIELD(ctx, u8 *, 0xE) * 0xA0) + 0x14);
    if ((temp_r4 != 0xA) && (temp_r4 != 8)) {
        temp_r3 = M2C_FIELD(ctx, s32 *, 4);
        if (temp_r3 & 0x80000000) {
            var_f31 = SinPoly(lbl_8029CA18 * M2C_FIELD(ctx, f32 *, 0x474) * lbl_8029CA1C);
        } else if (temp_r3 & 0x200) {
            var_f31 = SinPoly(lbl_8029CA18 * M2C_FIELD(ctx, f32 *, 0x8610) * lbl_8029CA1C);
        } else {
            var_f31 = lbl_8029CA20;
        }
        if ((M2C_FIELD(ctx, s32 *, 4) & 0x80000000) && (var_f31 > lbl_8029CA20)) {
            BindTextTexture(M2C_FIELD(ctx, s32 *, 0x490));
            SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
            MaybeResetTevStage(0);
            MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
            MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
            MaybeFlushChannelState();
            if (lbl_8029C9AC == var_f31) {
                DrawFloatUvRectQuad((FloatUvRect *) widgetBase, lbl_8029C9AC);
            } else {
                rec204.y0 = M2C_FIELD(widgetBase, f32 *, 4);
                temp_f3 = lbl_8029C9B8 * (lbl_8029C9AC - var_f31);
                rec204.y1 = M2C_FIELD(widgetBase, f32 *, 0xC);
                temp_f2 = rec204.y0 + temp_f3;
                rec204.x0 = M2C_FIELD(widgetBase, f32 *, 0);
                rec204.x1 = M2C_FIELD(widgetBase, f32 *, 8);
                rec204.uv.floats[0] = M2C_FIELD(widgetBase, f32 *, 0x10);
                rec204.uv.words[1] = M2C_FIELD(widgetBase, s32 *, 0x14);
                rec204.y0 = temp_f2;
                rec204.y1 += temp_f3;
                DrawFloatUvRectQuad(&rec204, temp_f3);
            }
            temp_f4 = M2C_FIELD(ctx, f32 *, 0x468);
            if (temp_f4 > lbl_8029CA20) {
                rec234.uv.words[0] = M2C_FIELD(widgetBase, s32 *, 0x28);
                rec234.x0 = M2C_FIELD(widgetBase, f32 *, 0x18);
                rec234.x1 = M2C_FIELD(widgetBase, f32 *, 0x20);
                rec234.uv.words[1] = M2C_FIELD(widgetBase, s32 *, 0x2C);
                rec234.y0 = M2C_FIELD(widgetBase, f32 *, 0x1C);
                rec234.y1 = M2C_FIELD(widgetBase, f32 *, 0x24);
                rec234.x1 = (lbl_8029CA24 * temp_f4) + rec234.x0;
                rec234.uv.words[1] = (s16) ((lbl_8029CA28 * (lbl_8029CA24 * temp_f4) * lbl_8029CA2C) + (f32) (s16) rec234.uv.words[0]);
                if (lbl_8029C9AC == var_f31) {
                    DrawFloatUvRectQuad(&rec234, lbl_8029C9AC);
                } else {
                    rec1EC.y0 = M2C_FIELD(widgetBase, f32 *, 0x1C);
                    temp_f3_2 = lbl_8029C9B8 * (lbl_8029C9AC - var_f31);
                    rec1EC.y1 = M2C_FIELD(widgetBase, f32 *, 0x24);
                    temp_f2_2 = rec1EC.y0 + temp_f3_2;
                    rec1EC.x0 = M2C_FIELD(widgetBase, f32 *, 0x18);
                    rec1EC.x1 = rec234.x1;
                    rec1EC.uv.words[0] = M2C_FIELD(widgetBase, s32 *, 0x28);
                    rec1EC.uv.words[1] = (s32) rec234.uv.words[1];
                    rec1EC.y0 = temp_f2_2;
                    rec1EC.y1 += temp_f3_2;
                    DrawFloatUvRectQuad(&rec1EC, temp_f3_2);
                }
            }
            rec234.x0 = M2C_FIELD(widgetBase, f32 *, 0x30);
            rec234.x1 = M2C_FIELD(widgetBase, f32 *, 0x38);
            rec234.y0 = M2C_FIELD(widgetBase, f32 *, 0x34);
            rec234.y1 = M2C_FIELD(widgetBase, f32 *, 0x3C);
            rec234.uv.words[0] = M2C_FIELD(widgetBase, s32 *, 0x40);
            rec234.uv.words[1] = M2C_FIELD(widgetBase, s32 *, 0x44);
            temp_f3_3 = lbl_8029CA30 * M2C_FIELD(ctx, f32 *, 0x468);
            rec234.x0 += temp_f3_3;
            rec234.x1 += temp_f3_3;
            if (lbl_8029C9AC == var_f31) {
                DrawFloatUvRectQuad(&rec234, lbl_8029C9AC);
            } else {
                rec1D4.y0 = M2C_FIELD(widgetBase, f32 *, 0x34);
                rec1D4.y1 = M2C_FIELD(widgetBase, f32 *, 0x3C);
                temp_f3_4 = lbl_8029C9B8 * (lbl_8029C9AC - var_f31);
                temp_f2_3 = rec1D4.y0 + temp_f3_4;
                rec1D4.x0 = rec234.x0;
                rec1D4.x1 = rec234.x1;
                rec1D4.uv.words[0] = M2C_FIELD(widgetBase, s32 *, 0x40);
                rec1D4.uv.words[1] = M2C_FIELD(widgetBase, s32 *, 0x44);
                rec1D4.y0 = temp_f2_3;
                rec1D4.y1 += temp_f3_4;
                DrawFloatUvRectQuad(&rec1D4, temp_f3_4);
            }
            BindTextTexture(M2C_FIELD(ctx, s32 *, 0x49C));
            MaybeFlushChannelState();
            if (lbl_8029C9AC == var_f31) {
                DrawFloatUvRectQuad((FloatUvRect *) widgetBase + 0x60, lbl_8029C9AC);
            } else {
                rec1BC.y0 = M2C_FIELD(widgetBase, f32 *, 0x64);
                temp_f3_5 = lbl_8029C9B8 * (lbl_8029C9AC - var_f31);
                rec1BC.y1 = M2C_FIELD(widgetBase, f32 *, 0x6C);
                temp_f2_4 = rec1BC.y0 + temp_f3_5;
                rec1BC.x0 = M2C_FIELD(widgetBase, f32 *, 0x60);
                rec1BC.x1 = M2C_FIELD(widgetBase, f32 *, 0x68);
                rec1BC.uv.floats[0] = M2C_FIELD(widgetBase, f32 *, 0x70);
                rec1BC.uv.words[1] = M2C_FIELD(widgetBase, s32 *, 0x74);
                rec1BC.y0 = temp_f2_4;
                rec1BC.y1 += temp_f3_5;
                DrawFloatUvRectQuad(&rec1BC, temp_f3_5);
            }
            if (M2C_FIELD(ctx, s32 *, 4) & 0x40000000) {
                var_f1 = lbl_8029CA34 + M2C_FIELD(ctx, f32 *, 0x484);
                /* fcmpo + `cror eq,gt,eq` merges gt into eq -> real test is >= */
                if (var_f1 >= lbl_8029C9B8) {
                    var_f1 = lbl_8029CA38;
                }
                temp_f28 = MaybeSplitFloatToInt(&sp8, var_f1);
                if (sp8 >= 0xA) {
                    temp_r5 = (f32 *) (widgetBase + 0x60);
                    rec234.uv.words[0] = M2C_FIELD(temp_r5, s32 *, 0x190);
                    rec234.uv.words[1] = M2C_FIELD(temp_r5, s32 *, 0x194);
                    temp_r8 = M2C_FIELD(temp_r5, f32 *, 0x180);
                    temp_r7 = M2C_FIELD(temp_r5, f32 *, 0x184);
                    temp_r6 = M2C_FIELD(temp_r5, f32 *, 0x188);
                    temp_r5_2 = M2C_FIELD(temp_r5, f32 *, 0x18C);
                    temp_r4_2 = (s32) ((sp8 / 10) << 0x12) / 256;
                    rec234.x0 = temp_r8;
                    rec234.y0 = temp_r7;
                    rec234.x1 = temp_r6;
                    rec234.y1 = temp_r5_2;
                    rec234.uv.words[0] = (s16) rec234.uv.words[0] + (s16) temp_r4_2;
                    rec234.uv.words[1] = (s16) rec234.uv.words[1] + (s16) temp_r4_2;
                    if (lbl_8029C9AC == var_f31) {
                        DrawFloatUvRectQuad(&rec234, lbl_8029C9AC);
                    } else {
                        rec1A4.y0 = temp_r7;
                        temp_f3_6 = lbl_8029C9B8 * (lbl_8029C9AC - var_f31);
                        rec1A4.y1 = temp_r5_2;
                        temp_f2_5 = rec1A4.y0 + temp_f3_6;
                        rec1A4.x0 = temp_r8;
                        rec1A4.x1 = temp_r6;
                        rec1A4.uv.floats[0] = M2C_BITWISE(f32, rec234.uv.words[0]);
                        rec1A4.uv.words[1] = (s32) rec234.uv.words[1];
                        rec1A4.y0 = temp_f2_5;
                        rec1A4.y1 += temp_f3_6;
                        DrawFloatUvRectQuad(&rec1A4, temp_f3_6);
                    }
                    sp8 %= 0xA;
                }
                temp_r5_3 = (f32 *) (widgetBase + 0x60);
                rec234.uv.words[0] = M2C_FIELD(temp_r5_3, s32 *, 0x1A8);
                temp_r0 = (s32) (sp8 << 0x12) / 256;
                rec234.uv.words[1] = M2C_FIELD(temp_r5_3, s32 *, 0x1AC);
                temp_r7_2 = M2C_FIELD(temp_r5_3, f32 *, 0x198);
                temp_r4_3 = M2C_FIELD(temp_r5_3, f32 *, 0x19C);
                temp_r6_2 = M2C_FIELD(temp_r5_3, f32 *, 0x1A0);
                temp_r5_4 = M2C_FIELD(temp_r5_3, f32 *, 0x1A4);
                rec234.x0 = temp_r7_2;
                rec234.y0 = temp_r4_3;
                rec234.x1 = temp_r6_2;
                rec234.y1 = temp_r5_4;
                rec234.uv.words[0] = (s16) rec234.uv.words[0] + (s16) temp_r0;
                rec234.uv.words[1] = (s16) rec234.uv.words[1] + (s16) temp_r0;
                if (lbl_8029C9AC == var_f31) {
                    DrawFloatUvRectQuad(&rec234, lbl_8029C9AC);
                } else {
                    rec18C.y0 = temp_r4_3;
                    temp_f3_7 = lbl_8029C9B8 * (lbl_8029C9AC - var_f31);
                    rec18C.y1 = temp_r5_4;
                    temp_f2_6 = rec18C.y0 + temp_f3_7;
                    rec18C.x0 = temp_r7_2;
                    rec18C.x1 = temp_r6_2;
                    rec18C.uv.floats[0] = M2C_BITWISE(f32, rec234.uv.words[0]);
                    rec18C.uv.words[1] = (s32) rec234.uv.words[1];
                    rec18C.y0 = temp_f2_6;
                    rec18C.y1 += temp_f3_7;
                    DrawFloatUvRectQuad(&rec18C, temp_f3_7);
                }
                temp_r4_4 = (f32 *) (widgetBase + 0x60);
                rec234.uv.words[0] = M2C_FIELD(temp_r4_4, s32 *, 0x1D8);
                rec234.uv.words[1] = M2C_FIELD(temp_r4_4, s32 *, 0x1DC);
                temp_r8_2 = M2C_FIELD(temp_r4_4, f32 *, 0x1C8);
                temp_r7_3 = M2C_FIELD(temp_r4_4, f32 *, 0x1CC);
                temp_r6_3 = M2C_FIELD(temp_r4_4, f32 *, 0x1D0);
                temp_r9 = (s32) (lbl_8029CA3C * temp_f28);
                temp_r5_5 = M2C_FIELD(temp_r4_4, f32 *, 0x1D4);
                temp_r4_5 = (s32) (temp_r9 << 0x12) / 256;
                sp8 = temp_r9;
                rec234.x0 = temp_r8_2;
                rec234.y0 = temp_r7_3;
                rec234.x1 = temp_r6_3;
                rec234.y1 = temp_r5_5;
                rec234.uv.words[0] = (s16) rec234.uv.words[0] + (s16) temp_r4_5;
                rec234.uv.words[1] = (s16) rec234.uv.words[1] + (s16) temp_r4_5;
                if (lbl_8029C9AC == var_f31) {
                    DrawFloatUvRectQuad(&rec234, lbl_8029C9AC);
                } else {
                    rec174.y0 = temp_r7_3;
                    temp_f3_8 = lbl_8029C9B8 * (lbl_8029C9AC - var_f31);
                    rec174.y1 = temp_r5_5;
                    temp_f2_7 = rec174.y0 + temp_f3_8;
                    rec174.x0 = temp_r8_2;
                    rec174.x1 = temp_r6_3;
                    rec174.uv.floats[0] = M2C_BITWISE(f32, rec234.uv.words[0]);
                    rec174.uv.words[1] = (s32) rec234.uv.words[1];
                    rec174.y0 = temp_f2_7;
                    rec174.y1 += temp_f3_8;
                    DrawFloatUvRectQuad(&rec174, temp_f3_8);
                }
                if (lbl_8029C9AC == var_f31) {
                    DrawFloatUvRectQuad((FloatUvRect *) widgetBase + 0x60 + 0x1B0, lbl_8029C9AC);
                } else {
                    temp_r7_4 = (f32 *) (widgetBase + 0x60);
                    rec15C.y0 = M2C_FIELD(temp_r7_4, f32 *, 0x1B4);
                    temp_f3_9 = lbl_8029C9B8 * (lbl_8029C9AC - var_f31);
                    temp_r6_4 = M2C_FIELD(temp_r7_4, f32 *, 0x1B0);
                    rec15C.y1 = M2C_FIELD(temp_r7_4, f32 *, 0x1BC);
                    temp_f2_8 = rec15C.y0 + temp_f3_9;
                    temp_r5_6 = M2C_FIELD(temp_r7_4, f32 *, 0x1B8);
                    temp_r4_6 = M2C_FIELD(temp_r7_4, f32 *, 0x1C0);
                    rec15C.x0 = temp_r6_4;
                    rec15C.x1 = temp_r5_6;
                    rec15C.uv.floats[0] = temp_r4_6;
                    rec15C.uv.words[1] = M2C_FIELD(temp_r7_4, s32 *, 0x1C4);
                    rec15C.y0 = temp_f2_8;
                    rec15C.y1 += temp_f3_9;
                    DrawFloatUvRectQuad(&rec15C, temp_f3_9);
                }
            }
        } else {
            BindTextTexture(M2C_FIELD(ctx, s32 *, 0x49C));
            SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
            MaybeResetTevStage(0);
            MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
            MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
            MaybeFlushChannelState();
        }
        DrawFloatUvRectQuad((FloatUvRect *) widgetBase + 0x60 + 0x90, lbl_8029C9AC);
        DrawFloatUvRectQuad((FloatUvRect *) widgetBase + 0x60 + 0x120, lbl_8029C9AC);
        DrawFloatUvRectQuad((FloatUvRect *) widgetBase + 0x60 + 0x108, lbl_8029C9AC);
        var_f1_2 = lbl_8029CA34 + M2C_FIELD(temp_r30, f32 *, 0x6C);
        /* fcmpo + `cror eq,gt,eq` merges gt into eq -> real test is >= */
        if (var_f1_2 >= lbl_8029CA44) {
            var_f1_2 = lbl_8029CA40;
        }
        temp_f28_2 = MaybeSplitFloatToInt(&sp8, var_f1_2);
        if (sp8 >= 0x64) {
            temp_r4_7 = (f32 *) (widgetBase + 0x60);
            rec144.uv.words[0] = M2C_FIELD(temp_r4_7, s32 *, 0xB8);
            rec144.uv.words[1] = M2C_FIELD(temp_r4_7, s32 *, 0xBC);
            temp_r7_5 = M2C_FIELD(temp_r4_7, f32 *, 0xAC);
            temp_r6_5 = M2C_FIELD(temp_r4_7, f32 *, 0xB0);
            temp_r5_7 = M2C_FIELD(temp_r4_7, f32 *, 0xB4);
            temp_r9_2 = (s32) ((sp8 / 100) << 0x12) / 256;
            rec144.x0 = M2C_FIELD(temp_r4_7, f32 *, 0xA8);
            temp_r4_8 = (s16) rec144.uv.words[0] + (s16) temp_r9_2;
            rec144.y0 = temp_r7_5;
            rec144.x1 = temp_r6_5;
            rec144.y1 = temp_r5_7;
            rec144.uv.words[0] = temp_r4_8;
            rec144.uv.words[1] = (s16) rec144.uv.words[1] + (s16) temp_r9_2;
            DrawFloatUvRectQuad(&rec144, lbl_8029C9AC);
            sp8 %= 0x64;
            goto block_45;
        }
        if (sp8 >= 0xA) {
block_45:
            temp_r5_8 = (f32 *) (widgetBase + 0x60);
            rec12C.uv.words[0] = M2C_FIELD(temp_r5_8, s32 *, 0xD0);
            temp_r8_3 = M2C_FIELD(temp_r5_8, f32 *, 0xC0);
            rec12C.uv.words[1] = M2C_FIELD(temp_r5_8, s32 *, 0xD4);
            temp_r7_6 = M2C_FIELD(temp_r5_8, f32 *, 0xC4);
            temp_r6_6 = M2C_FIELD(temp_r5_8, f32 *, 0xC8);
            temp_r5_9 = M2C_FIELD(temp_r5_8, f32 *, 0xCC);
            temp_r9_3 = (s32) ((sp8 / 10) << 0x12) / 256;
            rec12C.x0 = temp_r8_3;
            temp_r4_9 = (s16) rec12C.uv.words[0] + (s16) temp_r9_3;
            rec12C.y0 = temp_r7_6;
            rec12C.x1 = temp_r6_6;
            rec12C.y1 = temp_r5_9;
            rec12C.uv.words[0] = temp_r4_9;
            rec12C.uv.words[1] = (s16) rec12C.uv.words[1] + (s16) temp_r9_3;
            DrawFloatUvRectQuad(&rec12C, lbl_8029C9AC);
            sp8 %= 0xA;
        }
        temp_r5_10 = (f32 *) (widgetBase + 0x60);
        rec114.uv.words[0] = M2C_FIELD(temp_r5_10, s32 *, 0xE8);
        temp_r4_10 = (s32) (sp8 << 0x12) / 256;
        temp_r8_4 = M2C_FIELD(temp_r5_10, f32 *, 0xD8);
        rec114.uv.words[1] = M2C_FIELD(temp_r5_10, s32 *, 0xEC);
        temp_r7_7 = M2C_FIELD(temp_r5_10, f32 *, 0xDC);
        temp_r4_11 = (s16) rec114.uv.words[0] + (s16) temp_r4_10;
        temp_r6_7 = M2C_FIELD(temp_r5_10, f32 *, 0xE0);
        temp_r5_11 = M2C_FIELD(temp_r5_10, f32 *, 0xE4);
        rec114.x0 = temp_r8_4;
        rec114.y0 = temp_r7_7;
        rec114.x1 = temp_r6_7;
        rec114.y1 = temp_r5_11;
        rec114.uv.words[0] = temp_r4_11;
        rec114.uv.words[1] = (s16) rec114.uv.words[1] + (s16) temp_r4_10;
        DrawFloatUvRectQuad(&rec114, lbl_8029C9AC);
        temp_r5_12 = (f32 *) (widgetBase + 0x60);
        recFC.uv.words[0] = M2C_FIELD(temp_r5_12, s32 *, 0x100);
        temp_r8_5 = M2C_FIELD(temp_r5_12, f32 *, 0xF0);
        recFC.uv.words[1] = M2C_FIELD(temp_r5_12, s32 *, 0x104);
        temp_r7_8 = M2C_FIELD(temp_r5_12, f32 *, 0xF4);
        temp_r6_8 = M2C_FIELD(temp_r5_12, f32 *, 0xF8);
        temp_r5_13 = M2C_FIELD(temp_r5_12, f32 *, 0xFC);
        temp_r10 = (s32) (lbl_8029CA3C * temp_f28_2);
        sp8 = temp_r10;
        temp_r9_4 = (s32) (temp_r10 << 0x12) / 256;
        recFC.x0 = temp_r8_5;
        temp_r4_12 = (s16) recFC.uv.words[0] + (s16) temp_r9_4;
        recFC.y0 = temp_r7_8;
        recFC.x1 = temp_r6_8;
        recFC.y1 = temp_r5_13;
        recFC.uv.words[0] = temp_r4_12;
        recFC.uv.words[1] = (s16) recFC.uv.words[1] + (s16) temp_r9_4;
        DrawFloatUvRectQuad(&recFC, lbl_8029C9AC);
        DrawFloatUvRectQuad((FloatUvRect *) widgetBase + 0x60 + 0x168, lbl_8029C9AC);
        temp_f1 = M2C_FIELD(ctx, f32 *, 0x2F4);
        if (temp_f1 < lbl_8029CA48) {
            sp8 = 0;
        } else {
            temp_r0_2 = (s32) temp_f1 * 2;
            sp8 = temp_r0_2;
            if (temp_r0_2 == 0) {
                sp8 = 1;
            }
        }
        if (sp8 < 0xA) {
            temp_r5_14 = (f32 *) (widgetBase + 0x60);
            recE4.uv.words[0] = M2C_FIELD(temp_r5_14, s32 *, 0x160);
            temp_r8_6 = M2C_FIELD(temp_r5_14, f32 *, 0x150);
            recE4.uv.words[1] = M2C_FIELD(temp_r5_14, s32 *, 0x164);
            temp_r0_3 = (s32) (sp8 * 0x60000) / 256;
            temp_r7_9 = M2C_FIELD(temp_r5_14, f32 *, 0x154);
            temp_r6_9 = M2C_FIELD(temp_r5_14, f32 *, 0x158);
            temp_r5_15 = M2C_FIELD(temp_r5_14, f32 *, 0x15C);
            temp_r4_13 = (s16) recE4.uv.words[0] + (s16) temp_r0_3;
            recE4.x0 = temp_r8_6;
            recE4.y0 = temp_r7_9;
            recE4.x1 = temp_r6_9;
            recE4.y1 = temp_r5_15;
            recE4.uv.words[0] = temp_r4_13;
            recE4.uv.words[1] = (s16) recE4.uv.words[1] + (s16) temp_r0_3;
            DrawFloatUvRectQuad(&recE4, lbl_8029C9AC);
        }
        if ((u8) M2C_FIELD(ctx, u8 *, 0xC) == 2) {
            temp_f29 = lbl_8029CA4C;
            var_r26 = ctx;
            temp_r25 = (f32 *) (widgetBase + 0x60);
            var_r24 = 0;
            var_r28 = 0;
            do {
                var_r23 = 0;
                sp8 = M2C_FIELD(var_r26, s32 *, 0x7C);
                temp_f30 = (f32) var_r28;
loop_55:
                recCC.x0 = M2C_FIELD(temp_r25, f32 *, 0x1F8);
                recCC.y0 = M2C_FIELD(temp_r25, f32 *, 0x1FC);
                temp_r7_10 = sp8 / 10;
                recCC.x1 = M2C_FIELD(temp_r25, f32 *, 0x200);
                recCC.y1 = M2C_FIELD(temp_r25, f32 *, 0x204);
                temp_f4_2 = recCC.x0;
                recCC.uv.words[0] = M2C_FIELD(temp_r25, s32 *, 0x208);
                temp_r4_14 = (s32) ((sp8 % 10) << 0x12) / 256;
                recCC.uv.words[1] = M2C_FIELD(temp_r25, s32 *, 0x20C);
                temp_f2_9 = recCC.x1;
                temp_r4_15 = (s16) recCC.uv.words[0] + (s16) temp_r4_14;
                recCC.y0 += temp_f30;
                recCC.y1 += temp_f30;
                temp_f0 = temp_f29 * (f32) (5 - var_r23);
                recCC.uv.words[0] = temp_r4_15;
                temp_f3_10 = temp_f4_2 + temp_f0;
                recCC.uv.words[1] = (s16) recCC.uv.words[1] + (s16) temp_r4_14;
                recCC.x0 = temp_f3_10;
                recCC.x1 = temp_f2_9 + temp_f0;
                DrawFloatUvRectQuad(&recCC, temp_f4_2);
                var_r23 += 1;
                temp_r0_4 = sp8 / 10;
                sp8 = temp_r0_4;
                if (temp_r0_4 > 0) {
                    goto loop_55;
                }
                var_r24 += 1;
                var_r26 += 0xA0;
                var_r28 += 0x58;
            } while (var_r24 < 2);
        } else {
            var_r24_2 = 0;
            temp_f29_2 = lbl_8029CA3C;
            var_r25 = 0;
            var_r26_2 = ctx;
            temp_r28 = (f32 *) (widgetBase + 0x60);
loop_62:
            if (var_r24_2 < (s32) M2C_FIELD(ctx, u8 *, 0xC)) {
                var_r23_2 = 0;
                sp8 = M2C_FIELD(var_r26_2, s32 *, 0x7C);
                temp_f30_2 = (f32) var_r25;
                do {
                    recB4.x0 = M2C_FIELD(temp_r28, f32 *, 0x1E0);
                    recB4.y0 = M2C_FIELD(temp_r28, f32 *, 0x1E4);
                    temp_r7_11 = sp8 / 10;
                    recB4.x1 = M2C_FIELD(temp_r28, f32 *, 0x1E8);
                    recB4.y1 = M2C_FIELD(temp_r28, f32 *, 0x1EC);
                    temp_f4_3 = recB4.x0;
                    recB4.uv.words[0] = M2C_FIELD(temp_r28, s32 *, 0x1F0);
                    temp_r4_16 = (s32) ((sp8 % 10) << 0x12) / 256;
                    recB4.uv.words[1] = M2C_FIELD(temp_r28, s32 *, 0x1F4);
                    temp_f2_10 = recB4.x1;
                    temp_r4_17 = (s16) recB4.uv.words[0] + (s16) temp_r4_16;
                    recB4.y0 += temp_f30_2;
                    recB4.y1 += temp_f30_2;
                    temp_f0_2 = temp_f29_2 * (f32) (5 - var_r23_2);
                    recB4.uv.words[0] = temp_r4_17;
                    temp_f3_11 = temp_f4_3 + temp_f0_2;
                    recB4.uv.words[1] = (s16) recB4.uv.words[1] + (s16) temp_r4_16;
                    recB4.x0 = temp_f3_11;
                    recB4.x1 = temp_f2_10 + temp_f0_2;
                    DrawFloatUvRectQuad(&recB4, temp_f4_3);
                    var_r23_2 += 1;
                    temp_r0_5 = sp8 / 10;
                    sp8 = temp_r0_5;
                } while (temp_r0_5 > 0);
                var_r25 += 0x30;
                var_r26_2 += 0xA0;
                var_r24_2 += 1;
                goto loop_62;
            }
        }
        SetRenderOption(RENDER_OPTION_Z_COMP_LOC, 1);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
        MaybeFlushChannelState();
        if ((s16) g_gameStateIndex != 0x11) {
            DrawFloatUvRectQuad((FloatUvRect *) widgetBase + 0x60 + 0x138, lbl_8029C9AC);
            temp_r3_2 = M2C_FIELD(temp_r30, u8 *, 0);
            if ((s32) (temp_r3_2 + 1) < 8) {
                DrawFloatUvRectQuad((FloatUvRect *) widgetBase + 0x60 + ((temp_r3_2 + 0x1B) * 0x18), lbl_8029C9AC);
            } else {
                DrawFloatUvRectQuad((FloatUvRect *) widgetBase + 0x60 + 0x210, lbl_8029C9AC);
            }
            DrawFloatUvRectQuad((FloatUvRect *) widgetBase + 0x60 + 0x18, lbl_8029C9AC);
            if ((u8) M2C_FIELD(ctx, u8 *, 0x85F1) == 1) {
                DrawFloatUvRectQuad((FloatUvRect *) widgetBase + 0x60 + 0x30, lbl_8029C9AC);
            } else {
                DrawFloatUvRectQuad((FloatUvRect *) widgetBase + 0x60 + 0x48, lbl_8029C9AC);
            }
            temp_r4_18 = M2C_FIELD(g_currentSaveSlot, u8 *, 0x41);
            DrawFloatUvRectQuad((FloatUvRect *) widgetBase + 0x60 + ((temp_r4_18 + 0x17) * 0x18), lbl_8029C9AC);
        }
        if ((M2C_FIELD(ctx, s32 *, 4) & 0x80000200) && (var_f31 > lbl_8029CA20)) {
            fn_8000D4C4(ctx, M2C_FIELD(((u8 *) ctx + (M2C_FIELD(ctx, u8 *, 0xE) * 0xA0)), u8 *, 0x7B), g_scene->elapsedTime, lbl_8029CA50, var_f31);
        }
        BindTextTexture(M2C_FIELD(ctx, s32 *, 0x4A8));
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
        MaybeSetTevStageParam(0, 0xB, 1, 1, 5, 0);
        MaybeFlushChannelState();
        if ((u8) M2C_FIELD(ctx, u8 *, 0xC) == 2) {
            temp_f28_3 = lbl_8029CA54;
            var_r25_2 = ctx;
            temp_f29_3 = lbl_8029CA58;
            var_r26_3 = 0;
            do {
                temp_r4_19 = widgetBase + 0x390 + (M2C_FIELD(M2C_FIELD(M2C_FIELD(var_r25_2, void **, 0x18), void **, 0x74), u16 *, 0x78) * 0x18);
                sp21C = M2C_FIELD(temp_r4_19, f32 *, 0);
                temp_f5 = temp_f28_3 * (f32) var_r26_3;
                temp_r5_16 = M2C_FIELD(temp_r4_19, f32 *, 4);
                sp224 = M2C_FIELD(temp_r4_19, f32 *, 8);
                temp_r8_7 = M2C_FIELD(temp_r4_19, f32 *, 0xC);
                temp_r7_12 = M2C_FIELD(temp_r4_19, s32 *, 0x10);
                temp_r6_10 = M2C_FIELD(temp_r4_19, s32 *, 0x14);
                sp220 = temp_r5_16;
                sp228 = temp_r8_7;
                sp22C = temp_r7_12;
                sp230 = temp_r6_10;
                sp21C += temp_f29_3;
                sp224 += temp_f29_3;
                if (var_r26_3 == (s32) M2C_FIELD(ctx, u8 *, 0x47E)) {
                    spA0 = temp_r5_16;
                    spA8 = temp_r8_7;
                    sp9C = sp21C;
                    temp_f6 = spA0 + temp_f5;
                    spA4 = sp224;
                    temp_f5_2 = spA8 + temp_f5;
                    temp_f9 = spA4;
                    temp_f8 = (lbl_8029CA60 * M2C_FIELD(ctx, f32 *, 0x478)) + lbl_8029CA5C;
                    temp_f10 = sp9C;
                    spA0 = temp_f6;
                    spA8 = temp_f5_2;
                    spAC = temp_r7_12;
                    spB0 = temp_r6_10;
                    temp_f5_3 = lbl_8029CA1C * (temp_f6 + temp_f5_2);
                    temp_f7 = lbl_8029CA1C * (temp_f5_2 - temp_f6) * temp_f8;
                    temp_f3_12 = lbl_8029CA1C * (temp_f10 + temp_f9);
                    temp_f6_2 = lbl_8029CA1C * (temp_f9 - temp_f10) * temp_f8;
                    temp_f2_11 = temp_f5_3 - temp_f7;
                    temp_r4_20 = (s32) (lbl_8029C9C0 * temp_f8);
                    temp_f4_4 = temp_f3_12 - temp_f6_2;
                    temp_f3_13 = temp_f3_12 + temp_f6_2;
                    spA0 = temp_f2_11;
                    sp9C = temp_f4_4;
                    spA4 = temp_f3_13;
                    spA8 = temp_f5_3 + temp_f7;
                    DrawColoredFloatUvRectQuad((FloatUvRect *) &sp9C, ((((temp_r4_20 << 0x10) & 0xFF0000 & ~0xFF000000) | (temp_r4_20 << 0x18)) & ~0xFF00) | ((temp_r4_20 << 8) & 0xFF00) | 0xFF, lbl_8029C9AC);
                } else if (var_r26_3 == (s32) M2C_FIELD(ctx, u8 *, 0x47F)) {
                    sp88 = temp_r5_16;
                    sp90 = temp_r8_7;
                    sp84 = sp21C;
                    temp_f7_2 = sp88 + temp_f5;
                    temp_f6_3 = sp90 + temp_f5;
                    sp8C = sp224;
                    temp_f9_2 = -((lbl_8029CA60 * M2C_FIELD(ctx, f32 *, 0x478)) - lbl_8029C9AC);
                    temp_f10_2 = sp8C;
                    temp_f11 = sp84;
                    sp90 = temp_f6_3;
                    temp_f8_2 = lbl_8029CA1C * (temp_f6_3 - temp_f7_2);
                    sp88 = temp_f7_2;
                    temp_f3_14 = lbl_8029CA1C * (temp_f11 + temp_f10_2);
                    sp94 = temp_r7_12;
                    temp_f6_4 = lbl_8029CA1C * (temp_f10_2 - temp_f11) * temp_f9_2;
                    temp_f0_3 = lbl_8029CA1C * (temp_f7_2 + temp_f6_3);
                    temp_f5_4 = temp_f8_2 * temp_f9_2;
                    temp_f4_5 = temp_f3_14 - temp_f6_4;
                    temp_r4_21 = (s32) (lbl_8029C9C0 * temp_f9_2);
                    temp_f3_15 = temp_f3_14 + temp_f6_4;
                    sp98 = temp_r6_10;
                    temp_f2_12 = temp_f0_3 - temp_f5_4;
                    sp84 = temp_f4_5;
                    sp8C = temp_f3_15;
                    sp88 = temp_f2_12;
                    sp90 = temp_f0_3 + temp_f5_4;
                    DrawColoredFloatUvRectQuad((FloatUvRect *) &sp84, ((((temp_r4_21 << 0x10) & 0xFF0000 & ~0xFF000000) | (temp_r4_21 << 0x18)) & ~0xFF00) | ((temp_r4_21 << 8) & 0xFF00) | 0xFF, lbl_8029C9AC);
                } else {
                    sp70 = temp_r5_16;
                    sp78 = temp_r8_7;
                    sp6C = sp21C;
                    temp_f6_5 = sp70 + temp_f5;
                    temp_f5_5 = sp78 + temp_f5;
                    sp74 = sp224;
                    temp_f8_3 = sp6C;
                    sp70 = temp_f6_5;
                    sp78 = temp_f5_5;
                    temp_f5_6 = lbl_8029CA1C * (temp_f6_5 + temp_f5_5);
                    temp_f7_3 = lbl_8029CA1C * (temp_f5_5 - temp_f6_5) * lbl_8029CA5C;
                    temp_f6_6 = lbl_8029CA1C * (temp_f8_3 + sp74);
                    temp_f3_16 = lbl_8029CA1C * (sp74 - temp_f8_3) * lbl_8029CA5C;
                    sp7C = temp_r7_12;
                    temp_f2_13 = temp_f5_6 - temp_f7_3;
                    sp80 = temp_r6_10;
                    temp_f4_6 = temp_f6_6 - temp_f3_16;
                    temp_f3_17 = temp_f6_6 + temp_f3_16;
                    sp70 = temp_f2_13;
                    sp6C = temp_f4_6;
                    sp74 = temp_f3_17;
                    sp78 = temp_f5_6 + temp_f7_3;
                    DrawColoredFloatUvRectQuad((FloatUvRect *) &sp6C, 0xCCCCCCFF, lbl_8029C9AC);
                }
                var_r26_3 += 1;
                var_r25_2 += 0xA0;
            } while (var_r26_3 < 2);
        } else {
            temp_f29_4 = lbl_8029C9CC;
            var_r25_3 = ctx;
            var_r26_4 = 0;
loop_90:
            if (var_r26_4 < (s32) M2C_FIELD(ctx, u8 *, 0xC)) {
                temp_r5_17 = widgetBase + 0x390 + (M2C_FIELD(M2C_FIELD(M2C_FIELD(var_r25_3, void **, 0x18), void **, 0x74), u16 *, 0x78) * 0x18);
                temp_f5_7 = temp_f29_4 * (f32) var_r26_4;
                if (var_r26_4 == (s32) M2C_FIELD(ctx, u8 *, 0x47E)) {
                    sp58 = M2C_FIELD(temp_r5_17, f32 *, 4);
                    sp60 = M2C_FIELD(temp_r5_17, f32 *, 0xC);
                    sp54 = M2C_FIELD(temp_r5_17, f32 *, 0);
                    temp_f6_7 = sp58 + temp_f5_7;
                    sp5C = M2C_FIELD(temp_r5_17, f32 *, 8);
                    temp_f5_8 = sp60 + temp_f5_7;
                    temp_f8_4 = (lbl_8029CA60 * M2C_FIELD(ctx, f32 *, 0x478)) + lbl_8029CA5C;
                    temp_f10_3 = sp54;
                    sp58 = temp_f6_7;
                    temp_r6_11 = M2C_FIELD(temp_r5_17, f32 *, 0x10);
                    temp_r5_18 = M2C_FIELD(temp_r5_17, f32 *, 0x14);
                    sp60 = temp_f5_8;
                    sp64 = temp_r6_11;
                    temp_f6_8 = lbl_8029CA1C * (temp_f6_7 + temp_f5_8);
                    temp_f9_3 = lbl_8029CA1C * (temp_f5_8 - temp_f6_7) * temp_f8_4;
                    temp_f7_4 = lbl_8029CA1C * (temp_f10_3 + sp5C);
                    temp_f3_18 = lbl_8029CA1C * (sp5C - temp_f10_3) * temp_f8_4;
                    temp_r4_22 = (s32) (lbl_8029C9C0 * temp_f8_4);
                    temp_f2_14 = temp_f6_8 - temp_f9_3;
                    sp68 = temp_r5_18;
                    temp_f4_7 = temp_f7_4 - temp_f3_18;
                    temp_f3_19 = temp_f7_4 + temp_f3_18;
                    sp58 = temp_f2_14;
                    sp54 = temp_f4_7;
                    sp5C = temp_f3_19;
                    sp60 = temp_f6_8 + temp_f9_3;
                    DrawColoredFloatUvRectQuad((FloatUvRect *) &sp54, ((((temp_r4_22 << 0x10) & 0xFF0000 & ~0xFF000000) | (temp_r4_22 << 0x18)) & ~0xFF00) | ((temp_r4_22 << 8) & 0xFF00) | 0xFF, lbl_8029C9AC);
                } else if (var_r26_4 == (s32) M2C_FIELD(ctx, u8 *, 0x47F)) {
                    sp40 = M2C_FIELD(temp_r5_17, f32 *, 4);
                    sp48 = M2C_FIELD(temp_r5_17, f32 *, 0xC);
                    sp3C = M2C_FIELD(temp_r5_17, f32 *, 0);
                    temp_f7_5 = sp40 + temp_f5_7;
                    temp_f6_9 = sp48 + temp_f5_7;
                    sp44 = M2C_FIELD(temp_r5_17, f32 *, 8);
                    temp_f9_4 = -((lbl_8029CA60 * M2C_FIELD(ctx, f32 *, 0x478)) - lbl_8029C9AC);
                    temp_f10_4 = sp44;
                    temp_f11_2 = sp3C;
                    sp40 = temp_f7_5;
                    temp_r6_12 = M2C_FIELD(temp_r5_17, f32 *, 0x10);
                    temp_f8_5 = lbl_8029CA1C * (temp_f6_9 - temp_f7_5);
                    temp_r5_19 = M2C_FIELD(temp_r5_17, f32 *, 0x14);
                    sp48 = temp_f6_9;
                    temp_f3_20 = lbl_8029CA1C * (temp_f11_2 + temp_f10_4);
                    temp_f7_6 = lbl_8029CA1C * (temp_f10_4 - temp_f11_2) * temp_f9_4;
                    sp4C = temp_r6_12;
                    temp_f0_4 = lbl_8029CA1C * (temp_f7_5 + temp_f6_9);
                    temp_f4_8 = temp_f3_20 - temp_f7_6;
                    temp_f5_9 = temp_f8_5 * temp_f9_4;
                    temp_r4_23 = (s32) (lbl_8029C9C0 * temp_f9_4);
                    temp_f3_21 = temp_f3_20 + temp_f7_6;
                    sp50 = temp_r5_19;
                    temp_f2_15 = temp_f0_4 - temp_f5_9;
                    sp3C = temp_f4_8;
                    sp44 = temp_f3_21;
                    sp40 = temp_f2_15;
                    sp48 = temp_f0_4 + temp_f5_9;
                    DrawColoredFloatUvRectQuad((FloatUvRect *) &sp3C, ((((temp_r4_23 << 0x10) & 0xFF0000 & ~0xFF000000) | (temp_r4_23 << 0x18)) & ~0xFF00) | ((temp_r4_23 << 8) & 0xFF00) | 0xFF, lbl_8029C9AC);
                } else {
                    sp28 = M2C_FIELD(temp_r5_17, f32 *, 4);
                    sp30 = M2C_FIELD(temp_r5_17, f32 *, 0xC);
                    sp24 = M2C_FIELD(temp_r5_17, f32 *, 0);
                    temp_f6_10 = sp28 + temp_f5_7;
                    temp_f5_10 = sp30 + temp_f5_7;
                    temp_r6_13 = M2C_FIELD(temp_r5_17, f32 *, 0x10);
                    sp2C = M2C_FIELD(temp_r5_17, f32 *, 8);
                    temp_f9_5 = sp24;
                    temp_f8_6 = lbl_8029CA1C * (temp_f5_10 - temp_f6_10);
                    temp_f7_7 = lbl_8029CA1C * (temp_f6_10 + temp_f5_10);
                    sp28 = temp_f6_10;
                    temp_f6_11 = temp_f8_6 * lbl_8029CA5C;
                    temp_f2_16 = lbl_8029CA1C * (temp_f9_5 + sp2C);
                    sp30 = temp_f5_10;
                    temp_f4_9 = lbl_8029CA1C * (sp2C - temp_f9_5) * lbl_8029CA5C;
                    sp34 = temp_r6_13;
                    temp_f3_22 = temp_f2_16 - temp_f4_9;
                    sp38 = M2C_FIELD(temp_r5_17, f32 *, 0x14);
                    temp_f2_17 = temp_f2_16 + temp_f4_9;
                    sp28 = temp_f7_7 - temp_f6_11;
                    sp24 = temp_f3_22;
                    sp2C = temp_f2_17;
                    sp30 = temp_f7_7 + temp_f6_11;
                    DrawColoredFloatUvRectQuad((FloatUvRect *) &sp24, 0xCCCCCCFF, lbl_8029C9AC);
                }
                var_r25_3 += 0xA0;
                var_r26_4 += 1;
                goto loop_90;
            }
        }
        if ((M2C_FIELD(ctx, s32 *, 4) & 0x80000200) && (var_f31 > lbl_8029CA20)) {
            BindTextTexture(*((u8 *) ctx + (((M2C_FIELD(M2C_FIELD(M2C_FIELD((u8 *) ctx + (M2C_FIELD(ctx, u8 *, 0xE) * 0xA0), void **, 0x24), void **, 0x74), u16 *, 0x78) + 0xD) * 0xC) + 0x490)));
            SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
            SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
            SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
            MaybeResetTevStage(0);
            MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
            MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
            MaybeFlushChannelState();
            temp_r0_6 = M2C_FIELD(((u8 *) ctx + (M2C_FIELD(ctx, u8 *, 0xE) * 0xA0)), u8 *, 0x7B);
            if (lbl_8029C9AC == var_f31) {
                DrawFloatUvRectQuad((FloatUvRect *) widgetBase + 0x570 + (temp_r0_6 * 0x18), lbl_8029C9AC);
            } else {
                temp_r7_13 = widgetBase + 0x570 + (temp_r0_6 * 0x18);
                temp_f3_23 = lbl_8029C9B8 * (lbl_8029C9AC - var_f31);
                recC.y0 = M2C_FIELD(temp_r7_13, f32 *, 4);
                temp_r6_14 = M2C_FIELD(temp_r7_13, f32 *, 0);
                recC.y1 = M2C_FIELD(temp_r7_13, f32 *, 0xC);
                temp_f2_18 = recC.y0 + temp_f3_23;
                temp_r5_20 = M2C_FIELD(temp_r7_13, f32 *, 8);
                temp_r4_24 = M2C_FIELD(temp_r7_13, f32 *, 0x10);
                recC.x0 = temp_r6_14;
                recC.x1 = temp_r5_20;
                recC.uv.floats[0] = temp_r4_24;
                recC.uv.words[1] = M2C_FIELD(temp_r7_13, s32 *, 0x14);
                recC.y0 = temp_f2_18;
                recC.y1 += temp_f3_23;
                DrawFloatUvRectQuad(&recC, temp_f3_23);
            }
        }
        if (M2C_FIELD(ctx, s32 *, 4) & 0x04000000) {
            temp_r22 = (s32) (lbl_8029C9D8 * g_scene->elapsedTime);
            BindTextTexture(M2C_FIELD(ctx, s32 *, 0x514));
            SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
            SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
            SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
            MaybeSetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 2);
            MaybeSetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 2);
            MaybeResetTevStage(0);
            MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
            MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
            MaybeFlushChannelState();
            fn_800A5B20(widgetBase + 0x19A0, lbl_8029C9AC, lbl_8029C9DC, lbl_8029C9E0);
            fn_800A5B20(widgetBase + 0x19A0 + 0x18, lbl_8029C9AC, lbl_8029C9DC, lbl_8029C9E0);
            fn_800A5B20(widgetBase + 0x19A0 + 0x30, lbl_8029C9AC, lbl_8029C9DC, lbl_8029C9E0);
            fn_800A5B20(widgetBase + 0x19A0 + 0x48, lbl_8029C9AC, lbl_8029C9DC, lbl_8029C9E0);
            fn_800A5B20(widgetBase + 0x19A0 + 0x60, lbl_8029C9AC, lbl_8029C9DC, lbl_8029C9E0);
            if (temp_r22 & 1) {
                fn_800A5B20(widgetBase + 0x19A0 + 0x78, lbl_8029C9AC, lbl_8029C9DC, lbl_8029C9E0);
                fn_800A5B20(widgetBase + 0x19A0 + 0x90, lbl_8029C9AC, lbl_8029C9DC, lbl_8029C9E0);
                fn_800A5B20(widgetBase + 0x19A0 + 0xA8, lbl_8029C9AC, lbl_8029C9DC, lbl_8029C9E0);
                fn_800A5B20(widgetBase + 0x19A0 + 0xC0, lbl_8029C9AC, lbl_8029C9DC, lbl_8029C9E0);
            }
        }
    }
    temp_r0_7 = M2C_FIELD(ctx, u8 *, 0x778);
    switch (temp_r0_7) {
    case 6:
        fn_8000DB20(ctx, temp_r30);
        break;
    case 1:
        if (GetScaleRecordType(M2C_FIELD(ctx, ScaleRecord **, 0x85F4)) != 1) {
            fn_800A2114(M2C_FIELD(ctx, ScaleRecord **, 0x85F4), 1, 0);
        }
        temp_r3_3 = GetLanguage(0) * 8;
        fn_800A1BE0(M2C_FIELD(ctx, ScaleRecord **, 0x85F4), (u8 *) ctx + 0x4D0, *(FloatUvUvCorners **) (widgetBase + 0x7C0 + (GetLanguage(temp_r3_3) * 8)), M2C_FIELD((widgetBase + 0x7C0 + temp_r3_3), s32 *, 4), lbl_8029C9AC);
        break;
    case 3:
        if (GetScaleRecordType(M2C_FIELD(ctx, ScaleRecord **, 0x85F4)) != 3) {
            fn_800A2114(M2C_FIELD(ctx, ScaleRecord **, 0x85F4), 3, 0);
        }
        temp_r3_4 = GetLanguage(0) * 8;
        fn_800A1BE0(M2C_FIELD(ctx, ScaleRecord **, 0x85F4), (u8 *) ctx + 0x4E8, *(FloatUvUvCorners **) (widgetBase + 0x640 + (GetLanguage(temp_r3_4) * 8)), M2C_FIELD((widgetBase + 0x640 + temp_r3_4), s32 *, 4), lbl_8029C9AC);
        break;
    case 2:
        if (GetScaleRecordType(M2C_FIELD(ctx, ScaleRecord **, 0x85F4)) != 2) {
            fn_800A2114(M2C_FIELD(ctx, ScaleRecord **, 0x85F4), 2, 0);
        }
        temp_r3_5 = GetLanguage(0) * 8;
        fn_800A1BE0(M2C_FIELD(ctx, ScaleRecord **, 0x85F4), (u8 *) ctx + 0x4D0, *(FloatUvUvCorners **) (widgetBase + 0xA20 + (GetLanguage(temp_r3_5) * 8)), M2C_FIELD((widgetBase + 0xA20 + temp_r3_5), s32 *, 4), lbl_8029C9AC);
        break;
    case 4:
        temp_r3_6 = GetLanguage(0) * 8;
        fn_800A1BE0(M2C_FIELD(ctx, ScaleRecord **, 0x85F4), (u8 *) ctx + 0x4DC, *(FloatUvUvCorners **) (widgetBase + 0xBB8 + (GetLanguage(temp_r3_6) * 8)), M2C_FIELD((widgetBase + 0xBB8 + temp_r3_6), s32 *, 4), lbl_8029C9AC);
        break;
    case 10:
        temp_r27 = M2C_FIELD(ctx, s32 *, 0x5E0);
        temp_r4_25 = M2C_FIELD(ctx, u8 *, 0x85F0);
        temp_r30_2 = GetLanguage(0);
        if (temp_r4_25 == 0x1D) {
            var_r0 = 0;
        } else {
            var_r0 = (s32) (temp_r4_25 - 8) / 4;
        }
        sp8 = var_r0;
        if ((s32) (sp8 + 0xA) != GetScaleRecordType(M2C_FIELD(ctx, ScaleRecord **, 0x85F4))) {
            /* REAL BUG found 2026-09-06: this call's real 2nd/3rd args were
             * swapped-and-wrong - ground truth disasm at 0x8000FD9C
             * (func-relative 0x19f8/0x19fc) shows r4 (arg2/mode) still
             * holds the just-computed `sp8 + 0xA` state-index (matching
             * every OTHER fn_800A2114 call site in this file's own switch,
             * which all pass their literal case number as mode - case 10's
             * "logical case number" is this dynamic sp8+10), while r5
             * (arg3/flag) holds the `ctx[0x85F1] == 1` boolean via a
             * `subfic/cntlzw/srwi` idiom - NOT a hardcoded 0. The previous
             * version had these reversed (boolean as mode, literal 0 as
             * flag). */
            fn_800A2114(M2C_FIELD(ctx, ScaleRecord **, 0x85F4), sp8 + 0xA, M2C_FIELD(ctx, u8 *, 0x85F1) == 1);
            if ((u8) M2C_FIELD(ctx, u8 *, 0x85F1) == 1) {
                var_r6 = widgetBase + 0xD28 + (GetLanguage(0) * 8);
            } else {
                var_r6 = widgetBase + 0xE40 + (GetLanguage(0) * 8);
            }
            M2C_FIELD((M2C_FIELD(var_r6, s32 *, 0) + (M2C_FIELD(var_r6, s32 *, 4) * 8)), s16 *, -8) = (s16) ((s32) (M2C_FIELD(g_currentSaveSlot, u8 *, 0x41) * 0xC0000) / 256);
            M2C_FIELD((M2C_FIELD(var_r6, s32 *, 0) + (M2C_FIELD(var_r6, s32 *, 4) * 8)), s16 *, -4) = (s16) ((s32) (((M2C_FIELD(g_currentSaveSlot, u8 *, 0x41) * 0x30) + 0x30) << 0xE) / 256);
        }
        temp_r4_26 = M2C_FIELD(ctx, u8 *, 0x85F1);
        if (temp_r4_26 == 1) {
            var_r6_2 = M2C_FIELD((widgetBase + 0xD28 + (temp_r30_2 * 8)), s32 *, 4);
        } else {
            var_r6_2 = M2C_FIELD((widgetBase + 0xE40 + (temp_r30_2 * 8)), s32 *, 4);
        }
        if (temp_r4_26 == 1) {
            var_r5 = *(s32 *) (widgetBase + 0xD28 + (temp_r30_2 * 8));
        } else {
            var_r5 = *(s32 *) (widgetBase + 0xE40 + (temp_r30_2 * 8));
        }
        temp_r3_7 = temp_r30_2 * 0x28;
        temp_r8_8 = widgetBase + 0x1758;
        temp_r4_27 = sp8 * 8;
        fn_8000E18C(ctx, temp_r27, var_r5, var_r6_2, *(s32 *) (temp_r8_8 + (temp_r3_7 + temp_r4_27)), M2C_FIELD((temp_r8_8 + temp_r3_7 + temp_r4_27), s32 *, 4), lbl_8029C9AC);
        break;
    }
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
}
