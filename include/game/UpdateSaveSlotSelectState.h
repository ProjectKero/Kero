#ifndef GAME_UPDATESAVESLOTSELECTSTATE
#define GAME_UPDATESAVESLOTSELECTSTATE

#include <dolphin/types.h>

/* Real 1-arg signature (game/SaveSlotSelectState.c, .text:0x8009D3E4) -
 * `elapsedFrames` real catch-up-frame count, same convention as
 * UpdateShopState/UpdateCourseSelectState. */
void UpdateSaveSlotSelectState(s32 elapsedFrames);

#endif
