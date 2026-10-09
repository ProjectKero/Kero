#ifndef _GAME_SONGBANK
#define _GAME_SONGBANK

#include <dolphin/types.h>
#include "musyx/musyx.h"

/* The music table: one MusyX sequence per song. LoadSongBank (run once at
 * boot) loads songs.pack, keeps the buffer resident, and fills each entry's
 * arrangement from the pack's leading offset table and its group/song ids
 * from a 16-entry SongBankSourceEntry table. */
typedef struct SongBankEntry {
    /* 0x00 */ void *arrangement;   /* this song's MusyX arrangement file, inside the resident songs.pack buffer */
    /* 0x04 */ SND_GROUPID groupId;
    /* 0x06 */ SND_SONGID songId;
    /* 0x08 */ SND_SEQID handle;    /* SND_SEQ_ERROR_ID while not playing */
    /* 0x0C */ SND_PLAYPARA playPara;
} SongBankEntry; /* size 0x2c */

typedef struct SongBankSourceEntry {
    s32 groupId;
    s32 songId;
} SongBankSourceEntry;

/* The decompressed songs.pack buffer, loaded by LoadSongBank and never freed. */
extern void *g_songBankBuffer;

#endif
