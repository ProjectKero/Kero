/* Landed 2026-09 (13-entry callback-table investigation, follow-up pass):
 * NOT byte-exact - a real residual gap remains, documented below rather
 * than chased further this pass. This is table entry index 2 (0-based)
 * of the 13-entry function-pointer table at .data:0x8016F000-0x8016F034
 * documented in sweep_8009AA3C.c's comment.
 *
 * This is the memory-card-format-checking entry the earlier pass's report
 * referred to: on first call (`subStep` guard), it linear-scans the
 * `recordCount` scanned card directory `records` for one whose file name
 * matches the literal string "RibbitKing" (lbl_8014C88C) - confirmed via a
 * direct DOL string read, not guessed. If no record matches, it seeds a
 * fresh "RibbitKing" `cardStat` (memset+strcpy) and reads the file via
 * SubmitCardReadByNameJob; if a match was found, it reads that record's
 * `fileNo` via SubmitCardReadByIdJob instead (both were
 * fn_800AED28/fn_800AEDDC - now landed, see game/CardWorkerJobs.c).
 *
 * Crc32 (game/Crc32.c, zlib's crc32 with a caller-supplied table) takes
 * its table from `crcTable`. This function validates the checksum of the
 * 0x414 bytes after the first word of `cardFile.saveData` against that
 * stored first word before trusting it (copied into the
 * global g_saveDataBuffer scratch buffer on success). That 0x418-byte buffer
 * holds up to 4 "slot" sub-records (0x100 bytes apart, magic 0x4B44 =
 * "KD" at each slot's +0x18) - the slot-validity loop here (checking each
 * slot's magic + a bit in a shared flags byte at +0x11, clearing the
 * magic if the bit says the slot shouldn't count) is a real 4-iteration
 * `for` loop in the source (NOT 4 unrolled constant-mask ifs, which
 * compiles to the wrong instruction selection entirely).
 *
 * NonMatching. Remaining residuals: retail computes `cardFile.saveData`'s
 * address once for both the Crc32 check and the memcpy (this compile
 * rematerializes it), the slot-validity loop's unrolling differs
 * (retail uses plain lhz/addi, this compile lhzu), and one `li r3,7`
 * return site is tail-merged differently. */
#include <dolphin/types.h>
#include "game/SaveSlotSelectState.h"
#include <string.h>
#include "m2c_macros.h"
#include "game/CardWorkerJobs.h"
#include "game/GetConfigFields0x38To0x64.h"
#include "game/Crc32.h"

s32 GetCardWorkerResult(void);
s32 GetConfigField0x38(void);
s32 GetConfigField0x44(void);
int strcmp(const char *s1, const char *s2);
char *strcpy(char *dst, const char *src);
extern char lbl_8014C88C[0xB];
extern u8 g_saveDataBuffer[0x418];

s32 fn_8009C960(SaveSlotSelectState *arg0) {
    s32 temp_r3;
    s32 var_r28;
    u8 *slotPtr;
    s32 j;

    if (arg0->subStep == 0) {
        for (var_r28 = 0; var_r28 < (s32) arg0->recordCount; var_r28++) {
            if (strcmp(arg0->records[var_r28].stat.fileName, lbl_8014C88C) == 0) {
                break;
            }
        }
        if (var_r28 >= (s32) arg0->recordCount) {
            memset(&arg0->cardStat, 0, sizeof(CARDStat));
            strcpy(arg0->cardStat.fileName, lbl_8014C88C);
            arg0->cardStat.length = arg0->fileLength;
            SubmitCardReadByNameJob(0, &arg0->cardStat, &arg0->cardFile);
        } else {
            SubmitCardReadByIdJob(0, arg0->records[var_r28].fileNo, &arg0->cardFile);
        }
        arg0->subStep = 1U;
    }
    temp_r3 = GetCardWorkerResult();
    switch (temp_r3) {                              /* irregular */
    case 0:
        arg0->foundFileLength = GetConfigField0x44();
        if ((arg0->foundFileLength == arg0->fileLength)
            && (Crc32(arg0->crcTable, 0, arg0->cardFile.saveData + 4, 0x414) == *(u32 *) arg0->cardFile.saveData)) {
            memcpy(g_saveDataBuffer, arg0->cardFile.saveData, 0x418);
            arg0->savedSlotCount = 0U;
            slotPtr = g_saveDataBuffer + 0x18;
            for (j = 0; j < 4; j++) {
                if (M2C_FIELD(slotPtr, u16 *, 0) == 0x4B44) {
                    if (M2C_FIELD(g_saveDataBuffer, u8 *, 0x11) & (1 << j)) {
                        arg0->savedSlotCount = (u8) (arg0->savedSlotCount + 1);
                    } else {
                        M2C_FIELD(slotPtr, u16 *, 0) = 0U;
                    }
                }
                slotPtr += 0x100;
            }
            arg0->newSaveFile = 0;
            if (GetConfigField0x38() >= 1) {
                if ((s32) GetConfigFieldRatio0x34Over0x3C() >= 2) {
                    arg0->messageKind = 0;
                    return 7;
                }
                arg0->messageKind = 7;
                return 7;
            }
            arg0->messageKind = 6;
            return 7;
        }
        arg0->messageKind = 3;
        return 8;
    case -4:
    case -10:
        arg0->newSaveFile = 1;
        if (GetConfigField0x38() >= 2) {
            if ((s32) GetConfigFieldRatio0x34Over0x3C() >= 4) {
                arg0->messageKind = 0;
                return 7;
            }
            arg0->messageKind = 7;
            return 7;
        }
        arg0->messageKind = 6;
        return 7;
    case -6:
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
