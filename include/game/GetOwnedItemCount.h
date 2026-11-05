#ifndef GAME_GETITEMPURCHASECOUNT_H
#define GAME_GETITEMPURCHASECOUNT_H

#include <dolphin/types.h>
#include "game/SaveSlotState.h"

struct SaveSlotData;

s32 GetOwnedItemCount(struct SaveSlotData *save, s32 item);

#endif
