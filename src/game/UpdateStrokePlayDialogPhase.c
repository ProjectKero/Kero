#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/SharedConstants.h"
#include "game/TextLinePair.h"
#include "game/sweep_data/sweep_data_80143640.h"
#include "game/WidgetRecord.h"
#include "game/AllocWidgetRecord.h"
#include "game/ToggleRecordFlagAndTeardown.h"
#include "game/PadTriggerPopup.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/fn_800BAF1C.h"
#include "game/fn_800BAF28.h"
#include "game/GetLanguage.h"
#include "game/UpdateStrokePlayDialogPhase.h"

/**
 * @note Address: 0x80090420
 * @note Size: 0x1A0
 *
 * Stroke play's "Quit?" dialog phase: the same code as attract mode's
 * UpdateAttractModeDialogPhase (game/AttractMode.c) with stroke play's own
 * prompt text and constants, and confirming quit goes to the world hub
 * rather than the front end. On the first call opens the prompt widget
 * and the two-item popup; then, once the popup is answered, tears both
 * down and returns 0 (done), or -1 while it is still open.
 *
 * Retail re-reads `ctx->704`/`ctx->708` at every use; caching them in
 * locals costs an extra callee-saved register.
 */
s32 UpdateStrokePlayDialogPhase(void *ctx_, PadSlot *pad, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    s32 language = GetLanguage();

    if (ctx[2] == 0) {
        *(WidgetRecord **) (ctx + 0x704) = AllocWidgetRecord(0, 0, 0x1E, 4);
        fn_800BAF1C(*(f32 **) (ctx + 0x704), lbl_8029E8B8, lbl_8029E8BC);
        fn_800BAF28(*(s16 **) (ctx + 0x704), 0x140, 0x140);
        SetWidgetRecordText(*(WidgetRecord **) (ctx + 0x704), lbl_8014C800);

        *(PadTriggerPopupRecord **) (ctx + 0x708) = AllocPadTriggerPopupRecord();

        if (*(PadTriggerPopupRecord **) (ctx + 0x708) != NULL) {
            AddPadTriggerPopupItem(*(PadTriggerPopupRecord **) (ctx + 0x708), 0, lbl_80169FF8[language].line1, 8);
            AddPadTriggerPopupItem(*(PadTriggerPopupRecord **) (ctx + 0x708), 1, lbl_80169FF8[language].line0, 0);
        }

        SetPadTriggerPopupPos(*(PadTriggerPopupRecord **) (ctx + 0x708), 0xC4, 0xCC, 1);
        SetPadTriggerPopupSlidePos(*(PadTriggerPopupRecord **) (ctx + 0x708), -0xC8, 0x14, 1);
        ConfigurePadRepeatState(1, 0xF0000F, 0x14, 0xA);

        (*(PadTriggerPopupRecord **) (ctx + 0x708))->flags |= 5;
        ctx[2] = (u8) (ctx[2] + 1);
    }

    {
        s32 result;

        if (GetPadTriggerPopupResult(*(PadTriggerPopupRecord **) (ctx + 0x708), &result) != 0) {
            ToggleRecordFlagAndTeardown(*(WidgetRecord **) (ctx + 0x704));
            *(WidgetRecord **) (ctx + 0x704) = NULL;
            ReleasePadTriggerPopupRecord(*(PadTriggerPopupRecord **) (ctx + 0x708));
            *(PadTriggerPopupRecord **) (ctx + 0x708) = NULL;
            ClearPadSlotFlags(1);

            if (result == 1) {
                g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
            }
            return 0;
        }
    }

    return -1;
}
