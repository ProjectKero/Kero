/* Landed 2026-09 (13-entry callback-table investigation, follow-up pass):
 * confirmed TRUE 100% via disasm-verified compile (not a raw m2c guess -
 * m2c's own output needed a real fix: the "return 2 if field[1] != 0xC
 * else 0" branchless expression at the end of case 0 decompiles to a
 * different (still-correct-looking) bit trick than what MWCC actually
 * emits for `(x == 0xC) ? 0 : 2` - had to derive the real boolean sense
 * by hand-tracing the andc/nor/srawi sequence against retail's own
 * bytes). Also needed BOOL (not m2c's guessed u8/s8) for g_resetHandled,
 * matching its real declaration in game/main.c.
 *
 * This is table entry index 9 (0-based) of the 13-entry function-pointer
 * table at .data:0x8016F000-0x8016F034 documented in sweep_8009AA3C.c's
 * comment. Shares the same "one-time init (guarded by `subStep`), then dispatch on GetCardWorkerResult() to pick
 * the next `messageKind` and a return status code" shape as every other
 * decompiled entry in this table. It builds the save file with
 * PrepareSaveCardFile and writes `cardStat`/`cardFile` with
 * SubmitCardWriteByNameJob (was fn_800AEC74). */
#include <dolphin/types.h>
#include "game/GetCardWorkerResult.h"
#include "game/SaveSlotSelectState.h"
#include "game/PrepareSaveCardFile.h"


#include "game/CardWorkerJobs.h"
#include "main.h"

s32 fn_8009B51C(SaveSlotSelectState *arg0) {
    s32 temp_r3_2;
    u8 temp_r3;

    if (arg0->subStep == 0) {
        arg0->flags = arg0->flags & ~0x26;
        arg0->prevMessageKind = 0;
        if (arg0->deleteMode != 0) {
            arg0->messageKind = 0x13;
        } else {
            arg0->messageKind = 0x10;
        }
        PrepareSaveCardFile(arg0);
        g_resetHandled = TRUE;
        SubmitCardWriteByNameJob(0, &arg0->cardStat, &arg0->cardFile);
        arg0->subStep = 1;
    }
    temp_r3_2 = GetCardWorkerResult();
    switch (temp_r3_2) {
    case 0:
        arg0->messageKind = 0;
        g_resetHandled = FALSE;
        temp_r3 = arg0->prevPhase;
        return (temp_r3 == 0xC) ? 0 : 2;
    case -3:
        g_resetHandled = FALSE;
        arg0->messageKind = 1;
        return 0;
    default:
        arg0->messageKind = 0xB;
        g_resetHandled = FALSE;
        return 0xA;
    case -1:
        return -1;
    }
}
