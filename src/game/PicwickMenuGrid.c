#include <dolphin/types.h>
#include "game/PicwickState.h"
#include <dolphin/pad.h>
#include "m2c_macros.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/SaveSlotState.h"
#include "game/PlayUISound.h"
#include "game/MaybeSetBgmVolume.h"
#include "game/MaybeSetSeVolume.h"
#include "game/PicwickMenuGrid.h"

/* set by game/ShopMenuGrid.c when leaving the Shop into Picwick via
 * PAD_BUTTON_X - gates which state PAD_BUTTON_B returns to below (back to
 * the Shop vs back to the course/hub screen). */
extern u8 lbl_8029C0C4;

extern s32 g_gameStateFlags;
extern s16 g_nextGameStateIndex;

/* Real 0xC4-byte table (u16[0x62]) - see game/PicwickState.c's own
 * MaybeInitPicwickState, which already independently confirmed this
 * type/size via game/PicwickState.c's own real disasm. Read here as
 * several small parallel {x, y} u16 pairs at fixed byte offsets, each
 * indexed by a per-tab list cursor - same access shape as
 * MaybeInitPicwickState's own "table-driven overrides" section. */
extern u16 lbl_8016A868[0x62];

/* ForwardOneArgToSetSoundModeByte's real signature is void(void) (game/StereoMonoModeThunk.c,
 * byte-exact) - every real caller's own r3 setup is dead, confirmed at this
 * function's own 2 call sites (li r3,0/1 then bl, matching
 * game/OptionsMenu.c's own identical documented case). Declared locally
 * with the dead 1-arg shape to match retail's real bytes at the call site. */
#include "game/StereoMonoModeThunk.h"

/* Widget-highlight animation rate/position constants - same shared-constant
 * idiom as game/PicwickState.c/game/UpdateVsArenaSetupState.c (a small pool
 * of f32 statics reused across many widgets' rate/threshold fields). */
extern f32 lbl_8029DB9C;  /* highlight-move animation rate */
extern f32 lbl_8029DBA0;  /* "reset to origin" target x */
extern f32 lbl_8029DBA4;  /* "reset to origin" rate */
extern f32 lbl_8029DBA8;  /* "reset to origin" target (single-field arrays) */
extern f32 lbl_8029DBAC;  /* idle-flash target */
extern f32 lbl_8029DBB0;  /* idle timer reset value */
/* NOT confirmed to be a "timer reset value" (an earlier pass's guess) -
 * real disasm shows this loaded via `lfd` immediately before an
 * `xoris rX, rX, 0x8000` + `fsubs` sequence, the standard PPC unsigned-
 * int-to-double bias-constant trick; still unused in this file's own body
 * (0 real references vs retail's 29) - see this function's own top comment
 * "KNOWN OPEN GAP" section. */
extern const f64 lbl_8029DBB8;

/**
 * @note Address: 0x8005B898
 * @note Size: 0x249C
 * @note Match: 73.04% (fuzzy)
 *
 * The Picwick screen's (game state 4, see GAME_STATE_PICWICK in
 * include/game/GameState.h - the hub-world companion character
 * "Basket-kun"/"Picwick", a 3-tab FROGS/ITEMS/OPTIONS management menu)
 * real per-catch-up-frame state machine. Found via a fresh full-blob
 * candidate sweep (tools/m2c_sweep.py's find_candidates(), which lists
 * every STT_FUNC symbol living in dtk's auto_*.o passthrough objects -
 * i.e. every function with genuinely zero Object() claim) ranked by size
 * - the winner, 9372 bytes (~2340 instructions), the largest remaining
 * unclaimed function in the game at the time.
 *
 * NOT a fresh, unidentified function: game/sweep_data/sweep_data_8016A5F8.c's
 * own `jumptable_8016B37C` comment already named this address ("the same
 * large fn_8005B898/DrawPicwickScreenFrame-area 'Picwick' state functions") while
 * documenting a DIFFERENT table, and game/PicwickState_2.c's
 * `UpdatePicwickState` independently confirms the call chain: it
 * forwards to `UpdatePicwickScreenFrame(g_picwickState, arg)` (game/UpdatePicwickScreenFrame.c, now
 * decompiled - the real outer per-catch-up-frame pad-polling loop), which
 * in turn calls `fn_8005B898(ctx, ctx->pad0)` once per frame - this
 * function. `pad` is therefore always player 0's own cached PadSlot
 * (refreshed once per frame by the outer loop, matching
 * game/ShopMenuGrid.c's identical "player 0 uses the cached g_padStatus"
 * convention).
 *
 * Dispatches on `state`'s own mode byte (+0x7DF, set to 1 by
 * game/PicwickState.c's MaybeInitPicwickState) through the SAME real
 * 7-entry jump table (`jumptable_8016B37C`, already independently landed
 * in game/sweep_data/sweep_data_8016A5F8.c) that function's own comment
 * names: mode 0 is idle (jump target is literally this function's own
 * shared "do nothing, return" tail - confirmed via the jump table's own
 * `fn_8005B898 + 0x247C` entry landing exactly on that block), mode 1 is
 * the top-level tab bar (PAD_BUTTON_LEFT/RIGHT move a 0-2 tab highlight
 * cursor at +0x7DE, PAD_BUTTON_A commits it into the active tab byte at
 * +0x7DD, PAD_BUTTON_DOWN drills into whichever tab is committed: 0 =
 * FROGS -> mode 4, 1 = ITEMS -> mode 2 or 3, 2 = OPTIONS -> mode 6), modes
 * 2/3 are the ITEMS tab's browsing/pick-and-place sub-modes (a "pick an
 * item into a loadout" list-shift over `saveSlot`'s own +0x19/+0x1A/+0x1E
 * per-category counters - the SAME fields include/game/SaveSlotState.h's
 * own header comment already documents as "per-category Shop
 * item-collection counters"), modes 4/5 are the FROGS tab's equivalent
 * pick/browse sub-modes, and mode 6 is the OPTIONS tab - its own inner
 * switch on a 0-4 row cursor (+0x7E5) is independently confirmed via
 * game/OptionsMenu.c's `MaybeUpdateSoundOptionsMenu`, which edits the SAME
 * fields with the SAME row order (0 = stereo/mono via `ForwardOneArgToSetSoundModeByte`,
 * toggling `saveSlot+0x3E` bit 0; 1 = BGM volume 0-3 at `saveSlot+0xB6`
 * via MaybeSetBgmVolume; 2 = SE volume 0-3 at `saveSlot+0xB7` via
 * MaybeSetSeVolume; 3 = a 2nd on/off toggle at `saveSlot+0x3E` bit 2,
 * matching include/game/GameSettings.h's own "likely Vibration" note; 4 =
 * a 0-2 setting at `saveSlot+0xC8`, i.e. Controller Type) - this function
 * edits the live save-slot fields directly rather than going through
 * MaybeUpdateSoundOptionsMenu's own buffered `OptionsMenuState`, so it's a
 * separate, simpler settings editor embedded in Picwick's own OPTIONS tab
 * rather than a literal call into that other menu.
 *
 * Every mode shares the same PAD_BUTTON_B handling: play sound 0x188, set
 * mode 0 (idle), and request a transition back to whichever screen we
 * came from - GAME_STATE_SHOP if `lbl_8029C0C4` (set by
 * game/ShopMenuGrid.c when it sent us here) is non-zero, else
 * GAME_STATE_COURSE_SELECT. Every mode also gates ALL of its own input
 * handling behind `xHeld` (+0x7DC, recomputed fresh every mode from
 * `pad->held & PAD_BUTTON_X`) - the exact same "holding X suppresses menu
 * input" idiom game/OptionsMenu.c's own `menuState->xHeld` already
 * documents.
 *
 * The widget-highlight-move idiom seen throughout (`state+0xD0`/`+0xD4`
 * and `+0xE0`/`+0xE4`, always written together as a {newTargetX, rate}
 * pair) is the SAME `{current, target, rate, threshold}` 4-float
 * "approach-integrator" struct include/game/UpdateVsArenaSetupState.h's
 * own `VsArenaWidget` already establishes for a different screen (`current`
 * lives 4 bytes earlier, at +0xCC/+0xDC respectively, matching
 * MaybeInitPicwickState's own init pattern of writing +0xD0 and +0xCC to
 * the same value together, i.e. `current = target` for a no-animation
 * snap) - not modeled as a named struct here, kept as raw offsets to match
 * game/PicwickState.c's own established "opaque pointer, field layout not
 * fully confirmed" convention for this exact state block.
 *
 * NonMatching: real control flow, mode dispatch, and field offsets
 * cross-checked against direct disasm (build/GKREB2/asm/auto_01_8005B4A8_text.s
 * for the dispatch tail, and build/GKREB2/obj/game/PicwickMenuGrid.o's own
 * retail bytes/relocations directly for everything inside this function's
 * own range, via tools/elfutil.py raw_symbol_bytes+disasm). 1 real m2c bug
 * fixed throughout: every `MaybePlayUISound` call site was mis-decompiled
 * with 2-6 bogus extra arguments (m2c unifying this function's ~30 call
 * sites under one over-permissive inferred signature) - the REAL signature
 * (`void MaybePlayUISound(s32 soundId)`, already confirmed elsewhere, see
 * include/game/PlayUISound.h) takes exactly 1 argument; every other
 * "argument" m2c printed was a leftover/dead register value from
 * whichever earlier field read happened to still occupy that register,
 * not a real parameter (same dead-argument class as game/OptionsMenu.c's
 * own documented ForwardOneArgToSetSoundModeByte case). The 2 "reset N widgets to their
 * neutral position" blocks (17 slots AND 13 slots, both from `+0x5F0` - a
 * single shared scratch area reused by whichever tab is active, NOT two
 * separate `+0x5F0`/`+0x710` regions as an earlier pass guessed) are
 * written as clean `for` loops rather than m2c's raw unrolled-plus-
 * remainder shape, matching game/PicwickState.c's own documented
 * convention of letting MWCC reproduce -O4's real unroll shape from a
 * compile-time-bounded loop rather than hand-unrolling; confirmed via
 * retail's own compiled shape (16-unrolled-plus-1-tail-loop for the
 * 17-count, 12-plus-1 for the 13-count) and the reset guard's real
 * threshold (5, not the list's own trip count - a separate precondition).
 * The exact on-screen meaning of each tab's own list-scroll/pick sub-modes
 * (2-5) beyond "browses/reassigns a saveSlot-backed collection list" is
 * not independently confirmed from a screenshot this pass (unlike the
 * OPTIONS tab, which cross-checks cleanly against game/OptionsMenu.c) -
 * left with generic offset-based comments rather than guessed field names,
 * matching this project's own established tolerance for partially-
 * understood state blobs (see include/game/UpdateVsArenaSetupState.h's own
 * extensive `unkXX` usage).
 *
 * RESOLVED 2026-09-06 (3rd pass) - the "2 extra registers" whole-function
 * register-pressure gap 2 earlier passes had left as an unisolated "modes
 * 2-5, whole-mode granularity" open item was root-caused via systematic
 * bisection (stub every mode/handler down to nothing, reintroduce one at a
 * time, rebuild+check the prologue each step): it was NEVER modes 2/3/5 or
 * even most of mode 4 - it was exactly ONE block, mode 4's own
 * PAD_BUTTON_A handler's post-loop "commit the picked frog" block, which
 * cached `lastEntryX`/`lastEntryY` (both `lbl_8016A868 + 0x68`/`+0x6A`) in
 * named pointer locals reused both BEFORE and AFTER a `MaybePlayUISound`
 * call - forcing MWCC to keep both resident in 2 more callee-saved GPRs
 * across the call boundary (retail's real disasm confirms it does NOT do
 * this: it re-derives both addresses fresh, via 2 more cheap SDA-relative
 * `lis`/`addi` pairs, after the call instead of keeping them live across
 * it). Removing just those 2 cached pointers - inlining the same
 * `lbl_8016A868 + 0x68/0x6A + cursor*4` computation directly at each of
 * the 2 (pre-call, post-call) use sites instead - restored retail's exact
 * narrow `stw r28-r31` prologue with zero other changes, fixing every
 * mode's persistent-register numbering at once (a cascading win: this
 * single fix realigns register numbers throughout the ENTIRE function, not
 * just mode 4, since the wide-vs-narrow frame choice is a single whole-
 * function decision). One remaining, separate, minor side effect NOT yet
 * chased further: the stack frame is still 0x20 bytes larger than retail's
 * (`-0x60` vs `-0x40`) because of an unrelated `stfd f31`/`psq_st f31`
 * pair - see the `lbl_8029DB9C` paired-single-hoisting note earlier in
 * this comment, a pre-existing, independently-documented MWCC redundancy-
 * elimination artifact from this SAME constant being referenced ~36 times
 * across the function, not a new issue introduced by this fix.
 *
 * UPDATE 2026-09-06: 2 more real, fixed issues found this pass. (1) The 2
 * "shift list" loops (case 2 PAD_BUTTON_A, case 4 PAD_BUTTON_A) cached
 * `entry`/`rec` as pointers incremented once per iteration; real disasm
 * shows retail instead RECOMPUTES both addresses fresh from the loop
 * index every iteration (`lhz r6, 0x2(r5)` off a freshly-added base+index,
 * not an incrementing pointer) - rewriting both loops to declare `entry`/
 * `rec` INSIDE the loop body, computed from the index each time, closed a
 * chunk of the register-pressure gap (raw diff count dropped, though the
 * `stmw r26` prologue itself is not yet fully resolved). (2) `lbl_8029DB9C`
 * (the shared widget-animation "rate" constant) was independently re-
 * loaded via its own `lfs` at EVERY store site - real disasm shows retail
 * loads it ONCE per block and reuses the same FPR for every store in that
 * block (e.g. both the D4 and E4 highlight-cursor fields, or all 2-3
 * per-record fields inside a loop iteration); this was NOT the same
 * "13 vs 5 lbl_8029DBA0 gap" the previous pass's comment described -
 * re-counting via a clean rawdiff (not contaminated by objdiff's own
 * trailing relocation-summary section, which a naive grep can double-count
 * against) shows `lbl_8029DBA0`/`lbl_8029DBA4` were ALREADY 13-for-13 before
 * this pass; the STALE "13 vs 5" claim was corrected. The REAL, previously
 * uncounted gap was `lbl_8029DB9C` itself: retail references it 40 times,
 * this file's own compiled output referenced it 110 times (each site
 * reloading instead of caching) before this pass's fix - introducing a
 * local `f32 rate = lbl_8029DB9C;` once per block (reused for every store
 * in that block) at every one of the ~24 sites closed this gap and
 * dropped 58.29% -> 59.21% (2239 -> 2198 real word diffs) in this one
 * pass. Side effect worth watching: MWCC's own redundancy elimination now
 * additionally hoists ONE of these many identical-valued locals into a
 * persistent, callee-saved paired-single register (`f31`, with a new
 * `stfd`+`psq_st` prologue save retail does NOT have) - a real, if minor,
 * NEW divergence from this fix, not chased further since the net effect
 * is still a clear improvement.
 *
 * (3) The SAME redundant-reload issue additionally applied to the 2 bulk
 * "reset N widgets" for-loops (17-slot ITEMS reset, 13-slot FROGS reset):
 * `lbl_8029DBA8` and `lbl_8029DB9C` are LOOP-INVARIANT (same value every
 * iteration) but were declared INSIDE the loop body, so retail's own
 * unrolled-plus-tail shape loads them ONCE for the whole loop while ours
 * reloaded per-iteration (17+13 = 30 redundant loads). Hoisting both to
 * `f32 origin = lbl_8029DBA8; f32 rate = lbl_8029DB9C;` BEFORE the `for`
 * (not just before the loop body) let MWCC's own unroller reuse one
 * loaded register across every unrolled copy, matching retail exactly -
 * `lbl_8029DBA8` went from 38 references (should be 10) to an exact
 * 10-for-10 match, and dropped 59.21% -> 61.09% (2198 -> 2142 real word
 * diffs) in this one pass alone - the single largest gain of this
 * session. `lbl_8029DB9C` is now 36 vs retail's 40 (close, a few sites
 * likely still cache at the wrong granularity - not fully chased).
 *
 * Separately, a genuinely unexplained real reference (29x `lbl_8029DBB8`,
 * an f64 in .sdata2 holding the classic signed-int-to-double magic-bias
 * constant 0x4330000080000000, plus 7x a sibling `lbl_8029DBC0` holding
 * the unsigned variant 0x4330000000000000) appears throughout every mode
 * including OPTIONS - this file's own (f32)(M2C_FIELD(...u16...)) casts
 * DO already compile to the identical bias-trick instruction sequence
 * (`lis 0x4330`/`xoris ...,0x8000`/`stw`/`lfd`/`fsubs`), just referencing
 * an MWCC-internal ANONYMOUS pool constant (`@512`-style) instead of this
 * named symbol - confirmed NOT a manual union/bias helper in retail's
 * source (both sides emit the identical automatic-conversion shape), so
 * the named-vs-anonymous split is a compiler pool-symbol-naming difference
 * whose triggering condition (why retail's copy of this SAME implicit
 * conversion resolves to a real named .sdata2 symbol) is still not
 * identified - a future pass should try compiling a case with the
 * constant referenced as an explicit named `extern const f64` literal
 * elsewhere in the same translation unit to see if MWCC's literal-pool
 * folding picks it up, or check whether this is a `-pool`/cflags
 * difference per the compiler-config playbook rather than a C-source-
 * level fix at all.
 *
 * SESSION 2026-09-06 (3rd pass), continued - after root-causing the
 * register-pressure gap above (61.09% -> 61.41%) and fixing a real
 * inverted-condition branch-layout bug in case 3's PAD_BUTTON_A handler
 * (the "success" 0x178 call was nested inside an early-return-on-fail
 * guard clause instead of a positive `if`, which compiles retail's real
 * 0x178/0x17C call sites in the OPPOSITE order - confirmed via ordered
 * linear-disasm+relocation cross-check, not the aligned text diff; fixed,
 * 61.41% -> 61.89%), this pass found ONE dominant remaining structural bug
 * class, confirmed via a systematic read-count audit (a script counting
 * every `lbz`/`lhz`/`lwz` off `r28` at each `state+0x7Dx`/`+0x7Ex` offset
 * in both retail's and our own compiled object): **retail re-reads nearly
 * every one of this function's own per-mode cursor/index/counter fields
 * (+0x7DE list-highlight, +0x7E0/+0x7E1/+0x7E2/+0x7E3 per-tab cursors,
 * +0x7E5 OPTIONS row, +0x7E6/+0x7E7 per-tab item counts) FRESH from memory
 * at every point of use, rather than caching the value in a local after
 * the initial read** - the same "don't cache, re-derive fresh" pattern
 * this project has documented before for pointer fields, but recurring
 * here at a much larger scale (retail had 36 MORE reads of `+0x7E1` alone,
 * 31 more of `+0x7E3`, spread across nearly every mode's own LEFT/RIGHT/
 * UP/DOWN navigation handler and the mode-1 tab-bar DOWN dispatch). Fixing
 * this - removing the cached `idx`/`count`/`cursor`/`row` local from each
 * handler and replacing every subsequent use (especially after a writeback
 * to the SAME field) with a fresh `M2C_FIELD(state, u8*, offset)` read -
 * closed the object's own real size gap from ~740 bytes short of retail's
 * true 9372 bytes down to 4 bytes short, and raised this function's fuzzy
 * match from 61.89% to 73.04% (raw word-diff count 2142 -> 2293... in an
 * absolute sense the count didn't drop much, since realigning register
 * numbers/instruction positions shifts WHICH words differ as much as it
 * reduces how many do - the object SIZE gap closing from ~740 to 4 bytes
 * is the more reliable signal of real progress here, not the raw diff
 * count alone). The single most extreme instance: case 3's ITEMS "pick an
 * item into a loadout" success block independently re-read `state+0x7E6`
 * (or recomputed `saveSlot+idx`) fresh for EVERY ONE of its ~8 field
 * stores plus the stock-decrement, never caching the `rec`/`item` pointer
 * at all - the exact mirror-image block in case 5 (FROGS tab, `+0x7E7`)
 * looks identical by inspection but did NOT respond the same way to the
 * identical rewrite (it closed the read-count gap but *grew* the object
 * past retail's real size and made the raw diff count measurably WORSE,
 * confirmed via `rawdiff` before/after - reverted, left in its prior,
 * partially-cached form) - a reminder that "looks like the same shape" is
 * not sufficient without re-verifying via `rawdiff`/object size after
 * every single instance, not just the first one that works.
 *
 * Also fixed along the way: `MaybeSetBgmVolume`/`MaybeSetSeVolume`'s own
 * call argument, and the post-decrement/increment mute-flag recheck, were
 * both being fed the cached `volume` local instead of a fresh
 * `state+0xB6`/`+0xB7` re-read (same fresh-read pattern, applied to the
 * OPTIONS tab).
 *
 * KNOWN REMAINING GAP, not yet root-caused: `saveSlot` and `inputBits`
 * still occupy `r30`/`r31` instead of retail's real `r29`/`r30` (`state`
 * itself IS correctly `r28`, confirmed byte-exact) - a pure register-
 * NUMBERING shift, not the earlier register-COUNT/frame-width bug (both
 * sides still use exactly 4 callee-saved GPRs, r28-r31). Bisection
 * (stubbing each mode 2-5 individually, then all of them at once down to
 * just mode 1 + mode 6) did NOT isolate a single culprit block the way
 * the earlier register-COUNT bug did - every configuration tried still
 * showed the same misalignment, including one where stubbing MORE code
 * made `state` itself regress too, suggesting a more diffuse, function-
 * wide register-allocation interaction rather than one fixable block. Left
 * for a future pass - try the permuter (this file is single-function and
 * has no raw `asm{}`, so it's a valid target, just a large/slow one given
 * the function's size), or a fresh declaration-order sweep of the top-
 * level locals against real ground truth. A second, smaller, pre-existing
 * side effect also remains: the stack frame is still 0x20 bytes wider than
 * retail's (`-0x60` vs `-0x40`) from the `lbl_8029DB9C` paired-single f31
 * hoist noted earlier in this comment.
 */
void MaybeUpdatePicwickMenuGrid(void *state, PadSlot *pad) {
    u32 held;
    s32 inputBits;
    void *saveSlot;
    s32 x, y;
    u8 mode;

    saveSlot = g_currentSaveSlot;
    inputBits = pad->trg;
    held = pad->held;

    if ((s8) pad->prevStickX < -0x1E) {
        if (M2C_FIELD(state, s32 *, 0x14) == 0) {
            inputBits |= PAD_BUTTON_LEFT;
        }
        M2C_FIELD(state, s32 *, 0x14) = (s8) pad->prevStickX + M2C_FIELD(state, s32 *, 0x14) + 0x1E;
    } else if ((s8) pad->prevStickX > 0x1E) {
        if (M2C_FIELD(state, s32 *, 0x14) == 0) {
            inputBits |= PAD_BUTTON_RIGHT;
        }
        M2C_FIELD(state, s32 *, 0x14) = ((s8) pad->prevStickX + M2C_FIELD(state, s32 *, 0x14)) - 0x1E;
    } else {
        M2C_FIELD(state, s32 *, 0x14) = 0;
    }

    if ((s8) pad->prevStickY < -0x1E) {
        if (M2C_FIELD(state, s32 *, 0x18) == 0) {
            inputBits |= PAD_BUTTON_DOWN;
        }
        M2C_FIELD(state, s32 *, 0x18) = (s8) pad->prevStickY + M2C_FIELD(state, s32 *, 0x18) + 0x1E;
    } else if ((s8) pad->prevStickY > 0x1E) {
        if (M2C_FIELD(state, s32 *, 0x18) == 0) {
            inputBits |= PAD_BUTTON_UP;
        }
        M2C_FIELD(state, s32 *, 0x18) = ((s8) pad->prevStickY + M2C_FIELD(state, s32 *, 0x18)) - 0x1E;
    } else {
        M2C_FIELD(state, s32 *, 0x18) = 0;
    }

    x = M2C_FIELD(state, s32 *, 0x14);
    if (x < -0x1F4) {
        inputBits |= PAD_BUTTON_LEFT;
        M2C_FIELD(state, s32 *, 0x14) = x + 0xC8;
    } else if (x > 0x1F4) {
        inputBits |= PAD_BUTTON_RIGHT;
        M2C_FIELD(state, s32 *, 0x14) = x - 0xC8;
    }
    y = M2C_FIELD(state, s32 *, 0x18);
    if (y < -0x1F4) {
        inputBits |= PAD_BUTTON_DOWN;
        M2C_FIELD(state, s32 *, 0x18) = y + 0xC8;
    } else if (y > 0x1F4) {
        inputBits |= PAD_BUTTON_UP;
        M2C_FIELD(state, s32 *, 0x18) = y - 0xC8;
    }

    mode = M2C_FIELD(state, u8 *, 0x7DF);
    switch (mode) {
    case 0: /* idle - PAD_BUTTON_B (below) is what leaves this state */
        break;

    case 1: /* tab bar: LEFT/RIGHT highlight a tab, A commits it, DOWN enters it */
        M2C_FIELD(state, u8 *, 0x7DC) = (u8) ((held >> 0xA) & 1);
        if (M2C_FIELD(state, u8 *, 0x7DC) == 0) {
            if (inputBits & PAD_BUTTON_B) {
                MaybePlayUISound(0x188);
                M2C_FIELD(state, u8 *, 0x7DF) = 0;
                if (lbl_8029C0C4 != 0) {
                    g_nextGameStateIndex = GAME_STATE_SHOP;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                } else {
                    g_nextGameStateIndex = GAME_STATE_COURSE_SELECT;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                }
                return;
            }
            if (inputBits & PAD_BUTTON_A) {
                M2C_FIELD(state, u8 *, 0x7DD) = M2C_FIELD(state, u8 *, 0x7DE);
                MaybePlayUISound(0x178);
                return;
            }
            if (inputBits & PAD_BUTTON_DOWN) {
                u8 tab = M2C_FIELD(state, u8 *, 0x7DD);
                switch (tab) {
                case 0: { /* FROGS */
                    f32 rate = lbl_8029DB9C;
                    f32 resetX = lbl_8029DBA0;
                    f32 resetY = lbl_8029DBA4;
                    M2C_FIELD(state, u8 *, 0x7E2) = (u8) (M2C_FIELD(state, u8 *, 0x7E7) - 1);
                    M2C_FIELD(state, u8 *, 0x7DF) = 4;
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E2) * 4 + 0x68) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E2) * 4 + 0x6A) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x710) = resetX;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x714) = resetY;
                    break;
                }
                case 1: /* ITEMS */
                    if (M2C_FIELD(state, u8 *, 0x7E6) != 0) {
                        f32 rate = lbl_8029DB9C;
                        M2C_FIELD(state, u8 *, 0x7E0) = (u8) (M2C_FIELD(state, u8 *, 0x7E6) - 1);
                        M2C_FIELD(state, u8 *, 0x7DF) = 2;
                        M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E0) * 4 + 0x48) + 0x1A);
                        M2C_FIELD(state, f32 *, 0xD4) = rate;
                        M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E0) * 4 + 0x4A) + 0x10);
                        M2C_FIELD(state, f32 *, 0xE4) = rate;
                    } else {
                        f32 rate = lbl_8029DB9C;
                        M2C_FIELD(state, u8 *, 0x7DF) = 3;
                        M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E1) * 4) + 0x1A);
                        M2C_FIELD(state, f32 *, 0xD4) = rate;
                        M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E1) * 4 + 2) + 0x10);
                        M2C_FIELD(state, f32 *, 0xE4) = rate;
                        M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F0) = lbl_8029DBA0;
                        M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F4) = lbl_8029DBA4;
                    }
                    break;
                case 2: /* OPTIONS */
                    M2C_FIELD(state, u8 *, 0x7DF) = 6;
                    break;
                }
                MaybePlayUISound(0x184);
                return;
            }
            /* state->0x7DE is NOT cached across these reads - real disasm
             * shows retail re-reads it fresh (a plain `lbz`) at every use
             * after the decrement/increment writeback, rather than reusing
             * the already-computed new index value from a register (the
             * same "retail re-reads a field fresh instead of caching it"
             * pattern already confirmed repeatedly elsewhere in this file -
             * here pushed one level further: not just a pointer, the plain
             * scalar index itself is never kept in a local across 2+ uses). */
            if (inputBits & PAD_BUTTON_LEFT) {
                if (M2C_FIELD(state, u8 *, 0x7DE) != 0) {
                    f32 rate = lbl_8029DB9C;
                    M2C_FIELD(state, u8 *, 0x7DE) = (u8) (M2C_FIELD(state, u8 *, 0x7DE) - 1);
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7DE) * 4 + 0x5C) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7DE) * 4 + 0x5E) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                    MaybePlayUISound(0x177);
                } else {
                    MaybePlayUISound(0x17C);
                }
            }
            if (inputBits & PAD_BUTTON_RIGHT) {
                if (M2C_FIELD(state, u8 *, 0x7DE) < 2) {
                    f32 rate = lbl_8029DB9C;
                    M2C_FIELD(state, u8 *, 0x7DE) = (u8) (M2C_FIELD(state, u8 *, 0x7DE) + 1);
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7DE) * 4 + 0x5C) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7DE) * 4 + 0x5E) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                    MaybePlayUISound(0x177);
                    return;
                }
                MaybePlayUISound(0x17C);
                return;
            }
        }
        break;

    case 2: /* ITEMS: pick an item from the STOCKED-style list into a loadout */
        M2C_FIELD(state, u8 *, 0x7DC) = (u8) ((held >> 0xA) & 1);
        if (M2C_FIELD(state, u8 *, 0x7DC) == 0) {
            if (inputBits & PAD_BUTTON_B) {
                MaybePlayUISound(0x188);
                M2C_FIELD(state, u8 *, 0x7DF) = 0;
                if (lbl_8029C0C4 != 0) {
                    g_nextGameStateIndex = GAME_STATE_SHOP;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                } else {
                    g_nextGameStateIndex = GAME_STATE_COURSE_SELECT;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                }
                return;
            }
            if (inputBits & PAD_BUTTON_UP) {
                u8 idx = 1;
                f32 rate = lbl_8029DB9C;
                M2C_FIELD(state, u8 *, 0x7DF) = 1;
                M2C_FIELD(state, u8 *, 0x7DE) = idx;
                M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, idx * 4 + 0x5C) + 0x1A);
                M2C_FIELD(state, f32 *, 0xD4) = rate;
                M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, idx * 4 + 0x5E) + 0x10);
                M2C_FIELD(state, f32 *, 0xE4) = rate;
                MaybePlayUISound(0x184);
                return;
            }
            if (inputBits & PAD_BUTTON_DOWN) {
                u8 idx = M2C_FIELD(state, u8 *, 0x7E1);
                f32 rate = lbl_8029DB9C;
                M2C_FIELD(state, u8 *, 0x7DF) = 3;
                M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, idx * 4) + 0x1A);
                M2C_FIELD(state, f32 *, 0xD4) = rate;
                M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, idx * 4 + 2) + 0x10);
                M2C_FIELD(state, f32 *, 0xE4) = rate;
                M2C_FIELD((u8 *) state + idx * 0x10, f32 *, 0x5F0) = lbl_8029DBA0;
                M2C_FIELD((u8 *) state + idx * 0x10, f32 *, 0x5F4) = lbl_8029DBA4;
                MaybePlayUISound(0x184);
                return;
            }
            if (inputBits & PAD_BUTTON_A) {
                /* Shift saveSlot's own per-item "recently picked" list up by
                 * 1 (freeing the slot at the current cursor), then place the
                 * picked item's own {x, y} table position into either the
                 * "active" record (+0x230/+0x4A0) if it still has stock
                 * left (saveSlot+idx+0x1E != 0) or the "depleted" record
                 * (+0x110/+0x380) otherwise, bump its own stock counter
                 * (capped at 0x63), and re-target the highlight widget to
                 * either the new list end (no items left) or the current
                 * cursor's own new item. */
                u8 count = (u8) (M2C_FIELD(state, u8 *, 0x7E6) - 1);
                u8 cursor = M2C_FIELD(state, u8 *, 0x7E0);
                u8 pickedIdx = (u8) (M2C_FIELD((u8 *) saveSlot + cursor, u8 *, 0x19) - 1);
                u8 *pickedRecord;
                u8 stock;

                M2C_FIELD(state, u8 *, 0x7E6) = count;
                while (cursor < count) {
                    u8 *item = (u8 *) saveSlot + cursor;
                    u8 *entry = (u8 *) lbl_8016A868 + cursor * 4;
                    u8 *rec = (u8 *) state + cursor * 0x10;
                    u8 next = M2C_FIELD(item, u8 *, 0x1A);
                    f32 rate = lbl_8029DB9C;
                    cursor += 1;
                    M2C_FIELD(item, u8 *, 0x19) = next;
                    M2C_FIELD(rec, f32 *, 0x230) = (f32) M2C_FIELD(entry, u16 *, 0x4C);
                    M2C_FIELD(rec, f32 *, 0x22C) = (f32) M2C_FIELD(entry, u16 *, 0x4C);
                    M2C_FIELD(rec, f32 *, 0x4A0) = (f32) M2C_FIELD(entry, u16 *, 0x4E);
                    M2C_FIELD(rec, f32 *, 0x49C) = (f32) M2C_FIELD(entry, u16 *, 0x4E);
                    M2C_FIELD(rec, f32 *, 0x230) = (f32) M2C_FIELD(entry, u16 *, 0x48);
                    M2C_FIELD(rec, f32 *, 0x234) = rate;
                    M2C_FIELD(rec, f32 *, 0x4A0) = (f32) M2C_FIELD(entry, u16 *, 0x4A);
                    M2C_FIELD(rec, f32 *, 0x4A4) = rate;
                }

                pickedRecord = (u8 *) saveSlot + pickedIdx;
                if (M2C_FIELD(pickedRecord, u8 *, 0x1E) != 0) {
                    u8 *itemEntry = (u8 *) lbl_8016A868 + cursor * 4;
                    u8 *dst = (u8 *) state + cursor * 0x10;
                    f32 rate = lbl_8029DB9C;
                    M2C_FIELD((u8 *) state + cursor, s8 *, 0x7E8) = (s8) (pickedIdx + 1);
                    M2C_FIELD(dst, f32 *, 0x230) = (f32) M2C_FIELD(itemEntry, u16 *, 0x48);
                    M2C_FIELD(dst, f32 *, 0x22C) = (f32) M2C_FIELD(itemEntry, u16 *, 0x48);
                    M2C_FIELD(dst, f32 *, 0x4A0) = (f32) M2C_FIELD(itemEntry, u16 *, 0x4A);
                    M2C_FIELD(dst, f32 *, 0x49C) = (f32) M2C_FIELD(itemEntry, u16 *, 0x4A);
                    M2C_FIELD(dst, f32 *, 0x230) = (f32) M2C_FIELD(lbl_8016A868, u16 *, pickedIdx * 4);
                    M2C_FIELD(dst, f32 *, 0x234) = rate;
                    M2C_FIELD(dst, f32 *, 0x4A0) = (f32) M2C_FIELD(lbl_8016A868, u16 *, pickedIdx * 4 + 2);
                    M2C_FIELD(dst, f32 *, 0x4A4) = rate;
                } else {
                    u8 *itemEntry = (u8 *) lbl_8016A868 + cursor * 4;
                    u8 *dst = (u8 *) state + pickedIdx * 0x10;
                    f32 rate = lbl_8029DB9C;
                    M2C_FIELD((u8 *) state + cursor, s8 *, 0x7E8) = 0;
                    M2C_FIELD(dst, f32 *, 0x110) = (f32) M2C_FIELD(itemEntry, u16 *, 0x48);
                    M2C_FIELD(dst, f32 *, 0x10C) = (f32) M2C_FIELD(itemEntry, u16 *, 0x48);
                    M2C_FIELD(dst, f32 *, 0x380) = (f32) M2C_FIELD(itemEntry, u16 *, 0x4A);
                    M2C_FIELD(dst, f32 *, 0x37C) = (f32) M2C_FIELD(itemEntry, u16 *, 0x4A);
                    M2C_FIELD(dst, f32 *, 0x110) = (f32) M2C_FIELD(lbl_8016A868, u16 *, pickedIdx * 4);
                    M2C_FIELD(dst, f32 *, 0x114) = rate;
                    M2C_FIELD(dst, f32 *, 0x380) = (f32) M2C_FIELD(lbl_8016A868, u16 *, pickedIdx * 4 + 2);
                    M2C_FIELD(dst, f32 *, 0x384) = rate;
                }

                M2C_FIELD((u8 *) saveSlot + M2C_FIELD(state, u8 *, 0x7E6), s8 *, 0x19) = 0;
                stock = M2C_FIELD(pickedRecord, u8 *, 0x1E);
                if (stock < 0x63) {
                    M2C_FIELD(pickedRecord, u8 *, 0x1E) = (u8) (stock + 1);
                }

                if (M2C_FIELD(state, u8 *, 0x7E6) == 0) {
                    f32 rate = lbl_8029DB9C;
                    M2C_FIELD(state, u8 *, 0x7DF) = 3;
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E1) * 4) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E1) * 4 + 2) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F0) = lbl_8029DBA0;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F4) = lbl_8029DBA4;
                    MaybePlayUISound(0x184);
                } else if (M2C_FIELD(state, u8 *, 0x7E0) >= M2C_FIELD(state, u8 *, 0x7E6)) {
                    f32 rate = lbl_8029DB9C;
                    M2C_FIELD(state, u8 *, 0x7E0) = (u8) (M2C_FIELD(state, u8 *, 0x7E0) - 1);
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E0) * 4 + 0x48) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E0) * 4 + 0x4A) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                }
                MaybePlayUISound(0x178);
                return;
            }
            if (inputBits & PAD_BUTTON_LEFT) {
                if (M2C_FIELD(state, u8 *, 0x7E0) != 0) {
                    f32 rate = lbl_8029DB9C;
                    M2C_FIELD(state, u8 *, 0x7E0) = (u8) (M2C_FIELD(state, u8 *, 0x7E0) - 1);
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E0) * 4 + 0x48) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E0) * 4 + 0x4A) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                    MaybePlayUISound(0x184);
                } else {
                    MaybePlayUISound(0x17C);
                }
            }
            if (inputBits & PAD_BUTTON_RIGHT) {
                if ((s32) M2C_FIELD(state, u8 *, 0x7E0) < (s32) (M2C_FIELD(state, u8 *, 0x7E6) - 1)) {
                    f32 rate = lbl_8029DB9C;
                    M2C_FIELD(state, u8 *, 0x7E0) = (u8) (M2C_FIELD(state, u8 *, 0x7E0) + 1);
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E0) * 4 + 0x48) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E0) * 4 + 0x4A) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                    MaybePlayUISound(0x184);
                    return;
                }
                MaybePlayUISound(0x17C);
                return;
            }
        }
        break;

    case 3: /* ITEMS: browse the empty/default list state */
        M2C_FIELD(state, u8 *, 0x7DC) = (u8) ((held >> 0xA) & 1);
        if (M2C_FIELD(state, u8 *, 0x7DC) == 0) {
            if (inputBits & PAD_BUTTON_B) {
                MaybePlayUISound(0x188);
                M2C_FIELD(state, u8 *, 0x7DF) = 0;
                if (lbl_8029C0C4 != 0) {
                    g_nextGameStateIndex = GAME_STATE_SHOP;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                } else {
                    g_nextGameStateIndex = GAME_STATE_COURSE_SELECT;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                }
                return;
            }
            if ((inputBits & PAD_BUTTON_UP) && M2C_FIELD(state, u8 *, 0x7E1) < 5) {
                /* Reset all 17 ITEMS-list widgets to their neutral origin,
                 * matching game/PicwickState.c's own "reset a run of
                 * VsArenaWidget-style records" idiom. Confirmed via real
                 * disasm (build/GKREB2/obj/game/PicwickMenuGrid.o): the
                 * guard threshold is 5 (not 0x11 - that was a stale guess),
                 * and the 17 records live at state+0x5F0 directly (NOT
                 * +0x100 - that extra base offset was a real bug), 0x10
                 * bytes apart, compiled as 16 unrolled stores plus a real
                 * 1-iteration tail loop for the 17th (index 16). */
                u32 i;
                f32 origin = lbl_8029DBA8;
                f32 rate = lbl_8029DB9C;
                for (i = 0; i < 17; i++) {
                    u8 *rec = (u8 *) state + i * 0x10;
                    M2C_FIELD(rec, f32 *, 0x5F0) = origin;
                    M2C_FIELD(rec, f32 *, 0x5F4) = rate;
                }
                {
                    f32 rate = lbl_8029DB9C;
                    if (M2C_FIELD(state, u8 *, 0x7E6) != 0) {
                        M2C_FIELD(state, u8 *, 0x7E0) = (u8) (M2C_FIELD(state, u8 *, 0x7E6) - 1);
                        M2C_FIELD(state, u8 *, 0x7DF) = 2;
                        M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E0) * 4 + 0x48) + 0x1A);
                        M2C_FIELD(state, f32 *, 0xD4) = rate;
                        M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E0) * 4 + 0x4A) + 0x10);
                        M2C_FIELD(state, f32 *, 0xE4) = rate;
                    } else {
                        M2C_FIELD(state, u8 *, 0x7DF) = 1;
                        M2C_FIELD(state, u8 *, 0x7DE) = 1;
                        M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, 1 * 4 + 0x5C) + 0x1A);
                        M2C_FIELD(state, f32 *, 0xD4) = rate;
                        M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, 1 * 4 + 0x5E) + 0x10);
                        M2C_FIELD(state, f32 *, 0xE4) = rate;
                    }
                }
                MaybePlayUISound(0x184);
                return;
            }
            if (inputBits & PAD_BUTTON_A) {
                /* Retail duplicates the "can't pick this item" fail sound
                 * across 2 SEPARATE call sites - one for idx>0x10, one
                 * shared by the count>=5/no-stock guard below - rather than
                 * merging them into one shared trailing call the way a
                 * natural nested-if would. Confirmed via real disasm
                 * (a `bl MaybePlayUISound` this file's compiled output was
                 * missing outright, not just a register/branch-shape
                 * residual). Matching that exact duplication here.
                 *
                 * The 2nd guard is a POSITIVE-sense nested if (success block
                 * inside `if (count<5 && hasStock)`), not an early-return on
                 * the failure condition - confirmed via a real ordered-call
                 * cross-check (build/GKREB2/obj's own linear disasm): the
                 * compiled `0x178`/`0x17C` MaybePlayUISound call SITES are
                 * laid out in the OPPOSITE order from a naive early-return
                 * guard clause (retail emits the SUCCESS block's own 0x178
                 * call BEFORE the 2nd guard's 0x17C fail call in the
                 * compiled instruction stream), which only happens when the
                 * source nests the success path inside a positive `if`
                 * rather than returning early on the negated condition. */
                u8 idx = M2C_FIELD(state, u8 *, 0x7E1);
                u8 count;
                if (idx > 0x10) {
                    MaybePlayUISound(0x17C);
                    return;
                }
                count = M2C_FIELD(state, u8 *, 0x7E6);
                if (count < 5 && M2C_FIELD((u8 *) saveSlot + idx, u8 *, 0x1E) != 0) {
                    /* Neither `count`/`state+0x7E6` NOR `item`/`saveSlot+idx`
                     * is cached in a pointer local across this block - real
                     * disasm shows EVERY ONE of the ~8 field stores below
                     * (plus the item->0x1E decrement) independently re-reads
                     * state->0x7E6 (or recomputes saveSlot+idx) fresh via
                     * its own `lbz`, rather than reusing one already-
                     * computed `rec`/`item` pointer - the same "retail
                     * re-reads instead of caching" pattern this whole file
                     * has confirmed repeatedly, here at its most extreme
                     * (every single field access, not just a handful). */
                    u16 x = (u16) M2C_FIELD(lbl_8016A868, u16 *, idx * 4);
                    u16 y = M2C_FIELD(lbl_8016A868, u16 *, idx * 4 + 2);
                    f32 rate = lbl_8029DB9C;
                    M2C_FIELD((u8 *) saveSlot + M2C_FIELD(state, u8 *, 0x7E6), s8 *, 0x19) = (s8) (idx + 1);
                    M2C_FIELD((u8 *) saveSlot + idx, u8 *, 0x1E) = (u8) (M2C_FIELD((u8 *) saveSlot + idx, u8 *, 0x1E) - 1);
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E6) * 0x10, f32 *, 0x230) = (f32) x;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E6) * 0x10, f32 *, 0x22C) = (f32) x;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E6) * 0x10, f32 *, 0x4A0) = (f32) y;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E6) * 0x10, f32 *, 0x49C) = (f32) y;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E6) * 0x10, f32 *, 0x230) = (f32) M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E6) * 4);
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E6) * 0x10, f32 *, 0x234) = rate;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E6) * 0x10, f32 *, 0x4A0) = (f32) M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E6) * 4 + 2);
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E6) * 0x10, f32 *, 0x4A4) = rate;
                    M2C_FIELD(state, u8 *, 0x7E6) = (u8) (M2C_FIELD(state, u8 *, 0x7E6) + 1);
                    MaybePlayUISound(0x178);
                    return;
                }
                MaybePlayUISound(0x17C);
                return;
            }
            /* A 2nd, distinct PAD_BUTTON_UP handler (confirmed via m2c
             * re-decompile against a synthetic jumptable_8016B37C stand-in,
             * since that data is now claimed elsewhere as real C and no
             * longer available as a raw auto-blob for m2c's usual cross-
             * object jtbl lookup) - completely missing from this file
             * before. UP is tested a SECOND time (independent of the
             * bulk-reset block above, which only fires when idx<5): with
             * idx>4, it "scroll up by one page of 5" (idx-5), snapping to
             * 0xE specifically when idx was already at the max (0x11) -
             * NOT idx-5=0xC, a genuine special-cased wrap value, not a
             * plain modular subtraction. Every one of these page-scroll
             * moves also resets the widget being navigated AWAY FROM back
             * to lbl_8029DBA8/lbl_8029DB9C (the same "neutral origin" pair
             * the bulk reset above uses) before setting the new position's
             * own widget to lbl_8029DBA0/lbl_8029DBA4 (a distinct "reset to
             * origin, about to animate in" pair) - this is the real source
             * of the previously-documented "13 total lbl_8029DBA0
             * references vs 5 modeled" gap, split across this handler,
             * PAD_BUTTON_DOWN below (also previously entirely missing),
             * and case 5's mirror-image FROGS list. */
            if (inputBits & PAD_BUTTON_UP) {
                if (M2C_FIELD(state, u8 *, 0x7E1) > 4) {
                    f32 rate = lbl_8029DB9C;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F0) = lbl_8029DBA8;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F4) = rate;
                    M2C_FIELD(state, u8 *, 0x7E1) = (M2C_FIELD(state, u8 *, 0x7E1) < 0x11) ? (u8) (M2C_FIELD(state, u8 *, 0x7E1) - 5) : 0xE;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F0) = lbl_8029DBA0;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F4) = lbl_8029DBA4;
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E1) * 4) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E1) * 4 + 2) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                    MaybePlayUISound(0x184);
                } else {
                    MaybePlayUISound(0x17C);
                }
            }
            /* PAD_BUTTON_DOWN: mirror image of the UP page-scroll above
             * (idx+5), with the same kind of special-cased snap values near
             * the top of the range (0xC->0x10, >0xC->0x11) rather than a
             * plain +5 throughout - also entirely missing before. */
            if (inputBits & PAD_BUTTON_DOWN) {
                if (M2C_FIELD(state, u8 *, 0x7E1) < 0xF) {
                    f32 rate = lbl_8029DB9C;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F0) = lbl_8029DBA8;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F4) = rate;
                    if (M2C_FIELD(state, u8 *, 0x7E1) < 0xC) {
                        M2C_FIELD(state, u8 *, 0x7E1) = (u8) (M2C_FIELD(state, u8 *, 0x7E1) + 5);
                    } else if (M2C_FIELD(state, u8 *, 0x7E1) == 0xC) {
                        M2C_FIELD(state, u8 *, 0x7E1) = 0x10;
                    } else {
                        M2C_FIELD(state, u8 *, 0x7E1) = 0x11;
                    }
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F0) = lbl_8029DBA0;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F4) = lbl_8029DBA4;
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E1) * 4) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E1) * 4 + 2) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                    MaybePlayUISound(0x184);
                } else {
                    MaybePlayUISound(0x17C);
                }
            }
            if (inputBits & PAD_BUTTON_LEFT) {
                if (M2C_FIELD(state, u8 *, 0x7E1) != 0) {
                    /* Reset the widget being navigated AWAY FROM back to
                     * lbl_8029DBA8/lbl_8029DB9C before moving - see the
                     * PAD_BUTTON_UP handler above for the fuller writeup;
                     * this single-step LEFT/RIGHT case was ALSO missing
                     * this reset before (previously only updated the D0-E4
                     * highlight cursor, never the per-item widget). */
                    f32 rate = lbl_8029DB9C;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F0) = lbl_8029DBA8;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F4) = rate;
                    M2C_FIELD(state, u8 *, 0x7E1) = (u8) (M2C_FIELD(state, u8 *, 0x7E1) - 1);
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F0) = lbl_8029DBA0;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F4) = lbl_8029DBA4;
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E1) * 4) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E1) * 4 + 2) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                    MaybePlayUISound(0x184);
                } else {
                    MaybePlayUISound(0x17C);
                }
            }
            if (inputBits & PAD_BUTTON_RIGHT) {
                if (M2C_FIELD(state, u8 *, 0x7E1) < 0x11) {
                    f32 rate = lbl_8029DB9C;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F0) = lbl_8029DBA8;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F4) = rate;
                    M2C_FIELD(state, u8 *, 0x7E1) = (u8) (M2C_FIELD(state, u8 *, 0x7E1) + 1);
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F0) = lbl_8029DBA0;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F4) = lbl_8029DBA4;
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E1) * 4) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E1) * 4 + 2) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                    MaybePlayUISound(0x184);
                    return;
                }
                MaybePlayUISound(0x17C);
                return;
            }
        }
        break;

    case 4: /* FROGS: browse/pick sub-mode */
        M2C_FIELD(state, u8 *, 0x7DC) = (u8) ((held >> 0xA) & 1);
        if (M2C_FIELD(state, u8 *, 0x7DC) == 0) {
            if (inputBits & PAD_BUTTON_B) {
                MaybePlayUISound(0x188);
                M2C_FIELD(state, u8 *, 0x7DF) = 0;
                if (lbl_8029C0C4 != 0) {
                    g_nextGameStateIndex = GAME_STATE_SHOP;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                } else {
                    g_nextGameStateIndex = GAME_STATE_COURSE_SELECT;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                }
                return;
            }
            if (inputBits & PAD_BUTTON_A) {
                if (M2C_FIELD(state, u8 *, 0x7E7) > 1) {
                    u8 anchor = M2C_FIELD(state, u8 *, 0x7E2);
                    u8 last = (u8) (M2C_FIELD((u8 *) saveSlot + anchor, u8 *, 6) - 1);
                    u8 count;

                    M2C_FIELD((u8 *) saveSlot + last, s8 *, 9) = 3;
                    M2C_FIELD(state, u8 *, 0x7E7) = (u8) (M2C_FIELD(state, u8 *, 0x7E7) - 1);
                    count = M2C_FIELD(state, u8 *, 0x7E7);

                    while (anchor < count) {
                        u8 *item = (u8 *) saveSlot + anchor;
                        u8 *entry = (u8 *) lbl_8016A868 + anchor * 4;
                        u8 *rec = (u8 *) state + anchor * 0x10;
                        u8 next = M2C_FIELD(item, u8 *, 7);
                        f32 rate = lbl_8029DB9C;
                        anchor += 1;
                        M2C_FIELD(item, u8 *, 6) = next;
                        M2C_FIELD(rec, f32 *, 0x350) = (f32) M2C_FIELD(entry, u16 *, 0x6C);
                        M2C_FIELD(rec, f32 *, 0x34C) = (f32) M2C_FIELD(entry, u16 *, 0x6C);
                        M2C_FIELD(rec, f32 *, 0x5C0) = (f32) M2C_FIELD(entry, u16 *, 0x6E);
                        M2C_FIELD(rec, f32 *, 0x5BC) = (f32) M2C_FIELD(entry, u16 *, 0x6E);
                        M2C_FIELD(rec, f32 *, 0x350) = (f32) M2C_FIELD(entry, u16 *, 0x68);
                        M2C_FIELD(rec, f32 *, 0x354) = rate;
                        M2C_FIELD(rec, f32 *, 0x5C0) = (f32) M2C_FIELD(entry, u16 *, 0x6A);
                        M2C_FIELD(rec, f32 *, 0x5C4) = rate;
                    }

                    {
                        /* lastEntryX/lastEntryY (lbl_8016A868+0x68/+0x6A) are
                         * NOT cached across the MaybePlayUISound(0x178) call
                         * below - real disasm confirms retail re-derives both
                         * addresses fresh after the call (a cheap SDA-
                         * relative lis/addi each) rather than keeping them
                         * resident in 2 more callee-saved registers across a
                         * function call boundary. Caching them was the real
                         * root cause of this function's whole-function
                         * "2 extra registers" register-pressure gap (this
                         * mode's own PAD_BUTTON_A handler is the ONLY one of
                         * modes 2-5 that actually needs it - confirmed by
                         * bisection: stubbing every other mode/handler still
                         * reproduced the wide stmw r26 prologue as long as
                         * this exact block was present, and removing only
                         * this block's 2 cached pointers - keeping
                         * everything else identical - restored retail's
                         * narrow stw r28-r31 prologue outright). */
                        u8 cursor = M2C_FIELD(state, u8 *, 0x7E2);
                        u8 *dst = (u8 *) state + last * 0x10;
                        u8 *entry2 = (u8 *) lbl_8016A868 + last * 4;
                        f32 rate = lbl_8029DB9C;

                        M2C_FIELD(dst, f32 *, 0x280) = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x68 + cursor * 4);
                        M2C_FIELD(dst, f32 *, 0x27C) = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x68 + cursor * 4);
                        M2C_FIELD(dst, f32 *, 0x4F0) = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x6A + cursor * 4);
                        M2C_FIELD(dst, f32 *, 0x4EC) = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x6A + cursor * 4);
                        M2C_FIELD(dst, f32 *, 0x280) = (f32) M2C_FIELD(entry2, u16 *, 0x74);
                        M2C_FIELD(dst, f32 *, 0x284) = rate;
                        M2C_FIELD(dst, f32 *, 0x4F0) = (f32) M2C_FIELD(entry2, u16 *, 0x76);
                        M2C_FIELD(dst, f32 *, 0x4F4) = rate;
                        M2C_FIELD((u8 *) saveSlot + anchor, s8 *, 6) = 0;
                        MaybePlayUISound(0x178);

                        if (cursor >= M2C_FIELD(state, u8 *, 0x7E7)) {
                            cursor -= 1;
                            M2C_FIELD(state, u8 *, 0x7E2) = cursor;
                            M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, 0x68 + cursor * 4) + 0x1A);
                            M2C_FIELD(state, f32 *, 0xD4) = rate;
                            M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, 0x6A + cursor * 4) + 0x10);
                            M2C_FIELD(state, f32 *, 0xE4) = rate;
                            MaybePlayUISound(0x184);
                            return;
                        }
                    }
                } else {
                    MaybePlayUISound(0x17C);
                    return;
                }
            }
            if (inputBits & PAD_BUTTON_UP) {
                /* UP/DOWN were SWAPPED here (a real inverted-condition bug,
                 * confirmed via m2c re-decompile): UP commits to the tab
                 * bar (mode 1, tab-highlight index 0), DOWN drills into the
                 * ITEMS/OPTIONS-style "browse the empty FROGS list" mode 5 -
                 * the OPPOSITE of what this file previously had each key
                 * doing. */
                u8 idx = M2C_FIELD(state, u8 *, 0x7E2);
                f32 rate = lbl_8029DB9C;
                M2C_FIELD(state, u8 *, 0x7DF) = 1;
                M2C_FIELD(state, u8 *, 0x7DE) = 0;
                M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, 0) + 0x1A);
                M2C_FIELD(state, f32 *, 0xD4) = rate;
                M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, 2) + 0x10);
                M2C_FIELD(state, f32 *, 0xE4) = rate;
                MaybePlayUISound(0x184);
                (void) idx;
                return;
            }
            if (inputBits & PAD_BUTTON_DOWN) {
                f32 rate = lbl_8029DB9C;
                M2C_FIELD(state, u8 *, 0x7DF) = 5;
                M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E3) * 4) + 0x1A);
                M2C_FIELD(state, f32 *, 0xD4) = rate;
                M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E3) * 4 + 2) + 0x10);
                M2C_FIELD(state, f32 *, 0xE4) = rate;
                M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x710) = lbl_8029DBA0;
                M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x714) = lbl_8029DBA4;
                MaybePlayUISound(0x184);
                return;
            }
            if (inputBits & PAD_BUTTON_LEFT) {
                if (M2C_FIELD(state, u8 *, 0x7E2) != 0) {
                    f32 rate = lbl_8029DB9C;
                    M2C_FIELD(state, u8 *, 0x7E2) = (u8) (M2C_FIELD(state, u8 *, 0x7E2) - 1);
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E2) * 4 + 0x68) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E2) * 4 + 0x6A) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                    MaybePlayUISound(0x184);
                } else {
                    MaybePlayUISound(0x17C);
                }
            }
            if (inputBits & PAD_BUTTON_RIGHT) {
                if ((s32) M2C_FIELD(state, u8 *, 0x7E2) < (s32) (M2C_FIELD(state, u8 *, 0x7E7) - 1)) {
                    f32 rate = lbl_8029DB9C;
                    M2C_FIELD(state, u8 *, 0x7E2) = (u8) (M2C_FIELD(state, u8 *, 0x7E2) + 1);
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E2) * 4 + 0x68) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E2) * 4 + 0x6A) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                    MaybePlayUISound(0x184);
                    return;
                }
                MaybePlayUISound(0x17C);
                return;
            }
        }
        break;

    case 5: /* FROGS: browse the empty/default list state */
        M2C_FIELD(state, u8 *, 0x7DC) = (u8) ((held >> 0xA) & 1);
        if (M2C_FIELD(state, u8 *, 0x7DC) == 0) {
            if (inputBits & PAD_BUTTON_B) {
                MaybePlayUISound(0x188);
                M2C_FIELD(state, u8 *, 0x7DF) = 0;
                if (lbl_8029C0C4 != 0) {
                    g_nextGameStateIndex = GAME_STATE_SHOP;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                } else {
                    g_nextGameStateIndex = GAME_STATE_COURSE_SELECT;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                }
                return;
            }
            if ((inputBits & PAD_BUTTON_UP) && M2C_FIELD(state, u8 *, 0x7E3) < 5) {
                /* Reset all 13 FROGS-list widgets to their neutral origin.
                 * Confirmed via real disasm: same state+0x5F0 base as the
                 * ITEMS tab's own 17-record reset above (a shared scratch
                 * area reused by whichever tab is active) - NOT +0xC0, that
                 * was a stale guess. Compiled as 12 unrolled stores plus a
                 * real 1-iteration tail loop for the 13th (index 12). */
                u32 i;
                f32 origin = lbl_8029DBA8;
                f32 rate = lbl_8029DB9C;
                for (i = 0; i < 13; i++) {
                    u8 *rec = (u8 *) state + i * 0x10;
                    M2C_FIELD(rec, f32 *, 0x5F0) = origin;
                    M2C_FIELD(rec, f32 *, 0x5F4) = rate;
                }
                {
                    f32 rate = lbl_8029DB9C;
                    M2C_FIELD(state, u8 *, 0x7E2) = (u8) (M2C_FIELD(state, u8 *, 0x7E7) - 1);
                    M2C_FIELD(state, u8 *, 0x7DF) = 4;
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E2) * 4 + 0x68) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E2) * 4 + 0x6A) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                }
                MaybePlayUISound(0x184);
                return;
            }
            if (inputBits & PAD_BUTTON_A) {
                u8 count = M2C_FIELD(state, u8 *, 0x7E7);
                if (count < 3) {
                    u8 idx = M2C_FIELD(state, u8 *, 0x7E3);
                    if (M2C_FIELD((u8 *) saveSlot + idx, u8 *, 9) > 2) {
                        u8 *item = (u8 *) saveSlot + idx;
                        u8 *entry = (u8 *) lbl_8016A868 + idx * 4;
                        u8 *rec = (u8 *) state + count * 0x10;
                        u16 x = M2C_FIELD(entry, u16 *, 0);
                        u16 y = M2C_FIELD(entry, u16 *, 2);
                        f32 rate = lbl_8029DB9C;

                        M2C_FIELD((u8 *) saveSlot + count, s8 *, 6) = (s8) (idx + 1);
                        M2C_FIELD(item, s8 *, 9) = 0;
                        M2C_FIELD(rec, f32 *, 0x350) = (f32) x;
                        M2C_FIELD(rec, f32 *, 0x34C) = (f32) x;
                        M2C_FIELD(rec, f32 *, 0x5C0) = (f32) y;
                        M2C_FIELD(rec, f32 *, 0x5BC) = (f32) y;
                        M2C_FIELD(rec, f32 *, 0x350) = (f32) M2C_FIELD(lbl_8016A868, u16 *, count * 4 + 0x68);
                        M2C_FIELD(rec, f32 *, 0x354) = rate;
                        M2C_FIELD(rec, f32 *, 0x5C0) = (f32) M2C_FIELD(lbl_8016A868, u16 *, count * 4 + 0x6A);
                        M2C_FIELD(rec, f32 *, 0x5C4) = rate;
                        M2C_FIELD(state, u8 *, 0x7E7) = (u8) (count + 1);
                        MaybePlayUISound(0x178);
                        return;
                    }
                }
                MaybePlayUISound(0x17C);
                return;
            }
            /* A 2nd, distinct PAD_BUTTON_UP handler - mirror-image of case
             * 3's own (see its doc comment for the fuller writeup), but
             * WITHOUT case 3's special-cased snap values near the range
             * ends (this list only spans 0-0xC, so a plain idx-5/idx+5
             * never needs one). Was entirely missing before. */
            if (inputBits & PAD_BUTTON_UP) {
                if (M2C_FIELD(state, u8 *, 0x7E3) > 4) {
                    f32 rate = lbl_8029DB9C;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x710) = lbl_8029DBA8;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x714) = rate;
                    M2C_FIELD(state, u8 *, 0x7E3) = (u8) (M2C_FIELD(state, u8 *, 0x7E3) - 5);
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x710) = lbl_8029DBA0;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x714) = lbl_8029DBA4;
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E3) * 4 + 0x74) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E3) * 4 + 0x76) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                    MaybePlayUISound(0x184);
                } else {
                    MaybePlayUISound(0x17C);
                }
            }
            if (inputBits & PAD_BUTTON_DOWN) {
                if (M2C_FIELD(state, u8 *, 0x7E3) < 8) {
                    /* Reset the widget being navigated AWAY FROM - see case
                     * 3's PAD_BUTTON_UP doc comment. Missing before (this
                     * handler existed, but never reset the old position's
                     * own widget, only the D0-E4 highlight cursor). */
                    f32 rate = lbl_8029DB9C;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x710) = lbl_8029DBA8;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x714) = rate;
                    M2C_FIELD(state, u8 *, 0x7E3) = (u8) (M2C_FIELD(state, u8 *, 0x7E3) + 5);
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x710) = lbl_8029DBA0;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x714) = lbl_8029DBA4;
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E3) * 4 + 0x74) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E3) * 4 + 0x76) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                    MaybePlayUISound(0x184);
                } else {
                    MaybePlayUISound(0x17C);
                }
            }
            if (inputBits & PAD_BUTTON_LEFT) {
                if (M2C_FIELD(state, u8 *, 0x7E3) != 0) {
                    f32 rate = lbl_8029DB9C;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x710) = lbl_8029DBA8;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x714) = rate;
                    M2C_FIELD(state, u8 *, 0x7E3) = (u8) (M2C_FIELD(state, u8 *, 0x7E3) - 1);
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x710) = lbl_8029DBA0;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x714) = lbl_8029DBA4;
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E3) * 4 + 0x74) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E3) * 4 + 0x76) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                    MaybePlayUISound(0x184);
                } else {
                    MaybePlayUISound(0x17C);
                }
            }
            if (inputBits & PAD_BUTTON_RIGHT) {
                if (M2C_FIELD(state, u8 *, 0x7E3) < 0xC) {
                    f32 rate = lbl_8029DB9C;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x710) = lbl_8029DBA8;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x714) = rate;
                    M2C_FIELD(state, u8 *, 0x7E3) = (u8) (M2C_FIELD(state, u8 *, 0x7E3) + 1);
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x710) = lbl_8029DBA0;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x714) = lbl_8029DBA4;
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E3) * 4 + 0x74) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(lbl_8016A868, u16 *, M2C_FIELD(state, u8 *, 0x7E3) * 4 + 0x76) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                    MaybePlayUISound(0x184);
                    return;
                }
                MaybePlayUISound(0x17C);
                return;
            }
        }
        break;

    case 6: /* OPTIONS - see game/OptionsMenu.c's own MaybeUpdateSoundOptionsMenu
             * for the SAME row layout, independently confirmed. */
        M2C_FIELD(state, u8 *, 0x7DC) = (u8) ((held >> 0xA) & 1);
        if (M2C_FIELD(state, u8 *, 0x7DC) == 0) {
            if (inputBits & PAD_BUTTON_B) {
                MaybePlayUISound(0x188);
                M2C_FIELD(state, u8 *, 0x7DF) = 0;
                if (lbl_8029C0C4 != 0) {
                    g_nextGameStateIndex = GAME_STATE_SHOP;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                } else {
                    g_nextGameStateIndex = GAME_STATE_COURSE_SELECT;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                }
                return;
            }
            /* Real button mapping (confirmed via m2c re-decompile): UP/DOWN
             * move the row cursor (0-4, Sound/BGM/SE/Vibration/Controller),
             * and pressing UP while already on row 0 is what exits back to
             * the tab bar - LEFT/RIGHT are reserved exclusively for
             * adjusting the selected row's own value (matching the per-row
             * switch below, which was already correct). This file
             * previously had it backwards: LEFT/RIGHT drove row navigation
             * and PAD_BUTTON_A (checking the wrong field, 0x7E4 instead of
             * 0x7E5) drove the tab-bar exit - a real inverted-mapping bug,
             * not a codegen artifact. */
            if ((inputBits & PAD_BUTTON_UP) && M2C_FIELD(state, u8 *, 0x7E5) == 0) {
                M2C_FIELD(state, u8 *, 0x7DF) = 1;
                MaybePlayUISound(0x184);
                return;
            }
            if (inputBits & (PAD_BUTTON_UP | PAD_BUTTON_DOWN)) {
                if (inputBits & PAD_BUTTON_UP) {
                    if (M2C_FIELD(state, u8 *, 0x7E5) != 0) {
                        f32 rate = lbl_8029DB9C;
                        M2C_FIELD(state, u8 *, 0x7E5) = (u8) (M2C_FIELD(state, u8 *, 0x7E5) - 1);
                        MaybePlayUISound(0x184);
                        M2C_FIELD(state, f32 *, 0xF0) = lbl_8029DBAC;
                        M2C_FIELD(state, f32 *, 0xF4) = rate;
                        M2C_FIELD(state, f32 *, 0x100) = (f32) ((M2C_FIELD(state, u8 *, 0x7E5) << 5) + 0xB9);
                        M2C_FIELD(state, f32 *, 0x104) = rate;
                        M2C_FIELD(state, s8 *, 0x7E4) = 1;
                        M2C_FIELD(state, f32 *, 0x7F0) = lbl_8029DBB0;
                    } else {
                        MaybePlayUISound(0x17C);
                    }
                }
                if (inputBits & PAD_BUTTON_DOWN) {
                    if (M2C_FIELD(state, u8 *, 0x7E5) < 4) {
                        f32 rate = lbl_8029DB9C;
                        M2C_FIELD(state, u8 *, 0x7E5) = (u8) (M2C_FIELD(state, u8 *, 0x7E5) + 1);
                        MaybePlayUISound(0x184);
                        M2C_FIELD(state, f32 *, 0xF0) = lbl_8029DBAC;
                        M2C_FIELD(state, f32 *, 0xF4) = rate;
                        M2C_FIELD(state, f32 *, 0x100) = (f32) ((M2C_FIELD(state, u8 *, 0x7E5) << 5) + 0xB9);
                        M2C_FIELD(state, f32 *, 0x104) = rate;
                        M2C_FIELD(state, s8 *, 0x7E4) = 1;
                        M2C_FIELD(state, f32 *, 0x7F0) = lbl_8029DBB0;
                        return;
                    }
                    MaybePlayUISound(0x17C);
                    return;
                }
            } else {
                u8 row = M2C_FIELD(state, u8 *, 0x7E5);
                switch (row) {
                case 0: /* Sound (stereo/mono) */
                    if (inputBits & PAD_BUTTON_LEFT) {
                        u16 flags = M2C_FIELD(saveSlot, u16 *, 0x3E);
                        if (!(flags & 1)) {
                            M2C_FIELD(saveSlot, u16 *, 0x3E) = (u16) (flags | 1);
                            ForwardOneArgToSetSoundModeByte(0);
                            MaybePlayUISound(0x184);
                        } else {
                            MaybePlayUISound(0x17C);
                        }
                    }
                    if (inputBits & PAD_BUTTON_RIGHT) {
                        u16 flags = M2C_FIELD(saveSlot, u16 *, 0x3E);
                        if (flags & 1) {
                            M2C_FIELD(saveSlot, u16 *, 0x3E) = (u16) (flags & ~1);
                            ForwardOneArgToSetSoundModeByte(1);
                            MaybePlayUISound(0x184);
                            return;
                        }
                        MaybePlayUISound(0x17C);
                        return;
                    }
                    break;
                case 1: /* BGM Volume */
                    /* saveSlot->0xB6 is NOT cached across these blocks -
                     * real disasm shows retail re-reads it FRESH (a plain
                     * `lbz`) both for the post-decrement/increment "still
                     * nonzero?" mute-flag check AND again as
                     * MaybeSetBgmVolume's own argument, rather than reusing
                     * the local `volume` value it already has in a
                     * register - the same "retail re-reads a field fresh
                     * instead of caching it" pattern this project has
                     * confirmed repeatedly elsewhere. `volume` is kept only
                     * for the initial 0/3-bound guard and the +-1 math. */
                    if (inputBits & PAD_BUTTON_LEFT) {
                        u8 volume = M2C_FIELD(saveSlot, u8 *, 0xB6);
                        if (volume != 0) {
                            volume -= 1;
                            M2C_FIELD(saveSlot, u8 *, 0xB6) = volume;
                            if (M2C_FIELD(saveSlot, u8 *, 0xB6) != 0) {
                                M2C_FIELD(saveSlot, u16 *, 0x3E) = (u16) (M2C_FIELD(saveSlot, u16 *, 0x3E) | 2);
                            } else {
                                M2C_FIELD(saveSlot, u16 *, 0x3E) = (u16) (M2C_FIELD(saveSlot, u16 *, 0x3E) & ~2);
                            }
                            MaybeSetBgmVolume(M2C_FIELD(saveSlot, u8 *, 0xB6));
                            MaybePlayUISound(0x184);
                        } else {
                            MaybePlayUISound(0x17C);
                        }
                    }
                    if (inputBits & PAD_BUTTON_RIGHT) {
                        u8 volume = M2C_FIELD(saveSlot, u8 *, 0xB6);
                        if (volume < 3) {
                            volume += 1;
                            M2C_FIELD(saveSlot, u8 *, 0xB6) = volume;
                            if (M2C_FIELD(saveSlot, u8 *, 0xB6) != 0) {
                                M2C_FIELD(saveSlot, u16 *, 0x3E) = (u16) (M2C_FIELD(saveSlot, u16 *, 0x3E) | 2);
                            } else {
                                M2C_FIELD(saveSlot, u16 *, 0x3E) = (u16) (M2C_FIELD(saveSlot, u16 *, 0x3E) & ~2);
                            }
                            MaybeSetBgmVolume(M2C_FIELD(saveSlot, u8 *, 0xB6));
                            MaybePlayUISound(0x184);
                            return;
                        }
                        MaybePlayUISound(0x17C);
                        return;
                    }
                    break;
                case 2: /* SE Volume */
                    /* Same "re-read fresh, don't cache" pattern as BGM
                     * volume above - real disasm shows MaybeSetSeVolume's
                     * own argument is a fresh `lbz saveSlot+0xB7` rather
                     * than the already-computed `volume` local. */
                    if (inputBits & PAD_BUTTON_LEFT) {
                        u8 volume = M2C_FIELD(saveSlot, u8 *, 0xB7);
                        if (volume != 0) {
                            volume -= 1;
                            M2C_FIELD(saveSlot, u8 *, 0xB7) = volume;
                            MaybeSetSeVolume(M2C_FIELD(saveSlot, u8 *, 0xB7));
                            MaybePlayUISound(0x184);
                        } else {
                            MaybePlayUISound(0x17C);
                        }
                    }
                    if (inputBits & PAD_BUTTON_RIGHT) {
                        u8 volume = M2C_FIELD(saveSlot, u8 *, 0xB7);
                        if (volume < 3) {
                            volume += 1;
                            M2C_FIELD(saveSlot, u8 *, 0xB7) = volume;
                            MaybeSetSeVolume(M2C_FIELD(saveSlot, u8 *, 0xB7));
                            MaybePlayUISound(0x184);
                            return;
                        }
                        MaybePlayUISound(0x17C);
                        return;
                    }
                    break;
                case 3: /* 2nd on/off toggle - likely Vibration, see include/game/GameSettings.h */
                    if (inputBits & PAD_BUTTON_LEFT) {
                        u16 flags = M2C_FIELD(saveSlot, u16 *, 0x3E);
                        if (!(flags & 4)) {
                            M2C_FIELD(saveSlot, u16 *, 0x3E) = (u16) (flags | 4);
                            MaybePlayUISound(0x184);
                        } else {
                            MaybePlayUISound(0x17C);
                        }
                    }
                    if (inputBits & PAD_BUTTON_RIGHT) {
                        u16 flags = M2C_FIELD(saveSlot, u16 *, 0x3E);
                        if (flags & 4) {
                            M2C_FIELD(saveSlot, u16 *, 0x3E) = (u16) (flags & ~4);
                            MaybePlayUISound(0x184);
                            return;
                        }
                        MaybePlayUISound(0x17C);
                        return;
                    }
                    break;
                case 4: /* Controller Type */
                    if (inputBits & PAD_BUTTON_LEFT) {
                        u8 controllerType = M2C_FIELD(saveSlot, u8 *, 0xC8);
                        if (controllerType != 0) {
                            controllerType -= 1;
                            M2C_FIELD(saveSlot, u8 *, 0xC8) = controllerType;
                            MaybePlayUISound(0x184);
                        } else {
                            MaybePlayUISound(0x17C);
                        }
                    }
                    if (inputBits & PAD_BUTTON_RIGHT) {
                        u8 controllerType = M2C_FIELD(saveSlot, u8 *, 0xC8);
                        if (controllerType < 2) {
                            controllerType += 1;
                            M2C_FIELD(saveSlot, u8 *, 0xC8) = controllerType;
                            MaybePlayUISound(0x184);
                            return;
                        }
                        MaybePlayUISound(0x17C);
                    }
                    break;
                }
            }
        }
        break;
    }
}
