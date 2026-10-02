#ifndef GAME_STATEASSETTABLE_H
#define GAME_STATEASSETTABLE_H

#include <dolphin/types.h>

/* DVD asset path (format string) per game state or course; NULL where a
 * slot is unused. States pass &g_stateAssetTable[i] to LoadStateScene, and
 * OpRequestGameStateTransition only allows a slot that is non-NULL. */
extern char *g_stateAssetTable[52];

#endif
