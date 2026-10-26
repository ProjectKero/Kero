#include <dolphin/types.h>
#include <dolphin/card.h>
#include <string.h>

#include "game/UpdateCardBootLoad.h"
#include "game/main.h"
#include "game/CardWorkerThread.h"
#include "game/CardWorkerJobs.h"
#include "game/GetCardWorkerResult.h"
#include "game/CardWorkerStateGetters.h"
#include "game/GameBoot.h"

/**
 * @note Address: 0x80005724
 * @note Size: 0x29C
 * @note Match: 100%
 *
 * RunBootSequence's BOOT_STAGE_CARD_LOAD handler - a 6-phase
 * (`cardState->phase`) memory-card bring-up sequencer that mounts the card,
 * scans its directory into `cardState->records`, searches those records for
 * one whose CARDStat.fileName equals "RibbitKing" (the game's fixed save
 * file name - see game/CardWorkerJobs.c and game/SaveSlotSelect.c's
 * identical search), and
 * reads that file's contents in if found. `cardState->saveLoaded` (checked by
 * RunBootSequence right after this returns) records whether that read
 * completed - RunBootSequence only resets the language when it didn't, and
 * otherwise takes the language from the save file. `cardState->done` is the
 * overall "this whole sequencer is finished" flag RunBootSequence polls
 * every frame; once set,
 * this function's only remaining job (run on the frame(s) after) is to submit
 * an unmount job if `cardState->cardMounted` shows the card is still mounted,
 * so it isn't left mounted forever.
 *
 * `cardState` is a BootCardState (game/GameBoot.h): `records`
 * (CardFileRecord[CARD_MAX_FILE] at +0xC0) is the scanned directory
 * (game/CardFileRecordScan.c), and `workArea` (u8[CARD_WORKAREA_SIZE]) the
 * CARD work area SubmitCardMountJob hands to CARDMount. After it, an
 * anonymous union holds two uses of the same bytes: `worker.stack` is
 * StartCardWorkerThread's stack early on, and `save.data` the found
 * RibbitKing file's read destination once the thread is idle (by then the
 * thread is parked on its condvar with shallow stack use). `save.data`'s
 * size (0x4000) is just the most this allocation can hold; the save file's
 * length isn't known statically. The 0x1000 bytes between `workArea` and
 * the stack (`worker.pad`) are never accessed.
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
        StartCardWorkerThread(cardState->worker.stack, 0x1000, 0x12);
        cardState->started = 1;
        cardState->phase++;
        break;

    case 1:
        result = GetCardWorkerResult();
        switch (result) {
        case 0:
            SubmitCardMountJob(0, cardState->workArea);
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
        result = GetCardWorkerResult();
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
        result = GetCardWorkerResult();
        switch (result) {
        case 0:
            cardState->recordCount = GetCardRecordCount();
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
            if (strcmp(cardState->records[i].stat.fileName, "RibbitKing") == 0) {
                break;
            }
        }
        if (i >= cardState->recordCount) {
            cardState->done = 1;
        } else {
            SubmitCardReadByIdJob(0, cardState->records[i].fileNo, cardState->save.data);
            cardState->phase++;
        }
        break;

    case 5:
        result = GetCardWorkerResult();
        switch (result) {
        case 0:
            g_bootSaveLoaded = TRUE;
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
