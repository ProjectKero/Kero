/* Memory Card Manager: entry 4 of the 13-entry state table at
 * .data:0x8016F000 (see sweep_8009AA3C.c), a 4-state sub-machine:
 *  0: finds the "RibbitKing" save record (lbl_8014C88C) and builds the same
 *     popup as fn_8009BC80's case 0;
 *  1: polls CARDProbeEx and AccessBitfieldFlagRecord, checking the record's
 *     page count ((byteSize + 0x1FFF) >> 13) against 4 minus the pages in use
 *     (MaybeGetConfigFieldRatio0x34Over0x3C);
 *  2: finds the record again and submits SubmitCardDeleteJob;
 *  3: dispatches on GetCardWorkerResult. */
#include <dolphin/types.h>
#include "game/AppendWidgetEntry.h"
#include "game/TextLinePair.h"
#include "m2c_macros.h"
#include "game/MemoryCardConfigContext.h"
#include "game/fn_8009A02C.h"
#include "game/CardWorkerJobs.h"
#include "game/GameSettings.h"
#include "game/GetLanguage.h"

/* Kept as local declarations rather than the real shared headers
 * (dolphin/card.h / game/GetConfigFields0x38To0x64.h) - this file's own
 * TRUE 100% match was hand-tuned against a fragile register-allocation
 * plateau (see this file's own top comment); including the real headers
 * pulls enough extra declared-type scope into this TU to shift register
 * allocation elsewhere in the function (confirmed via rawdiff regression:
 * 956 -> 968 bytes). Only the symbol NAMES were stale, not the types -
 * see game/GetConfigFields0x38To0x64.c / dolphin/card/CARDMount.c for
 * the real definitions this now correctly links against. */
s32 GetCardWorkerResult(void);
s32 MaybeGetConfigField0x38(void);
u32 MaybeGetConfigFieldRatio0x34Over0x3C(void);
s32 CARDProbeEx(s32 channel, s32 *memSize, s32 *sectorSize);
M2C_UNK MaybeStoreDualSlotValue(void *, s32);
M2C_UNK fn_800BA768(void *);
s32 AccessBitfieldFlagRecord(void *, s32 *);
M2C_UNK fn_800BC148(void *, s32, s32, s32);
M2C_UNK fn_800BC158(void *, s32, s32, s32);
M2C_UNK InitPadTriggerPopupRecord(void *, void *, s32, s32);
M2C_UNK ReleasePadTriggerPopupRecord(void *);
void *AllocPadTriggerPopupRecord(void *, s32, void *);
int strcmp(const char *s1, const char *s2);
extern char lbl_8014C88C[0xB];
extern void *lbl_80169B4C[6];
extern const f32 lbl_8029EAF0;

s32 fn_8009B8C4(MemoryCardConfigContext *arg0) {
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r28_2;
    s32 temp_r3_2;
    s32 temp_r3_5;
    s32 temp_r4_2;
    u32 pageCount;
    u32 pagesLeft;
    s32 var_r27;
    s32 var_r31;
    s32 var_r3;
    s32 temp_r4;
    void *temp_r3;
    void *temp_r3_4;
    void *temp_r5;
    u8 *var_r28;
    void *gameSettings;
    s32 temp_r28;

    var_r31 = -1;
    switch ((s32) arg0->unk02) {
    case 0:
        for (var_r28 = (u8 *) arg0, var_r27 = 0;
             var_r27 < (s32) arg0->unk6B;
             var_r28 += 0x5B40, var_r27++) {
            if (strcmp((char *) (var_r28 + 0x5F64), lbl_8014C88C) == 0) {
                break;
            }
        }
        if (var_r27 >= (s32) arg0->unk6B) {
            return 0;
        }
        fn_800BA768(arg0->ptr10);
        MaybeStoreDualSlotValue(arg0->ptr10,
                                 M2C_FIELD(lbl_80169B4C[GetLanguage()], s32 *, 8));
        temp_r5 = arg0->ptr10;
        temp_r4 = M2C_FIELD(temp_r5, u16 *, 0x20) & ~4;
        M2C_FIELD(temp_r5, u16 *, 0x20) = (u16) temp_r4;
        arg0->unk6D = 0;
        arg0->subState = 0;
        arg0->flags = arg0->flags & ~7;
        gameSettings = &g_gameSettings;
        temp_r28 = M2C_FIELD(gameSettings, u8 *, 5);
        if ((temp_r3 = AllocPadTriggerPopupRecord(gameSettings, temp_r4, temp_r5)) != NULL) {
            AppendWidgetEntry(temp_r3, 0, lbl_80169FF8[temp_r28].line0, 0);
            AppendWidgetEntry(temp_r3, 1, lbl_80169FF8[temp_r28].line1, 8);
            fn_800BC158(temp_r3, 0x1B3, 0x154, 1);
            fn_800BC148(temp_r3, 0x1B3, 0x154, 1);
            M2C_FIELD(temp_r3, u16 *, 0x28) = M2C_FIELD(temp_r3, u16 *, 0x28) & ~0x4005;
            InitPadTriggerPopupRecord(temp_r3, &fn_8009A02C, 0x10, 0);
            M2C_FIELD(temp_r3, f32 *, 0x20) = lbl_8029EAF0;
        }
        arg0->ptr14 = temp_r3;
        arg0->unk02 = 1;
    default:
        return var_r31;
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
                temp_r4_2 = arg0->unk78;
                var_r31 = 7;
                arg0->firstTouch = 1;
                pageCount = (u32) (temp_r4_2 + 0x1FFF) >> 13;
                arg0->unk70 = 0;
                pagesLeft = 4 - pageCount;
                if (MaybeGetConfigField0x38() >= 1) {
                    if (MaybeGetConfigFieldRatio0x34Over0x3C() >= pagesLeft) {
                        arg0->subState = 0;
                    } else {
                        arg0->subState = 7;
                    }
                } else {
                    arg0->subState = 6;
                }
            }
        }
        if ((var_r31 != -1) || (arg0->unk02 != 1)) {
            temp_r3_4 = arg0->ptr10;
            M2C_FIELD(temp_r3_4, u16 *, 0x20) = M2C_FIELD(temp_r3_4, u16 *, 0x20) | 4;
            ReleasePadTriggerPopupRecord(arg0->ptr14);
            arg0->ptr14 = NULL;
        }
        return var_r31;
    case 2:
        for (var_r28 = (u8 *) arg0, var_r27 = 0;
             var_r27 < (s32) arg0->unk6B;
             var_r28 += 0x5B40, var_r27++) {
            if (strcmp((char *) (var_r28 + 0x5F64), lbl_8014C88C) == 0) {
                break;
            }
        }
        if (var_r27 >= (s32) arg0->unk6B) {
            var_r31 = 0;
        } else {
            SubmitCardDeleteJob(0, M2C_FIELD(((u8 *) arg0 + (var_r27 * 0x5B40)), s32 *, 0x5F60));
            arg0->unk02 = arg0->unk02 + 1;
        }
        return var_r31;
    case 3:
        temp_r3_5 = GetCardWorkerResult();
        switch (temp_r3_5) {
        case -1:
            break;
        case 0:
            arg0->subState = 0;
        default:
            var_r31 = 0;
            break;
        case -5:
            var_r31 = 0xA;
            arg0->subState = 0xD;
            break;
        }
        return var_r31;
    }
}
