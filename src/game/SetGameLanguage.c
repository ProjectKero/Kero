#include <dolphin/types.h>
#include "game/LanguageMenu.h"
#include "game/GameSettings.h"

/**
 * @note Address: 0x800238CC
 * @note Size: 0x50
 * @note Match: 100%
 *
 * Sets `g_gameSettings.language` to `language` if it's 1 or 2 (Japanese/
 * English?), else defaults to 1, then applies it via
 * MaybeSetLanguageStringTables.
 */
void SetGameLanguage(s32 language) {
    if (language == GAME_LANGUAGE_ENGLISH || language == GAME_LANGUAGE_SPANISH) {
        g_gameSettings.language = (u8) language;
    } else {
        g_gameSettings.language = GAME_LANGUAGE_ENGLISH;
    }
    MaybeSetLanguageStringTables(g_gameSettings.language);
}
