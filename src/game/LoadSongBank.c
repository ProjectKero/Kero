#include <dolphin/types.h>
#include "game/SongBank.h"
#include "game/LoadDvdAssetEntry.h"

/* Index 11 (the last) of the 12 consecutive 4-byte DVD-format-string
 * slots at .sdata:0x8029BC50-0x8029BC7C - "songs.pack" itself (see
 * game/HubTransitionEntry.c's own comment for the full 12-slot list).
 * Only game/HubTransitionEntry.c's own slot (index 2, "title%s.cat") has
 * a shared canonical name (g_titleCatPath) so far - kept as a local raw
 * extern here for the same reason that file gives for its own slot 5
 * (awardtex%s.cat) etc.: every other slot is still independently
 * referenced only from still-unported code. */
extern char *lbl_8029BC7C;

/* 16 consecutive 8-byte metadata records read alongside songs.pack's own
 * offset table (1 per song) - real per-field meaning not confirmed, see
 * game/SongBank.h's own top comment. */
extern SongBankSourceEntry lbl_801678B8[0x10];

/* Raw byte-array declaration lives in game/OSInternalStateGap1a.c
 * (u8[0x4]) - redeclared here with its real confirmed type (the
 * resident, never-freed songs.pack buffer pointer this function itself
 * stashes it in, matching this project's established convention of a
 * gap file's raw bytes being reinterpreted with a real type once
 * identified elsewhere, e.g. LevelState.c's own several such externs). */
extern void *lbl_8029C1B4;

/**
 * @note Address: 0x800CBB88
 * @note Size: 0x9C
 * @note Match: 100%
 *
 * First-time decompile (cross-checked via m2c) - the real, previously
 * unidentified music/song-bank loader. See game/SongBank.h for the full
 * writeup. Sole known caller: game/GameBoot.c's boot-sequence switch,
 * case 6 (run once at boot).
 */
void LoadSongBank(void) {
    s32 size;
    SongBankSourceEntry *table = lbl_801678B8;
    s32 i;
    u8 *buf;

    MaybeInitSongBankTable(0x10);

    buf = (u8 *) LoadDvdAssetEntry(&lbl_8029BC7C, &size);
    if (buf != NULL) {
        u32 *offsets = (u32 *) buf;

        for (i = 0; i < 0x10; i++, table++) {
            SetSongBankEntry(i, table->w0, table->w1, buf + offsets[i + 1]);
        }
    }

    lbl_8029C1B4 = buf;
}
