/* Landed 2026-09 (13-entry callback-table investigation, follow-up pass):
 * confirmed TRUE 100% via disasm-verified compile (not a raw m2c guess -
 * m2c's own output needed a real fix: the "return 2 if field[1] != 0xC
 * else 0" branchless expression at the end of case 0 decompiles to a
 * different (still-correct-looking) bit trick than what MWCC actually
 * emits for `(x == 0xC) ? 0 : 2` - had to derive the real boolean sense
 * by hand-tracing the andc/nor/srawi sequence against retail's own
 * bytes). Also needed BOOL (not m2c's guessed u8/s8) for g_resetHandled,
 * matching its real declaration in src/main.c.
 *
 * This is table entry index 9 (0-based) of the 13-entry function-pointer
 * table at .data:0x8016F000-0x8016F034 documented in sweep_8009AA3C.c's
 * comment. Shares the same "one-time init (guarded by the byte flag at
 * +2), then dispatch on MaybeGetConfigField0x30() to pick the next
 * sub-state (+0x72) and a return status code" shape as every other
 * decompiled entry in this table. arg0+0x4A0/arg0+0x2DF9E0 passed to
 * MaybeSubmitCardWriteByNameJob (was fn_800AEC74) match the same two offsets used by table entries 0 and 1
 * (sweep_8009CDCC.c/sweep_8009CCE8.c use +0x2D49E0 and +0x520
 * respectively for the analogous one-time-init call) - all three are
 * clearly the same per-phase "init sub-state" helper family, called
 * with a small per-entry config blob pointer whose real struct isn't
 * decoded yet. */
#include <dolphin/types.h>
#include "m2c_macros.h"

extern BOOL g_resetHandled;

s32 MaybeGetConfigField0x30(void);
M2C_UNK fn_8009E6C8(void *);
#include "game/CardWorkerJobs.h"

s32 fn_8009B51C(void *arg0) {
    s32 temp_r3_2;
    u8 temp_r3;

    if (M2C_FIELD(arg0, u8 *, 2) == 0) {
        M2C_FIELD(arg0, s32 *, 4) = M2C_FIELD(arg0, s32 *, 4) & ~0x26;
        M2C_FIELD(arg0, s8 *, 0x6D) = 0;
        if (M2C_FIELD(arg0, u8 *, 0x60) != 0) {
            M2C_FIELD(arg0, s16 *, 0x72) = 0x13;
        } else {
            M2C_FIELD(arg0, s16 *, 0x72) = 0x10;
        }
        fn_8009E6C8(arg0);
        g_resetHandled = 1;
        MaybeSubmitCardWriteByNameJob(0, (CARDStat *) ((s8 *) arg0 + 0x4A0), (s8 *) arg0 + 0x2DF9E0);
        M2C_FIELD(arg0, u8 *, 2) = 1;
    }
    temp_r3_2 = MaybeGetConfigField0x30();
    switch (temp_r3_2) {
    case 0:
        M2C_FIELD(arg0, s16 *, 0x72) = 0;
        g_resetHandled = 0;
        temp_r3 = M2C_FIELD(arg0, u8 *, 1);
        return (temp_r3 == 0xC) ? 0 : 2;
    case -3:
        g_resetHandled = 0;
        M2C_FIELD(arg0, s16 *, 0x72) = 1;
        return 0;
    default:
        M2C_FIELD(arg0, s16 *, 0x72) = 0xB;
        g_resetHandled = 0;
        return 0xA;
    case -1:
        return -1;
    }
}
