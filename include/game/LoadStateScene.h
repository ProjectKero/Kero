#ifndef GAME_LOADSTATESCENE_H
#define GAME_LOADSTATESCENE_H

#include <dolphin/types.h>
#include "game/Scene.h"

void LoadStateScene(Scene *scene, char **path, BOOL mergeStaticNodes, void (*onLoaded)(void));

#endif
