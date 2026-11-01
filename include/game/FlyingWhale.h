#ifndef GAME_FLYINGWHALE_H
#define GAME_FLYINGWHALE_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/FlyingWhaleExtraData.h"

void TickFlyingWhale(Scene *scene, Actor *actor);
s32 MoveFlyingWhaleOwner(Scene *scene, Actor *actor, FlyingWhaleExtraData *extra, f32 dt);
s32 UpdateFlyingWhaleWaiting(Scene *scene, Actor *unused, FlyingWhaleExtraData *ctx);

/* How close the frog has to land, per ring (SetFlyingWhaleRing). */
extern f32 g_flyingWhaleRingRadii[4];

#endif
