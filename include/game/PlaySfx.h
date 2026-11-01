#ifndef GAME_PLAYSFX_H
#define GAME_PLAYSFX_H

#include <dolphin/types.h>

void PlaySfxPanned(s32 sfxId, s32 pan);

/* Real canonical return type is s32, not void: PlaySfx is a genuine
 * tail call to StartSfxVoice (itself s32-returning) - see
 * game/InvokeMarkerCallbackE.c's own doc comment. */
s32 PlaySfx(s32 sfxId);

void PlaySfxAtVolume(s32 sfxId, s32 volume);

void PlayUISound(s32 soundId);

#endif
