#include <dolphin/types.h>
#include "game/Scene.h"
#include <dolphin/pad.h>
#include "game/CourseSelectState.h"
#include "game/GameSystem.h"
#include "game/GetStride0xCArrayElementAddress.h"
#include "game/SetupHubTransitionHintWidget.h"
#include "game/AccessBitfieldFlagRecord.h"
#include "game/ReleasePadTriggerPopupRecord.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/fn_80010F90.h"
#include "game/Actor.h"
#include "game/DolphinRuntimeState.h"
#include "game/GetTextureCacheSlot.h"
#include "game/RenderPipelineState.h"
#include "game/SaveSlotState.h"
#include "game/fn_800B0888.h"

/* Per FUV object, the render slots (1-based, 0 = none) of up to four
 * objects that are switched off when it is switched on. */
extern u8 lbl_80169F10[][4];

/**
 * @note Address: 0x80045F50
 * @note Size: 0x1F0
 *
 * Toggles FUV object `id` in the save slot's shown-objects mask. Objects
 * 0x1A-0x1C are textures swapped onto the state's cached message texture
 * slot; every other object is a render slot (from
 * g_renderSlotHandleTable[0x32]) whose hidden flag follows its bit.
 * Switching an object on also switches off every object its
 * lbl_80169F10 entry lists.
 */
void ToggleFuvObject(CourseSelectState *state, s32 id) {
    u64 bit = (u64) 1 << id;
    Actor *obj;
    s32 i;
    u8 *conflicts;

    ((SaveSlotData *) g_currentSaveSlot)->fuvObjectsShown ^= bit;
    obj = (Actor *) g_renderSlotHandleTable[FUV_OBJECT_SLOT_BASE + id];
    if (((SaveSlotData *) g_currentSaveSlot)->fuvObjectsShown & bit) {
        if (id >= 0x1A && id < 0x1D) {
            s32 tex = fn_800B0888((void *) g_renderSlotHandleTable[0x4C], id - 0x1A);

            if (tex >= 0 && state->msgTexCacheSlot != NULL) {
                *(s16 *) (*(u8 **) ((u8 *) state->msgTexCacheSlot + 0x20) + 8) =
                    *(s16 *) (*(u8 **) ((u8 *) GetTextureCacheSlot(g_renderState.messageTexCacheBase, tex) + 0x20) + 8);
            }
        } else if (obj != NULL) {
            obj->flags &= ~FUV_OBJECT_HIDDEN;
        }
        conflicts = lbl_80169F10[id];
        for (i = 0; i < 4; i++) {
            s32 slot = conflicts[i];

            if (slot > 0) {
                if (id < 0x1A || id >= 0x1D) {
                    Actor *other = (Actor *) g_renderSlotHandleTable[slot - 1];

                    if (other != NULL) {
                        other->flags |= FUV_OBJECT_HIDDEN;
                    }
                }
                ((SaveSlotData *) g_currentSaveSlot)->fuvObjectsShown &= ~((u64) 1 << (slot - 1 - FUV_OBJECT_SLOT_BASE));
            }
        }
    } else if (id >= 0x1A && id < 0x1D) {
        if (state->msgTexCacheSlot != NULL) {
            *(s16 *) (*(u8 **) ((u8 *) state->msgTexCacheSlot + 0x20) + 8) = state->field0x1BC;
        }
    } else if (obj != NULL) {
        obj->flags |= FUV_OBJECT_HIDDEN;
    }
}

/**
 * @note Address: 0x80046140
 * @note Size: 0x170
 * @note Match: 100.00% (fuzzy)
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
 *   any other result instead toggles that FUV object via
 *   ToggleFuvObject and clears bit 0x8000 of the widget's own +0x28
 *   flags halfword, staying on the detail widget.
 *
 * Every frame (regardless of sub-state), keeps `state->field0x1C`'s actor
 * ticking via `fn_80010F90`, same as this cluster's 2 sibling substeps.
 */
s32 MaybeUpdateCourseSelectHintCategoryBrowser(CourseSelectState *state, PadSlot *pad, f32 dt) {
    s32 result;
    s32 actorFieldC = (s32) g_scene->activeView;

    fn_80010F90(state->field0x1C, 0, 0, actorFieldC);

    switch (state->phaseEntered) {
    case 0:
        state->activePopupWidget = SetupHubTransitionHintWidget(9, 0, fn_800B9B10(9));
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
            state->activePopupWidget = SetupHubTransitionHintWidget(result + 0xA, 0, fn_800B9B10(9));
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
                ToggleFuvObject(state, result);
                *(u16 *) ((u8 *) state->activePopupWidget + 0x28) &= ~0x8000;
            }
        }
        break;
    }
    return -1;
}
