#ifndef GAME_PARTICLEBLADES_H
#define GAME_PARTICLEBLADES_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include <dolphin/mtx.h>
#include "game/Scene.h"

struct SceneView;

void DrawParticleBlades(struct SceneView *view, Actor *node, void *item);

void DrawParticleChannelQuads(struct SceneView *view, Actor *node, void *item);

struct ParticleEmitter;
s32 BeginAdditiveParticleDraw(struct ParticleEmitter *ctx);

void GetInverseViewRotation(void *item, void *node, Mtx44 mtx);

/* The particle quads' texture-coordinate tables: rows of four s16 (left and right
 * texture coordinates, then top and bottom), picked by a task's `vertexArray`. */
extern s16 g_ringUvRows[38][4];

struct SceneView;

void DrawEmptyParticleItem(struct SceneView *view, Actor *node, void *item);

#endif
