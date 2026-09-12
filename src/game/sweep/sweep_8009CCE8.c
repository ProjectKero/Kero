/* Landed 2026-09 (13-entry callback-table investigation, follow-up pass):
 * confirmed TRUE 100% via disasm-verified compile - the one real fix
 * needed over m2c's raw guess was MaybeGetConfigField0x64()'s return
 * type (m2c guessed s8, but its real declaration in
 * game/GetConfigField0x64.c is s32; storing the s8-truncated guess
 * into a local before comparing against 0 inserts an extra `extsb.`
 * retail doesn't have).
 *
 * This is table entry index 1 (0-based) of the 13-entry function-pointer
 * table at .data:0x8016F000-0x8016F034 documented in sweep_8009AA3C.c's
 * comment. Shares the same "one-time init (guarded by the byte flag at
 * +2), then dispatch on MaybeGetConfigField0x30() to pick the next
 * sub-state (+0x72) and a return status code" shape as every other
 * decompiled entry - the case 0 sub-dispatch here also reads
 * MaybeGetConfigField0x64()/MaybeGetConfigField0x38()/
 * MaybeGetConfigFieldRatio0x34Over0x3C() (2026-09-10: real name, was
 * fn_800AFC18), the same trio table entry 0 (sweep_8009CDCC.c) does NOT
 * use, so this entry's specific state machine differs from its
 * neighbors even though the outer shape matches.
 *
 * MaybeGetConfigFieldRatio0x34Over0x3C's real return type is u32 (see
 * game/GetConfigFields0x38To0x64.c), but THIS call site's own comparison
 * against 4 needs a signed `cmpwi` to match retail (the shared header's
 * u32 declaration generates an unsigned `cmplwi` instead, a confirmed
 * regression) - kept as a local s32 declaration instead, same
 * per-call-site type divergence class as MaybeGetConfigField0x64 above.
 * All 3 config getters declared locally here (not via the shared header)
 * to avoid a redeclaration conflict with this one's own divergent type. */
#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/CardWorkerJobs.h"

s32 MaybeGetConfigField0x30(void);
s32 MaybeGetConfigField0x38(void);
s32 MaybeGetConfigFieldRatio0x34Over0x3C(void);
s32 MaybeGetConfigField0x64(void);

s32 fn_8009CCE8(void *arg0) {
    s32 temp_r3;
    s32 temp_r3_2;

    if (M2C_FIELD(arg0, u8 *, 2) == 0) {
        MaybeSubmitCardScanRecordsJob(0, (s8 *) arg0 + 0x520);
        M2C_FIELD(arg0, u8 *, 2) = 1;
    }
    temp_r3 = MaybeGetConfigField0x30();
    switch (temp_r3) {
    case -3:
        M2C_FIELD(arg0, s16 *, 0x72) = 1;
    default:
        return 0;
    case 0:
        temp_r3_2 = MaybeGetConfigField0x64();
        if (temp_r3_2 > 0) {
            M2C_FIELD(arg0, s8 *, 0x6B) = temp_r3_2;
            return 6;
        }
        if (MaybeGetConfigField0x38() >= 2) {
            if (MaybeGetConfigFieldRatio0x34Over0x3C() >= 4) {
                M2C_FIELD(arg0, s16 *, 0x72) = 0;
                return 7;
            }
            M2C_FIELD(arg0, s16 *, 0x72) = 7;
            return 7;
        }
        M2C_FIELD(arg0, s16 *, 0x72) = 6;
        return 7;
    case -1:
        return -1;
    }
}
