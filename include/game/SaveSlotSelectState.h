#ifndef GAME_SAVESLOTSELECTSTATE_H
#define GAME_SAVESLOTSELECTSTATE_H

#include <dolphin/types.h>
#include <stddef.h>
#include <dolphin/card.h>
#include "game/CardWorkerState.h"
#include "game/PadTriggerPopup.h"
#include "game/TextureCacheEntry.h"
#include "game/TexBindingCache.h"
#include "game/WidgetRecord.h"
#include "game/WidgetRecords.h"
#include "game/TypewriterText.h"
#include "game/Movie.h"

/* The Memory Card save file as written to the card: CARDStat.commentAddr is
 * 0 and iconAddr SAVE_CARD_FILE_ICON_ADDR (see PrepareSaveCardFile), and the
 * whole image is SaveSlotSelectState.fileLength (0x4000) bytes. */
#define SAVE_CARD_FILE_ICON_ADDR offsetof(SaveCardFile, bannerIcons)

typedef struct SaveCardFile {
    char comment[0x40];      /* +0x0000 - game name + file comment, per language */
    u8 bannerIcons[0x3800];  /* +0x0040 - banner and icon images */
    u8 saveData[0x418];      /* +0x3840 - checksummed copy of g_saveDataBuffer */
    u8 pad3C58[0x4000 - 0x3C58];
} SaveCardFile;

/* SaveSlotSelectState.flags */
#define SAVE_SELECT_FLAG_CRAWL_A 1                    /* DrawSaveScreenTextCrawl draws two more quads */
#define SAVE_SELECT_FLAG_CRAWL_B 2                    /* DrawSaveScreenTextCrawl draws one more quad */
#define SAVE_SELECT_FLAG_SAVED_SLOTS 4                   /* set with the message phase when saved slots exist; cleared when the confirm popup opens */
#define SAVE_SELECT_FLAG_MESSAGE_PHASE 8                   /* set when a message phase begins; cleared when the confirm popup opens */
#define SAVE_SELECT_FLAG_CONFIRM_A 0x10               /* set when the memory-card confirm popup opens */
#define SAVE_SELECT_FLAG_CONFIRM_B 0x20               /* set with CONFIRM_A; cleared when the next phase starts */
#define SAVE_SELECT_FLAG_MESSAGE_4_SEEN 0x10000       /* message kind 4 was shown */
#define SAVE_SELECT_FLAG_MESSAGE_UNUSED_20000 0x20000 /* never set */
#define SAVE_SELECT_FLAG_MESSAGE_5_SEEN 0x40000       /* message kind 5 was shown */
#define SAVE_SELECT_FLAG_MESSAGE_6_SEEN 0x80000       /* message kind 6 was shown */
#define SAVE_SELECT_FLAG_MESSAGE_7_SEEN 0x100000      /* message kind 7 was shown */
#define SAVE_SELECT_FLAGS_MESSAGES_SEEN 0x1F0000      /* any of the message bits */
#define SAVE_SELECT_FLAGS_MESSAGES_4_TO_6 0xF0000     /* the bits the save screen clears when it restarts */

/* The 0x2E39E0-byte heap block behind g_saveSlotSelectState, allocated by
 * both InitSaveSlotSelectState (the "PLAY WHICH GAME?" slot picker, game
 * states SAVE_SLOT_SELECT and SAVE_SLOT_DELETE) and InitSaveScreenState
 * (GAME_STATE_SAVE_SCREEN). Each screen's update runs a phase-handler table
 * indexed by `phase` (g_saveSlotSelectPhaseHandlers for the slot picker,
 * g_saveScreenStateHandlers for the save screen); every handler receives
 * this block. Most of it is the Memory Card work space: the scanned card
 * directory, the CARD work area, the card worker thread's stack and the
 * save file image. Init zeroes everything before `cardFile`. */
typedef struct SaveSlotSelectState {
    u8 phase;               /* +0x00 - index into the screen's phase-handler table */
    u8 prevPhase;           /* +0x01 - the phase transitioned from */
    u8 subStep;             /* +0x02 - per-phase step, reset to 0 on every phase change;
                             * most handlers use it as a first-tick guard */
    u8 cursor;              /* +0x03 - the slot picker's slot cursor (0-3), or the
                             * save screen's yes/no cursor */
    s32 flags;              /* +0x04 - bit flags; 1 and 2 select what
                             * DrawSaveScreenTextCrawl draws */
    f32 pulsePhase;         /* +0x08 - advanced by elapsed time, wraps at 12*pi */
    u32 bgScrollPhase;      /* +0x0C - background scroll counter, wraps at 0x780 */
    WidgetRecord *widget;   /* +0x10 - the shared hint/message box */
    PadTriggerPopupRecord *popup;     /* +0x14 - the yes/no confirmation popup */
    PadTriggerPopupRecord *helpPopup; /* +0x18 - the X-held help overlay */
    TypewriterText *typewriter;       /* +0x1C - the save screen's typewriter text */
    TextureCacheEntry textures[4];    /* +0x20 - the screen's texture catalog entries;
                                       * textures[0] is the background/decoration atlas */
    void *dvdAssetList;     /* +0x50 - the loaded texture catalog, freed on exit */
    Movie *movie;           /* +0x54 - the save screen's background movie */
    u8 pad58[0x60 - 0x58];
    u8 deleteMode;          /* +0x60 - set when entered as GAME_STATE_SAVE_SLOT_DELETE */
    s8 randPhaseA;          /* +0x61 - re-rolled (mod 3) whenever randTimerA reloads */
    s8 randPhaseB;          /* +0x62 - re-rolled (mod 2) whenever randTimerB reloads */
    u8 showHelpOverlay;     /* +0x63 - X held: open helpPopup; cleared on phase change */
    u16 randTimerA;         /* +0x64 - decorative animation timer, reloads to 180-419 */
    u16 randTimerB;         /* +0x66 - same, paired with randPhaseB */
    u8 cardStatus;          /* +0x68 - last card probe classification (ProbeCardStatus):
                             * 1 ready, 2 wrong device, 3 no card/error */
    u8 unused69;            /* +0x69 - cleared with recordCount and cardStatus; never read */
    u8 newSaveFile;         /* +0x6A - no valid save file was read from the card, so
                             * g_saveDataBuffer is (re)created from scratch */
    u8 recordCount;         /* +0x6B - number of scanned entries in `records` */
    u8 cardMounted;         /* +0x6C */
    u8 prevMessageKind;     /* +0x6D - the messageKind last shown in `widget` */
    u8 unused6E;            /* +0x6E - set when a slot record is created fresh; never read */
    u8 unused6F;            /* +0x6F - set when the memory card confirm popup opens; never read */
    u8 savedSlotCount;      /* +0x70 - save slots in use in the save file read */
    u8 saveResult;          /* +0x71 - card write outcome: 1 done, 2 failed */
    s16 messageKind;        /* +0x72 - 0 hides `widget`; N shows message N-1 of
                             * g_saveMessageTexts[language] */
    u32 fileLength;         /* +0x74 - save file size (0x4000), CARDStat.length */
    u32 foundFileLength;    /* +0x78 - length of the save file found on the card */
    s32 cardMemSize[2];     /* +0x7C - CARDProbeEx memSize, per channel */
    s32 cardSectorSize[2];  /* +0x84 - CARDProbeEx sectorSize, per channel */
    u32 crcTable[256];      /* +0x8C - CRC-32 table built by make_crc_table */
    u8 pad48C[0x4A0 - 0x48C];
    CARDStat cardStat;      /* +0x4A0 - the save file's card status */
    u8 pad50C[0x520 - 0x50C];
    CardFileRecord records[CARD_MAX_FILE]; /* +0x520 - the scanned card directory */
    u8 workArea[CARD_WORKAREA_SIZE];       /* +0x2D49E0 - CARDMount's work area */
    u8 workerStack[0x1000]; /* +0x2DE9E0 - the card worker thread's stack, which
                             * grows down from cardFile (StartCardWorkerThread) */
    SaveCardFile cardFile;  /* +0x2DF9E0 */
} SaveSlotSelectState; /* 0x2E39E0 bytes */

/* The save screen / save slot select state (both allocate this struct); NULL otherwise. */
extern SaveSlotSelectState *g_saveSlotSelectState;

#endif
