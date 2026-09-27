#ifndef GAME_INITSLIDESHOWSTATE
#define GAME_INITSLIDESHOWSTATE

#include <dolphin/types.h>

void InitSlideshowState(void);

/* The slideshow state, allocated by InitSlideshowState and freed by
 * ExitSlideshowState; NULL otherwise. */
extern void *g_slideshowState;

#endif
