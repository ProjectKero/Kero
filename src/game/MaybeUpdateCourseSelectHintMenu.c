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
#include "game/fn_80134D70.h"
#include "game/ResolvedCourseHandle.h"


/* Still-unclaimed neighbor - real 4-arg call shape confirmed here AND in
 * this same file's 2 siblings (game/MaybeUpdateCourseSelectHintSubmenu.c,
 * game/MaybeUpdateCourseSelectHintCategoryBrowser.c): called every frame
 * with (state->field0x1C, 0, 0, g_actorManager->0xC) regardless of
 * phaseEntered/widget state - since this runs across substeps 0-3
 * unconditionally, field0x1C is likely a persistent "currently displayed
 * planet actor" handle kept ticking while any of this hint-menu family is
 * open, not just CourseSelectStateInit's own one-time spawn-loop scratch
 * value (see that field's own header comment). Real callee body not
 * decompiled yet. */
extern void fn_80010F90(void *actor, s32 b, s32 c, s32 d);

/**
 * @note Address: 0x800463D4
 * @note Size: 0x114
 * @note Match: 84.99%
 *
 * GAME_STATE_COURSE_SELECT (3)'s substep-1 handler (lbl_8016850C[3+1]) -
 * was fn_800463D4. One-time phase-entry setup opens a 4-line hint/message
 * box widget via `SetupHubTransitionHintWidget(7, 0, fn_800B9B10(9))` (kind 7: see
 * game/SetupHubTransitionHintWidget.c's own already-decompiled kind switch - box position
 * (0x62,0x7C), 4-line per-language `lbl_80169E40` hint table) into
 * `state->activePopupWidget`, matching this same file's 2 siblings
 * (game/MaybeUpdateCourseSelectHintSubmenu.c uses kind 8,
 * game/MaybeUpdateCourseSelectHintCategoryBrowser.c uses kind 9/dynamic) -
 * together these 3 substeps form one hint/tutorial menu tree reachable
 * from GAME_STATE_COURSE_SELECT (exact real trigger/entry point and
 * on-screen text not identified - only the widget plumbing is confirmed
 * via ground-truth disasm).
 *
 * Every frame, keeps `state->field0x1C`'s actor ticking via `fn_80010F90`
 * (see this file's own extern comment), then polls the popup widget via
 * `AccessBitfieldFlagRecord` for a chosen line index. Once chosen: closes the widget,
 * clears the pointer, releases the pad lock (`ClearPadSlotFlags(1)`), and
 * dispatches by the chosen line:
 * - line 3 -> substep 2 (game/MaybeUpdateCourseSelectHintSubmenu.c)
 * - line 2 -> substep 3 (game/MaybeUpdateCourseSelectHintCategoryBrowser.c)
 * - any other line -> substep 0 (back to the idle/browse phase), first
 *   notifying `fn_80134D70(g_actorManager->0x44, hazardSoundSlot, NULL, ...)`
 *   IF `g_resolvedCourseHandle`'s own `hazardSoundSlot` field (see
 *   include/game/ResolvedCourseHandle.h - a file-local guess of "hint seen
 *   flag" here was superseded by the richer name game/DispatchActorMovementState.c's own
 *   doc comment independently confirms for this same field) is nonzero
 *   (real 4-arg signature per game/fn_80134D70.h - `a`/`b`/`c` are all
 *   confirmed real values at this call site; `d` is a genuinely
 *   coincidentally-live register here - retail never reloads r6 between
 *   this function's own entry-time `g_actorManager->0xC` load and this
 *   call, so reusing that same local is the most plausible real value,
 *   but it isn't source-visible - flagged simplification, same class as
 *   game/MaybeUpdateCourseSelectSelection.c's own documented `soundId`/
 *   return-value cases).
 *
 * NonMatching: every field offset, widget kind, and dispatch value
 * confirmed via full ground-truth disasm cross-check; not byte-tuned
 * against retail (honest first-cut landing, same bar as
 * game/UpdateVsArenaSetupState.c). UPDATED 2026-09-10: fixed the same
 * `lbl_80262718` extern-type bug as game/MaybeUpdateCourseSelectHintSubmenu.c
 * (a stray `void *` instead of the real `u8[0x3C0]` array, which made
 * `&lbl_80262718` address via `sda21` instead of retail's real
 * `lis`/`addi` pair) - 84.62% -> 84.99% fuzzy. Remaining diffs are
 * elsewhere in the function, not chased further this pass.
 */
s32 MaybeUpdateCourseSelectHintMenu(CourseSelectState *state, PadSlot *pad, f32 dt) {
    s32 result;
    s32 actorFieldC = (s32) g_actorManager->primaryWidget;

    if (state->phaseEntered == 0) {
        state->activePopupWidget = SetupHubTransitionHintWidget(7, 0, (u32) fn_800B9B10(9));
        ConfigurePadRepeatState(1, 0xF, 0xA, 5);
        state->phaseEntered = 1;
    }

    fn_80010F90(state->field0x1C, 0, 0, actorFieldC);

    if (AccessBitfieldFlagRecord(state->activePopupWidget, &result) != 0) {
        ReleasePadTriggerPopupRecord(state->activePopupWidget);
        state->activePopupWidget = NULL;
        ClearPadSlotFlags(1);

        switch (result) {
        case 4:
            return 3;
        case 3:
            return 2;
        default: {
            s16 hazardSoundSlot = g_resolvedCourseHandle.hazardSoundSlot;
            if (hazardSoundSlot != 0) {
                fn_80134D70((s32) g_actorManager->eventRecords, hazardSoundSlot, NULL, actorFieldC);
            }
            return 0;
        }
        }
    }
    return -1;
}
