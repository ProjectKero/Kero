#include <dolphin/types.h>
#include <dolphin/card.h>
#include <string.h>
#include "game/UpdateCardBootLoad.h"
#include "game/CardWorkerThread.h"
#include "game/CardWorkerJobs.h"
#include "game/MaybeGetConfigField0x30.h"
#include "game/GetConfigFields0x38To0x64.h"

extern s32 lbl_8029C05C; /* real type is s32 (not the still-unconfirmed void* placeholder game/MaybeRunHubTransitionLoadSequence.c's own extern comment uses) - set to 1 here once this boot-time RibbitKing-save read finishes; that other file only ever tests it `!= NULL`, i.e. `!= 0`, which still holds either way. */
extern char kRibbitKingSaveMagic2[11]; /* "RibbitKing\0" - a 3rd copy of the same literal-pool string as game/sweep_data/sweep_data_80143640.c's own kRibbitKingSaveMagic (0x8014C8D8) and lbl_8014C88C (0x8014C88C) */

/**
 * @note Address: 0x80005724
 * @note Size: 0x29C
 * @note Match: 99.251495%
 *
 * game/GameBoot.c's own BOOT_STAGE_CARD_LOAD handler - a 6-phase
 * (`cardState->phase`) memory-card bring-up sequencer that mounts the card,
 * scans its directory into the raw region right after `cardState` (see
 * the offset table below), searches those records for one whose
 * CARDStat.fileName equals "RibbitKing" (this game's own fixed save-file
 * name - see game/CardWorkerJobs.c's cluster and
 * game/sweep/sweep_8009C960.c's identical search elsewhere), and reads
 * that file's contents in if found. `cardState->saveLoaded` (checked by
 * game/GameBoot.c's own caller right after this returns) records whether
 * that read actually completed - GameBoot.c only runs its own
 * language-reset fallback when it didn't, implying a successfully-read
 * RibbitKing file carries its own language preference.
 * `cardState->done` is the overall "this whole sequencer is finished"
 * flag GameBoot.c polls every frame; once set, this function's only
 * remaining job (run on the frame(s) after) is to submit an unmount job
 * if `cardState->cardMounted` shows the card is still mounted, so it
 * isn't left mounted forever.
 *
 * Takes a real `BootCardState*` (game/GameBoot.h) for its first 0x28
 * bytes - `started`/`phase`/`cardMounted`/`saveLoaded`/`done`/
 * `recordCount` all real named fields there now (retyping made zero
 * difference to this function's own match%, confirmed via a real
 * rebuild) - but the raw region beyond it stays offset-documented bytes,
 * not further struct fields, since it's owned by game/CardFileRecordScan.c
 * instead (all offsets below relative to `cardState`, cast to `u8*` as
 * `raw` for the arithmetic - see game/GameBoot.c's own top comment for the
 * full 0x2E39A0-byte blob):
 *   +0x0C0      CardFileRecord[127] - the scanned directory (game/
 *               CardFileRecordScan.c), matching CARD_MAX_FILE *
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
 * NonMatching (99.25% fuzzy, 3 real byte diffs across 167 instructions).
 * Remaining gap is case 4's own record-address computation: retail
 * materializes `raw + i*0x5B40` as a real pointer then loads at a
 * fixed +0x5B00 offset, while this compile picks an indexed lwzx off
 * `raw` instead - the same indexed-load-vs-materialized-pointer
 * addressing-mode tie-break class already documented for fn_800A62B4/
 * fn_8011BFE4/fn_8006DE18/fn_80074144 elsewhere in this project, not
 * controllable from C source.
 */
void UpdateCardBootLoad(BootCardState *cardState) {
    u8 *raw = (u8 *) cardState;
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
        MaybeStartCardWorkerThread(raw + 0x2DF580, 0x1000, 0x12);
        cardState->started = 1;
        cardState->phase++;
        break;

    case 1:
        result = MaybeGetConfigField0x30();
        switch (result) {
        case 0:
            SubmitCardMountJob(0, (CARDMemoryCard *) (raw + 0x2D4580));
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
            SubmitCardScanRecordsJob(0, raw + 0xC0);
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
            if (strcmp((char *) (raw + i * 0x5B40 + 0x5B04), kRibbitKingSaveMagic2) == 0) {
                break;
            }
        }
        if (i >= cardState->recordCount) {
            cardState->done = 1;
        } else {
            SubmitCardReadByIdJob(0, *(s32 *) (raw + i * 0x5B40 + 0x5B00), raw + 0x2DF9A0);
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
