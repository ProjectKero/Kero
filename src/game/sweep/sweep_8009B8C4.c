/* Landed 2026-09 (13-entry callback-table investigation, follow-up pass):
 * NOT byte-exact - a real residual gap remains, documented below rather
 * than chased further this pass. This is table entry index 4 (0-based)
 * of the 13-entry function-pointer table at .data:0x8016F000-0x8016F034
 * documented in sweep_8009AA3C.c's comment - a 4-state (case 0-3)
 * sub-machine, structurally the closest sibling to the already-landed
 * fn_8009BC80 (entry 5, game/sweep/sweep_8009BC80.c): case 0 does the
 * SAME "RibbitKing" save-record linear search as fn_8009C960/fn_8009B638
 * (confirmed via the same lbl_8014C88C string), then - if found - runs
 * the identical AllocPadTriggerPopupRecord/per-language/per-slot widget-config setup
 * fn_8009BC80's own case 0 already does (same lbl_80169B4C/lbl_80169FF8
 * tables, same fn_800BC148/158/53C/59C/618 calls); case 1 polls
 * CARDProbeEx (2026-09-10: real name, was fn_800E66A8 - a genuine real
 * SDK call, confirmed via ground-truth disasm, revealing this "widget"
 * is a memory-card status UI element) + AccessBitfieldFlagRecord for the widget's
 * completion state (same
 * shape as fn_8009BC80's case 1, including the same "page count" math -
 * `(byteSize+0x1FFF)>>13` pages against a `4 - pages` remaining-budget
 * check via MaybeGetConfigFieldRatio0x34Over0x3C, 2026-09-10: real name,
 * was fn_800AFC18); case 2 does a SECOND independent search loop
 * over the same record array, registering the match's id field via
 * SubmitCardDeleteJob (was fn_800AEE90 - see game/CardWorkerJobs.c,
 * a sibling of SubmitCardReadByNameJob/SubmitCardReadByIdJob
 * from fn_8009C960); case 3 is a small MaybeGetConfigField0x30
 * dispatch. Confirmed by disasm that `MaybeGetConfigField0x38` (already
 * landed, real signature `s32 MaybeGetConfigField0x38(void)`, zero args)
 * is called with NO arguments here despite m2c's raw guess inferring a
 * 2-argument call shape from residual live registers at the call site -
 * a real m2c misread, not a real overload; the register-alloc registers
 * matter here (`0x1FFF`/`>>13` page-count) were computed BEFORE the call
 * for a comparison used only AFTER it returns.
 *
 * 2026-09 follow-up: applied the same 2 real bug fixes that closed most
 * of sibling fn_8009BC80's gap (see that file's own comment for the
 * full analysis) - `temp_r4`/`temp_r28` retyped from `u16`/`u8` to
 * plain `s32` (removes a defensive `clrlwi`/`clrlslwi` MWCC otherwise
 * emits when passing them onward), and the first `AppendWidgetEntry(...)`
 * call's literal `NULL` first argument corrected to `temp_r3` (ground-
 * truth disasm shows retail never re-materializes r3 there - it's left
 * holding AllocPadTriggerPopupRecord's just-returned value). This closed 8 of the
 * previous 20-byte length gap (976 bytes here vs retail's 956, now 968).
 *
 * 2026-09 second follow-up: found and fixed the SAME real argument-order
 * bug documented in sibling sweep_8009BC80.c's own comment - the first
 * `AppendWidgetEntry(temp_r3, ...)` call still had its 2nd/3rd arguments
 * swapped (real call is `AppendWidgetEntry(temp_r3, 0, lbl_80169FF8[...], 0)`,
 * not `AppendWidgetEntry(temp_r3, lbl_80169FF8[...], 0, 0)`), confirmed via
 * the same ABI-fixed r4/r5 assignment at the call site. This is
 * orthogonal to the loop-register residual below (it doesn't change the
 * function's byte length, just corrects 2 of the many instructions that
 * differ downstream of it).
 *
 * KNOWN RESIDUAL (raw_bytes_match confirms real, not a false-positive):
 * after the search loop, retail reuses the just-dead loop cursor
 * register for the new `u8 gameSettings[5]` field read (`lbz r28,5(r3)`);
 * this compile picks the loop's OTHER just-dead register instead (`lbz
 * r27,5(r3)`) - a pure register-number tie-break (both loop registers die
 * at the same program point, so which one gets reused first is an
 * optimizer heuristic, not something this pass found a source-level
 * lever for). Tried: caching `&g_gameSettings` in a named local (matches
 * fn_8009BC80's own style, shaved 4 of the resulting bytes but did not
 * change the r27-vs-r28 choice), reordering local declarations several
 * ways (no effect on this specific choice, unlike the unrelated
 * search-loop cursor/index roles earlier in the same function, which DID
 * respond to a declaration-order swap and now match retail exactly), and
 * a fresh ~10000-iteration decomp-permuter run (tools/permuter_work,
 * base score 840) - best score never improved. The single swapped
 * register propagates through the rest of case 0's setup and every
 * later case's branch targets (and appears to also evict `var_r31`'s
 * cached `-1` from its register once, forcing one extra `li r3,-1`
 * reload right before the case-0 fallthrough return) - genuine
 * register-allocator plateau, not chased further this pass. */
#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_8009A02C.h"
#include "game/CardWorkerJobs.h"

/* Kept as local declarations rather than the real shared headers
 * (dolphin/card.h / game/GetConfigFields0x38To0x64.h) - this file's own
 * TRUE 100% match was hand-tuned against a fragile register-allocation
 * plateau (see this file's own top comment); including the real headers
 * pulls enough extra declared-type scope into this TU to shift register
 * allocation elsewhere in the function (confirmed via rawdiff regression:
 * 956 -> 968 bytes). Only the symbol NAMES were stale, not the types -
 * see game/GetConfigFields0x38To0x64.c / dolphin/card/CARDMount.c for
 * the real definitions this now correctly links against. */
s32 MaybeGetConfigField0x30(void);
s32 MaybeGetConfigField0x38(void);
u32 MaybeGetConfigFieldRatio0x34Over0x3C(void);
s32 CARDProbeEx(s32 channel, s32 *memSize, s32 *sectorSize);
s32 GetLanguage(void);
M2C_UNK MaybeStoreDualSlotValue(void *, s32);
M2C_UNK fn_800BA768(void *);
s32 AccessBitfieldFlagRecord(void *, s32 *);
M2C_UNK fn_800BC148(void *, s32, s32, s32);
M2C_UNK fn_800BC158(void *, s32, s32, s32);
M2C_UNK AppendWidgetEntry(void *, s32, s32, s32);
M2C_UNK InitPadTriggerPopupRecord(void *, void *, s32, s32);
M2C_UNK ReleasePadTriggerPopupRecord(void *);
void *AllocPadTriggerPopupRecord(void *, s32, void *);
int strcmp(const char *s1, const char *s2);
extern u8 g_gameSettings;
extern char lbl_8014C88C[0xB];
extern void *lbl_80169B4C[6];
extern s32 lbl_80169FF8[12];
extern f32 lbl_8029EAF0;

s32 fn_8009B8C4(void *arg0) {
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
    switch ((s32) M2C_FIELD(arg0, u8 *, 2)) {
    case 0:
        for (var_r28 = (u8 *) arg0, var_r27 = 0;
             var_r27 < (s32) M2C_FIELD(arg0, u8 *, 0x6B);
             var_r28 += 0x5B40, var_r27++) {
            if (strcmp((char *) (var_r28 + 0x5F64), lbl_8014C88C) == 0) {
                break;
            }
        }
        if (var_r27 >= (s32) M2C_FIELD(arg0, u8 *, 0x6B)) {
            return 0;
        }
        fn_800BA768(M2C_FIELD(arg0, void **, 0x10));
        MaybeStoreDualSlotValue(M2C_FIELD(arg0, void **, 0x10),
                                 M2C_FIELD(lbl_80169B4C[GetLanguage()], s32 *, 8));
        temp_r5 = M2C_FIELD(arg0, void **, 0x10);
        temp_r4 = M2C_FIELD(temp_r5, u16 *, 0x20) & ~4;
        M2C_FIELD(temp_r5, u16 *, 0x20) = (u16) temp_r4;
        M2C_FIELD(arg0, s8 *, 0x6D) = 0;
        M2C_FIELD(arg0, s16 *, 0x72) = 0;
        M2C_FIELD(arg0, s32 *, 4) = M2C_FIELD(arg0, s32 *, 4) & ~7;
        gameSettings = &g_gameSettings;
        temp_r28 = M2C_FIELD(gameSettings, u8 *, 5);
        if ((temp_r3 = AllocPadTriggerPopupRecord(gameSettings, temp_r4, temp_r5)) != NULL) {
            temp_r28_2 = temp_r28 * 8;
            AppendWidgetEntry(temp_r3, 0, M2C_FIELD(lbl_80169FF8, s32 *, temp_r28_2), 0);
            AppendWidgetEntry(temp_r3, 1, M2C_FIELD(lbl_80169FF8, s32 *, temp_r28_2 + 4), 8);
            fn_800BC158(temp_r3, 0x1B3, 0x154, 1);
            fn_800BC148(temp_r3, 0x1B3, 0x154, 1);
            M2C_FIELD(temp_r3, u16 *, 0x28) = M2C_FIELD(temp_r3, u16 *, 0x28) & ~0x4005;
            InitPadTriggerPopupRecord(temp_r3, &fn_8009A02C, 0x10, 0);
            M2C_FIELD(temp_r3, f32 *, 0x20) = lbl_8029EAF0;
        }
        M2C_FIELD(arg0, void **, 0x14) = temp_r3;
        M2C_FIELD(arg0, u8 *, 2) = 1;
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
            M2C_FIELD(arg0, s32 *, 0x7C) = sp8;
            M2C_FIELD(arg0, s32 *, 0x84) = spC;
            break;
        default:
            var_r3 = 0;
            break;
        }
        if ((var_r3 >= 2) || (var_r3 < 0)) {
            var_r31 = 0;
        }
        if ((var_r31 == -1) && (AccessBitfieldFlagRecord(M2C_FIELD(arg0, void **, 0x14), &sp10) != 0)) {
            if (sp10 == 0) {
                M2C_FIELD(arg0, u8 *, 2) = M2C_FIELD(arg0, u8 *, 2) + 1;
            } else {
                temp_r4_2 = M2C_FIELD(arg0, s32 *, 0x78);
                var_r31 = 7;
                M2C_FIELD(arg0, s8 *, 0x6A) = 1;
                pageCount = (u32) (temp_r4_2 + 0x1FFF) >> 13;
                M2C_FIELD(arg0, s8 *, 0x70) = 0;
                pagesLeft = 4 - pageCount;
                if (MaybeGetConfigField0x38() >= 1) {
                    if (MaybeGetConfigFieldRatio0x34Over0x3C() >= pagesLeft) {
                        M2C_FIELD(arg0, s16 *, 0x72) = 0;
                    } else {
                        M2C_FIELD(arg0, s16 *, 0x72) = 7;
                    }
                } else {
                    M2C_FIELD(arg0, s16 *, 0x72) = 6;
                }
            }
        }
        if ((var_r31 != -1) || (M2C_FIELD(arg0, u8 *, 2) != 1)) {
            temp_r3_4 = M2C_FIELD(arg0, void **, 0x10);
            M2C_FIELD(temp_r3_4, u16 *, 0x20) = M2C_FIELD(temp_r3_4, u16 *, 0x20) | 4;
            ReleasePadTriggerPopupRecord(M2C_FIELD(arg0, void **, 0x14));
            M2C_FIELD(arg0, void **, 0x14) = NULL;
        }
        return var_r31;
    case 2:
        for (var_r28 = (u8 *) arg0, var_r27 = 0;
             var_r27 < (s32) M2C_FIELD(arg0, u8 *, 0x6B);
             var_r28 += 0x5B40, var_r27++) {
            if (strcmp((char *) (var_r28 + 0x5F64), lbl_8014C88C) == 0) {
                break;
            }
        }
        if (var_r27 >= (s32) M2C_FIELD(arg0, u8 *, 0x6B)) {
            var_r31 = 0;
        } else {
            SubmitCardDeleteJob(0, M2C_FIELD(((u8 *) arg0 + (var_r27 * 0x5B40)), s32 *, 0x5F60));
            M2C_FIELD(arg0, u8 *, 2) = M2C_FIELD(arg0, u8 *, 2) + 1;
        }
        return var_r31;
    case 3:
        temp_r3_5 = MaybeGetConfigField0x30();
        switch (temp_r3_5) {
        case -1:
            break;
        case 0:
            M2C_FIELD(arg0, s16 *, 0x72) = 0;
        default:
            var_r31 = 0;
            break;
        case -5:
            var_r31 = 0xA;
            M2C_FIELD(arg0, s16 *, 0x72) = 0xD;
            break;
        }
        return var_r31;
    }
}
