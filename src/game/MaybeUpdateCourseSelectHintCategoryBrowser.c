#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <dolphin/pad.h>
#include "game/CourseSelectState.h"
#include "game/GameSystem.h"
#include "game/GetStride0xCArrayElementAddress.h"
#include "game/SetupHubTransitionHintWidget.h"
#include "game/AccessBitfieldFlagRecord.h"
#include "game/ReleasePadTriggerPopupRecord.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/fn_80045F50.h"

extern void fn_80010F90(void *actor, s32 b, s32 c, s32 d); /* see game/MaybeUpdateCourseSelectHintMenu.c's own/* still-unclaimed neighbor immediately following this file's own substep-4 sibling (game/MaybeUpdateCourseSelectTransitionOut.c) in .text - real 1-arg (CourseSelectState*) signature confirmed via this file's own call site; return value (if any) discarded here */

/**
 * @note Address: 0x80046140
 * @note Size: 0x170
 * @note Match: 99.89%
 *
 * GAME_STATE_COURSE_SELECT (3)'s substep-3 handler (lbl_8016850C[3+3]) -
 * was fn_80046140. Reached from game/MaybeUpdateCourseSelectHintMenu.c's
 * (substep 1) own "line 2" choice; the 3rd and deepest tier of this
 * hint-menu family. Has its OWN internal `phaseEntered` sub-state machine
 * (0/1/2, distinct from the substep-index itself):
 *
 * - 0: opens a 4-line "category" hint widget via
 *   `SetupHubTransitionHintWidget(9, 0, fn_800B9B10(9))` (kind 9: see
 *   game/SetupHubTransitionHintWidget.c's own kind switch - box (0x9C,0x98), `lbl_80169D30`
 *   table, plus its own per-category "already seen" bit tests) into
 *   `state->activePopupWidget`; advances its own sub-state to 1.
 * - 1: polls that widget. Once a category line is chosen: if the result
 *   is negative, closes the widget and returns to substep 1 (back up a
 *   level in the hint menu). Otherwise opens a SECOND, detail-list widget
 *   via `SetupHubTransitionHintWidget(10 + category, 0, fn_800B9B10(9))` - kinds 10-13 are
 *   game/SetupHubTransitionHintWidget.c's own confirmed per-bit-range savedata "hints
 *   seen" scan/list displays, one per category - clears bit 0x4000 of
 *   that new widget's own +0x28 flags halfword (real per-bit meaning
 *   unconfirmed), and advances its own sub-state to 2.
 * - 2: polls the detail widget. Once finished: a result of exactly -1
 *   closes it and resets the sub-state to 0 (back to the category list);
 *   any other result instead calls `fn_80045F50(state)` (see this file's
 *   own extern comment) and clears bit 0x8000 of the widget's own +0x28
 *   flags halfword, staying on the detail widget.
 *
 * Every frame (regardless of sub-state), keeps `state->field0x1C`'s actor
 * ticking via `fn_80010F90`, same as this cluster's 2 sibling substeps.
 *
 * NonMatching, 95.3% -> 97.6% fuzzy (2026-09-06, permuter-assisted):
 * every field offset, widget kind, sub-state value, and flag bit
 * confirmed via full ground-truth disasm cross-check. The permuter
 * found retail's real switch control-flow shape - case 1's body ends
 * with 2 real `return -1;` statements back to back (the 2nd otherwise
 * unreachable dead code), while case 2's body has NO explicit trailing
 * return at all, instead falling through into `default`'s own
 * `return -1;` - both cases return -1 either way, so this is a pure
 * control-flow-shape match, not a logic change. Verified via a real
 * rebuild + report regen, not the permuter's own score alone.
 *
 * UPDATED 2026-09-10: 97.6% -> ~99.8% fuzzy. Found the real remaining
 * bug via rawdiff - every `return -1;` immediately following a
 * `state->phaseEntered = N;` store was compiling its own local `li
 * r3,-1` instead of falling through to the switch's single shared exit
 * (retail sets r3=-1 exactly once, at the function's real tail).
 * Restructuring every case to `break;` and moving the `return -1;` to
 * after the switch closed 61 of 63 raw byte diffs (63 -> 2). Sole
 * remaining residual: a 2-word register tie-break (r4 vs r0) holding
 * the detail-widget's poll result across its `== -1` test in case 2 -
 * tried scoping it to a fresh local, made things worse (2 -> 5 diffs),
 * reverted; not chased further.
 *
 * RE-CHECKED 2026-09-10: retried the residual with 3 more angles (block-
 * scoping BOTH case 1's and case 2's `result` into their own case-local
 * declarations instead of just case 2's; swapping `result`/`actorFieldC`
 * declaration order; flipping the comparison to `-1 == result`) - the
 * block-scope-both variant regressed identically to the earlier fresh-
 * local attempt (2 -> 5 diffs), the other two were no-ops (still 2).
 * Confirmed plateau, not a short-run false negative from casual manual
 * tries; a real permuter run is the remaining lever.
 */
s32 MaybeUpdateCourseSelectHintCategoryBrowser(CourseSelectState *state, PadSlot *pad, f32 dt) {
    s32 result;
    s32 actorFieldC = (s32) g_actorManager->primaryWidget;

    fn_80010F90(state->field0x1C, 0, 0, actorFieldC);

    switch (state->phaseEntered) {
    case 0:
        state->activePopupWidget = SetupHubTransitionHintWidget(9, 0, (u32) fn_800B9B10(9));
        ConfigurePadRepeatState(1, 0xF, 0xA, 5);
        state->phaseEntered = 1;
        break;

    case 1:
        if (AccessBitfieldFlagRecord(state->activePopupWidget, &result) != 0) {
            ReleasePadTriggerPopupRecord(state->activePopupWidget);
            if (result < 0) {
                state->activePopupWidget = NULL;
                ClearPadSlotFlags(1);
                return 1;
            }
            state->activePopupWidget = SetupHubTransitionHintWidget(result + 0xA, 0, (u32) fn_800B9B10(9));
            *(u16 *) ((u8 *) state->activePopupWidget + 0x28) &= ~0x4000;
            state->phaseEntered = 2;
        }
        break;

    case 2:
        if (AccessBitfieldFlagRecord(state->activePopupWidget, &result) != 0) {
            if (result == -1) {
                ReleasePadTriggerPopupRecord(state->activePopupWidget);
                state->phaseEntered = 0;
            } else {
                fn_80045F50(state);
                *(u16 *) ((u8 *) state->activePopupWidget + 0x28) &= ~0x8000;
            }
        }
        break;
    }
    return -1;
}
