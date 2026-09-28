#include <dolphin/types.h>
#include "game/Scene.h"
#include <dolphin/pad.h>
#include "game/WorldHubState.h"
#include "game/GameSystem.h"
#include "game/ResourceSlotTable.h"
#include "game/SetupHelpPopupWidget.h"
#include "game/PadTriggerPopup.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/fn_80134D70.h"
#include "game/ResolvedCourseHandle.h"
#include "game/SteerActorWithStick.h"



/**
 * @note Address: 0x800463D4
 * @note Size: 0x114
 *
 * World hub phase 1, the hint menu: the first frame opens help popup
 * kind 7 (four lines) with pad repeat. Every frame the player stands
 * still. Once a line is chosen the popup closes and the pad lock is
 * released: line 3 opens phase 2 (UpdateCourseSelectHintSubmenu), line 4
 * phase 3 (UpdateCourseSelectHintCategoryBrowser), and any other line
 * returns to phase 0, first starting the course's hazard sound event
 * with the chosen line.
 */
s32 UpdateCourseSelectHintMenu(WorldHubState *state, PadSlot *pad, f32 dt) {
    s32 result;
    SceneView *view = g_scene->activeView;

    if (state->phaseEntered == 0) {
        state->activePopupWidget = SetupHelpPopupWidget(7, 0, GetResourceSlot(9));
        ConfigurePadRepeatState(1, 0xF, 0xA, 5);
        state->phaseEntered = 1;
    }

    SteerActorWithStick(state->models[0], 0, 0, view);

    if (GetPadTriggerPopupResult(state->activePopupWidget, &result) != 0) {
        ReleasePadTriggerPopupRecord(state->activePopupWidget);
        state->activePopupWidget = NULL;
        ClearPadSlotFlags(1);

        switch (result) {
        default: {
            s16 hazardSoundSlot = g_resolvedCourseHandle.hazardSoundSlot;
            if (hazardSoundSlot != 0) {
                fn_80134D70((s32) g_scene->eventRecords, hazardSoundSlot, NULL, result);
            }
            return 0;
        }
        case 3:
            return 2;
        case 4:
            return 3;
        }
    }
    return -1;
}
