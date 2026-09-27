/* Memory Card Manager: entry 4 of the 13-entry state table at
 * .data:0x8016F000 (see sweep_8009AA3C.c), a 4-state sub-machine:
 *  0: finds the "RibbitKing" save record (lbl_8014C88C) and builds the same
 *     popup as fn_8009BC80's case 0;
 *  1: polls CARDProbeEx and GetPadTriggerPopupResult, checking the record's
 *     page count ((byteSize + 0x1FFF) >> 13) against 4 minus the pages in use
 *     (GetConfigFieldRatio0x34Over0x3C);
 *  2: finds the record again and submits SubmitCardDeleteJob;
 *  3: dispatches on GetCardWorkerResult. */
#include <dolphin/types.h>
#include "game/PadTriggerPopup.h"
#include "game/TextLinePair.h"
#include "m2c_macros.h"
#include "game/MemoryCardConfigContext.h"
#include "game/MemoryCardConfirmPopup.h"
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
s32 GetConfigField0x38(void);
u32 GetConfigFieldRatio0x34Over0x3C(void);
s32 CARDProbeEx(s32 channel, s32 *memSize, s32 *sectorSize);
M2C_UNK StoreDualSlotValue(void *, s32);
M2C_UNK fn_800BA768(void *);
int strcmp(const char *s1, const char *s2);
extern char lbl_8014C88C[0xB];
extern void *lbl_80169B4C[6];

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
    void *temp_r3_4;
    void *temp_r5;
    u8 *var_r28;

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
        StoreDualSlotValue(arg0->ptr10,
                                 M2C_FIELD(lbl_80169B4C[GetLanguage()], s32 *, 8));
        temp_r5 = arg0->ptr10;
        temp_r4 = M2C_FIELD(temp_r5, u16 *, 0x20) & ~4;
        M2C_FIELD(temp_r5, u16 *, 0x20) = (u16) temp_r4;
        arg0->unk6D = 0;
        arg0->subState = 0;
        arg0->flags = arg0->flags & ~7;
        arg0->popup = OpenMemoryCardConfirmPopup(0, 8);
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
        if ((var_r31 == -1) && (GetPadTriggerPopupResult(arg0->popup, &sp10) != 0)) {
            if (sp10 == 0) {
                arg0->unk02 = arg0->unk02 + 1;
            } else {
                temp_r4_2 = arg0->unk78;
                var_r31 = 7;
                arg0->firstTouch = 1;
                pageCount = (u32) (temp_r4_2 + 0x1FFF) >> 13;
                arg0->unk70 = 0;
                pagesLeft = 4 - pageCount;
                if (GetConfigField0x38() >= 1) {
                    if (GetConfigFieldRatio0x34Over0x3C() >= pagesLeft) {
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
            ReleasePadTriggerPopupRecord(arg0->popup);
            arg0->popup = NULL;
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
            SubmitCardDeleteJob(0, M2C_FIELD(arg0, s32 *, var_r27 * 0x5B40 + 0x5F60));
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
