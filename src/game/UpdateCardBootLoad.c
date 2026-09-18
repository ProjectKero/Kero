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
 * Takes a real `BootCardState*` (game/GameBoot.h), now a real struct all
 * the way through its full sizeof (== 0x2E39A0, confirmed via a real
 * compile-time check - see game/GameBoot.c's own GameHeapAlloc call):
 *   `records` (CardFileRecord[CARD_MAX_FILE] at +0xC0) - the scanned
 *      directory (game/CardFileRecordScan.c). Case 4's own
 *      `cardState->records[i].fileNo`/`.statBytes` access is what closed
 *      this function's last register-allocation tie: the struct's own
 *      array field lets MWCC materialize the same loop-invariant
 *      `raw+0xC0` base pointer retail's real source used, which a
 *      manually cast-and-indexed `(CardFileRecord*)(raw+0xC0)` expression
 *      at each use site (tried first) did NOT reproduce - regressed to
 *      94-98%, since MWCC instead folded the +0xC0 into each iteration's
 *      field offset.
 *   `workArea` (u8[CARD_WORKAREA_SIZE]) - opaque CARDMemoryCard buffer
 *      for SubmitCardMountJob (CARDMemoryCard has no defined fields in
 *      dolphin/card.h, hence the plain byte array).
 *   an anonymous union of the 2 real, genuinely-overlapping uses of this
 *      tail region: `worker.stack` is MaybeStartCardWorkerThread's own
 *      stack early on; `save.data` is the found RibbitKing file's read
 *      destination once the thread is idle (real retail overlap, not a
 *      transcription error - the thread is parked on its own condvar
 *      with shallow stack usage by the time this read runs). `save.data`'s
 *      declared size (0x4000) is just the max this allocation can hold -
 *      the real save file's length isn't statically known. Also surfaced
 *      a real, previously-undocumented 0x1000-byte gap between `workArea`
 *      and the stack with no confirmed access anywhere (`worker.pad`).
 *
 * TRUE 100% - the "indexed lwzx vs materialized pointer" tie documented
 * here in earlier passes (still real for fn_8011BFE4/AppendS32RingBufferEntry
 * elsewhere in this project - fn_8006DE18 and SetActorSpawnRecordFlagBit0x8000
 * were the same class and are now ALSO fixed, see those files' own comments)
 * turned out to be fixable after all once `records` became a real struct
 * field instead of a pointer computed at each use site - not a fundamental
 * compiler limitation, just the wrong C shape.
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
        MaybeStartCardWorkerThread(cardState->worker.stack, 0x1000, 0x12);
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
            SubmitCardReadByIdJob(0, cardState->records[i].fileNo, cardState->save.data);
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
