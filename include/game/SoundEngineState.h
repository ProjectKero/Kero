#ifndef GAME_SOUNDENGINESTATE_H
#define GAME_SOUNDENGINESTATE_H

#include <dolphin/types.h>

/* Current sound-engine sub-struct pointer (&lbl_80264280+0x18, set up by
 * game/InitSoundEngineState.c's own MaybeInitSoundEngineState). Real
 * field layout only partially confirmed: +0x3E (flags word), +0xB6/
 * +0xB7/+0xC8 (see game/GameSettings.h's bgmVolume/seVolume/
 * controllerType), +0x41 (game/LevelState.c), +4/+6 (game/
 * BasketballState.c), +0x7C (game/GetSoundEngineField.c) - not enough
 * to model as a real named struct yet,
 * left as an opaque pointer with raw-offset access at each site. */
extern void *g_soundEngineState;

#endif
