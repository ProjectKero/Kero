#ifndef GAME_INITJPTITLESTATE
#define GAME_INITJPTITLESTATE

#include <dolphin/types.h>

void InitJpTitleState(void);

/* The JP title state, allocated by InitJpTitleState and freed by
 * ExitJpTitleState; NULL otherwise. */
extern void *g_jpTitleState;

#endif
