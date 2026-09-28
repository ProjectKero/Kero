/* Landed 2026-09 (13-entry callback-table investigation, follow-up pass):
 * confirmed TRUE 100% via disasm-verified compile - the one real fix
 * needed over m2c's raw guess was a void*-arithmetic illegal-type
 * compile error: `arg0 + 0x2D49E0` needs an explicit (s8 *) cast (the
 * asm is a genuine addis/addi pair adding a large constant offset to
 * arg0, not an absolute address load - r31/arg0 is the addis base
 * register, not r0).
 *
 * This is table entry index 0 (0-based) of the 13-entry function-pointer
 * table at .data:0x8016F000-0x8016F034 documented in sweep_8009AA3C.c's
 * comment. Shares the same "one-time init (guarded by `subStep`), then dispatch on GetCardWorkerResult() to pick
 * the next `messageKind` and a return status code" shape as every other
 * decompiled entry in this table (see sweep_8009B51C.c/sweep_8009CCE8.c
 * for the sibling entries). The one-time init call is
 * SubmitCardMountJob(0, arg0->workArea) (was `fn_800AF118` - see
 * game/CardWorkerJobs.c), mounting the memory card into the CARD work
 * area embedded in the save-screen state. */
#include <dolphin/types.h>
#include "game/GetCardWorkerResult.h"
#include "game/SaveSlotSelectState.h"
#include "game/CardWorkerJobs.h"


s32 fn_8009CDCC(SaveSlotSelectState *arg0) {
    s32 temp_r3;

    if (arg0->subStep == 0) {
        SubmitCardMountJob(0, arg0->workArea);
        arg0->subStep = 1;
    }
    temp_r3 = GetCardWorkerResult();
    switch (temp_r3) {
    case 0:
        arg0->messageKind = 0;
        arg0->cardMounted = 1;
        return 5;
    case -6:
        arg0->messageKind = 2;
        return 9;
    case -13:
        arg0->messageKind = 2;
        return 9;
    case -3:
        arg0->messageKind = 1;
    default:
        return 0;
    case -2:
        arg0->messageKind = 5;
        return 7;
    case -5:
    case -128:
        arg0->messageKind = 4;
        return 7;
    case -1:
        return -1;
    }
}
