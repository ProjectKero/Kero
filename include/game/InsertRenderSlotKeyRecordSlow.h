#ifndef GAME_INSERTRENDERSLOTKEYRECORDSLOW_H
#define GAME_INSERTRENDERSLOTKEYRECORDSLOW_H

#include <dolphin/types.h>
#include "game/AnimSkeleton.h"
#include "game/RenderSlotKeyTable.h"

AnimSkeleton *InsertRenderSlotKeyRecordSlow(RenderSlotKeyTable *table, const char *key, void *data, s32 dataSize, void **outData);

#endif
