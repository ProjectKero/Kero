#include <dolphin/types.h>
#include "game/fn_800CD028.h"
#include "game/SoundBankState.h"

void sndRemoveListener(void *a);

/**
 * @note Address: 0x800CD028
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * If `g_songBankState.fieldA4` is set, clears it and calls
 * `sndRemoveListener(&g_songBankState.pad014)`. Real struct/field meaning not
 * confirmed - `g_songBankState`'s own known SongBank sub-struct
 * (include/game/SongBank.h) lives at a different offset (+0x464+),
 * so this is a separate, still-unidentified region of the same shared
 * runtime-state blob.
 */
void fn_800CD028(void) {
    if (g_songBankState.fieldA4 != 0) {
        g_songBankState.fieldA4 = 0;
        sndRemoveListener(&g_songBankState.pad014);
    }
}
