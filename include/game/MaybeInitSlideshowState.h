#ifndef GAME_MAYBEINITSLIDESHOWSTATE
#define GAME_MAYBEINITSLIDESHOWSTATE

#include <dolphin/types.h>

void MaybeInitSlideshowState(void);

/* The slideshow state, allocated by MaybeInitSlideshowState and freed by
 * MaybeExitSlideshowState; NULL otherwise. */
extern void *g_slideshowState;

#endif
