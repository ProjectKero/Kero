#ifndef _GAME_LEVELEXITDEBUGFLAGANDSOUNDTHUNKS
#define _GAME_LEVELEXITDEBUGFLAGANDSOUNDTHUNKS

#include <dolphin/types.h>
#include "musyx/musyx.h"

void ForwardToMaybeSetDebugFlagByte0x4(void);
BOOL AlsoForwardToSndFXKeyOff(SND_VOICEID vid);

#endif
