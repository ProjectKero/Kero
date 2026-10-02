#ifndef _GAME_FN_800AD458
#define _GAME_FN_800AD458

#include <dolphin/types.h>
#include "game/Scene.h"

void LoadStateScene(Scene *scene, char **path, BOOL mergeStaticNodes, void (*onLoaded)(void));

#endif
