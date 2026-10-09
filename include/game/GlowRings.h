#ifndef GAME_GLOWRINGS_H
#define GAME_GLOWRINGS_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/DepthSortedDrawList.h"
#include "game/Scene.h"

/* Shows the level's glow rings at `pos` for two seconds. `unused` is passed
 * by the caller (a float strength) but never read. */
s32 ShowGlowRingsAt(Vec *pos, f32 unused);

void DrawGlowRings(SceneView *view, Actor *node, void *item);
s32 TickFadeOutCountdown(void *self, f32 delta);

#endif
