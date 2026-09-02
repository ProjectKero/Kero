#ifndef GAME_GAMESETTINGS_H
#define GAME_GAMESETTINGS_H

#include <dolphin/types.h>

/* Small persistent settings blob (lbl_8029C060, real .sbss storage
 * defined in game/OSInternalStateGap1a.c). Field layout confirmed via
 * every real reader/writer across the project:
 *  - soundModeOffset: MainLoop.c seeds it as `(OSGetSoundMode()!=0)+4`
 *    (so 4 or 5); game/InitSoundEngineState.c copies it verbatim into
 *    the sound engine's own +0x3E flags word, then separately ORs in
 *    bit 0 there if OSGetSoundMode() is non-default - real, not
 *    guessed (both fields independently confirmed via disasm). Typed
 *    `u16` (not `s16`) because InitSoundEngineState.c's own read uses a
 *    zero-extending `lhz`, not a sign-extending `lha` - confirmed via
 *    raw_bytes_match once the field read stopped going through a
 *    `*(u16*)&` cast; MainLoop.c's own write side always goes through an
 *    explicit `*(s16*)&`/local-s16 cast already, so retyping the field
 *    itself doesn't change that store's codegen (stores don't
 *    sign/zero-extend). NOT
 *    confirmed to be the retail Options screen's own "Sound:
 *    Stereo/Mono" toggle (that reads as a user-selectable persisted
 *    preference in a real screenshot of the menu; this field is
 *    re-derived from OSGetSoundMode() fresh every boot in MainLoop.c,
 *    not loaded from save data) - if that toggle is persisted at all,
 *    its storage hasn't been found yet.
 *  - bgmVolume/seVolume: MainLoop.c always seeds both to 3;
 *    game/InitSoundEngineState.c copies them into the sound engine's
 *    own +0xB6/+0xB7 fields respectively. Strong match against a real
 *    Options-screen screenshot (Sound/BGM/SE/Vibration/Controller
 *    Type): BGM and SE both show a 4-level dot slider with the 4th
 *    (max) dot selected by default - exactly the `3` (0-indexed max of
 *    4 levels) both fields default to. Not yet independently confirmed
 *    via disasm of an in-game Options-menu setter, only the boot-time
 *    default and the sound-engine consumer.
 *  - controllerType: MainLoop.c seeds it to 0; copied into the sound
 *    engine's own +0xC8 field by game/InitSoundEngineState.c (which is
 *    a little odd for a "controller type" value living inside sound
 *    init - not fully reconciled). Matches the same screenshot's
 *    "Controller Type: A/B/C" control, default "A" (index 0).
 *  - language: the active language index, used extensively
 *    (game/LanguageSelectMenu.c's cursor seed, game/GameBoot.c's own
 *    boot-time language menu, game/OptionsLanguageSetting.c's setter,
 *    game/HubTransition.c resets it to 1, game/GetLanguage.c's
 *    MaybeGetLanguage is a trivial "return this field" accessor).
 *  - pad6: never read or written anywhere in the project so far.
 *    HYPOTHESIS (not confirmed): the same screenshot's remaining
 *    "Vibration: On/Off" toggle has no other known storage location -
 *    plausible this is it, but no code path to either byte has been
 *    found, so it's left as unconfirmed padding rather than named. */
typedef struct GameSettings {
    u16 soundModeOffset;  /* +0x0 */
    u8 bgmVolume;         /* +0x2 - 0-3, default 3 (max) */
    u8 seVolume;          /* +0x3 - 0-3, default 3 (max) */
    u8 controllerType;    /* +0x4 - 0=A/1=B/2=C, default 0 */
    u8 language;          /* +0x5 */
    u8 pad6[2];           /* +0x6-0x7 - possibly Vibration, unconfirmed */
} GameSettings;

extern GameSettings g_gameSettings;

#endif
