#ifndef GAME_CARDFILERECORDSCAN
#define GAME_CARDFILERECORDSCAN

#include <dolphin/types.h>
#include <dolphin/card.h>

/* One cached memory card file, as built by ScanCardFileRecords and kept
 * current by WriteCardFileByName. g_cardWorkerState.records points at an
 * array of CARD_MAX_FILE of these. */
typedef struct CardFileRecord {
    u8 iconData[0x5A00];         /* +0x0000: banner/icon image data (also the scratch buffer for card reads) */
    u8 comment[0x40];            /* +0x5A00: the file's comment block */
    s32 fileNo;                  /* +0x5A40: CARD directory index */
    CARDStat stat;               /* +0x5A44 */
    s32 iconCursor;              /* +0x5AB0: running icon animation tick total */
    s32 iconFrameStartTick[14];  /* +0x5AB4 */
    s32 iconFrameImageIndex[14]; /* +0x5AEC */
    u8 unk5B24[0x1C];            /* +0x5B24 */
} CardFileRecord;

s32 ScanCardFileRecords(int channel, CardFileRecord *records);

s32 WriteCardFileByName(int channel, CARDStat *fileStat, void *data);

#endif
