#ifndef GAME_PARTICLEBLADES_H
#define GAME_PARTICLEBLADES_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include <dolphin/mtx.h>

struct SceneView;

void DrawParticleBlades(struct SceneView *view, Actor *node, void *item);

void DrawParticleChannelQuads(struct SceneView *view, Actor *node, void *item);

s32 SetActorTexturedBlendState(void *ctx);

void GetInverseViewRotation(void *arg0, void *arg1, Mtx44 mtx);

/* The particle quads' texture-coordinate tables: rows of four s16 (left and right
 * texture coordinates, then top and bottom), picked by a task's `vertexArray`. */
extern s16 g_ringUvRows[38][4];

#endif
