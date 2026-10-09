#ifndef GAME_PARTICLEBLADES_H
#define GAME_PARTICLEBLADES_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include <dolphin/mtx.h>

void DrawParticleBlades(struct SceneView *view, Actor *node, void *item);
void DrawParticleChannelQuads(struct SceneView *view, Actor *node, void *item);
s32 SetActorTexturedBlendState(void *ctx);
void GetInverseViewRotation(void *arg0, void *arg1, Mtx44 mtx);

#endif
