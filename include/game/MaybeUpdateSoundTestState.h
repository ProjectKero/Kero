#ifndef GAME_MAYBEUPDATESOUNDTESTSTATE
#define GAME_MAYBEUPDATESOUNDTESTSTATE

#include <dolphin/types.h>

/* Real 1-arg signature (s32 elapsedFrames) - was void(void), a stale
 * placeholder (dropped a real argument). Matches this project's own
 * established `MaybeUpdateXState(s32 elapsedFrames)` convention (see
 * e.g. game/MaybeUpdateHolePreviewState.c). */
void MaybeUpdateSoundTestState(s32 elapsedFrames);

#endif
