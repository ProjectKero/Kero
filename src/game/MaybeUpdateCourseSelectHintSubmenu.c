#include <dolphin/types.h>
#include <dolphin/pad.h>
#include "game/CourseSelectState.h"
#include "game/GameSystem.h"
#include "game/GetStride0xCArrayElementAddress.h"
#include "game/SetupHubTransitionHintWidget.h"
#include "game/fn_800BC10C.h"
#include "game/fn_800BC618.h"
#include "game/fn_8012ED64.h"
#include "game/fn_80134D70.h"

extern void *g_actorManager;
extern void *lbl_80262718; /* see game/MaybeUpdateCourseSelectHintMenu.c's own extern comment - same "hint seen" halfword at +0x6A */
extern void fn_80010F90(void *actor, s32 b, s32 c, s32 d); /* see game/MaybeUpdateCourseSelectHintMenu.c's own extern comment */

/**
 * @note Address: 0x800462B0
 * @note Size: 0x124
 *
 * GAME_STATE_COURSE_SELECT (3)'s substep-2 handler (lbl_8016850C[3+2]) -
 * was fn_800462B0. Near-identical shape to this file's own sibling
 * game/MaybeUpdateCourseSelectHintMenu.c (substep 1), reached from THAT
 * substep's own "line 3" choice. One-time phase-entry setup opens a
 * 3-line hint/message box widget via `SetupHubTransitionHintWidget(8, 0, fn_800B9B10(9))`
 * (kind 8: see game/SetupHubTransitionHintWidget.c's own kind switch - box position
 * (0xAC,0xA4), 3-line per-language `lbl_80169E58` hint table).
 *
 * On completion: line 0 -> substep 0 (idle/browse), first notifying
 * `fn_80134D70(g_actorManager->0x44, hintSeenFlag, NULL, 3)` IF
 * `lbl_80262718`'s own +0x6A halfword is nonzero (here `d`=3 is a REAL
 * confirmed literal argument, unlike the sibling substep's own
 * coincidentally-live case - see that file's comment); line 1 -> sets
 * `state->pendingTransitionKind = 4` and advances to substep 4
 * (game/MaybeUpdateCourseSelectTransitionOut.c); any other line -> stays
 * in this same hint-menu family at substep 1.
 *
 * NonMatching: every field offset, widget kind, and dispatch value
 * confirmed via full ground-truth disasm cross-check; not byte-tuned
 * against retail (honest first-cut landing, same bar as
 * game/UpdateVsArenaSetupState.c). Ran the permuter 2026-09-06 (~25,900
 * iterations, -j 10, GC/2.7 + `-use_lmw_stmw on`): best score never
 * left the base (110) - a genuine plateau, not chased further.
 */
s32 MaybeUpdateCourseSelectHintSubmenu(CourseSelectState *state, PadSlot *pad, f32 dt) {
    s32 result;
    s32 actorFieldC = *(s32 *) ((u8 *) g_actorManager + 0xC);

    if (state->phaseEntered == 0) {
        state->activePopupWidget = SetupHubTransitionHintWidget(8, 0, (u32) fn_800B9B10(9));
        fn_8012ED64(1, 0xF, 0xA, 5);
        state->phaseEntered = 1;
    }

    fn_80010F90(state->field0x1C, 0, 0, actorFieldC);

    if (fn_800BC10C(state->activePopupWidget, &result) != 0) {
        fn_800BC618(state->activePopupWidget);
        state->activePopupWidget = NULL;
        ClearPadSlotFlags(1);

        switch (result) {
        case 0: {
            s16 hintSeenFlag = *(s16 *) ((u8 *) &lbl_80262718 + 0x6A);
            if (hintSeenFlag != 0) {
                fn_80134D70(*(s32 *) ((u8 *) g_actorManager + 0x44), hintSeenFlag, NULL, 3);
            }
            return 0;
        }
        case 1:
            state->pendingTransitionKind = 4;
            return 4;
        default:
            return 1;
        }
    }
    return -1;
}
