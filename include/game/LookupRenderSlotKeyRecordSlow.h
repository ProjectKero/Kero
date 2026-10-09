#ifndef GAME_LOOKUPRENDERSLOTKEYRECORDSLOW_H
#define GAME_LOOKUPRENDERSLOTKEYRECORDSLOW_H

#include <dolphin/types.h>
#include "game/AnimSkeleton.h"
#include "game/RenderSlotKeyTable.h"
#include "game/InsertRenderSlotKeyRecordSlow.h"
#include "game/ResetRenderSlotLookupTable.h"

AnimSkeleton *LookupRenderSlotKeyRecordSlow(RenderSlotKeyTable *table, const char *key, void **outData);

#endif
