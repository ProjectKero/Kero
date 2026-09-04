#include <dolphin/types.h>
#include <string.h>
#include "game/SongBank.h"

extern u8 lbl_80269A00[0x480];

/**
 * @note Address: 0x800CD860
 * @note Size: 0x24
 *
 * First-time decompile (cross-checked via m2c). See game/SongBank.h for
 * the full writeup.
 */
void MaybeSetSongBankEntry(s32 index, s16 field0, s16 field1, void *data) {
    SongBankEntry *table = *(SongBankEntry **) (lbl_80269A00 + 0x464);
    SongBankEntry *entry = &table[index];

    entry->data = data;
    entry->field0 = field0;
    entry->field1 = field1;
}

/**
 * @note Address: 0x800CD884
 * @note Size: 0x13C
 *
 * First-time decompile (cross-checked via m2c - retail's own real 8x
 * unrolled `handle = -1` init loop reproduced here as a plain `for`, the
 * same "natural C loop, let -O4 do its own unrolling" convention used
 * throughout this project). See game/SongBank.h for the full writeup.
 */
void MaybeInitSongBankTable(s32 count) {
    void **tablePtr = (void **) (lbl_80269A00 + 0x464);

    if (*tablePtr == NULL) {
        void *(*alloc)(s32) = *(void *(**)(s32)) lbl_80269A00;
        SongBankEntry *table;
        s32 i;

        *tablePtr = alloc(count * sizeof(SongBankEntry));

        table = (SongBankEntry *) *tablePtr;
        memset(table, 0, count * sizeof(SongBankEntry));

        for (i = 0; i < count; i++) {
            table[i].handle = -1;
        }
    }
}
