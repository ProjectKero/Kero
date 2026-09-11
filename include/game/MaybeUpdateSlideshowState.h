#ifndef GAME_MAYBEUPDATESLIDESHOWSTATE
#define GAME_MAYBEUPDATESLIDESHOWSTATE

#include <dolphin/types.h>

/* Real 1-arg signature (s32 elapsedFrames) - was void(void), a stale
 * placeholder (dropped a real argument). Matches this project's own
 * established `MaybeUpdateXState(s32 elapsedFrames)` convention. */
void MaybeUpdateSlideshowState(s32 elapsedFrames);

#endif
