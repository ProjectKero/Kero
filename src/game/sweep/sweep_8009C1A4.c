/* Memory Card Manager: entry 10 of the 13-entry state table at
 * .data:0x8016F000 (see sweep_8009AA3C.c). fn_8009BF64's setup with the
 * message at lbl_80169B4C[language] + 0x24 and the two lines' flags
 * swapped, then a two-switch cascade on the poll result plus an
 * `arg0->+4 & 0x1F0000` check on completion.
 *
 * NonMatching: register allocation differs throughout (retail keeps arg0 in
 * r30 and hoists `li r31, -1` into the prologue). */
#include <dolphin/types.h>
#include "game/AppendWidgetEntry.h"
#include "game/TextLinePair.h"
#include <dolphin/card.h>
#include "m2c_macros.h"
#include "game/MemoryCardConfigContext.h"
#include "game/fn_8009A02C.h"
#include "game/InitPadTriggerPopupRecord.h"
#include "game/GameSettings.h"
#include "game/GetLanguage.h"

M2C_UNK MaybeStoreDualSlotValue(void *, s32);
M2C_UNK fn_800BA768(void *);
s32 AccessBitfieldFlagRecord(void *, s32 *);
M2C_UNK fn_800BC148(void *, s32, s32, s32);
M2C_UNK fn_800BC158(void *, s32, s32, s32);
M2C_UNK ReleasePadTriggerPopupRecord(void *);
void *AllocPadTriggerPopupRecord(void *, s32, void *);
extern void *lbl_80169B4C[6];
extern const f32 lbl_8029EAF0;

s32 fn_8009C1A4(MemoryCardConfigContext *arg0) {
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r28_2;
    s32 temp_r3_2;
    s32 var_r31;
    s32 var_r3;
    s32 temp_r4;
    void *temp_r3;
    s32 temp_r28;
    void *gameSettings;
    void *temp_r3_3;
    void *temp_r5;

    var_r31 = -1;
    if (arg0->unk02 == 0) {
        fn_800BA768(arg0->ptr10);
        MaybeStoreDualSlotValue(arg0->ptr10,
                                 M2C_FIELD(lbl_80169B4C[GetLanguage()], s32 *, 0x24));
        temp_r5 = arg0->ptr10;
        temp_r4 = M2C_FIELD(temp_r5, u16 *, 0x20) & ~4;
        M2C_FIELD(temp_r5, u16 *, 0x20) = (u16) temp_r4;
        arg0->unk6D = 0;
        arg0->subState = 0;
        arg0->flags = arg0->flags & ~7;
        gameSettings = &g_gameSettings;
        temp_r28 = M2C_FIELD(gameSettings, u8 *, 5);
        if ((temp_r3 = AllocPadTriggerPopupRecord(gameSettings, temp_r4, temp_r5)) != NULL) {
            AppendWidgetEntry(temp_r3, 0, lbl_80169FF8[temp_r28].line0, 8);
            AppendWidgetEntry(temp_r3, 1, lbl_80169FF8[temp_r28].line1, 0);
            fn_800BC158(temp_r3, 0x1B3, 0x154, 1);
            fn_800BC148(temp_r3, 0x1B3, 0x154, 1);
            M2C_FIELD(temp_r3, u16 *, 0x28) = M2C_FIELD(temp_r3, u16 *, 0x28) & ~0x4005;
            InitPadTriggerPopupRecord(temp_r3, &fn_8009A02C, 0x10, 0);
            M2C_FIELD(temp_r3, f32 *, 0x20) = lbl_8029EAF0;
        }
        arg0->ptr14 = temp_r3;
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
    switch (var_r3) {
    case 3:
        arg0->subState = 1;
        /* fallthrough */
    default:
    case 2:
        var_r31 = 0;
        break;
    }
    if ((var_r31 == -1) && (AccessBitfieldFlagRecord(arg0->ptr14, &sp10) != 0)) {
        if (sp10 == 0) {
            var_r31 = 0xD;
        } else if (arg0->flags & 0x1F0000) {
            var_r31 = 0xF;
        } else {
            var_r31 = 2;
        }
    }
    if (var_r31 != -1) {
        temp_r3_3 = arg0->ptr10;
        M2C_FIELD(temp_r3_3, u16 *, 0x20) = M2C_FIELD(temp_r3_3, u16 *, 0x20) | 4;
        ReleasePadTriggerPopupRecord(arg0->ptr14);
        arg0->ptr14 = NULL;
    }
    return var_r31;
}
