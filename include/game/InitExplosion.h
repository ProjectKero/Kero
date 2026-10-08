#ifndef GAME_INITEXPLOSION_H
#define GAME_INITEXPLOSION_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ExplosionExtraData.h"

Actor *InitExplosion(Actor *parent, Actor *actor, ExplosionTemplate *tmpl, Vec *pos);

#endif
