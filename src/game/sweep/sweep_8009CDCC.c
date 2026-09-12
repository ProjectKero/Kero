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
 * comment. Shares the same "one-time init (guarded by the byte flag at
 * +2), then dispatch on MaybeGetConfigField0x30() to pick the next
 * sub-state (+0x72) and a return status code" shape as every other
 * decompiled entry in this table (see sweep_8009B51C.c/sweep_8009CCE8.c
 * for the sibling entries). The one-time init call is
 * MaybeSubmitCardMountJob(0, arg0+0x2D49E0) (was `fn_800AF118` - see
 * game/CardWorkerJobs.c), mounting the memory card into a work area
 * embedded in this save-screen state (+0x2D49E0 here, +0x520 for entry
 * 1, +0x4A0 for entry 9 - each entry's own work-area slot in the same
 * large per-phase state blob). */
#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/CardWorkerJobs.h"

s32 MaybeGetConfigField0x30(void);

s32 fn_8009CDCC(void *arg0) {
    s32 temp_r3;

    if (M2C_FIELD(arg0, u8 *, 2) == 0) {
        MaybeSubmitCardMountJob(0, (CARDMemoryCard *) ((s8 *) arg0 + 0x2D49E0));
        M2C_FIELD(arg0, u8 *, 2) = 1;
    }
    temp_r3 = MaybeGetConfigField0x30();
    switch (temp_r3) {
    case 0:
        M2C_FIELD(arg0, s16 *, 0x72) = 0;
        M2C_FIELD(arg0, s8 *, 0x6C) = 1;
        return 5;
    case -6:
        M2C_FIELD(arg0, s16 *, 0x72) = 2;
        return 9;
    case -13:
        M2C_FIELD(arg0, s16 *, 0x72) = 2;
        return 9;
    case -3:
        M2C_FIELD(arg0, s16 *, 0x72) = 1;
    default:
        return 0;
    case -2:
        M2C_FIELD(arg0, s16 *, 0x72) = 5;
        return 7;
    case -5:
    case -128:
        M2C_FIELD(arg0, s16 *, 0x72) = 4;
        return 7;
    case -1:
        return -1;
    }
}
