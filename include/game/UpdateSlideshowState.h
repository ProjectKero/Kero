#ifndef GAME_UPDATESLIDESHOWSTATE
#define GAME_UPDATESLIDESHOWSTATE

#include <dolphin/types.h>

/* Real 1-arg signature (s32 elapsedFrames) - was void(void), a stale
 * placeholder (dropped a real argument). Matches this project's own
 * established `UpdateXState(s32 elapsedFrames)` convention. */
void UpdateSlideshowState(s32 elapsedFrames);

#endif
