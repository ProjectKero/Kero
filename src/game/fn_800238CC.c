#include <dolphin/types.h>
#include "game/LanguageMenu.h"
#include "game/GameSettings.h"

/**
 * @note Address: 0x800238CC
 * @note Size: 0x50
 *
 * Sets `g_gameSettings.language` to `arg0` if it's 1 or 2 (Japanese/
 * English?), else defaults to 1, then applies it via
 * MaybeSetLanguageStringTables. `arg0`'s real type is `s32` - m2c's
 * own `s8` guess made the initial `== 1` compare need an extra
 * `extsb` retail's disasm doesn't have.
 *
 * TRUE 100% - rawdiff IDENTICAL.
 */
void fn_800238CC(s32 arg0) {
    if (arg0 == 1 || arg0 == 2) {
        g_gameSettings.language = (u8) arg0;
    } else {
        g_gameSettings.language = 1;
    }
    MaybeSetLanguageStringTables(g_gameSettings.language);
}
