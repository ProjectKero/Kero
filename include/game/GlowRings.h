#ifndef GAME_GLOWRINGS_H
#define GAME_GLOWRINGS_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/ParticleEmitter.h"

Actor *SpawnGlowRingNode(void);

struct ParticleEmitter;

/* Shows the level's glow rings at `pos` for two seconds. `unused` is passed
 * by the caller (a float strength) but never read. */
s32 ShowGlowRingsAt(Vec *pos, f32 unused);

void DrawGlowRings(SceneView *view, Actor *node, void *rawItem);
void DrawFadingTube(s32 rowIndex, f32 *from, f32 *to, u32 colorA, u32 colorB, f32 blend, f32 fade);
void DrawFadingRing(s32 rowIndex, f32 *from, f32 *to, u32 colorA, u32 colorB, f32 blend, f32 fade);
s32 TickFadeOutCountdown(struct ParticleEmitter *base, f32 delta);

#endif
