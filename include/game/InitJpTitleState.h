#ifndef GAME_INITJPTITLESTATE
#define GAME_INITJPTITLESTATE

#include <dolphin/types.h>
#include "game/JpTitleState.h"

void InitJpTitleState(void);

/* The JP title state, allocated by InitJpTitleState and freed by
 * ExitJpTitleState; NULL otherwise. */
extern JpTitleState *g_jpTitleState;

#endif
