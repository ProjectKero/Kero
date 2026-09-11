#ifndef GAME_MAYBEUPDATEENDINGSTATE
#define GAME_MAYBEUPDATEENDINGSTATE

#include <dolphin/types.h>

/* Real 1-arg signature (s32 elapsedFrames) - was void(void), a stale
 * placeholder (dropped a real argument). Matches this project's own
 * established `MaybeUpdateXState(s32 elapsedFrames)` convention. */
void MaybeUpdateEndingState(s32 elapsedFrames);

#endif
