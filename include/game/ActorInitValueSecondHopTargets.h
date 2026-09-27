#ifndef _GAME_ACTORINITVALUESECONDHOPTARGETS
#define _GAME_ACTORINITVALUESECONDHOPTARGETS

#include <dolphin/types.h>
#include "game/Actor.h"
#include "musyx/musyx.h"

void ForwardToFn800CD028(void);
void ForwardOffsetToThunk800CD5B4(Actor *actor);
void ForwardToThunk800CD3A8(SND_VOICEID vid);

#endif
