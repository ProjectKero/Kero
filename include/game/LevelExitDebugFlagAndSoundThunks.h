#ifndef _GAME_LEVELEXITDEBUGFLAGANDSOUNDTHUNKS
#define _GAME_LEVELEXITDEBUGFLAGANDSOUNDTHUNKS

#include <dolphin/types.h>
#include "musyx/musyx.h"

void ForwardToCancelMusicStream(void);
BOOL AlsoForwardToSndFXKeyOff(SND_VOICEID vid);
s32 ForwardSwappedToInvokeSoundFnWithCriticalSection(s32 arg0, s32 argA, s32 argB);

#endif
