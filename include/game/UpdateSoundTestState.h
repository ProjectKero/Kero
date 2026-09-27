#ifndef GAME_UPDATESOUNDTESTSTATE
#define GAME_UPDATESOUNDTESTSTATE

#include <dolphin/types.h>

/* Real 1-arg signature (s32 elapsedFrames) - was void(void), a stale
 * placeholder (dropped a real argument). Matches this project's own
 * established `UpdateXState(s32 elapsedFrames)` convention (see
 * e.g. game/UpdateHolePreviewState.c). */
void UpdateSoundTestState(s32 elapsedFrames);

#endif
