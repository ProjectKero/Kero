#include <dolphin/types.h>
#include "game/DvdAssetPaths.h"
#include "game/SongBank.h"
#include "game/LoadDvdAssetEntry.h"

/* Index 11 (the last) of the 12 consecutive 4-byte DVD-format-string
 * slots at .sdata:0x8029BC50-0x8029BC7C - "songs.pack" itself (see
 * game/FrontEndEntry.c's own comment for the full 12-slot list).
 * Only game/FrontEndEntry.c's own slot (index 2, "title%s.cat") has
 * a shared canonical name (g_titleCatPath) so far - kept as a local raw
 * extern here for the same reason that file gives for its own slot 5
 * (awardtex%s.cat) etc.: every other slot is still independently
 * referenced only from still-unported code. */

/* 16 consecutive 8-byte metadata records read alongside songs.pack's own
 * offset table (1 per song) - real per-field meaning not confirmed, see
 * game/SongBank.h's own top comment. */
extern SongBankSourceEntry g_songBankSources[0x10];

/**
 * @note Address: 0x800CBB88
 * @note Size: 0x9C
 * @note Match: 100% (fuzzy)
 *
 * The music/song-bank loader. See game/SongBank.h for the full writeup. Sole
 * known caller: game/GameBoot.c's boot-sequence switch, case 6 (run once at
 * boot).
 */
void LoadSongBank(void) {
    s32 size;
    SongBankSourceEntry *table = g_songBankSources;
    s32 i;
    u8 *buf;

    InitSongBankTable(0x10);

    buf = (u8 *) LoadDvdAssetEntry(&g_songsPackPath, &size);
    if (buf != NULL) {
        u32 *offsets = (u32 *) buf;

        for (i = 0; i < 0x10; i++, table++) {
            SetSongBankEntry(i, table->groupId, table->songId, buf + offsets[i + 1]);
        }
    }

    g_songBankBuffer = buf;
}
