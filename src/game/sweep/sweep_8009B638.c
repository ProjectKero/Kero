/* Memory Card Manager: entry 8 of the 13-entry state table at
 * .data:0x8016F000 (see sweep_8009AA3C.c), the "Erase Ribbit King save
 * data?" prompt. Builds the popup from lbl_80169B4C[language]'s +0x2C
 * message and the lbl_80169FF8 line pair, then polls CARDProbeEx and
 * AccessBitfieldFlagRecord; confirming clears the selected slot's "KD"
 * magic in g_saveDataBuffer. */
#include <dolphin/types.h>
#include "game/AppendWidgetEntry.h"
#include "game/TextLinePair.h"
#include <dolphin/card.h>
#include "m2c_macros.h"
#include "game/MemoryCardConfigContext.h"
#include "game/GameSettings.h"
#include "game/fn_8009A02C.h"
#include "game/InitPadTriggerPopupRecord.h"
#include "game/GetLanguage.h"

M2C_UNK MaybeStoreDualSlotValue(void *, s32);
M2C_UNK fn_800BA768(void *);
s32 AccessBitfieldFlagRecord(void *, s32 *);
M2C_UNK fn_800BC148(void *, s32, s32, s32);
M2C_UNK fn_800BC158(void *, s32, s32, s32);
M2C_UNK ReleasePadTriggerPopupRecord(void *);
void *AllocPadTriggerPopupRecord(void *, s32, void *);
extern void *lbl_80169B4C[6];
extern u8 g_saveDataBuffer[0x418];
extern const f32 lbl_8029EAF0;

s32 fn_8009B638(MemoryCardConfigContext *arg0) {
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r29_2;
    s32 temp_r3_2;
    s32 var_r29;
    s32 var_r3;
    u8 temp_r4_2;
    void *new_var[2];
    void *temp_r3_3;
    s32 temp_r29;
    void *gameSettings;
    s32 temp_r4;

    if (arg0->unk02 == 0) {
        fn_800BA768(arg0->ptr10);
        MaybeStoreDualSlotValue(arg0->ptr10,
                                 M2C_FIELD(lbl_80169B4C[GetLanguage()], s32 *, 0x2C));
        new_var[0] = arg0->ptr10;
        temp_r4 = M2C_FIELD(new_var[0], u16 *, 0x20) & ~4;
        M2C_FIELD(new_var[0], u16 *, 0x20) = (u16) temp_r4;
        arg0->unk6D = 0;
        arg0->subState = 0;
        arg0->flags = arg0->flags & ~0xE;
        arg0->flags = arg0->flags | 0x30;
        gameSettings = &g_gameSettings;
        temp_r29 = M2C_FIELD(gameSettings, u8 *, 5);
        if ((new_var[1] = AllocPadTriggerPopupRecord(gameSettings, temp_r4, new_var[0])) != NULL) {
            AppendWidgetEntry(new_var[1], 0, lbl_80169FF8[temp_r29].line0, 0);
            AppendWidgetEntry(new_var[1], 1, lbl_80169FF8[temp_r29].line1, 8);
            fn_800BC158(new_var[1], 0x1B3, 0x154, 1);
            fn_800BC148(new_var[1], 0x1B3, 0x154, 1);
            M2C_FIELD(new_var[1], u16 *, 0x28) = M2C_FIELD(new_var[1], u16 *, 0x28) & ~0x4005;
            InitPadTriggerPopupRecord(new_var[1], &fn_8009A02C, 0x10, 0);
            M2C_FIELD(new_var[1], f32 *, 0x20) = lbl_8029EAF0;
        }
        arg0->ptr14 = new_var[1];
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
    if ((var_r29 == -1) && (AccessBitfieldFlagRecord(arg0->ptr14, &sp10) != 0)) {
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
        ReleasePadTriggerPopupRecord(arg0->ptr14);
        arg0->ptr14 = NULL;
    }
    return var_r29;
}
