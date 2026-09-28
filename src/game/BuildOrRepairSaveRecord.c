#include <dolphin/types.h>
#include <string.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/GameSettings.h"
#include "game/GetCardWorkerResult.h"
#include "game/CardWorkerJobs.h"
#include "game/Crc32.h"
#include "game/PrepareSaveCardFile.h"

extern u8 g_saveDataBuffer[0x418]; /* see include/game/SaveSlotState.h */
extern char kRibbitKingSaveMagic[0xB]; /* "RibbitKing\0" - see game/ValidateSaveRecordMagicChecksum.c's own top comment. */
extern void *lbl_801696EC[6]; /* real .data object, size 0x18 = 6 pointers - a per-language table indexed by
                                * GetLanguage()'s return value, same convention as the already-confirmed
                                * lbl_80169B4C[6] (game/UpdateSaveScreenState.c's own extern comment). */
extern u8 lbl_8016F3C0[0x3800]; /* real .data object, size 0x3800 EXACTLY matches this function's own memcpy
                                  * length below - the very start of the big already-claimed sweep_data blob
                                  * game/sweep_data/sweep_data_8016F3C0.c documents (that file's own
                                  * g_saveScreenStateHandlers table lives much further in, at 0x80172BC0, well
                                  * past this 0x3800-byte copy's end at 0x801727C0 - no overlap). Used here
                                  * purely as a bulk byte-array copy source, real record-shape not needed. */

#include "game/GetLanguage.h"
#include "main.h"

/* Deferred code generation emits this file's functions in reverse
 * definition order: PrepareSaveCardFile is inlined into
 * BuildOrRepairSaveRecord and its out-of-line copy follows it. */
#pragma defer_codegen on
#pragma inline_depth(5)

/**
 * @note Address: 0x8009E6C8
 * @note Size: 0x1A0
 *
 * Builds the Memory Card save file: fills `ctx->cardStat` (file name
 * "RibbitKing", length, comment at file offset 0, RGB5A3 banner and a
 * 4-frame RGB5A3 icon looping at middle speed), stamps the active language
 * and a fresh CRC-32 into g_saveDataBuffer, then assembles the file image
 * in `ctx->cardFile`: this language's comment, the banner/icon images, and
 * the save data. Called by fn_8009B51C, and inlined into
 * BuildOrRepairSaveRecord, before each writes the file.
 */
void PrepareSaveCardFile(MemoryCardConfigContext *ctx) {
    memset(&ctx->cardStat, 0, sizeof(CARDStat));
    strcpy(ctx->cardStat.fileName, kRibbitKingSaveMagic);
    ctx->cardStat.length = ctx->fileLength;
    CARDSetCommentAddress(&ctx->cardStat, 0);
    CARDSetIconAddress(&ctx->cardStat, SAVE_CARD_FILE_ICON_ADDR);
    CARDSetBannerFormat(&ctx->cardStat, CARD_STAT_BANNER_RGB5A3);
    CARDSetIconFormat(&ctx->cardStat, 0, CARD_STAT_ICON_RGB5A3);
    CARDSetIconFormat(&ctx->cardStat, 1, CARD_STAT_ICON_RGB5A3);
    CARDSetIconFormat(&ctx->cardStat, 2, CARD_STAT_ICON_RGB5A3);
    CARDSetIconFormat(&ctx->cardStat, 3, CARD_STAT_ICON_RGB5A3);
    CARDSetIconSpeed(&ctx->cardStat, 0, CARD_STAT_SPEED_MIDDLE);
    CARDSetIconSpeed(&ctx->cardStat, 1, CARD_STAT_SPEED_MIDDLE);
    CARDSetIconSpeed(&ctx->cardStat, 2, CARD_STAT_SPEED_MIDDLE);
    CARDSetIconSpeed(&ctx->cardStat, 3, CARD_STAT_SPEED_MIDDLE);
    CARDSetIconSpeed(&ctx->cardStat, 4, CARD_STAT_SPEED_END);
    CARDSetIconAnim(&ctx->cardStat, CARD_STAT_ANIM_LOOP);

    g_saveDataBuffer[0x10] = g_gameSettings.language;
    *(u32 *) g_saveDataBuffer = Crc32(ctx->crcTable, 0, g_saveDataBuffer + 4, 0x414);

    memset(&ctx->cardFile, 0, ctx->fileLength);
    memcpy(ctx->cardFile.comment, lbl_801696EC[GetLanguage()], 0x40);
    memcpy((u8 *) &ctx->cardFile + SAVE_CARD_FILE_ICON_ADDR, lbl_8016F3C0, sizeof(ctx->cardFile.bannerIcons));
    memcpy(ctx->cardFile.saveData, g_saveDataBuffer, 0x418);
}

/**
 * @note Address: 0x8009E46C
 * @note Size: 0x25C
 *
 * Save-screen state (GAME_STATE_SAVE_SCREEN)'s own sub-state handler - real caller:
 * UpdateSaveScreenState (game/UpdateSaveScreenState.c), entry 11 of its own
 * 15-entry `g_saveScreenStateHandlers` function-pointer dispatch table (indexed by
 * `state->unk0`, called `(state, pad, dt)` - `pad`/`dt` unused here, kept for
 * signature consistency with sibling entries per
 * kero_dispatch_table_signature_consistency).
 *
 * One-time init (guarded by `unk02`): clears `unk6D`, sets the sub-state to
 * 0x10, builds the save file with PrepareSaveCardFile (inlined here; the
 * checksummed g_saveDataBuffer snapshot it writes into the file is what
 * game/ValidateSaveRecordMagicChecksum.c later verifies), sets
 * `g_resetHandled` and starts the card write with SubmitCardWriteByNameJob.
 *
 * Every tick: dispatches on `GetCardWorkerResult()`'s result. Result 0
 * clears the sub-state and `g_resetHandled`, sets `unk71` to 1 and returns
 * 0. Result -3 clears `g_resetHandled`, sets the sub-state to 1, returns
 * 0xC. Result -1 returns -1 unchanged. Anything else clears
 * `g_resetHandled`, sets `unk71` to 2 and the sub-state to 0xB, returns 0xC.
 */
s32 BuildOrRepairSaveRecord(void *state, PadSlot *pad, f32 dt) {
    MemoryCardConfigContext *ctx = state;
    s32 result;

    if (ctx->unk02 == 0) {
        ctx->unk6D = 0;
        ctx->subState = 0x10;
        PrepareSaveCardFile(ctx);

        g_resetHandled = TRUE;
        SubmitCardWriteByNameJob(0, &ctx->cardStat, &ctx->cardFile);
        ctx->unk02 = 1;
    }

    result = GetCardWorkerResult();
    switch (result) {
    case 0:
        ctx->subState = 0;
        g_resetHandled = FALSE;
        ctx->unk71 = 1;
        return 0;

    case -3:
        g_resetHandled = FALSE;
        ctx->subState = 1;
        return 0xC;

    default:
        g_resetHandled = FALSE;
        ctx->unk71 = 2;
        ctx->subState = 0xB;
        return 0xC;

    case -1:
        return -1;
    }
}
