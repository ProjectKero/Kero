#ifndef _GAME_SOUNDCRITICALSECTION
#define _GAME_SOUNDCRITICALSECTION

#include <dolphin/types.h>

void MaybeEnterSoundCriticalSection(void);
void MaybeExitSoundCriticalSection(void);

#endif
