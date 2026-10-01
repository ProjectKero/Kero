#ifndef _GAME_FN_80073070
#define _GAME_FN_80073070

#include <dolphin/types.h>
#include "game/Actor.h"

/* Picks the prize index (0-19) the gashapon machine drops. */
u8 fn_80073070(void *save, Actor *machine);

#endif
