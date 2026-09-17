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
 * `fn_80134D70(g_actorManager->0x44, hazardSoundSlot, NULL, 3)` IF
 * `g_resolvedCourseHandle`'s own `hazardSoundSlot` field (include/game/
 * ResolvedCourseHandle.h) is nonzero (here `d`=3 is a REAL
 * confirmed literal argument, unlike the sibling substep's own
 * coincidentally-live case - see that file's comment); line 1 -> sets
 * `state->pendingTransitionKind = 4` and advances to substep 4
 * (game/MaybeUpdateCourseSelectTransitionOut.c); any other line -> stays
 * in this same hint-menu family at substep 1.
 *
 * TRUE 100% (2026-09-10, rawdiff-confirmed IDENTICAL, 97.81% -> 100%):
 * every field offset, widget kind, and dispatch value confirmed via full
 * ground-truth disasm cross-check. The real bug was `lbl_80262718`'s own
 * extern declaration in this file - a stray `void *lbl_80262718;` (a
 * 4-byte object, SDA-eligible) instead of the real `u8[0x3C0]` array (see
 * game/CourseSelectStateInit.c's own extern comment) - which made MWCC
 * address `&lbl_80262718` via `li r3, lbl_80262718@sda21` instead of
 * retail's real `lis`/`addi` full-address pair. Fixing the extern's type
 * closed all 29 raw byte diffs. 0/73 instruction mismatches, 292 bytes
 * both sides. (The earlier ~25,900-iteration permuter plateau predates
 * this fix and was never going to find it - a wrong-type extern isn't a
 * register-allocation-shape bug the permuter's source mutations reach.)
 */
s32 MaybeUpdateCourseSelectHintSubmenu(CourseSelectState *state, PadSlot *pad, f32 dt) {
    s32 result;
    s32 actorFieldC = (s32) g_actorManager->primaryWidget;

    if (state->phaseEntered == 0) {
        state->activePopupWidget = SetupHubTransitionHintWidget(8, 0, (u32) fn_800B9B10(9));
        ConfigurePadRepeatState(1, 0xF, 0xA, 5);
        state->phaseEntered = 1;
    }

    fn_80010F90(state->field0x1C, 0, 0, actorFieldC);

    if (AccessBitfieldFlagRecord(state->activePopupWidget, &result) != 0) {
        ReleasePadTriggerPopupRecord(state->activePopupWidget);
        state->activePopupWidget = NULL;
        ClearPadSlotFlags(1);

        switch (result) {
        case 0: {
            s16 hazardSoundSlot = g_resolvedCourseHandle.hazardSoundSlot;
            if (hazardSoundSlot != 0) {
                fn_80134D70((s32) g_actorManager->eventRecords, hazardSoundSlot, NULL, 3);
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
