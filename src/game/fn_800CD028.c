#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_800CD028.h"

extern u8 g_songBankState[0x480];
void fn_8011A1A4(void *a);

/**
 * @note Address: 0x800CD028
 * @note Size: 0x40
 *
 * If `g_songBankState`'s own +0xA4 flag word is set, clears it and calls
 * `fn_8011A1A4(g_songBankState + 0x14)`. Real struct/field meaning not
 * confirmed - `g_songBankState`'s own known SongBank sub-struct
 * (include/game/SongBank.h) lives at a different offset (+0x464+),
 * so this is a separate, still-unidentified region of the same shared
 * runtime-state blob.
 *
 * TRUE 100% - rawdiff IDENTICAL.
 */
void fn_800CD028(void) {
    if (M2C_FIELD(g_songBankState, u32 *, 0xA4) != 0U) {
        M2C_FIELD(g_songBankState, u32 *, 0xA4) = 0U;
        fn_8011A1A4(g_songBankState + 0x14);
    }
}
