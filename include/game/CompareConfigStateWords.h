#ifndef GAME_COMPARECONFIGSTATEWORDS
#define GAME_COMPARECONFIGSTATEWORDS

#include <dolphin/types.h>

/* The body never reads its argument, but the callers (TickActorCode0C and
 * the Blizzard Monster's swirl state) set up r3 with the config word index
 * before the call: a dead-but-real parameter, as in SetConfigStateWord. */
s32 CompareConfigStateWords(s32 arg);

#endif
