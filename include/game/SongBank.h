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

/* Lazily allocates (via the function pointer at g_songBankState+0x0, called
 * with `count * sizeof(SongBankEntry)` as its own single argument -
 * presumably GameHeapAlloc or an equivalent wrapper, real target not
 * independently confirmed) and zero-initializes a `count`-entry
 * SongBankEntry table if g_songBankState+0x464 (the cached table pointer)
 * isn't already set, then sets every entry's own `handle` field to -1.
 * No-op if the table already exists (a real once-only guard, not a fresh
 * decompile guess - retail never re-allocates or re-zeroes on a 2nd
 * call). Sole known caller: LoadSongBank(16).
 */
void InitSongBankTable(s32 count);

/* Fills entry `index`'s arrangement and ids, leaving its handle alone.
 * The ids are s32: LoadSongBank passes the source words untruncated. */
void SetSongBankEntry(s32 index, s32 groupId, s32 songId, void *arrangement);

/* The real song-bank boot-time loader - see this header's own top
 * comment for the full writeup. Sole known caller: game/GameBoot.c's
 * boot-sequence switch, case 6.
 */
void LoadSongBank(void);

/* The decompressed songs.pack buffer, loaded by LoadSongBank and never freed. */
extern void *g_songBankBuffer;

#endif
