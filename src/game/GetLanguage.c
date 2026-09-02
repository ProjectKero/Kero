#include <dolphin/types.h>
#include "game/GameSettings.h"
#include "game/GetLanguage.h"

extern void MaybeSetLanguageStringTables(s32 language);

/**
 * @note Address: 0x8002391C
 * @note Size: 0xC
 *
 * A trivial accessor: ignores its own parameter entirely and always
 * returns `g_gameSettings.language`. True 100% (auto-integrated via
 * tools/m2c_sweep.py, byte-exact against retail).
 */
s32 MaybeGetLanguage(s32 unused) {
    return g_gameSettings.language;
}

/**
 * @note Address: 0x80023928
 * @note Size: 0x30
 *
 * Resets the active language to 1 and refreshes the language string
 * tables to match. True 100% (auto-integrated via tools/m2c_sweep.py,
 * byte-exact against retail).
 */
void MaybeResetLanguageToDefault(void) {
    g_gameSettings.language = 1;
    MaybeSetLanguageStringTables(1);
}
