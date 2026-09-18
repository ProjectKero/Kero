#include <dolphin/types.h>
#include <dolphin/pad.h>
#include "game/MainMenuState.h"
#include "game/GameSystem.h"
#include "game/PlayUISound.h"
#include "game/HubTransition.h"

extern f32 g_menuCursorScaleMax; /* shared "highlighted" animation target, see game/LanguageSelectMenu.c's own comment */
extern f32 g_menuCursorScaleMin; /* shared "dimmed" animation target */
extern f32 g_menuHighlightScaleSpeed; /* shared highlight-scale animation speed multiplier, CONFIRMED = 2.0 via direct DOL byte read (see game/OptionsMenu.c's own identical use) */

/* MaybePlayUISound's real 1-arg signature (a sound-id-keyed UI SFX trigger) is
 * already confirmed elsewhere in the project (game/OpForwardActorInitValue12.c,
 * also used identically by game/OptionsMenu.c). */

/**
 * @note Address: 0x800245C4
 * @note Size: 0x1C4
 * @note Match: 95.77% (fuzzy)
 *
 * See game/MainMenuState.h's own declaration for the full title-screen/
 * delete-save-reachability investigation writeup.
 *
 * NonMatching, 44/456 raw_bytes_match bytes differ - corrected 2026-09-02
 * from an earlier wrong "TRUE 100%" claim (the original agent's
 * verification method, built around a workaround for a broken shared
 * build environment, was flawed). Real logic 100% confirmed; 2 real
 * bugs found and fixed along the way: the one-time init block was
 * missing `menuState->xHeld = 0;` (retail zeroes it there too, offset
 * 0x24, even though it's also set unconditionally later in the
 * function on non-X-held frames - closed 103->44 diffs together with
 * caching `g_menuCursorScaleMin` into a local since it's read 3 times
 * in that same block), and the grow/shrink clamp loop needed a
 * `newScale` local instead of reading the struct field back for its
 * own comparison (retail keeps the new value live in a register and
 * stores once; reading the field back for the clamp check cost an
 * extra load/store round-trip).
 *
 * 2026-09 follow-up: closed 1 more diff in the init block. Ground-truth
 * disasm shows retail hoists BOTH `g_menuCursorScaleMin`/`Max`'s `lfs`
 * loads to the top of the block (right after the `initialized`/`xHeld`
 * flag setup), before either field store - our compile was instead
 * loading the (until-now-anonymous) `g_menuCursorScaleMax` late, right
 * at its one use site. Moving the `cursorScale[0] = g_menuCursorScaleMax;`
 * statement up to right after `minScale`'s own declaration (still no
 * named local for it - adding one, tried both as a second `f32 maxScale`
 * declared alongside `minScale` and as a separately-assigned local,
 * SWAPS which of f0/f1 gets which constant instead of just rescheduling
 * the load, a worse net result) reproduces retail's load order and its
 * exact f0=max/f1=min register assignment; the 2 stores that follow
 * (`promptScale`/`cursorScale[0]`) end up ordered oppositely from
 * retail's, which is the one still-open diff in this block, not
 * chased further this pass.
 *
 * 2026-09-06: permuter closed 1 more diff (94.07% -> 95.77% fuzzy) -
 * retail stores `xHeld = 0` right after `cursorScale[0] = max`, before
 * `promptScale = minScale`, not after. Pure statement-reorder in a
 * straight-line init block, verified via a real rebuild + report
 * regen.
 *
 * KNOWN RESIDUAL: the grow/shrink clamp loop's own register-role swap
 * (f0/f1 and r3/r4 swapped throughout) plus one extra branch, unrelated
 * to the init-block fix above - a good permuter candidate if revisited.
 */
s32 UpdateMainMenuState(MainMenuState *menuState, PadSlot *pad, f32 elapsedSeconds) {
    s32 cursorDelta;
    s32 newCursor;
    f32 step;
    s32 i;

    cursorDelta = 0;

    if (menuState->initialized == 0) {
        f32 minScale = g_menuCursorScaleMin;
        menuState->cursorScale[0] = g_menuCursorScaleMax;
        menuState->xHeld = 0;
        menuState->promptScale = minScale;
        menuState->cursorScale[2] = minScale;
        menuState->cursorScale[1] = minScale;
        menuState->cursor = 0;
        menuState->initialized = 1;
    }

    if (pad->held != 0) {
        menuState->promptScale = g_menuCursorScaleMin;
    }

    if (pad->held & PAD_BUTTON_X) {
        menuState->xHeld = 1;
        return -1;
    }
    menuState->xHeld = 0;

    if (pad->trg & PAD_BUTTON_B) {
        /* cursor-independent "quick start a new game" shortcut - see this
         * function's own header comment. */
        MaybePlayUISound(0x17B);
        return HUB_PHASE_TITLE_SCREEN;
    }

    if (pad->trg & PAD_BUTTON_A) {
        /* confirm the highlighted item. */
        MaybePlayUISound(0x179);
        /* The (s32) casts on both branches are load-bearing, not decoration:
         * MWCC computes an un-cast `cond ? HUB_PHASE_AWAIT_SAVE_SLOT_SELECT_LOAD
         * : HUB_PHASE_OPTIONS_MENU` as having HubPhase's own enum type (despite
         * both enumerators being plain `int` per the C standard), which
         * disables the adjacent-integer-values optimization retail's own
         * compile uses here (`subi/srwi/addi` computing 4+(cursor<2) directly)
         * in favor of a bulkier branch-based li/cmplwi/bge/li sequence -
         * confirmed via a real rebuild + raw_bytes_match regression (13 extra
         * mismatching bytes) the first time this was written without the
         * casts. Casting each branch back to `s32` restores the exact
         * original byte-identical codegen. */
        return (menuState->cursor < 2) ? (s32) HUB_PHASE_AWAIT_SAVE_SLOT_SELECT_LOAD : (s32) HUB_PHASE_OPTIONS_MENU;
    }

    if (pad->trg & (PAD_SYNTH_STICK_UP | PAD_BUTTON_UP)) {
        cursorDelta = -1;
    }
    if (pad->trg & (PAD_SYNTH_STICK_DOWN | PAD_BUTTON_DOWN)) {
        cursorDelta += 1;
    }

    if (cursorDelta != 0) {
        newCursor = menuState->cursor + cursorDelta;
        if (newCursor >= 0 && newCursor < 3) {
            menuState->cursor = (u8) newCursor;
            MaybePlayUISound(0x177);
        }
    }

    step = elapsedSeconds * g_menuHighlightScaleSpeed;

    for (i = 0; i < 3; i++) {
        if (menuState->cursor == i) {
            if (menuState->cursorScale[i] < g_menuCursorScaleMax) {
                f32 newScale = menuState->cursorScale[i] + step;
                if (newScale > g_menuCursorScaleMax) {
                    newScale = g_menuCursorScaleMax;
                }
                menuState->cursorScale[i] = newScale;
            }
        } else if (menuState->cursorScale[i] > g_menuCursorScaleMin) {
            f32 newScale = menuState->cursorScale[i] - step;
            if (newScale < g_menuCursorScaleMin) {
                newScale = g_menuCursorScaleMin;
            }
            menuState->cursorScale[i] = newScale;
        }
    }

    return -1;
}
