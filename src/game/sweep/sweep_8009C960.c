/* Landed 2026-09 (13-entry callback-table investigation, follow-up pass):
 * NOT byte-exact - a real residual gap remains, documented below rather
 * than chased further this pass. This is table entry index 2 (0-based)
 * of the 13-entry function-pointer table at .data:0x8016F000-0x8016F034
 * documented in sweep_8009AA3C.c's comment.
 *
 * This is the memory-card-format-checking entry the earlier pass's report
 * referred to: on first call (init flag at +2), it linear-scans an array
 * of up to arg0[0x6B] candidate save-file records (stride 0x5B40, id at
 * +0x5F60/name at +0x5F64 of each record) for one whose name matches the
 * literal string "RibbitKing" (lbl_8014C88C) - confirmed via a direct DOL
 * string read, not guessed. If no record matches, it seeds a fresh
 * "RibbitKing" entry at arg0+0x4A0 (memset+strcpy) and registers it via
 * SubmitCardReadByNameJob; if a match was found, it registers that
 * record's own id field via SubmitCardReadByIdJob instead (both
 * were fn_800AED28/fn_800AEDDC - now landed, see game/CardWorkerJobs.c).
 *
 * fn_800A1200 (still undecompiled, only its call-site signature nailed
 * down here) was fully read via disasm during this pass and is a classic
 * reflected table-driven CRC32 (index = (crc ^ byte) & 0xFF, crc =
 * table[index] ^ (crc >> 8), both seed and final result XORed with
 * 0xFFFFFFFF) - real signature
 * `u32 fn_800A1200(const u32 *table, u32 seed, const void *data, u32 length)`,
 * with the table itself embedded in arg0 at +0x8C. It validates the
 * checksum of a 0x414-byte save-data block at arg0+0x2E3224 against a
 * stored checksum at arg0+0x2E3220 before trusting it (copied into the
 * global g_saveDataBuffer scratch buffer on success). That 0x418-byte buffer
 * holds up to 4 "slot" sub-records (0x100 bytes apart, magic 0x4B44 =
 * "KD" at each slot's +0x18) - the slot-validity loop here (checking each
 * slot's magic + a bit in a shared flags byte at +0x11, clearing the
 * magic if the bit says the slot shouldn't count) is a real 4-iteration
 * `for` loop in the source, matching retail's own partially-unrolled
 * `slw`-based bit-shift codegen exactly (NOT 4 unrolled constant-mask
 * ifs, which is what a first attempt at this produced and which compiles
 * to the wrong instruction selection entirely - ties to the project's
 * "unrolled loop ctr plateau" precedent of trusting a plain loop over
 * hand-unrolling).
 *
 * KNOWN RESIDUAL (raw_bytes_match confirms real, not a false-positive):
 * the case-0 setup path takes the address `arg0+0x4A0` three times
 * (memset dst, strcpy dst, SubmitCardReadByNameJob's 2nd arg) - retail recomputes
 * this address fresh via `addi` at each of the three call sites (3
 * separate 4-byte computations), but this compile's optimizer commons
 * the address into a single cached register (r30) and reuses it via
 * `mr`, which is 4 bytes shorter overall and shifts every following
 * branch target for the rest of the function. Tried: reordering the two
 * loops (search loop, slot-validity loop) to real `for` loops with a
 * body+increment+bottom-test shape (this alone fixed the majority of an
 * initial near-total mismatch, including getting the search loop's own
 * r28/r29 register roles to agree with retail via a declaration-order
 * swap) and reverting an initial "single result variable" refactor of
 * the switch back to m2c's original per-branch `return N;` sites (also
 * needed - retail's own switch keeps 3 literal `li r3,7` sites here, not
 * one shared value flowing through a local). Not resolved: preventing
 * MWCC's cross-call CSE of the repeated `arg0+0x4A0` address itself - a
 * permuter run targeting just this ~20-instruction setup window is the
 * natural next step, not attempted this pass. 135 of 226 words differ,
 * essentially all downstream of this single 4-byte gap. */
#include <dolphin/types.h>
#include <string.h>
#include "m2c_macros.h"
#include "game/CardWorkerJobs.h"
#include "game/GetConfigFields0x38To0x64.h"

s32 GetCardWorkerResult(void);
s32 MaybeGetConfigField0x38(void);
s32 MaybeGetConfigField0x44(void);
u32 fn_800A1200(void *table, u32 seed, void *data, u32 length);
int strcmp(const char *s1, const char *s2);
char *strcpy(char *dst, const char *src);
extern char lbl_8014C88C[0xB];
extern u8 g_saveDataBuffer[0x418];

s32 fn_8009C960(void *arg0) {
    s32 temp_r3;
    u8 *var_r29;
    s32 var_r28;
    u8 *slotPtr;
    s32 j;

    if (M2C_FIELD(arg0, u8 *, 2) == 0) {
        for (var_r29 = (u8 *) arg0, var_r28 = 0;
             var_r28 < (s32) M2C_FIELD(arg0, u8 *, 0x6B);
             var_r29 += 0x5B40, var_r28++) {
            if (strcmp((char *) (var_r29 + 0x5F64), lbl_8014C88C) == 0) {
                break;
            }
        }
        if (var_r28 >= (s32) M2C_FIELD(arg0, u8 *, 0x6B)) {
            memset((u8 *) arg0 + 0x4A0, 0, 0x6C);
            strcpy((char *) arg0 + 0x4A0, lbl_8014C88C);
            M2C_FIELD(arg0, u32 *, 0x4C0) = M2C_FIELD(arg0, u32 *, 0x74);
            SubmitCardReadByNameJob(0, (CARDStat *) ((u8 *) arg0 + 0x4A0), (u8 *) arg0 + 0x2DF9E0);
        } else {
            SubmitCardReadByIdJob(0, M2C_FIELD(arg0, s32 *, var_r28 * 0x5B40 + 0x5F60), (u8 *) arg0 + 0x2DF9E0);
        }
        M2C_FIELD(arg0, u8 *, 2) = 1U;
    }
    temp_r3 = GetCardWorkerResult();
    switch (temp_r3) {                              /* irregular */
    case 0:
        M2C_FIELD(arg0, u32 *, 0x78) = MaybeGetConfigField0x44();
        if ((M2C_FIELD(arg0, u32 *, 0x78) == M2C_FIELD(arg0, u32 *, 0x74))
            && (fn_800A1200((u8 *) arg0 + 0x8C, 0, (u8 *) arg0 + 0x2E3224, 0x414) == M2C_FIELD(arg0, u32 *, 0x2E3220))) {
            memcpy(g_saveDataBuffer, (u8 *) arg0 + 0x2E3220, 0x418);
            M2C_FIELD(arg0, u8 *, 0x70) = 0U;
            slotPtr = g_saveDataBuffer + 0x18;
            for (j = 0; j < 4; j++) {
                if (M2C_FIELD(slotPtr, u16 *, 0) == 0x4B44) {
                    if (M2C_FIELD(g_saveDataBuffer, u8 *, 0x11) & (1 << j)) {
                        M2C_FIELD(arg0, u8 *, 0x70) = (u8) (M2C_FIELD(arg0, u8 *, 0x70) + 1);
                    } else {
                        M2C_FIELD(slotPtr, u16 *, 0) = 0U;
                    }
                }
                slotPtr += 0x100;
            }
            M2C_FIELD(arg0, s8 *, 0x6A) = 0;
            if (MaybeGetConfigField0x38() >= 1) {
                if ((s32) MaybeGetConfigFieldRatio0x34Over0x3C() >= 2) {
                    M2C_FIELD(arg0, s16 *, 0x72) = 0;
                    return 7;
                }
                M2C_FIELD(arg0, s16 *, 0x72) = 7;
                return 7;
            }
            M2C_FIELD(arg0, s16 *, 0x72) = 6;
            return 7;
        }
        M2C_FIELD(arg0, s16 *, 0x72) = 3;
        return 8;
    case -4:
    case -10:
        M2C_FIELD(arg0, s8 *, 0x6A) = 1;
        if (MaybeGetConfigField0x38() >= 2) {
            if ((s32) MaybeGetConfigFieldRatio0x34Over0x3C() >= 4) {
                M2C_FIELD(arg0, s16 *, 0x72) = 0;
                return 7;
            }
            M2C_FIELD(arg0, s16 *, 0x72) = 7;
            return 7;
        }
        M2C_FIELD(arg0, s16 *, 0x72) = 6;
        return 7;
    case -6:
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
