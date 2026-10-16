#ifndef GAME_GAMESETTINGS_H
#define GAME_GAMESETTINGS_H

#include <dolphin/types.h>

/* The Options settings (g_gameSettings), copied into the active save slot
 * by InitSoundEngineState and back by the save code.
 *  - optionFlags: OPTION_FLAG_MONO (the Sound row) and OPTION_FLAG_RUMBLE
 *    (the Vibration row). MainLoop seeds it as `(OSGetSoundMode() != 0) + 4`:
 *    rumble on, mono when the console is set to mono. The save slot's
 *    flags word uses the same bits.
 *  - bgmVolume/seVolume: 0-3, seeded to 3; the Options rows 1 and 2.
 *  - controllerLayout: the button layout, A/B/C (0-2), seeded to 0; the
 *    Options row 4. Each layout has its own icon set.
 *  - language: the active language index (GetLanguage).
 *  - pad6: never read or written. */
#define OPTION_FLAG_MONO 0x1
#define OPTION_FLAG_RUMBLE 0x4

typedef struct GameSettings {
    u16 optionFlags;      /* +0x0: OPTION_FLAG_* */
    u8 bgmVolume;         /* +0x2 - 0-3, default 3 (max) */
    u8 seVolume;          /* +0x3 - 0-3, default 3 (max) */
    u8 controllerLayout;    /* +0x4 - 0=A/1=B/2=C, default 0 */
    u8 language;          /* +0x5 */
    u8 pad6[2];           /* +0x6-0x7 - possibly Vibration, unconfirmed */
} GameSettings;

extern GameSettings g_gameSettings;

/* Real active values of GameSettings.language, confirmed via every real
 * setter's own validate-or-fallback-to-1 check (SetGameLanguage,
 * OptionsLanguageSetting). g_languagePreviewStrings also defines
 * French/German/Italian string data (values 3-5), but the shipped
 * selector hardcodes a 2-way English/Spanish toggle - no confirmed real
 * code path ever sets/compares against 3-5, so no named constants for
 * them here. */
typedef enum GameLanguage {
    GAME_LANGUAGE_ENGLISH = 1,
    GAME_LANGUAGE_SPANISH = 2
} GameLanguage;

#endif
