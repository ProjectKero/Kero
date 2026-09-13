#include <dolphin/types.h>
#include <dolphin/card.h>
#include <string.h>
#include "game/UpdateCardBootLoad.h"
#include "game/CardFileRecordScan.h"
#include "game/CardWorkerThread.h"
#include "game/CardWorkerJobs.h"
#include "game/MaybeGetConfigField0x30.h"
#include "game/GetConfigFields0x38To0x64.h"

extern s32 lbl_8029C05C; /* real type is s32 (not the still-unconfirmed void* placeholder game/MaybeRunHubTransitionLoadSequence.c's own extern comment uses) - set to 1 here once this boot-time RibbitKing-save read finishes; that other file only ever tests it `!= NULL`, i.e. `!= 0`, which still holds either way. */
extern char kRibbitKingSaveMagic2[11]; /* "RibbitKing\0" - a 3rd copy of the same literal-pool string as game/sweep_data/sweep_data_80143640.c's own kRibbitKingSaveMagic (0x8014C8D8) and lbl_8014C88C (0x8014C88C) */

/**
 * @note Address: 0x80005724
 * @note Size: 0x29C
 * @note Match: 100%
 *
 * game/GameBoot.c's own BOOT_STAGE_CARD_LOAD handler - a 6-phase
 * (`cardState->phase`) memory-card bring-up sequencer that mounts the card,
 * scans its directory into `cardState->records` (see the offset table
 * below), searches those records for one whose CARDStat.fileName equals
 * "RibbitKing" (this game's own fixed save-file name - see game/
 * CardWorkerJobs.c's cluster and game/sweep/sweep_8009C960.c's identical
 * search elsewhere), and reads that file's contents in if found.
 * `cardState->saveLoaded` (checked by game/GameBoot.c's own caller right
 * after this returns) records whether that read actually completed -
 * GameBoot.c only runs its own language-reset fallback when it didn't,
 * implying a successfully-read RibbitKing file carries its own language
 * preference. `cardState->done` is the overall "this whole sequencer is
 * finished" flag GameBoot.c polls every frame; once set, this function's
 * only remaining job (run on the frame(s) after) is to submit an unmount
 * job if `cardState->cardMounted` shows the card is still mounted, so it
 * isn't left mounted forever.
 *
 * Takes a real `BootCardState*` (game/GameBoot.h), including a real
 * `CardFileRecord records[CARD_MAX_FILE]` array field at +0xC0 - case 4's
 * own `cardState->records[i].fileNo`/`.statBytes` access is what actually
 * closed this function's last register-allocation tie (see below): the
 * struct's own array field lets MWCC materialize the same loop-invariant
 * `raw+0xC0` base pointer retail's real source used, which a manually
 * cast-and-indexed `(CardFileRecord*)(raw+0xC0)` expression at each use
 * site (tried first) did NOT reproduce - regressed to 94-98%, since MWCC
 * instead folded the +0xC0 into each iteration's field offset. Past the
 * array (CARDMemoryCard workArea, worker-thread stack, RibbitKing-save
 * read destination) stays raw offset-documented bytes, not further struct
 * fields, since those regions' real boundaries overlap in a way this
 * project hasn't cleanly modeled yet (see game/GameBoot.c's own top
 * comment for the full 0x2E39A0-byte allocation - NOT sizeof(BootCardState),
 * which is smaller, 0x2D4580, confirmed via a real compile-time check):
 *   +0x0C0      CardFileRecord[127] (`records`) - the scanned directory
 *               (game/CardFileRecordScan.c), matching CARD_MAX_FILE *
 *               sizeof(CardFileRecord) = 0x2D44C0 bytes exactly,
 *               immediately followed by:
 *   +0x2D4580   CARDMemoryCard workArea (CARD_WORKAREA_SIZE = 0xA000,
 *               for SubmitCardMountJob)
 *   +0x2DF580   u8[0x1000] - MaybeStartCardWorkerThread's own stack
 *   +0x2DF9A0   found RibbitKing file's read destination (inside the
 *               worker thread's own stack region above - real retail
 *               overlap, not a transcription error; the thread is
 *               parked on its own condvar with shallow stack usage by
 *               the time this read runs)
 *
 * TRUE 100% - the "indexed lwzx vs materialized pointer" tie documented
 * here in earlier passes (and still real for fn_800A62B4/fn_8011BFE4/
 * fn_8006DE18/fn_80074144 elsewhere in this project) turned out to be
 * fixable after all once `records` became a real struct field instead of
 * a pointer computed at each use site - not a fundamental compiler
 * limitation, just the wrong C shape.
 */
void UpdateCardBootLoad(BootCardState *cardState) {
    s32 result;
    s32 i;

    if (cardState->done != 0) {
        if (cardState->cardMounted != 0) {
            SubmitCardUnmountJob(0);
            cardState->cardMounted = 0;
        }
        return;
    }

    switch (cardState->phase) {
    case 0:
        MaybeStartCardWorkerThread(cardState->workerOrSave.worker.stack, 0x1000, 0x12);
        cardState->started = 1;
        cardState->phase++;
        break;

    case 1:
        result = MaybeGetConfigField0x30();
        switch (result) {
        case 0:
            SubmitCardMountJob(0, (CARDMemoryCard *) cardState->workArea);
            cardState->phase++;
            break;
        case CARD_RESULT_BUSY:
            break;
        default:
            cardState->done = 1;
            break;
        }
        break;

    case 2:
        result = MaybeGetConfigField0x30();
        switch (result) {
        case 0:
            cardState->cardMounted = 1;
            SubmitCardScanRecordsJob(0, cardState->records);
            cardState->phase++;
            break;
        case CARD_RESULT_BROKEN:
        case CARD_RESULT_ENCODING:
            cardState->cardMounted = 1;
            /* fallthrough - shares the "mark done" tail below with default */
        default:
            cardState->done = 1;
            break;
        case CARD_RESULT_BUSY:
            break;
        }
        break;

    case 3:
        result = MaybeGetConfigField0x30();
        switch (result) {
        case 0:
            cardState->recordCount = MaybeGetConfigField0x64();
            if (cardState->recordCount <= 0) {
                cardState->done = 1;
            }
            cardState->phase++;
            break;
        case CARD_RESULT_BUSY:
            break;
        default:
            cardState->done = 1;
            break;
        }
        break;

    case 4:
        for (i = 0; i < cardState->recordCount; i++) {
            if (strcmp((char *) cardState->records[i].statBytes, kRibbitKingSaveMagic2) == 0) {
                break;
            }
        }
        if (i >= cardState->recordCount) {
            cardState->done = 1;
        } else {
            SubmitCardReadByIdJob(0, cardState->records[i].fileNo, cardState->workerOrSave.save.data);
            cardState->phase++;
        }
        break;

    case 5:
        result = MaybeGetConfigField0x30();
        switch (result) {
        case 0:
            lbl_8029C05C = 1;
            cardState->saveLoaded = 1;
            cardState->done = 1;
            cardState->phase++;
            break;
        case CARD_RESULT_BUSY:
            break;
        default:
            cardState->done = 1;
            break;
        }
        break;
    }
}
