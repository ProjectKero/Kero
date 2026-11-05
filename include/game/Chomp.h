#ifndef GAME_CHOMP_H
#define GAME_CHOMP_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"

Actor *AttachCallbackAnimation(Actor *actor, void *callback);

void TickChomp(Scene *scene, Actor *actor);

/* launchYaw/yawSpread are stored into 16-bit fields. The only caller is
 * OpSetChompLaunch, which forwards script argument words. */
void SetChompLaunch(void *actor, s32 launchYaw, s32 yawSpread, f32 maxSpeed);

Actor *InitChomp(Actor *ctx);

#endif
