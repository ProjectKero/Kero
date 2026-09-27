/* Memory Card Manager: entry 11 of the 13-entry state table at
 * .data:0x8016F000 (see sweep_8009AA3C.c). The popup setup of
 * fn_8009BC80's case 0 (message at lbl_80169B4C[language] + 0x20) followed
 * directly by its poll, with no sub-state. */
#include <dolphin/types.h>
#include "game/PadTriggerPopup.h"
#include "game/TextLinePair.h"
#include <dolphin/card.h>
#include "m2c_macros.h"
#include "game/MemoryCardConfigContext.h"
#include "game/MemoryCardConfirmPopup.h"
#include "game/GameSettings.h"
#include "game/GetLanguage.h"

M2C_UNK StoreDualSlotValue(void *, s32);
M2C_UNK fn_800BA768(void *);
extern void *lbl_80169B4C[6];

s32 fn_8009BF64(MemoryCardConfigContext *arg0) {
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r28_2;
    s32 temp_r3_2;
    s32 var_r31;
    s32 var_r3;
    s32 temp_r4;
    void *temp_r3_3;
    void *temp_r5;

    var_r31 = -1;
    if (arg0->unk02 == 0) {
        fn_800BA768(arg0->ptr10);
        StoreDualSlotValue(arg0->ptr10,
                                 M2C_FIELD(lbl_80169B4C[GetLanguage()], s32 *, 0x20));
        temp_r5 = arg0->ptr10;
        temp_r4 = M2C_FIELD(temp_r5, u16 *, 0x20) & ~4;
        M2C_FIELD(temp_r5, u16 *, 0x20) = (u16) temp_r4;
        arg0->unk6D = 0;
        arg0->subState = 0;
        arg0->flags = arg0->flags & ~7;
        arg0->popup = OpenMemoryCardConfirmPopup(0, 8);
        arg0->unk02 = 1;
    }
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
    if ((var_r3 != 0) && (arg0->mode != var_r3)) {
        var_r31 = 0;
    }
    if ((var_r31 == -1) && (GetPadTriggerPopupResult(arg0->popup, &sp10) != 0)) {
        if (sp10 == 0) {
            var_r31 = 2;
        } else {
            var_r31 = 0;
        }
    }
    if (var_r31 != -1) {
        temp_r3_3 = arg0->ptr10;
        M2C_FIELD(temp_r3_3, u16 *, 0x20) = M2C_FIELD(temp_r3_3, u16 *, 0x20) | 4;
        ReleasePadTriggerPopupRecord(arg0->popup);
        arg0->popup = NULL;
    }
    return var_r31;
}
