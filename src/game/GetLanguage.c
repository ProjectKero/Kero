#include <dolphin/types.h>
#include "game/GameSettings.h"
#include "game/GetLanguage.h"
#include "game/LanguageMenu.h"


/**
 * @note Address: 0x8002391C
 * @note Size: 0xC
 * @note Match: 100%
 *
 * A trivial accessor: ignores its own parameter entirely and always
 * returns `g_gameSettings.language`.
 */
s32 MaybeGetLanguage(s32 unused) {
    return g_gameSettings.language;
}

/**
 * @note Address: 0x80023928
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Resets the active language to 1 and refreshes the language string
 * tables to match.
 */
void MaybeResetLanguageToDefault(void) {
    g_gameSettings.language = GAME_LANGUAGE_ENGLISH;
    MaybeSetLanguageStringTables(GAME_LANGUAGE_ENGLISH);
}
