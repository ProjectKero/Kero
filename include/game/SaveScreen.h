#ifndef _GAME_SAVESCREEN
#define _GAME_SAVESCREEN

#include <dolphin/types.h>
#include "game/SaveSlotSelectState.h"

s32 PollCardStatusChange(SaveSlotSelectState *arg0, void *arg1);
s32 PollCardStatusOrCancel(SaveSlotSelectState *arg0, void *arg1);
s32 ReprobeCardAfterUnmount(SaveSlotSelectState *arg0);
s32 RunSaveConfirmPopup(SaveSlotSelectState *arg0);

#endif
