/* Memory Card Manager: entry 8 of the 13-entry state table at
 * .data:0x8016F000 (see sweep_8009AA3C.c), the "Erase Ribbit King save
 * data?" prompt. Builds the popup from lbl_80169B4C[language]'s +0x2C
 * message and the lbl_80169FF8 line pair, then polls CARDProbeEx and
 * GetPadTriggerPopupResult; confirming clears the selected slot's "KD"
 * magic in g_saveDataBuffer. */
#include <dolphin/types.h>
#include "game/PadTriggerPopup.h"
#include "game/TextLinePair.h"
#include <dolphin/card.h>
#include "m2c_macros.h"
#include "game/MemoryCardConfigContext.h"
#include "game/GameSettings.h"
#include "game/MemoryCardConfirmPopup.h"
#include "game/GetLanguage.h"

M2C_UNK StoreDualSlotValue(void *, s32);
M2C_UNK fn_800BA768(void *);
extern void *lbl_80169B4C[6];
extern u8 g_saveDataBuffer[0x418];

s32 fn_8009B638(MemoryCardConfigContext *arg0) {
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r29_2;
    s32 temp_r3_2;
    s32 var_r29;
    s32 var_r3;
    u8 temp_r4_2;
    void *widget;
    void *temp_r3_3;
    s32 temp_r4;

    if (arg0->unk02 == 0) {
        fn_800BA768(arg0->ptr10);
        StoreDualSlotValue(arg0->ptr10,
                                 M2C_FIELD(lbl_80169B4C[GetLanguage()], s32 *, 0x2C));
        widget = arg0->ptr10;
        temp_r4 = M2C_FIELD(widget, u16 *, 0x20) & ~4;
        M2C_FIELD(widget, u16 *, 0x20) = (u16) temp_r4;
        arg0->unk6D = 0;
        arg0->subState = 0;
        arg0->flags = arg0->flags & ~0xE;
        arg0->flags = arg0->flags | 0x30;
        arg0->popup = OpenMemoryCardConfirmPopup(0, 8);
        arg0->unk6F = 1;
        arg0->unk02 = 1U;
    }
    var_r29 = -1;
    temp_r3_2 = CARDProbeEx(0, &sp8, &spC);
    switch (temp_r3_2) {
    case -1:
        var_r3 = 0;
        break;
    case -128:
    case -3:
        var_r3 = 3;
        break;
    case -2:
        var_r3 = 2;
        break;
    case 0:
        var_r3 = 1;
        arg0->unk7C = sp8;
        arg0->unk84 = spC;
        break;
    default:
        var_r3 = 0;
        break;
    }
    if ((var_r3 != 1) && (var_r3 != 0)) {
        var_r29 = 0;
    }
    if ((var_r29 == -1) && (GetPadTriggerPopupResult(arg0->popup, &sp10) != 0)) {
        if (sp10 == 0) {
            temp_r4_2 = arg0->selectedSlot;
            var_r29 = 0xD;
            M2C_FIELD(g_saveDataBuffer, u8 *, 0x11) = M2C_FIELD(g_saveDataBuffer, u8 *, 0x11) & ~(1 << temp_r4_2);
            M2C_FIELD((g_saveDataBuffer + (temp_r4_2 << 8)), s16 *, 0x18) = 0;
        } else {
            var_r29 = 0;
        }
    }
    if (var_r29 != -1) {
        temp_r3_3 = arg0->ptr10;
        M2C_FIELD(temp_r3_3, u16 *, 0x20) = M2C_FIELD(temp_r3_3, u16 *, 0x20) | 4;
        ReleasePadTriggerPopupRecord(arg0->popup);
        arg0->popup = NULL;
    }
    return var_r29;
}
