#ifndef GAME_SPIDERWEB_H
#define GAME_SPIDERWEB_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/SpiderwebExtraData.h"

s32 HitSpiderWeb(Actor *target, Actor *mover, Vec *moverPos);
void TickSpiderWeb(void *a, Actor *b);
s32 TickSpiderWebLaunch(void *a, Actor *b, SpiderwebExtraData *sub);

#endif
