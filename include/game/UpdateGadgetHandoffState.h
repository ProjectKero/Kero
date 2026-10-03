#ifndef GAME_UPDATEGADGETHANDOFFSTATE_H
#define GAME_UPDATEGADGETHANDOFFSTATE_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/GadgetHandoffContext.h"

s32 UpdateGadgetHandoffState(Scene *scene, Actor *actor, GadgetHandoffContext *ctx);

s32 UpdateGadgetReleaseState(Scene *scene, Actor *actor, GadgetHandoffContext *ctx);

#endif
