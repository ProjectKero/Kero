#ifndef GAME_SETLANGUAGESTRINGTABLES_H
#define GAME_SETLANGUAGESTRINGTABLES_H

#include <dolphin/types.h>
#include "game/GameSystem.h"
#include "game/GameSystem_2.h"
#include "game/LanguageMenu.h"
#include "game/FrontEnd.h"

/* Applies a language ID (real range/meaning not fully confirmed - values 1
 * and 2 are known-valid from game/OptionsLanguageSetting.c's own sanity
 * check) to the game's active string tables. */
void SetLanguageStringTables(s32 language);

#endif
