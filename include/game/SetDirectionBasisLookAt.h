#ifndef GAME_SETDIRECTIONBASISLOOKAT_H
#define GAME_SETDIRECTIONBASISLOOKAT_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/BuildSideBasisFromDirection.h"

/* SetSceneCameraLookAt for a DirectionBasis: aims `basis` from `eye` at
 * `target` with `up` as the up hint. Returns FALSE (leaving it alone) when
 * they coincide or `up` cannot be made perpendicular. */
BOOL SetDirectionBasisLookAt(DirectionBasis *basis, Vec *eye, Vec *target, Vec *up);

#endif
