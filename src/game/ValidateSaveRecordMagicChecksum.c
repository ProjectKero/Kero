#include <dolphin/types.h>
#include "game/SaveSlotSelectState.h"
#include "game/sweep_data/ValidateSaveRecordMagicChecksum.h"
#include <string.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/GetCardWorkerResult.h"

extern char kRibbitKingSaveMagic[0xB]; /* "RibbitKing\0" - the game's own title, used here as a save-record
                                         * validation magic string (see this file's own top comment). */
extern u8 g_saveDataBuffer[0x418]; /* see include/game/SaveSlotState.h - this function only touches its
                                     * 0x18-byte shared header region (+4/+8/+0xC/+0x13), not the 4 per-slot
                                     * SaveSlotData records that start at +0x18. */

s32 GetConfigField0x38(void); /* real def src/game/sweep/*.c reference only, no shared header project-wide */
s32 GetConfigFieldRatio0x34Over0x3C(void); /* real return type is u32 (include/game/GetConfigFields0x38To0x64.h),
                                                  * but THIS call site's own `< 2` comparison needs a signed
                                                  * cmpwi to match retail - same per-call-site divergence
                                                  * src/game/sweep/sweep_8009CCE8.c's own fn_8009CCE8 already
                                                  * documents, kept local instead of using the shared header. */
s32 GetConfigField0x44(void); /* real def src/game/GetConfigField0x44.c, no shared header project-wide yet */

#include "game/Crc32.h"
#include "game/CardWorkerJobs.h"

/**
 * @note Address: 0x8009E96C
 * @note Size: 0x248
 * @note Match: 100.00% (fuzzy)
 *
 * Save-screen state (GAME_STATE_SAVE_SCREEN)'s own sub-state handler - real caller:
 * UpdateSaveScreenState (game/UpdateSaveScreenState.c), entry 7 of its own
 * 15-entry `g_saveScreenStateHandlers` function-pointer dispatch table (indexed by
 * `state->phase`, called `(state, pad, dt)` - `pad`/`dt` unused here, kept for
 * signature consistency with sibling entries per
 * kero_dispatch_table_signature_consistency).
 *
 * One-time init (guarded by the byte flag at `state->subStep`): scans up to
 * `state->recordCount` entries of `state->records` looking for one whose
 * file name equals `kRibbitKingSaveMagic` ("RibbitKing\0") via
 * strcmp; if none match (loop runs out), returns 8 immediately without
 * setting the init flag (so the NEXT tick retries the same scan - the flag
 * is only latched once a match is found). On a match, calls
 * `SubmitCardReadByIdJob(0, record->fileNo, &state->cardFile)` for the matched
 * record and latches `state->subStep`.
 *
 * Every tick: dispatches on `GetCardWorkerResult()`'s result to pick the
 * next sub-state (`state->messageKind`) and a return status code, the same table
 * shape every sibling handler in this cluster uses - EXCEPT case 0, which
 * here does real extra work instead of just falling through: compares
 * `state->fileLength` against `GetConfigField0x44()`, and if they match,
 * runs a checksum check (`Crc32(state->crcTable, 0, saveData + 4, 0x414)`
 * against the checksum word stored at the start of the read file's
 * `cardFile.saveData`) gated behind
 * `GetConfigField0x38()`/`GetConfigFieldRatio0x34Over0x3C()`
 * threshold checks, then cross-checks the read save data's +4 word and +8
 * u64 against `g_saveDataBuffer`'s same header fields (return 0xE on
 * mismatch, 8 on match). If `state->fileLength` does NOT match
 * `GetConfigField0x44()`, returns a real branchless
 * `(g_saveDataBuffer[0x13] != 0) ? 8 : 9` (the exact `neg|or,srawi,+9` bit
 * trick retail uses, reproduced verbatim to match its real codegen).
 *
 * The buffer's +8..+0xF header is one u64, compared whole. The save data
 * is raw bytes (g_saveDataBuffer's image), so its header words are read
 * through casts, as g_saveDataBuffer's are.
 */
s32 ValidateSaveRecordMagicChecksum(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    s32 result;
    s32 index;

    if (state->subStep == 0) {
        index = 0;
        while (index < state->recordCount) {
            if (strcmp(state->records[index].stat.fileName, kRibbitKingSaveMagic) == 0) {
                break;
            }
            index += 1;
        }

        if (index >= state->recordCount) {
            return 8;
        }

        SubmitCardReadByIdJob(0, state->records[index].fileNo, &state->cardFile);
        state->subStep = 1;
    }

    result = GetCardWorkerResult();
    switch (result) {
    case 0:
        if (state->fileLength == GetConfigField0x44()) {
            u8 *saveData = state->cardFile.saveData;

            if (*(u32 *) saveData == Crc32(state->crcTable, 0, saveData + 4, 0x414)) {
                if (GetConfigField0x38() < 1) {
                    state->messageKind = 6;
                    return 0xC;
                }
                if (GetConfigFieldRatio0x34Over0x3C() < 2) {
                    state->messageKind = 7;
                    return 0xC;
                }
                if (*(u32 *) (g_saveDataBuffer + 4) != *(u32 *) (saveData + 4) ||
                    *(u64 *) (g_saveDataBuffer + 8) != *(u64 *) (saveData + 8)) {
                    return 0xE;
                }
                return 8;
            }
            state->messageKind = 3;
            return 9;
        }
        return ((s32) (-(s32) *(u8 *) (g_saveDataBuffer + 0x13) | *(u8 *) (g_saveDataBuffer + 0x13)) >> 0x1F) + 9;

    case -4:
        return 8;

    case -13:
    case -6:
        return 0xA;

    case -3:
        state->messageKind = 1;
        return 1;

    case -2:
        state->messageKind = 5;
        return 0xC;

    case -5:
    case -128:
        state->messageKind = 4;
        return 0xC;

    default:
        return 1;

    case -1:
        return -1;
    }
}
