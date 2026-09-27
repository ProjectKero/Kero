#include <dolphin/types.h>
#include <string.h>
#include "game/SongBank.h"
#include "game/SoundBankState.h"

/**
 * @note Address: 0x800CD860
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * The music/song-bank table. See game/SongBank.h for the full writeup.
 */
void SetSongBankEntry(s32 index, s32 groupId, s32 songId, void *arrangement) {
    SongBankEntry *table = g_songBankState.songTable;
    SongBankEntry *entry = &table[index];

    entry->arrangement = arrangement;
    entry->groupId = groupId;
    entry->songId = songId;
}

/**
 * @note Address: 0x800CD884
 * @note Size: 0x13C
 * @note Match: 100% (fuzzy)
 *
 * Allocates the song table with room for `count` entries, once, and marks
 * every entry as having no sequence (SND_SEQ_ERROR_ID). The size is
 * computed before the check, as in retail.
 */
void InitSongBankTable(s32 count) {
    s32 size = count * sizeof(SongBankEntry);
    s32 i;

    if (g_songBankState.songTable == NULL) {
        g_songBankState.songTable = g_songBankState.allocFn(size);
        memset(g_songBankState.songTable, 0, size);
        for (i = 0; i < count; i++) {
            g_songBankState.songTable[i].handle = SND_SEQ_ERROR_ID;
        }
    }
}
