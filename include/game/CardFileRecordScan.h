#ifndef GAME_CARDFILERECORDSCAN
#define GAME_CARDFILERECORDSCAN

#include <dolphin/types.h>
#include <dolphin/card.h>

/* Real per-CARD-file cache entry g_cardWorkerState.records/recordCount
 * indexes over - see game/CardFileRecordScan.c's own top comment for
 * the full field-by-field derivation. Confirmed size 0x5B40 (the same
 * stride game/CardWorkerThread.c's opcode-5 DELETE case, game/
 * fn_8009E0C4.c/game/ValidateSaveRecordMagicChecksum.c's save-magic scans, and game/
 * UpdateCardBootLoad.c's own boot-time RibbitKing-save search all use). */
typedef struct CardFileRecord {
    u8 iconData[0x5A00];  /* +0x0000: banner+icon raw pixel/palette bytes read directly off the card, from
                            * CARDStat.iconAddr through CARDStat.offsetData - see MaybeScanCardFileRecords */
    u8 comment[0x40];      /* +0x5A00: this file's 64-byte CARD comment, copied out of iconData at
                             * CARDStat.commentAddr */
    s32 fileNo;              /* +0x5A40: this file's CARD directory index (0 to CARD_MAX_FILE - 1) */
    u8 statBytes[0x6C];       /* +0x5A44: CARDStat snapshot, truncated - see .c file's top comment */
    s32 iconCursor;            /* +0x5AB0: reuses CARDStat's own trailing reserved_6C slot */
    s32 iconFrameStartTick[14];  /* +0x5AB4 */
    s32 iconFrameImageIndex[14]; /* +0x5AEC */
    u8 unk5B24[0x1C];              /* +0x5B24: not written by MaybeScanCardFileRecords/MaybeWriteCardFileByName */
} CardFileRecord;

s32 MaybeScanCardFileRecords(s32 channel, void *data);

s32 MaybeWriteCardFileByName(s32 channel, CARDStat *fileStat, void *data);

#endif
