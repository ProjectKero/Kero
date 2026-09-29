#ifndef GAME_BUILDFACINGBASISMTX44_H
#define GAME_BUILDFACINGBASISMTX44_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* Fills `dst` with a level basis around `actor`: row 1 is the world up axis,
 * row 2 the actor's horizontal heading and row 0 their cross product. */
void BuildFacingBasisMtx44(Mtx44 dst, Actor *actor);

#endif
