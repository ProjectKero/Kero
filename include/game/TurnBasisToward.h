#ifndef GAME_TURNBASISTOWARD
#define GAME_TURNBASISTOWARD

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/BuildSideBasisFromDirection.h"

DirectionBasis *TurnBasisToward(DirectionBasis *basis, Vec *from, Vec *a, Vec *b, f32 turn);

#endif
