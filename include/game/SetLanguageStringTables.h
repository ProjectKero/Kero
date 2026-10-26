#ifndef GAME_SETLANGUAGESTRINGTABLES_H
#define GAME_SETLANGUAGESTRINGTABLES_H

#include <dolphin/types.h>
#include "game/GameSystem.h"
#include "game/LanguageMenu.h"
#include "game/FrontEnd.h"

/* Applies a language ID to the game's active string tables
 * (OptionsLanguageSetting accepts 1 and 2). */
void SetLanguageStringTables(s32 language);

#endif
