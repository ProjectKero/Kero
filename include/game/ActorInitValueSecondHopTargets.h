#ifndef _GAME_ACTORINITVALUESECONDHOPTARGETS
#define _GAME_ACTORINITVALUESECONDHOPTARGETS

#include <dolphin/types.h>
#include "game/Actor.h"
#include "musyx/musyx.h"

void RemoveSoundListenerThunk(void);
void RemoveActorSoundEmitter(Actor *actor);
void KeyOffSfxVoice(SND_VOICEID vid);

#endif
