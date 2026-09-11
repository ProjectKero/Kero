#ifndef GAME_MAYBEUPDATESAVESLOTSELECTSTATE
#define GAME_MAYBEUPDATESAVESLOTSELECTSTATE

#include <dolphin/types.h>

/* Real 1-arg signature (game/SaveSlotSelectState.c, .text:0x8009D3E4) -
 * `elapsedFrames` real catch-up-frame count, same convention as
 * MaybeUpdateShopState/MaybeUpdateCourseSelectState. */
void MaybeUpdateSaveSlotSelectState(s32 elapsedFrames);

#endif
