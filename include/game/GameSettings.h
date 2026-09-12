#ifndef GAME_GAMESETTINGS_H
#define GAME_GAMESETTINGS_H

#include <dolphin/types.h>

/* Small persistent settings blob (lbl_8029C060, real .sbss storage
 * defined in game/OSInternalStateGap1a.c). Field layout confirmed via
 * every real reader/writer across the project:
 *  - soundModeOffset: MainLoop.c seeds it as `(OSGetSoundMode()!=0)+4`
 *    (so 4 or 5); game/InitSoundEngineState.c copies it verbatim into
 *    the active save slot's own +0x3E flags word (g_currentSaveSlot,
 *    see include/game/SaveSlotState.h), then separately ORs in
 *    bit 0 there if OSGetSoundMode() is non-default - real, not
 *    guessed (both fields independently confirmed via disasm). Typed
 *    `u16` (not `s16`) because InitSoundEngineState.c's own read uses a
 *    zero-extending `lhz`, not a sign-extending `lha` - confirmed via
 *    raw_bytes_match once the field read stopped going through a
 *    `*(u16*)&` cast; MainLoop.c's own write side always goes through an
 *    explicit `*(s16*)&`/local-s16 cast already, so retyping the field
 *    itself doesn't change that store's codegen (stores don't
 *    sign/zero-extend). UPDATE: bit 0 of this SAME field IS now confirmed
 *    to be the real Options menu's own editable Sound toggle after all -
 *    game/OptionsMenu.c's `MaybeUpdateSoundOptionsMenu` (phase 4 of
 *    g_hubTransitionHandlers, see game/HubTransition.c) reads/writes
 *    exactly `soundModeOffset & 1` as one of its 5 rows. A SECOND,
 *    previously-unknown single-bit toggle also lives in this field, at
 *    bit 2 - see pad6's own note below, its likely real home.
 *  - soundModeOffset bit 2: a 2nd on/off toggle the Options menu edits
 *    alongside bit 0 above (same call site, same field) - purpose not
 *    independently confirmed, but by elimination against the real
 *    Options screenshot (Sound/BGM/SE/Vibration/Controller Type, of
 *    which Sound/BGM/SE/Controller Type are all otherwise accounted for)
 *    this is very likely the "Vibration: On/Off" toggle - see pad6 below,
 *    which was this project's earlier (now superseded) guess for where
 *    that toggle lived.
 *  - bgmVolume/seVolume: MainLoop.c always seeds both to 3;
 *    game/InitSoundEngineState.c copies them into the active save
 *    slot's own +0xB6/+0xB7 fields respectively. Now independently confirmed
 *    (not just a screenshot-shape match) via game/OptionsMenu.c's own
 *    Options-menu rows 1/2, which read/write these exact fields 0-3 and
 *    push each change live via MaybeSetBgmVolume/MaybeSetSeVolume respectively.
 *  - controllerType: MainLoop.c seeds it to 0; copied into the active
 *    save slot's own +0xC8 field by game/InitSoundEngineState.c (which is
 *    a little odd for a "controller type" value living inside sound
 *    init - not fully reconciled). Now independently confirmed the same
 *    way as bgmVolume/seVolume above, via game/OptionsMenu.c's row 4
 *    (values 0-2, matching the screenshot's "Controller Type: A/B/C").
 *  - language: the active language index, used extensively
 *    (game/LanguageSelectMenu.c's cursor seed, game/GameBoot.c's own
 *    boot-time language menu, game/OptionsLanguageSetting.c's setter,
 *    game/HubTransition.c resets it to 1, game/GetLanguage.c's
 *    MaybeGetLanguage is a trivial "return this field" accessor).
 *  - pad6: still never read or written anywhere in the project. Formerly
 *    hypothesized to hold the Options screen's "Vibration" toggle -
 *    superseded now that game/OptionsMenu.c has shown that toggle is
 *    actually packed into soundModeOffset's own bit 2 instead (see
 *    above); left as genuinely unconfirmed padding. */
typedef struct GameSettings {
    u16 soundModeOffset;  /* +0x0 */
    u8 bgmVolume;         /* +0x2 - 0-3, default 3 (max) */
    u8 seVolume;          /* +0x3 - 0-3, default 3 (max) */
    u8 controllerType;    /* +0x4 - 0=A/1=B/2=C, default 0 */
    u8 language;          /* +0x5 */
    u8 pad6[2];           /* +0x6-0x7 - possibly Vibration, unconfirmed */
} GameSettings;

extern GameSettings g_gameSettings;

/* Real active values of GameSettings.language, confirmed via every real
 * setter's own validate-or-fallback-to-1 check (game/SetGameLanguage.c,
 * game/OptionsLanguageSetting.c). g_languagePreviewStrings also defines
 * French/German/Italian string data (values 3-5), but the shipped
 * selector hardcodes a 2-way English/Spanish toggle - no confirmed real
 * code path ever sets/compares against 3-5, so no named constants for
 * them here (see kero_mainloop_exoskeleton memory for the full writeup). */
typedef enum GameLanguage {
    GAME_LANGUAGE_ENGLISH = 1,
    GAME_LANGUAGE_SPANISH = 2
} GameLanguage;

#endif
