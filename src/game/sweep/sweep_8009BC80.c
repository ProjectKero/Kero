/* Memory Card Manager: entry 5 of the 13-entry state table at
 * .data:0x8016F000 (see sweep_8009AA3C.c), a 4-state sub-machine with its
 * own state byte at +2: case 0 builds the popup from
 * lbl_80169B4C[language]'s +0x4 message and the lbl_80169FF8 line pair,
 * case 1 polls CARDProbeEx and AccessBitfieldFlagRecord, cases 2 and 3
 * advance the state. */
#include <dolphin/types.h>
#include "game/AppendWidgetEntry.h"
#include "game/TextLinePair.h"
#include <dolphin/card.h>
#include "m2c_macros.h"
#include "game/MemoryCardConfigContext.h"
#include "game/fn_8009A02C.h"
#include "game/CardWorkerJobs.h"
#include "game/InitPadTriggerPopupRecord.h"
#include "game/GameSettings.h"
#include "game/GetLanguage.h"

s32 GetCardWorkerResult(void);
M2C_UNK MaybeStoreDualSlotValue(void *, s32);
M2C_UNK fn_800BA768(void *);
s32 AccessBitfieldFlagRecord(void *, s32 *);
M2C_UNK fn_800BC148(void *, s32, s32, s32);
M2C_UNK fn_800BC158(void *, s32, s32, s32);
M2C_UNK ReleasePadTriggerPopupRecord(void *);
void *AllocPadTriggerPopupRecord(void *, s32, void *);
extern void *lbl_80169B4C[6];
extern const f32 lbl_8029EAF0;

s32 fn_8009BC80(MemoryCardConfigContext *arg0) {
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r28_2;
    s32 temp_r3_2;
    s32 temp_r3_4;
    s32 var_r31;
    s32 var_r3;
    s32 temp_r4;
    u8 temp_r0;
    s32 temp_r28;
    void *gameSettings;
    void *new_var[2];
    void *temp_r5;

    var_r31 = -1;
    temp_r0 = arg0->unk02;
    switch ((s32) temp_r0) {
    case 0:
        fn_800BA768(arg0->ptr10);
        MaybeStoreDualSlotValue(arg0->ptr10,
                                 M2C_FIELD(lbl_80169B4C[GetLanguage()], s32 *, 4));
        temp_r5 = arg0->ptr10;
        temp_r4 = M2C_FIELD(temp_r5, u16 *, 0x20) & ~4;
        M2C_FIELD(temp_r5, u16 *, 0x20) = (u16) temp_r4;
        arg0->unk6D = 0;
        arg0->subState = 0;
        arg0->flags = arg0->flags & ~7;
        gameSettings = &g_gameSettings;
        temp_r28 = M2C_FIELD(gameSettings, u8 *, 5);
        if ((new_var[1] = AllocPadTriggerPopupRecord(gameSettings, temp_r4, temp_r5)) != NULL) {
            AppendWidgetEntry(new_var[1], 0, lbl_80169FF8[temp_r28].line0, 0);
            AppendWidgetEntry(new_var[1], 1, lbl_80169FF8[temp_r28].line1, 8);
            fn_800BC158(new_var[1], 0x1B3, 0x154, 1);
            fn_800BC148(new_var[1], 0x1B3, 0x154, 1);
            M2C_FIELD(new_var[1], u16 *, 0x28) = M2C_FIELD(new_var[1], u16 *, 0x28) & ~0x4005;
            InitPadTriggerPopupRecord(new_var[1], &fn_8009A02C, 0x10, 0);
            M2C_FIELD(new_var[1], f32 *, 0x20) = lbl_8029EAF0;
        }
        arg0->ptr14 = new_var[1];
        arg0->unk02 = 1;
        break;
    case 1:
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
        if ((var_r3 >= 2) || (var_r3 < 0)) {
            var_r31 = 0;
        }
        if ((var_r31 == -1) && (AccessBitfieldFlagRecord(arg0->ptr14, &sp10) != 0)) {
            if (sp10 == 0) {
                arg0->unk02 = arg0->unk02 + 1;
            } else {
                var_r31 = 7;
                arg0->flags = arg0->flags | 0x20000;
            }
        }
        if ((var_r31 != -1) || (arg0->unk02 != 1)) {
            new_var[0] = arg0->ptr10;
            M2C_FIELD(new_var[0], u16 *, 0x20) = M2C_FIELD(new_var[0], u16 *, 0x20) | 4;
            ReleasePadTriggerPopupRecord(arg0->ptr14);
            arg0->ptr14 = NULL;
        }
        break;
    case 2:
        SubmitCardFormatJob(0);
        arg0->subState = 8;
        arg0->unk02 = arg0->unk02 + 1;
        break;
    case 3:
        temp_r3_4 = GetCardWorkerResult();
        switch (temp_r3_4) {
        case -1:
            break;
        case 0:
        case -3:
            var_r31 = 0;
            arg0->subState = 0;
            break;
        default:
            var_r31 = 0xA;
            arg0->subState = 0xE;
            break;
        }
        break;
    }
    return var_r31;
}
