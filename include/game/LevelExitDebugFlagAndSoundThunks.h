#ifndef _GAME_LEVELEXITDEBUGFLAGANDSOUNDTHUNKS
#define _GAME_LEVELEXITDEBUGFLAGANDSOUNDTHUNKS

#include <dolphin/types.h>
#include "musyx/musyx.h"

void StopMusicStream(void);
BOOL StopSfx(SND_VOICEID vid);
s32 PlaySfxPannedAtVolume(s32 sfxId, s32 pan, s32 volume);

#endif
