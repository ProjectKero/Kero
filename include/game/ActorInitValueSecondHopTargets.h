#ifndef GAME_ACTORINITVALUESECONDHOPTARGETS_H
#define GAME_ACTORINITVALUESECONDHOPTARGETS_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "musyx/musyx.h"
#include "game/Scene.h"

void RemoveSceneSoundListener(void);
void RemoveActorSoundEmitter(Actor *actor);
void KeyOffSfxVoice(SND_VOICEID vid);
void UpdateSceneSoundListener(Scene *scene);

#endif
