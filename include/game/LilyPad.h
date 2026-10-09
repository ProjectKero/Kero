#ifndef GAME_LILYPAD_H
#define GAME_LILYPAD_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/LilyPadExtraData.h"

s32 HitLilyPad(Actor *target, Actor *mover, Vec *moverPos);
void TickLilyPad(Scene *scene, Actor *actor);
s32 TickLilyPadWobble(void *a, Actor *self, void *extra);
s32 TickLilyPadSwingOut(Scene *scene, Actor *actor, LilyPadExtraData *extra);

#endif
