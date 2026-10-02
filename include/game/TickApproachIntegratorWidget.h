#ifndef GAME_TICKAPPROACHINTEGRATORWIDGET
#define GAME_TICKAPPROACHINTEGRATORWIDGET

#include <dolphin/types.h>
#include "game/ApproachValue.h"

/* Returns 1 while the value is still on its way, 0 once it has reached the target. */
s32 TickApproachIntegratorWidget(ApproachValue *approach);

#endif
